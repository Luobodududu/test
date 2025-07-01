#include "dri_usart.h"
#if (USE_UART == 1)

#define GetRCC_USART(USARTx)    \
    (RCC_APB1Periph_USART2 << (uint32_t)(((uint32_t)(USARTx) - (uint32_t)(USART2))/0x400))


/* 数据位配置 */
static int8_t UsartDataBitsConfig(USART_InitTypeDef* USART_InitStructure, dev_uart_conf_t config)
{
    if(config->info_struct.data_bits == DATA_BITS_8)
        USART_InitStructure->USART_WordLength = USART_WordLength_8b;
    else if(config->info_struct.data_bits == DATA_BITS_9)
        USART_InitStructure->USART_WordLength = USART_WordLength_9b;
    else return -1;     //未知模式
    return 0;
}
/* 校验位配置 */
static int8_t UsartParityConfig(USART_InitTypeDef* USART_InitStructure, dev_uart_conf_t config)
{
    if(config->info_struct.parity == UART_PARITY_NONE)
        USART_InitStructure->USART_Parity = USART_Parity_No;
    else if(config->info_struct.parity == UART_PARITY_ODD)
        USART_InitStructure->USART_Parity = USART_Parity_Odd;
    else if( config->info_struct.parity == UART_PARITY_Even)
        USART_InitStructure->USART_Parity = USART_Parity_Even;
    else return -1;
    return 0;
}
/* 停止位配置 */
static int8_t UsartStopBitsConfig(USART_InitTypeDef* USART_InitStructure, dev_uart_conf_t config)
{
    if(config->info_struct.stop_bits == STOP_BITS_0_5)
        USART_InitStructure->USART_StopBits = USART_StopBits_0_5;
    else if(config->info_struct.stop_bits == STOP_BITS_1)
        USART_InitStructure->USART_StopBits = USART_StopBits_1;
    else if(config->info_struct.stop_bits == STOP_BITS_1_5)
        USART_InitStructure->USART_StopBits = USART_StopBits_1_5;
    else if(config->info_struct.stop_bits == STOP_BITS_2)
        USART_InitStructure->USART_StopBits = USART_StopBits_2;
    else return -1;
    return 0;
}
/* 流控配置 */
static int8_t UsartFlowControlConfig(USART_InitTypeDef* USART_InitStructure, dev_uart_conf_t config)
{
    if(config->info_struct.flow_control == UART_FLOW_CONTROL_NONE)
        USART_InitStructure->USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    else if(config->info_struct.flow_control == UART_FLOW_CONTROL_RTS)
        USART_InitStructure->USART_HardwareFlowControl = USART_HardwareFlowControl_RTS;
    else if(config->info_struct.flow_control == UART_FLOW_CONTROL_CTS)
        USART_InitStructure->USART_HardwareFlowControl = USART_HardwareFlowControl_CTS;
    else if(config->info_struct.flow_control == UART_FLOW_CONTROL_RTS_CTS)
        USART_InitStructure->USART_HardwareFlowControl = USART_HardwareFlowControl_RTS_CTS;
    else return -1;
    return 0;
}

/**
 * @brief 串口阻塞接收函数
 * 
 * @param dev_uart  串口设备
 * @param buff      接收缓存区
 * @param size      接收缓存区大小
 * @return uint16_t 实际接收字节数
 */
static uint16_t _UsartRead(dev_uart_t dev_uart, uint8_t* buff, uint16_t size)
{
    uint16_t timer = 10000;
    uint16_t cnt = 0;
    RestoreMember(dri_usart,dri_usart_t,dev_uart->driver_uart_hanle);
    for(cnt = 0; cnt < size; cnt++)
    {
        while(USART_GetFlagStatus(dri_usart->conf->USARTx, USART_FLAG_RXNE) == RESET){
            if(timer-- == 0){
                return cnt;      // @todo: 很简陋的超时检测，这里应该改为软件定时器检测超时
            }
        };
        buff[cnt] = USART_ReceiveData(dri_usart->conf->USARTx);
        timer = 10000;
    }
    return 0;
}

/**
 * @brief 串口阻塞写入函数
 * 
 * @param dev_uart  串口设备
 * @param data      写缓存
 * @param size      写缓存大小
 * @return uint16_t 实际写入字节数
 */
