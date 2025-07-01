#ifndef __TOOLS_H__
#define __TOOLS_H__
#ifdef __cplusplus
extern "C" {
#endif

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

typedef enum
{
    _log = 0,
    _assert,
}deal_type_e;

#define TOOLS_DEBUG 0
#if (TOOLS_DEBUG == 1)
/**
 * @brief 断言
 * @param discription 断言描述
 * @param condition 断言条件
 */
#define myassert(discription, condition)    \
    if (!(condition)) { deal_func(discription, __FILE__, __LINE__, _assert); }
#else
#define myassert(discription, condition) (void)(condition)
#endif

/**
 * @brief 日志
 * @param discription   日志描述
 * @param condition     日志条件
 */
#define myLog(discription, condition)   \
    if (!(condition)) { deal_func(discription, __FILE__, __LINE__, _log); }
void deal_func(char* discription, char* file, int line, deal_type_e deal_type);


/**
 * @brief   申请内存
 * @param type 类型
 * @param name 名字
 * @param size 大小
 */
#define ApplayMem(type,name,size)                    \
    type name = (type)malloc(size);   \
    myassert(#name" malloc error",name !=NULL);       \
    memset(name,0,size)              

/**
 * @brief 还原成员变量
 * @note 无类型检查，很危险
 * @todo 考虑通过typeof 实现类型检查
 */

#define RestoreMember(name,type,member)\
        type name = ((type)(member))

#define Awl_strlen(str)\
    (strlen(str) + 1)


//需要开启gnu11或gnu99拓展
#define myTypeof(x) typeof(x)
#define myTypeofCheck(type,x) \
({	myTypeof(type) __tmp = x; \
	myassert(#x" is not type of "#type, __tmp == x)\
})



#ifdef __cplusplus
}
#endif
#endif
