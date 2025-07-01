/*
 * ************************************************
 * 
 *              STM32 blink gcc demo
 * 
 *  CPU: STM32F103C8
 *  PIN: PA1
 * 
 * ************************************************
*/


#include "stm32f10x.h"          //cortex-M3
#include "dri_i2c.h"            //driver层
#include "dri_usart.h"          //driver层
#include "as5600.h"             //模块层
#include "al_encoder.h"         //模块抽象层
#include "controller_task.h"    //APP
#include "utestSerialDbg.h"     //APP

#define LED_PERIPH RCC_APB2Periph_GPIOC
#define LED_PORT GPIOC
#define LED_PIN GPIO_Pin_13




int main()
{
    Driver_I2C_Export();
    Dri_USART_EXPORT();
    Module_As5600_Export();

    while (1)
    {
        task();
    }
}
