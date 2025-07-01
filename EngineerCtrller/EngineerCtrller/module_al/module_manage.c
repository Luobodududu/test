#include "module_manage.h"

/**
 * @brief 模块管理文件
 * @file  module_manage.c
 * @note  实际上只是将模块节点连接起来, 用于查找模块
 */

static module_obj_s module_obj_entry = 
{
    .list = LIST_HEAD_INIT(module_obj_entry.list),
    .name = "\0",       // 随便取的名字，一般来说越短越好，减少内存占用
    .module_handler = NULL,
};

void ModuleAlRegister(module_obj_t module_obj, 
                        char* name, 
                        void* module_handler)
{
    module_obj->name = name;        
    module_obj->module_handler = module_handler;
    INIT_LIST_HEAD(&module_obj->list);
    list_add(&module_obj->list, &module_obj_entry.list);      
}

module_obj_t ModuleFind(char* name)
{
    module_obj_t module_obj_pos = NULL;
    module_obj_t module_obj_next = NULL;
    list_for_each_entry_safe(module_obj_pos, module_obj_next, &module_obj_entry.list, list)
    {
        if(strcmp(module_obj_pos->name, name) == 0)
            return module_obj_pos;
    }
    myLog("ModuleNotFind",0);
    return NULL;
}