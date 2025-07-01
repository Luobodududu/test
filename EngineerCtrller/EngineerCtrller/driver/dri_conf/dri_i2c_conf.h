#include "dev_i2c.h"
#if (USE_I2C == 1)
#ifndef __BSP_I2C_CONFIG__H
#define __BSP_I2C_CONFIG__H
#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f10x.h"
#include "drivertools.h"


#define CONF_I2C_DEVICE_0               \
{                                       \
        .I2Cx = I2C1,                   \
        .GPIO_Config_SCL = {            \
            .GPIOx = GPIOB,             \
            .Pinx = GPIO_Pin_9,         \
        },                              \
        .GPIO_Config_SDA = {            \
            .GPIOx = GPIOB,             \
            .Pinx = GPIO_Pin_8,         \
        },                              \
        .work_mode = SoftWare_I2C,      \
        .device_name = "Y_axis"         \
}

#define CONF_I2C_DEVICE_1               \
{                                       \
        .I2Cx = I2C1,                   \
        .GPIO_Config_SCL = {            \
            .GPIOx = GPIOB,             \
            .Pinx = GPIO_Pin_7,         \
        },                              \
        .GPIO_Config_SDA = {            \
            .GPIOx = GPIOB,             \
            .Pinx = GPIO_Pin_6,         \
        },                              \
        .work_mode = SoftWare_I2C,      \
        .device_name = "Z_axis"         \
}

#define CONF_I2C_DEVICE_2               \
{                                       \
        .I2Cx = I2C1,                   \
        .GPIO_Config_SCL = {            \
            .GPIOx = GPIOA,             \
            .Pinx = GPIO_Pin_7,         \
        },                              \
        .GPIO_Config_SDA = {            \
            .GPIOx = GPIOA,             \
            .Pinx = GPIO_Pin_6,         \
        },                              \
        .work_mode = SoftWare_I2C,      \
        .device_name = "X_axis"         \
}

#define CONF_I2C_DEVICE_3               \
{                                       \
        .I2Cx = I2C1,                   \
        .GPIO_Config_SCL = {            \
            .GPIOx = GPIOB,             \
            .Pinx = GPIO_Pin_1,         \
        },                              \
        .GPIO_Config_SDA = {            \
            .GPIOx = GPIOB,             \
            .Pinx = GPIO_Pin_0,         \
        },                              \
        .work_mode = SoftWare_I2C,      \
        .device_name = "Yaw"       \
}

#define CONF_I2C_DEVICE_4               \
{                                       \
        .I2Cx = I2C1,                   \
        .GPIO_Config_SCL = {            \
            .GPIOx = GPIOB,             \
            .Pinx = GPIO_Pin_11,         \
        },                              \
        .GPIO_Config_SDA = {            \
            .GPIOx = GPIOB,             \
            .Pinx = GPIO_Pin_10,         \
        },                              \
        .work_mode = SoftWare_I2C,      \
        .device_name = "Pitch"       \
}

#define CONF_I2C_DEVICE_5                   \
{                                       \
        .I2Cx = I2C1,                   \
        .GPIO_Config_SCL = {            \
            .GPIOx = GPIOA,             \
            .Pinx = GPIO_Pin_1,         \
        },                              \
        .GPIO_Config_SDA = {            \
            .GPIOx = GPIOA,             \
            .Pinx = GPIO_Pin_0,         \
        },                              \
        .work_mode = SoftWare_I2C,      \
        .device_name = "Roll"       \
}

#ifdef __cplusplus
}
#endif
#endif
#endif
