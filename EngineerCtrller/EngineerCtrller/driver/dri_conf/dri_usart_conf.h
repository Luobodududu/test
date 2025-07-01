#include "dev_uart.h"
#if (USE_UART == 1)
#ifndef __DRIVER_UART_CONFIG_H__
#define __DRIVER_UART_CONFIG_H__
#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f10x.h"
#include "drivertools.h"

#define CONF_USART_DEIVE0                                                           \
{                                                                                   \
        .USARTx = USART1,                                                           \
        .GPIO_Config_TX = {                                                         \
            .GPIOx = GPIOA,                                                         \
            .Pinx = GPIO_Pin_9,                                                     \
        },                                                                          \
        .GPIO_Config_RX = {                                                         \
            .GPIOx = GPIOA,                                                         \
            .Pinx = GPIO_Pin_10,                                                    \
        },                                                                          \
        .name = "Debugger"                                                          \
}

#define CONF_USART_DEIVE1                                                       \
{                                                                               \
    .USARTx = USART2,                                                           \
    .GPIO_Config_TX = {                                                         \
        .GPIOx = GPIOA,                                                         \
        .Pinx = GPIO_Pin_2,                                                     \
    },                                                                          \
    .GPIO_Config_RX = {                                                         \
        .GPIOx = GPIOA,                                                         \
        .Pinx = GPIO_Pin_3,                                                    \
    },                                                                          \
    .name = "Debugger_2"                                                          \
}


#ifdef __cplusplus
}
#endif
#endif
#endif
