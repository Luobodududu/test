#include "dri_i2c.h"
#if     (USE_I2C == 1)
#include "SysDelay.h"

/*STM32_SoftI2C相关函数*****************************************************************/
static void STM32_W_SDA(const driver_i2c_bus_t bsp_i2c_bus, const uint8_t value)
{
    GPIO_WriteBit(bsp_i2c_bus->config->GPIO_Config_SDA.GPIOx,
                    bsp_i2c_bus->config->GPIO_Config_SDA.Pinx,
                    ((BitAction)value));
    Delay_us(5);
}

static uint8_t STM32_R_SDA(const driver_i2c_bus_t bsp_i2c_bus)
{
    uint8_t value = GPIO_ReadInputDataBit(bsp_i2c_bus->config->GPIO_Config_SDA.GPIOx,
                                            bsp_i2c_bus->config->GPIO_Config_SDA.Pinx);
    Delay_us(5);
    return value;
}

static void STM32_W_SCL(const driver_i2c_bus_t bsp_i2c_bus, const uint8_t value)
{
    GPIO_WriteBit(bsp_i2c_bus->config->GPIO_Config_SCL.GPIOx,
                    bsp_i2c_bus->config->GPIO_Config_SCL.Pinx,
                    (BitAction)value);
    Delay_us(5);
}

__USED static uint8_t STM32_R_SCL(const driver_i2c_bus_t bsp_i2c_bus)
{
    uint8_t value = GPIO_ReadInputDataBit(bsp_i2c_bus->config->GPIO_Config_SCL.GPIOx,
                                            bsp_i2c_bus->config->GPIO_Config_SCL.Pinx);
    Delay_us(5);
    return value;
}

static void Driver_SoftI2C_Start(const i2c_bus_device_t bus)
{
    RestoreMember(bsp_i2c_bus, driver_i2c_bus_t, bus->driver_i2c_bus_handle);
    STM32_W_SDA(bsp_i2c_bus, 1);
    STM32_W_SCL(bsp_i2c_bus, 1);
    STM32_W_SDA(bsp_i2c_bus, 0);
    STM32_W_SCL(bsp_i2c_bus, 0);
}


static void Driver_SoftI2C_Stop(const i2c_bus_device_t bus)
{
    RestoreMember(bsp_i2c_bus, driver_i2c_bus_t, bus->driver_i2c_bus_handle);
    STM32_W_SDA(bsp_i2c_bus, 0);
    STM32_W_SCL(bsp_i2c_bus, 1);
    STM32_W_SDA(bsp_i2c_bus, 1);
}


static void  Driver_I2C_Send(const i2c_bus_device_t bus, const uint8_t data)
{
    RestoreMember(bsp_i2c_bus, driver_i2c_bus_t, bus->driver_i2c_bus_handle);
    for(uint8_t i = 0;i < 8;i++)
    {
        STM32_W_SDA(bsp_i2c_bus, data & (0x80 >> i));
        STM32_W_SCL(bsp_i2c_bus, 1);
        STM32_W_SCL(bsp_i2c_bus, 0);
    }
}

static void Driver_SoftI2C_Read(const i2c_bus_device_t bus, uint8_t* buffer)
{
    RestoreMember(bsp_i2c_bus, driver_i2c_bus_t, bus->driver_i2c_bus_handle);
    uint8_t data = 0;
    STM32_W_SDA(bsp_i2c_bus, 1);
    for(uint8_t i = 0;i < 8;i++)
    {
        STM32_W_SCL(bsp_i2c_bus, 1);
        if(STM32_R_SDA(bsp_i2c_bus) == 1) {data|= (0x80 >> i);}
        STM32_W_SCL(bsp_i2c_bus, 0);
    }
    (*buffer) = data;
}

static uint8_t Driver_SoftI2C_RecvAck(const i2c_bus_device_t bus)
{
    RestoreMember(bsp_i2c_bus, driver_i2c_bus_t, bus->driver_i2c_bus_handle);
    uint8_t AckBit = 0;
    STM32_W_SDA(bsp_i2c_bus, 1);
    STM32_W_SCL(bsp_i2c_bus, 1);
    AckBit = STM32_R_SDA(bsp_i2c_bus);
    STM32_W_SCL(bsp_i2c_bus, 0);
    return AckBit;
}

