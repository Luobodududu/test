#include "obj.h"
#if (USE_I2C == 1)
#ifndef __DRIVER_I2C_H__
#define __DRIVER_I2C_H__
#ifdef __cplusplus
extern "C" {
#endif

/*I2C_MSG_TYPE*******************************/
#define I2C_MSG_WRITE       0x01            /* 写 */
#define I2C_MSG_READ        0x01 << 1       /* 读 */
#define I2C_MSG_END         0x02

/*I2CWorkMode********************************/
#define SoftWare_I2C    0   /* 软件I2C */
#define HardWare_I2C    1   /* 硬件I2C */

/*I2C_InitMask**********************************/
#define I2C_Is_Slaver(init_mode)    (init_mode & 0x800)         /* 判断主从模式 */
#define I2C_Is_10_Bits(init_mode)   (init_mode & 0x400)         /* 判断7/10位地址模式 */
/* 获取I2C自身地址 */
#define I2C_GetSelfAddr(init_mode)      I2C_Is_10_Bits(init_mode)?(uint16_t)(init_mode & 0x3FF):(uint8_t)(init_mode & 0x7F)

/* I2C_InitInfo**********************************/
#define MasterEnable        0x00            /* 主模式 */
#define SlaverEnable        0x01 << 11      /* 从模式 */
#define I2C_ADD_7Bits       0x00            /* 7位地址模式 */
#define I2C_ADD_10Bits      0x01 << 10      /* 10位地址模式 */

/**
 * @brief 用于初始化I2C，第11位为主从位，第10位为地址格式，0:9/ 0:7位为自身地址  
 * @param is_slaver - 主从模式 -MasterEnable / SlaverEnable
 * @param addr_format - 地址格式 -I2C_ADD_7Bits / I2C_ADD_10Bits
 * @param selfAddr - 自身地址
 */
#define I2C_INIT_MODE(is_slaver,addr_format,selfAddr)\
        (uint16_t)((is_slaver) | (addr_format) | (selfAddr))


/* I2C消息配置结构体 */
typedef struct dev_i2c_msg* dev_i2c_msg_t;
typedef struct dev_i2c_msg dev_i2c_msg_s;
struct dev_i2c_msg {
    uint8_t reg_addr;       //寄存器地址
    uint8_t r_o_w;          //读写标志
    uint8_t *buf;           //数据缓冲区
    uint16_t len;           //数据长度
};

/* I2C总线设备结构体 */
typedef struct i2c_bus_device*  i2c_bus_device_t;
typedef struct i2c_bus_device   i2c_bus_device_s;
struct i2c_bus_device {
    device_obj_s parent;                  //    I2C设备父类
    const void*  driver_i2c_bus_handle;   //    底层硬件
    void*  __private__;                   //    私有数据
    /* I2C Method */
    void (*Configure)(i2c_bus_device_t bus, uint32_t init_Info, uint32_t Speed);     /* 初始化 *///？？？？？？？？？？init Info是啥？
    void (*MasterXfer)(i2c_bus_device_t bus, uint8_t device_waddr, dev_i2c_msg_t i2c_msg);   /* 主机读写 */
    //@todo 从机读写
};

/* I2C底层硬件操作结构体 */
typedef struct driver_i2c_ops*  driver_i2c_ops_t;
typedef struct driver_i2c_ops driver_i2c_ops_s;
struct driver_i2c_ops {
    void (*Init)(i2c_bus_device_t   bus, uint32_t init_mode, uint32_t Speed);   //初始化
    void (*start)(i2c_bus_device_t  bus);                                       //起始信号
    void (*stop)(i2c_bus_device_t   bus);                                       //停止信号
    void (*send)(i2c_bus_device_t   bus, uint8_t    data);                      //发送数据
    void (*read)(i2c_bus_device_t   bus, uint8_t*   buffer);                    //读取数据
    void (*send_ack)(i2c_bus_device_t   bus, uint8_t    ack);                   //发送ACK信号
    uint8_t (*recv_ack)(i2c_bus_device_t   bus);                                //接收ACK信号
};



/* API for Module */
i2c_bus_device_t I2C_DeviceFind(const char* device_name);     // module层向device层查找I2C设备
/* API for Driver */
int8_t I2C_DeviceRegister(i2c_bus_device_t i2c_bus,    // driver层向deivce层注册I2C设备
                        const driver_i2c_ops_t ops, 
                        const void* bsp_i2c_bus, 
                        char* device_name);


#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* __DRIVER_I2C_H__ */
#endif /* USE_I2C == 1 */
