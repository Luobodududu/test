#include "utestSerialDbg.h"

//static uint8_t rx_flag = 0;
void SerialDbgCbkHandle(device_obj_t obj, uint8_t* buff, uint16_t len)
{
    char info[] = "usart interrupt\r\n";
    utest_serial_dbg.ops.Write(utest_serial_dbg.__this__, (uint8_t*)info, Awl_strlen(info));
}

void UtestSerialDbgTask(void)
{

}