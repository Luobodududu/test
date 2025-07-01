#include "obj.h"

/* 静态全局表，作为所有表的入口 */
static dev_list_s dev_list_entry = 
{
    .device_type = UNKNOWTYPE,
    .dev_list = LIST_HEAD_INIT(dev_list_entry.dev_list),
    .list_head = LIST_HEAD_INIT(dev_list_entry.list_head),
};

/* 中断树入口 */
__attribute__((used)) static avl_tree_t* irq_tree_entry;


/**
 * @brief 将设备注册进设备表
 * 
 * @param dev_list  注册表
 * @param dev_obj   注册的设备对象
 * @return int16_t  设备ID
 */
static int16_t _DeviceReg(dev_list_t dev_list, device_obj_t dev_obj)
{
    if(dev_list == NULL || dev_obj == NULL)
    {
        return -1;
    }
    list_add(&dev_obj->dev_node,&dev_list->dev_list);
    return dev_list->device_cnt++;
}

/**
 * @brief 该函数暂时无用
 * 
 * @param dev_list 
 * @param dev_obj 
 * @return int8_t 
 */
static int8_t _DeviceDel(dev_list_t dev_list, device_obj_t dev_obj)
{
    if(dev_list == NULL || dev_obj == NULL)
    {
        return -1;
    }
    list_del(&dev_obj->dev_node);
    // free(dev_obj->device_handle);        
    // free(dev_obj);
    dev_list->device_cnt--;
    return 0;
}

/**
 * @brief 该函数暂时无用
 * 
 * @param dev_list 
 * @param name 
 * @return device_obj_t 
 */
static device_obj_t _DeviceQuery(dev_list_t dev_list, const char* name)
{
    device_obj_t dev_obj_pos = NULL;
    device_obj_t dev_obj_posnext = NULL;
    /* 遍历设备表，查询设备 */
    list_for_each_entry_safe(dev_obj_pos,
                            dev_obj_posnext,
                            &dev_list->dev_list,
                            dev_node)
    {
        if(strcmp(dev_obj_pos->name, name) == 0)
        {
            return dev_obj_pos;
        }
    }
    return NULL;    /* 设备不存在 */
}
static void _DeviceDestory(dev_list_t dev_list)
{
    device_obj_t dev_obj_pos = NULL;
    device_obj_t dev_obj_posnext = NULL;
    /* 遍历设备表，删除所有设备 */
    list_for_each_entry_safe(dev_obj_pos,
                            dev_obj_posnext,
                            &dev_list->dev_list,
                            dev_node)
    {
        _DeviceDel(dev_list,dev_obj_pos);
    }
    free(dev_list);
}

/**
 * @brief   设备表创建
 * 
 * @param   device_type 创建的设备表类型
 * @return  dev_list_t  创建好的设备表
 *          NULL        设备表创建失败
 */
static dev_list_t DevListCreate(uint16_t device_type)
{
    if(device_type == UNKNOWTYPE)
    {
        myLog("device_type is illegal", 0);
        return NULL;
    }
    ApplayMem(dev_list_t,dev_list,sizeof(dev_list_s));
    if(dev_list == NULL)
        return NULL;

    /* 设备表初始化 */
    INIT_LIST_HEAD(&dev_list->dev_list);        //初始化设备表
    INIT_LIST_HEAD(&dev_list->list_head);       //初始化设备表头
    dev_list->device_type = device_type;        
    dev_list->DeviceReg = _DeviceReg;           //设备注册函数
    dev_list->DeviceDel = _DeviceDel;           //设备删除函数
    dev_list->DeviceQuery = _DeviceQuery;       //设备查询函数
    dev_list->Destroy = _DeviceDestory;         //设备表销毁函数

    /* 将设备表加入设备表链表 */
    list_add(&dev_list->list_head,&dev_list_entry.list_head);
    return dev_list;
}

/**
 * @brief 查找设备类型为device_type的设备表
 * 
 * @param device_type 设备表类型
 * @return dev_list_t 设备表对象
 *         NULL       设备表不存在
 */
static dev_list_t DeviceListFind(uint16_t device_type)
{
    dev_list_t dev_list_pos = NULL;
    list_for_each_entry(dev_list_pos,
                        &dev_list_entry.list_head,
                        list_head)
    {
        if(dev_list_pos->device_type == device_type)
        {
            return dev_list_pos;
        }
    }
    return NULL;
}

/* 供设备层调用的API**************************************************************************/
/**
 * @brief 设备查找API
 * 
 * @param   device_type     查找设备类型
 * @param   name            设备名称
 * @return  device_obj_t    对应设备，
 *          NULL            表示设备不存在
 */
device_obj_t DeviceObjFind(uint16_t device_type, const char* name)
{
    dev_list_t dev_list = DeviceListFind(device_type);
    device_obj_t dev_obj = NULL;
    if(dev_list != NULL)
    {
        dev_obj = dev_list->DeviceQuery(dev_list,name);
    }
    return dev_obj;
}

/**
 * @brief 设备注册函数，将设备注册进设备表中
 * 
 * @param device_obj    设备父类
 * @param device_type   设备类型
 * @param name          设备名
 * @param device_handle 设备句柄
 * @return int8_t       0       注册成功
 *                      -1      注册失败
 */
int8_t DeviceObjRegister(device_obj_t device_obj,   // 设备父类
                        uint16_t device_type,       // 设备类型
                        char* name,                 // 设备名称
                        void* device_handle)        // 设备句柄
{
    
    if(device_type >= UNKNOWTYPE){ 
        myLog("device_type is unkonw", 0);    
        return -1;
    }
    dev_list_t dev_list = DeviceListFind(device_type);
    if(!dev_list)       //找不到设备表，则创建新的表
    {
        dev_list = DevListCreate(device_type);
        if(!dev_list)    return -1;     //创建失败
    }
    INIT_LIST_HEAD(&device_obj->dev_node);
    device_obj->device_type = device_type;
    device_obj->name = name;
    device_obj->device_handle = device_handle;
    device_obj->device_id = dev_list->DeviceReg(dev_list,device_obj);   // 注册设备进入设备表，返回设备ID
    return 0;
}


