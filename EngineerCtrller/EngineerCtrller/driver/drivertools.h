#ifndef __DRIVERTOOLS_H__
#define __DRIVERTOOLS_H__
#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f10x.h"
#include "dev_dmatools.h"       // 用于DMA管理

typedef struct gpio_config* gpio_config_t;
typedef struct gpio_config  gpio_config_s;
struct gpio_config {
    GPIO_TypeDef* GPIOx;        // GPIOx
    uint16_t      Pinx;          // 引脚号
};

typedef struct dma_config* dma_config_t;
typedef struct dma_config  dma_config_s;
struct dma_config {
    DMA_TypeDef*         DMAx;          // DMAx
    DMA_Channel_TypeDef* DMA_Channelx;  // DMA通道
    dma_control_s        dma_control;   // DMA控制结构体
    uint32_t             Priority;      // DMA优先级
};

void ConfigGpio(gpio_config_t config, uint8_t Mode);


#ifdef __cplusplus
}
#endif
#endif
