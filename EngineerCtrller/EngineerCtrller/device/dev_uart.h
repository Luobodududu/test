#include "obj.h"
#if (USE_UART == 1)
#ifndef __DEVICE_UART_H__
#define __DEVICE_UART_H__
#ifdef __cplusplus
extern "C" {
#endif

/*UART WorK Mode, 可或操作*************************************/
/* @todo: 硬件流控模式 */
#define UART_Tx_Mode          0x01 << 0
#define UART_Rx_Mode          0x01 << 1

/*UART Init Info, For User************************************/
/* Data Bits */
#define DATA_BITS_5         0x00            // 5位
#define DATA_BITS_6         0x01            // 6位
#define DATA_BITS_7         0x02            // 7位
#define DATA_BITS_8         0x03            // 8位
#define DATA_BITS_9         0x04            // 9位
/* Stop Bits */ 
#define STOP_BITS_0_5       0x00            // 0.5位
#define STOP_BITS_1         0x01            // 1位
#define STOP_BITS_1_5       0x02            // 1.5位
#define STOP_BITS_2         0x03            // 2位
/* Parity */
#define UART_PARITY_NONE         0x00       // 无校验
#define UART_PARITY_ODD          0x01       // 奇校验       
#define UART_PARITY_Even         0x02       // 偶校验
/* Flow Control */
#define UART_FLOW_CONTROL_NONE   0x00       // 无流控
#define UART_FLOW_CONTROL_RTS    0x01       // RTS
#define UART_FLOW_CONTROL_CTS    0x02       // CTS
#define UART_FLOW_CONTROL_RTS_CTS 0x03      // RTS+CTS

/* 默认配置 */
#define UART_DEFAULT_CONFIG                     \
{                                               \
    .baudrate = 115200,                         \
    .work_mode = UART_Normal_Tx_Mode | UART_Rx_Mode\
    .info_struct = {                            \
        .data_bits = DATA_BITS_8,               \
        .stop_bits = STOP_BITS_1,               \
        .parity = UART_PARITY_NONE,             \
       .flow_control = UART_FLOW_CONTROL_NONE   \
    }                                           \
}


/* 串口配置结构体 */
typedef struct dev_uart_conf* dev_uart_conf_t;
typedef struct dev_uart_conf  dev_uart_conf_s;
struct dev_uart_conf
{
    uint32_t baudrate;              // 波特率
    uint32_t tx_buff_len : 16;      // 发送缓冲区长度
    uint32_t rx_buff_len : 16;      // 接收缓冲区长度     
    struct init_info
    {
        uint16_t work_mode      : 2;    // 工作模式
        uint16_t data_bits      : 3;    // 数据位
        uint16_t stop_bits      : 2;    // 停止位
        uint16_t parity         : 2;    // 校验位
        uint16_t flow_control   : 2;    // 流控
        uint16_t reserved       : 5;    // 保留位
    }info_struct;
};

typedef struct dev_uart* dev_uart_t;
typedef struct dev_uart  dev_uart_s;

typedef struct driver_uart_ops* driver_uart_ops_t;
typedef struct driver_uart_ops  driver_uart_ops_s;
struct driver_uart_ops {
    int8_t   (*Configure)(dev_uart_t dev_uart);                                     // 配置串口, 返回0表示成功, -1表示失败
    uint16_t (*Write)(dev_uart_t self, uint8_t* data, uint16_t size);               // 发送数据, 返回实际写入字节数, 下同
    uint16_t (*Read)(dev_uart_t self, uint8_t* buff, uint16_t size);                // 轮询读取定长数据, 非必要请使用中断接收或DMA接收
    int8_t   (*DmaControl)(dev_uart_t dev_uart, uint16_t size, uint8_t direction);  // DMA控制
    /* 设置回调函数, 将在中断中回调 */
    void (*SetRxCbk)(dev_uart_t dev_uart,  pfRxIrqCbk RxIrqCbk);
    void (*SetTxcCbk)(dev_uart_t dev_uart, pfTxIrqCbk TxcIrqCbk);
};

/* 串口设备结构体 */
struct dev_uart {
    device_obj_s parent;                // UART设备父类
    const void* driver_uart_hanle;      // 串口驱动句柄
    driver_uart_ops_t ops;              // 串口设备操作集
    dev_uart_conf_s   config;           // 串口设备配置
    /*
        @todo RS485 Method / RS232 Method
        void (*RS485_Xfer)(dev_uart_t self, uint8_t* tx_buf, uint8_t* rx_buf, uint16_t len);
        void (*RS232_Xfer)(dev_uart_t self, uint8_t* tx_buf, uint8_t* rx_buf, uint16_t len);
    */
};




int8_t Uart_DeviceRegister(dev_uart_t dev_uart,
                                const driver_uart_ops_t ops,
                                const void* driver_handle,
                                char* dev_name);

dev_uart_t UART_DeviceFind(const char* dev_name);

#ifdef __cplusplus
}
#endif
#endif
#endif

