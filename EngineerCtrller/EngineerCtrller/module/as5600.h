#include "al_encoder.h"

#ifndef __AS5600__H
#define __AS5600__H

#include "dev_i2c.h"

#define AS5600_I2C_ADDR 0x36
#define AS5600_WADDR    ((AS5600_I2C_ADDR << 1) | 0x00)
#define AS5600_RADDR    AS5600_WADDR ^ 0x01

typedef enum
{
  AS5600_OK,                //正常
  AS5600_NoRet_ERR,         //没有返回数据
  AS5600_MH_ERR = 3,        //磁场太强    
  AS5600_ML_ERR = 4,        //磁场太弱
  AS5600_NM_ERR = 5,        //检测不到磁场
}as5600_staus_e;

typedef enum
{
  regAngleH = 0x0e,         //角度高八位
  regAngleL = 0x0f,         //角度低八位
  AS5600_STATUS_REG = 0x0B, //状态寄存器
}AS5600_Reg_def_e;

typedef struct module_as5600* module_as5600_t;
typedef struct module_as5600  module_as5600_s;
struct module_as5600
{
    al_encoder_s     al_encoder;
    i2c_bus_device_t i2c_device;
};

void Module_As5600_Export(void);

#endif
