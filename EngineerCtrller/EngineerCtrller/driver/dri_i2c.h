#include "dri_i2c_conf.h"
#if     (USE_I2C == 1)
#ifndef __BSP_I2C_H__
#define __BSP_I2C_H__
#ifdef __cplusplus
extern "C" {
#endif


/* STM32 硬件配置结构体 */
typedef struct dirver_i2c_bus_config* dirver_i2c_bus_config_t;
typedef struct dirver_i2c_bus_config  dirver_i2c_bus_config_s;
struct dirver_i2c_bus_config {
    I2C_TypeDef*    I2Cx;
    gpio_config_s   GPIO_Config_SCL;
    gpio_config_s   GPIO_Config_SDA;
    uint8_t         work_mode;
    char*           device_name;
};

/* I2C 驱动结构体 */
typedef struct driver_i2c_bus* driver_i2c_bus_t;
typedef struct driver_i2c_bus  driver_i2c_bus_s;
struct driver_i2c_bus {
    i2c_bus_device_s i2c_bus_device;    /* I2C 设备结构体父类*/
    dirver_i2c_bus_config_t config;     /* I2C 硬件配置结构体 */
};

void Driver_I2C_Export(void);

#ifdef __cplusplus
}
#endif
#endif
#endif
