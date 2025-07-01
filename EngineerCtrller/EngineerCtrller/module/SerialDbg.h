#ifndef __SERIALDBG_H__
#define __SERIALDBG_H__
#ifdef __cplusplus
extern "C" {
#endif

#include "dev_uart.h"

typedef struct Serial_dbg* Serial_dbg_t;
typedef struct Serial_dbg  Serial_dbg_s;

typedef struct Serial_dbg_ops* Serial_dbg_ops_t;
typedef struct Serial_dbg_ops  Serial_dbg_ops_s;
struct Serial_dbg_ops
{
    uint16_t (*Write)(Serial_dbg_t self, uint8_t* info, uint16_t size);         // 打印
    uint16_t (*PollReads)(Serial_dbg_t self, uint8_t* buff, uint16_t size);     // 轮询读取定长数据，不建议使用
};

struct Serial_dbg
{
    Serial_dbg_t        __this__;        
    dev_uart_t          dev_uart;        // 设备父类
    Serial_dbg_ops_s    ops;             // 串口操作
};

int8_t SerialDbgInit(Serial_dbg_t Serial_dbg, char* name);


#ifdef __cplusplus
}
#endif
#endif
