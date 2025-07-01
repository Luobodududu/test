#include "as5600.h"

static uint8_t as5600checkSelf(al_encoder_t encoder_this)
{
    myassert("the as5600 is null",encoder_this != NULL);
    RestoreMember(as5600,module_as5600_t,encoder_this->module_encoder_handler);
    
    uint8_t status_ret = 0;         //状态返回值
    uint8_t status_get = 0;         //从AS5600中读取状态寄存器
    dev_i2c_msg_s as5600_send_msg = 
    {
        .reg_addr = AS5600_STATUS_REG,
        .buf =  &status_get,
        .len = sizeof(status_get),
        .r_o_w = I2C_MSG_READ
    };
    as5600->i2c_device->MasterXfer(as5600->i2c_device,AS5600_WADDR,&as5600_send_msg);

    if(status_get != 0 && status_get != 0xFF)                   //检查有效值
    {
        for(int i = AS5600_MH_ERR; i < AS5600_NM_ERR; i++)      //详见AS5600手册
        {
            if(status_get & (1 << i))
            {
                status_ret = i;
                return status_ret;
            }
        }
        status_ret = AS5600_OK;                 //一切正常
    }
    else                                        //值无效，通信不成功
    {
        status_ret = AS5600_NoRet_ERR;
    }
    return status_ret;
}

static float as5600ReadOringalAngle(al_encoder_t encoder_this)
{
    myassert("the as5600 is null",encoder_this != NULL);
    RestoreMember(as5600,module_as5600_t,encoder_this->module_encoder_handler);
    uint8_t buff[2] = {0};      //H8 | L8
    dev_i2c_msg_s as5600_send_msg = 
    {
        .reg_addr = regAngleH,
        .buf =  buff,
        .len = sizeof(buff),
        .r_o_w = I2C_MSG_READ
    };
    as5600->i2c_device->MasterXfer(as5600->i2c_device,
                                        AS5600_WADDR,
                                        &as5600_send_msg);
    float recv_data = (uint16_t)(buff[0] << 8) | buff[1];
    return recv_data/4096.0f*360;
   
}

void __Init__(al_encoder_t encoder_this)
{
    myassert("the as5600 is null",encoder_this != NULL);
    RestoreMember(as5600,module_as5600_t,encoder_this->module_encoder_handler);
    as5600->i2c_device->Configure(as5600->i2c_device,I2C_INIT_MODE(MasterEnable,I2C_ADD_7Bits,0x0),0);
}

static al_encoder_ops_s as5600_ops = 
{
    .__Init__ = __Init__,
    .CheckSelf = as5600checkSelf,
    .ReadOriginalAngle = as5600ReadOringalAngle,
};

static char* name[] = 
{
    "Y_axis",
    "Z_axis",
    "X_axis",
    "Yaw",
    "Pitch",
    "Roll",
};

void Module_As5600_Export(void)
{
    for(int i = 0; i < sizeof(name)/sizeof(name[0]); i++)
    {
        ApplayMem(module_as5600_t,as5600,sizeof(module_as5600_s));
        as5600->i2c_device = I2C_DeviceFind(name[i]);
        if(as5600->i2c_device == NULL)                           //如果找不到设备, 严重错误，直接卡死
        {
            myassert("the as5600 not found",as5600->i2c_device != NULL);
        }
        al_encoder_register(&as5600->al_encoder,&as5600_ops,as5600,name[i]);
    }
}
