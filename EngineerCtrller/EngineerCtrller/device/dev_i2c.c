#include "dev_i2c.h"
#if (USE_I2C == 1)

typedef struct i2c_device_private* i2c_device_private_t;
typedef struct i2c_device_private  i2c_device_private_s;
struct i2c_device_private
{
    driver_i2c_ops_t ops;   //  驱动操作接口
    uint16_t self_addr;     //  设备地址
    //soft_timer_t timer;
};

/**
 * @brief 设备层I2C初始化
 * 
 * @param bus       待初始化的I2C总线设备
 * @param init_mode 初始化参数, From- I2C_INIT_MODE(is_slaver,addr_format,selfAddr)
 * @param speed 
 */
static void Configure(i2c_bus_device_t bus, uint32_t init_Info, uint32_t speed)
{
    myassert("i2c_bus is NULL",bus != NULL);
    RestoreMember(bus_priv,i2c_device_private_t,bus->__private__);
    bus_priv->self_addr = I2C_GetSelfAddr(init_Info);
    bus_priv->ops->Init(bus, init_Info, speed);
}

static void _MasterXfer(i2c_bus_device_t bus, uint8_t device_waddr,  dev_i2c_msg_t i2c_msg)
{
    myassert("i2c_bus is NULL",bus != NULL);
    myassert("i2c_msg is NULL",i2c_msg != NULL);

    RestoreMember(bus_priv,i2c_device_private_t,bus->__private__);  //  获取私有数据？？？？？？？？？？？？？？？？？怎么做到的
    
    myassert("no ops !!",bus_priv->ops != NULL);
    myassert("ops->start is null",  bus_priv->ops->start != NULL);
    myassert("ops->send is null",   bus_priv->ops->send != NULL);
    myassert("ops->read is null",   bus_priv->ops->read != NULL);
    myassert("ops->stop is null",   bus_priv->ops->stop != NULL);
    myassert("ops->recv_ack is null", bus_priv->ops->recv_ack != NULL);
    myassert("ops->stop is null", bus_priv->ops->stop != NULL);
    uint8_t ack_bits = 1;   //用于接收应答位

    /* 指定地址 */
    bus_priv->ops->start(bus);
    bus_priv->ops->send(bus, device_waddr);
    ack_bits = bus_priv->ops->recv_ack(bus);
    myLog("slaver ret nor ack when master sending device_waddr", ack_bits != 1);
    bus_priv->ops->send(bus, i2c_msg->reg_addr);        //寄存器地址
    ack_bits = bus_priv->ops->recv_ack(bus);
    myLog("slaver ret nor ack when master sending reg_addr", ack_bits != 1);
    
    if(i2c_msg->r_o_w == I2C_MSG_READ) /* 读数据 */
    {
        uint8_t read_addr = device_waddr ^ (0x01);
        bus_priv->ops->start(bus);                  //  重复起始
        bus_priv->ops->send(bus, read_addr);        //  读模式
        ack_bits = bus_priv->ops->recv_ack(bus);
        myLog("as5600 ret nor ack when master sending", ack_bits != 1);
        for(uint8_t i = 0;i < i2c_msg->len; i++)
        {
            bus_priv->ops->read(bus, &i2c_msg->buf[i]);
            bus_priv->ops->send_ack(bus, !(i2c_msg->len - i - 1));     //   没读完发0，读完发1
        }
    }
    else if (i2c_msg->r_o_w == I2C_MSG_WRITE)       /* 写数据 */
    {
        for(uint8_t i = 0;i < i2c_msg->len; i++)
        {
            bus_priv->ops->send(bus, i2c_msg->buf[i]);
            myLog("as5600 ret nor ack when master sending",bus_priv->ops->recv_ack(bus) != 1);
        }
    }
    bus_priv->ops->stop(bus);       /* 停止 */
}

i2c_bus_device_t I2C_DeviceFind(const char* device_name)
{
    device_obj_t device_obj_found = DeviceObjFind(DEVICE_I2C, device_name);
    if(device_obj_found == NULL)    
        return NULL;
    else 
        return (i2c_bus_device_t)(device_obj_found->device_handle);
}

int8_t I2C_DeviceRegister(i2c_bus_device_t i2c_bus, 
                        const driver_i2c_ops_t ops, 
                        const void* bsp_i2c_bus, //句柄
                        char* device_name)
{
    if(i2c_bus == NULL || ops == NULL || bsp_i2c_bus == NULL || device_name == NULL) 
        return -1;

    /* 注册I2C设备 */
    ApplayMem(i2c_device_private_t, i2c_bus_priv,sizeof(i2c_device_private_s));
    i2c_bus_priv->ops = ops;
    i2c_bus->__private__ = i2c_bus_priv;//？？？？？？？？？？？？？？
    i2c_bus->driver_i2c_bus_handle = bsp_i2c_bus;
    i2c_bus->Configure = Configure;
    i2c_bus->MasterXfer = _MasterXfer;
    if(DeviceObjRegister(&i2c_bus->parent, DEVICE_I2C, device_name, i2c_bus) != -1)
        return 0;
    else
        return -1;
}
#endif
