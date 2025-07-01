#ifndef __CORE_TREE_H__
#define __CORE_TREE_H__
#ifdef __cplusplus
extern "C" {
#endif

#include "AVL_Tree.h"
#include "tools.h"

/** 
 *  TODO : 考虑增加中断管理树，用于注册中断以及管理中断回调 
 *  实现思路：定义一个中断管理树以及中断描述符，中断描述符中包含中断号，中断回调函数，
*/


/**
 * @brief 设备注册树, 对AVL树形式上的封装，用于设备注册管理
 * @note 对于设备注册树的删除操作，实际是删除device_obj, 相当于此设备被回收
 *       在本框架中，由于不知道设备的具体类型，因此对于具体设备的私有数据是没办法回收的，
 *       这是一种缺陷
 * @todo 考虑将删除操作的回调函数下放到设备层去实现，触发删除时回调到设备层完成对设备私有数据的回收
 */
typedef struct devreg_tree* devreg_tree_t;
typedef struct devreg_tree  devreg_tree_s;
struct devreg_tree {
    void* devreg_tree_handle;
    uint16_t   device_type;

    void (*device_reg)(devreg_tree_t devreg_tree, void* device_obj);
    void (*device_del)(devreg_tree_t devreg_tree, uint16_t device_id);
    void* (*device_query)(devreg_tree_t devreg_tree, uint16_t device_id);
    void (*device_preorder)(devreg_tree_t devreg_tree, avl_visit hwtovisit);
};



void CORE_EXPORT(void);
devreg_tree_t devreg_tree_create(uint16_t device_type, 
                                    pf_avl_hash hash);
devreg_tree_t DevRegTreeFind(uint16_t device_type);

#ifdef __cplusplus
}
#endif
#endif
