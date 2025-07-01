#ifndef __OBJ__H
#define __OBJ__H
#ifdef __cplusplus
extern "C" {
#endif

/*include files ***********************************************/
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tools.h"
#include "CoreList.h"
#include "AVL_Tree.h"
#include "core_config.h"


/**
 * @brief   设备类型
 * @note    这个枚举变量不能使用宏定义代替，起到类型检查的作用
 */
typedef enum {
    DEVICE_PIN = 0,         // Pin设备
    DEVICE_UART,            // USART设备
    DEVICE_I2C,             // I2C设备
    DEVICE_SPI,             // SPI设备
    UNKNOWTYPE,             // 未知类型
}device_type_e;

typedef struct device_obj*  device_obj_t;
typedef struct device_obj   device_obj_s;
typedef void (*pfRxIrqCbk)(device_obj_t dev_obj, void* argv, uint16_t size);
typedef void (*pfTxIrqCbk)(device_obj_t dev_obj, void* argv, uint16_t size);
/* 设备父类结构体 */
struct device_obj {
    void*               device_handle;      //  设备类句柄
    struct list_head    dev_node;           //  设备节点
    uint16_t            device_type;        //  设备类型
    const char*         name;               //  设备名称
    uint16_t            device_id;          //  设备ID
    pfRxIrqCbk          RxIrqCbk;           //  接收中断回调函数
    pfTxIrqCbk          TxIrqCbk;           //  发送中断回调函数
};

/* 设备表结构体, 记录设备注册信息 */
typedef struct dev_list* dev_list_t;
typedef struct dev_list  dev_list_s;
struct dev_list {
    struct list_head dev_list;      //  设备表, 存储设备节点
    struct list_head list_head;     //  指向下一张设备表
    uint16_t   device_type;         //  设备类型
    uint16_t   device_cnt;          //  设备数量
    void (*Destroy)(dev_list_t dev_list);
    int16_t (*DeviceReg)(dev_list_t dev_list, device_obj_t dev_obj);
    int8_t (*DeviceDel)(dev_list_t dev_list, device_obj_t dev_obj);
    device_obj_t (*DeviceQuery)(dev_list_t dev_list, const char* name);
};

/* 中断类型 */
typedef enum {
    IRQ_EXTI = 0,
    IRQ_CNT,
    IRQ_RX,
    IRQ_TX,
    UNKNOWIRQ,      // 未知中断类型
}irq_type_e;

/* 中断类型树结构体，以中断类型作为键，以设备对象作为值 */
typedef struct irq_tree* irq_tree_t;
typedef struct irq_tree  irq_tree_s;
struct irq_tree {
    avl_tree_t  irq_tree;       // 注意，该类型不是指针，这是我编程风格上的不注意
    uint16_t    irq_type;       // 中断类型
};

/*设备管理层API*************************************************************************/
device_obj_t DeviceObjFind(uint16_t device_type, const char* name);
int8_t DeviceObjRegister(device_obj_t device_obj,
                        uint16_t device_type,
                        char* name,
                        void* device_handle);



#ifdef __cplusplus
}
#endif
#endif