#include "SerialDbg.h"

uint16_t SerialDbg_Write(Serial_dbg_t Serial_dbg, uint8_t* info, uint16_t size)
{
    return Serial_dbg->dev_uart->ops->Write(Serial_dbg->dev_uart, info, size);
}

uint16_t SerialDbg_PollReads(Serial_dbg_t Serial_dbg, uint8_t* buff, uint16_t size)
{
    return Serial_dbg->dev_uart->ops->Read(Serial_dbg->dev_uart, buff, size);
}

/**
 * @brief 串口调试器初始化
 * 
 * @param name 设备名
 * @return None. 
 */
int8_t SerialDbgInit(Serial_dbg_t Serial_dbg, char* name)
{
    Serial_dbg->__this__ = Serial_dbg;      // this指针绑定
    Serial_dbg->dev_uart = UART_DeviceFind(name);
    Serial_dbg->dev_uart->config.baudrate = 115200;
    Serial_dbg->dev_uart->config.info_struct.data_bits = DATA_BITS_8;
    Serial_dbg->dev_uart->config.info_struct.stop_bits = STOP_BITS_1;
    Serial_dbg->dev_uart->config.info_struct.parity = UART_PARITY_NONE;
    Serial_dbg->dev_uart->config.info_struct.flow_control = UART_FLOW_CONTROL_NONE;
    Serial_dbg->dev_uart->config.info_struct.work_mode = UART_Tx_Mode | UART_Rx_Mode;
    if(Serial_dbg->dev_uart->ops->Configure(Serial_dbg->dev_uart) != -1)
    {
        Serial_dbg->ops.Write = SerialDbg_Write;
        Serial_dbg->ops.PollReads = SerialDbg_PollReads;
        return 0;
    }
    else 
    {
        myLog("serail debugger init fail", 0);
        return -1;
    }
}
