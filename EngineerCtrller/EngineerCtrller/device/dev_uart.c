#include "dev_uart.h"
#if(USE_UART == 1)

dev_uart_t UART_DeviceFind(const char* dev_name)
{
    device_obj_t device_obj_found = DeviceObjFind(DEVICE_UART, dev_name);
    if(device_obj_found == NULL)
        return NULL;
    else
        return (dev_uart_t)(device_obj_found->device_handle);
}

int8_t Uart_DeviceRegister(dev_uart_t dev_uart,
                                const driver_uart_ops_t ops,
                                const void* driver_handle,
                                char* dev_name)
{
    if(dev_uart == NULL || ops == NULL || driver_handle == NULL || dev_name == NULL)     
        return -1;
    dev_uart->ops = ops;
    dev_uart->driver_uart_hanle = driver_handle;
    if(DeviceObjRegister(&dev_uart->parent, DEVICE_UART, dev_name, dev_uart) != -1)
        return 0;
    else
        return -1;
}


#endif