static uint16_t _UsartWrite(dev_uart_t dev_uart, uint8_t* data, uint16_t size)
{
    uint32_t timer = 100000;
    uint16_t cnt = 0;
    RestoreMember(dri_usart,dri_usart_t,dev_uart->driver_uart_hanle);
    myassert("usart tx_data null", data != NULL);
    for(cnt = 0; cnt < size; cnt++)
    {
        USART_ClearFlag(dri_usart->conf->USARTx, USART_FLAG_TXE);
        USART_SendData(dri_usart->conf->USARTx, data[cnt]);
        while(USART_GetFlagStatus(dri_usart->conf->USARTx, USART_FLAG_TXE) == RESET){
            if(--timer == 0)
                return cnt;        // @todo: 很简陋的超时检测，这里应该改为软件定时器检测超时
        };
        timer = 10000;
    }
    return cnt;
}

void (*SetRxCbk)(dev_uart_t dev_uart,  pfRxIrqCbk RxIrqCbk);
void (*SetTxcCbk)(dev_uart_t dev_uart, pfTxIrqCbk TxcIrqCbk);

void _UsartSetRxIndicate(dev_uart_t dev_uart, pfTxIrqCbk TxcIrqCbk)
{
    
}



/**
 * @brief USART初始化函数
 *
 * @param dev_uart  串口设备
 * @param config    串口配置
 * @return int8_t   0:成功  -1:失败
 */
static int8_t _UsartConfigure(dev_uart_t dev_uart)
{
    myassert("USART is null", dev_uart != NULL);
    RestoreMember(dri_usart,dri_usart_t,dev_uart->driver_uart_hanle);
    USART_InitTypeDef USART_InitStructure;
    USART_StructInit(&USART_InitStructure);
    //DMA_InitTypeDef DMA_InitStructure;
    // if(dev_uart->config.info_struct.work_mode & (0x01 << 2))     // DMA开时钟
    // {
    //     if(dri_usart->conf->USARTx == USART1 || dri_usart->conf->USARTx == USART2 || dri_usart->conf->USARTx == USART3)
    //         RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
    //     else if(dri_usart->conf->USARTx == UART4)
    //         RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA2, ENABLE);
    // }
    /* 硬件配置 */
    if(dev_uart->config.info_struct.work_mode & UART_Tx_Mode)
    {
        USART_InitStructure.USART_Mode |= USART_Mode_Tx;
    }
    if(dev_uart->config.info_struct.work_mode & UART_Rx_Mode)
    {
        USART_InitStructure.USART_Mode |= USART_Mode_Rx;
    }
    /* 串口结构体配置 */
    if(UsartDataBitsConfig(&USART_InitStructure, &dev_uart->config) == -1  ||
        UsartStopBitsConfig(&USART_InitStructure, &dev_uart->config) == -1 ||
        UsartParityConfig(&USART_InitStructure, &dev_uart->config) == -1   ||
        UsartFlowControlConfig(&USART_InitStructure, &dev_uart->config) == -1)
    {
        myLog("Usart Config err!", 0);
        return -1;
    }
    USART_InitStructure.USART_BaudRate = dev_uart->config.baudrate;              /* 波特率配置 */
    /* 开启串口时钟 */
    if(dri_usart->conf->USARTx == USART1)
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    else
        RCC_APB1PeriphClockCmd(GetRCC_USART(dri_usart->conf->USARTx), ENABLE);
    USART_Init(dri_usart->conf->USARTx, &USART_InitStructure);  // 初始化串口
    USART_Cmd(dri_usart->conf->USARTx, ENABLE);
    if(dev_uart->config.info_struct.work_mode & UART_Tx_Mode)
    {
        ConfigGpio(&dri_usart->conf->GPIO_Config_TX, GPIO_Mode_AF_PP);
    }
    if(dev_uart->config.info_struct.work_mode & UART_Rx_Mode)
    {
        ConfigGpio(&dri_usart->conf->GPIO_Config_RX, GPIO_Mode_IPU);
    }
    return 0;
}

static driver_uart_ops_s usart_normal_ops =
{
    .Configure = _UsartConfigure,
    .Write = _UsartWrite,
    .Read = _UsartRead,
};

static dri_usart_conf_s usart_conf[] =
{
    CONF_USART_DEIVE0,
    CONF_USART_DEIVE1,
};

/**
 * @brief 导出USART设备
 * @todo  串口流控相关操作
 */
void Dri_USART_EXPORT(void)
{
    for(uint8_t i = 0; i < sizeof(usart_conf)/sizeof(usart_conf[0]); i++)
    {
        ApplayMem(dri_usart_t, dri_usart, sizeof(dri_usart_s));
        dri_usart->conf = &usart_conf[i];
        int8_t ret = Uart_DeviceRegister(&dri_usart->parent,&usart_normal_ops,dri_usart,usart_conf[i].name);
        myassert("Uart_DeviceRegister err!",ret != -1);     // 硬件设备注册失败
    }
}


#endif
