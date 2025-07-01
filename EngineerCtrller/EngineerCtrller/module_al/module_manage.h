#ifndef __MODULE_MANAGE_H__
#define __MODULE_MANAGE_H__

#define MODULE_NAME_MAX_LEN 16

#include "CoreList.h"
#include "tools.h"
#include <string.h>


typedef struct module_obj* module_obj_t;
typedef struct module_obj  module_obj_s;
struct module_obj
{
    struct list_head list;          //  用于连接模块obj
    char* name;
    void* module_handler;           //  模块句柄
};

void ModuleAlRegister(module_obj_t module_obj, 
                        char* name,
                        void* module_handler);

module_obj_t ModuleFind(char* name);

#endif
