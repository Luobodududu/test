#include "drivertools.h"
#define GetRCC_GPIO(GPIOx)  \
    (RCC_APB2Periph_GPIOA << (uint32_t)(((uint32_t)GPIOx - (uint32_t)GPIOA)/0x400))

/**
 * @brief GPIO、DMA、NVIC配置函数统一
 * @file drivertools.c
 * @note DMA相关中断也可能放在这里
 */

void ConfigGpio(gpio_config_t config , uint8_t Mode)
{
    RCC_APB2PeriphClockCmd(GetRCC_GPIO(config->GPIOx), ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = config->Pinx;
    GPIO_InitStructure.GPIO_Mode = Mode;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(config->GPIOx, &GPIO_InitStructure);
    GPIO_SetBits(config->GPIOx, config->Pinx);
}

void ConfigDma(dma_config_t config)
{
    DMA_InitTypeDef DMA_InitStructure;
    DMA_StructInit(&DMA_InitStructure);
    if(config->DMAx == DMA1)        RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);  
    else if(config->DMAx == DMA2)   RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA2, ENABLE);
    DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)config->dma_control.m_buff;
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)config->dma_control.p_buff;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_MemoryDataSize_Byte; /* 通常来，说设置为Byte是足够的 */
    DMA_InitStructure.DMA_Priority = config->Priority;      /* 优先级 */
    /* M to M */
    if(config->dma_control.Dma_Mode & DMA_MTM_ENABLE)
        DMA_InitStructure.DMA_M2M = DMA_M2M_Enable;
    /* Normal or Circle */
    if(config->dma_control.Dma_Mode & DMA_CIRCLE_ENABLE)
        DMA_InitStructure.DMA_Mode =DMA_Mode_Circular;
    /* Pointer Inc */
    if(config->dma_control.m_buff_size > 1)
        DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    if(config->dma_control.p_buff_size > 1)
        DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Enable;
    DMA_Init(config->DMA_Channelx, &DMA_InitStructure);
}

void configNVIC(uint8_t IRQn, uint8_t PreemptionPriority, uint8_t SubPriority)
{
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = DMA1_Channel1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_Init(&NVIC_InitStructure);
}
