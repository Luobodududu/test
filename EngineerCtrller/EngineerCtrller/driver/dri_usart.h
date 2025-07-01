#include "dri_usart_conf.h"
#if (USE_UART == 1)
#ifndef __DRIVER_USART_H__
#define __DRIVER_USART_H__
#ifdef __cplusplus
extern "C" {
#endif

typedef struct dri_usart_conf* dri_usart_conf_t;
typedef struct dri_usart_conf  dri_usart_conf_s;
struct dri_usart_conf {
    USART_TypeDef*  USARTx;         // USARTx
    gpio_config_s   GPIO_Config_TX; // Tx引脚配置
    gpio_config_s   GPIO_Config_RX; // Rx引脚配置
    char*           name;           // 设备名称
};

typedef struct dri_usart* dri_usart_t;
typedef struct dri_usart  dri_usart_s;
struct dri_usart {
    dev_uart_s       parent;        // 父类
    dri_usart_conf_t conf;          // 配置
    
};

void Dri_USART_EXPORT(void);

#ifdef __cplusplus
}
#endif
#endif
#endif