static void Driver_SoftI2C_SendAck(const i2c_bus_device_t bus,const uint8_t ack)
{
    RestoreMember(bsp_i2c_bus, driver_i2c_bus_t, bus->driver_i2c_bus_handle);
    STM32_W_SDA(bsp_i2c_bus, ack);
    STM32_W_SCL(bsp_i2c_bus, 1);
    STM32_W_SCL(bsp_i2c_bus, 0);
}

/*STM32_HardWareI2C相关函数***************************************************************/
/**
 * @todo    硬件I2C相关API实现
 */


/*初始化函数, 软硬一致***************************************************************/
/**
 * @brief I2C_Init函数，根据 init_mode
 * 
 * @param bus   I2C总线设备
 * @param init_mode 初始化模式 
 * @param Speed     时钟速度
 * @todo    软件I2C模拟从机配置待实现
 */
static void Driver_I2C_Init(const i2c_bus_device_t bus, uint32_t init_mode, uint32_t Speed)
{
    myassert("i2c bus is null", bus != NULL);
    RestoreMember(driver_i2c_bus, driver_i2c_bus_t, bus->driver_i2c_bus_handle);
    
    /* 初始化GPIO */
    ConfigGpio(&driver_i2c_bus->config->GPIO_Config_SCL, GPIO_Mode_Out_OD);
    ConfigGpio(&driver_i2c_bus->config->GPIO_Config_SDA, GPIO_Mode_Out_OD);

    I2C_InitTypeDef I2C_InitStructure;
    switch(driver_i2c_bus->config->work_mode)
    {
        case SoftWare_I2C:
            //当前架构下，软件I2C和硬件I2C合并在一个文件中
            //TODO: 
            /*
                if(I2C_Is_Slaver(init_mode)) ...
                if(I2C_Is_10_Bits(init_mode))  ...
                if(...) ...
            */
        break;

        case HardWare_I2C:
            // TODO: 硬件i2c初始化
            I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
            I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
            I2C_InitStructure.I2C_OwnAddress1 = I2C_GetSelfAddr(init_mode);
            I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
            if(init_mode & I2C_Is_Slaver(init_mode))     //  如果地址格式位为1，则10为地址模式
                I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_10bit;
            else
                I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
            I2C_InitStructure.I2C_ClockSpeed = Speed;
            I2C_Init(driver_i2c_bus->config->I2Cx, &I2C_InitStructure);
        break;
    }
}

/* 软硬件I2C相关操作函数表***************************************************************/
static driver_i2c_ops_s soft_i2c_ops =
{
    .Init       = Driver_I2C_Init,
    .start      = Driver_SoftI2C_Start,
    .stop       = Driver_SoftI2C_Stop,
    .send       = Driver_I2C_Send,
    .read       = Driver_SoftI2C_Read,
    .send_ack   = Driver_SoftI2C_SendAck,
    .recv_ack   = Driver_SoftI2C_RecvAck,
};

static driver_i2c_ops_s hard_i2c_ops =
{
    .Init = Driver_I2C_Init,
};

/* I2C driver 配置结构体*************************************************************/
static dirver_i2c_bus_config_s soft_i2c1_config[] = 
{
    CONF_I2C_DEVICE_0,
    CONF_I2C_DEVICE_1,
    CONF_I2C_DEVICE_2,
    CONF_I2C_DEVICE_3,
    CONF_I2C_DEVICE_4,
    CONF_I2C_DEVICE_5
};

/**
 * @brief Driver层I2C 设备导出函数
 * @note  该函数在main中优先调用，用于注册I2C设备到设备管理器中
 */
void Driver_I2C_Export(void)
{
    driver_i2c_ops_t ops = NULL;

    for(uint16_t i = 0;i < sizeof(soft_i2c1_config)/sizeof(soft_i2c1_config[0]);i++)
    {
        ApplayMem(driver_i2c_bus_t, bsp_i2c_bus, sizeof(driver_i2c_bus_s));
        if(soft_i2c1_config[i].work_mode == SoftWare_I2C)
        {
            ops = &soft_i2c_ops;
        }
        else if(soft_i2c1_config[i].work_mode == HardWare_I2C)
        {
            ops = &hard_i2c_ops;
        }
        else myassert("i2c work mode is error", 0);     //未知模式
        bsp_i2c_bus->config = &soft_i2c1_config[i];
        /* 注册i2c设备 */
        int8_t ret = I2C_DeviceRegister(&(bsp_i2c_bus->i2c_bus_device),ops,bsp_i2c_bus,soft_i2c1_config[i].device_name);
        myassert("i2c device register fail",ret != -1); //硬件设备注册失败
    }
}
#endif
