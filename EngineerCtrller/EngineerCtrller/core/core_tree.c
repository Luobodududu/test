#include "core_tree.h"

avl_tree_t* core_tree;

/**
 * @brief 核心树的设备注册树销毁回调函数
 *
 * @param _devreg_tree 设备注册树
 * @note  销毁设备注册树时，会销毁该树下注册的所有设备
 */
static void core_tree_destory(void* _devreg_tree)
{
    myassert("the _device_tree is null", _devreg_tree != NULL);
    avl_tree_t* devreg_tree = (avl_tree_t*)_devreg_tree;
    devreg_tree->destory(devreg_tree);
}

/**
 * @brief 核心树哈希函数
 *
 * @param _device_tree
 * @return uint32_t 设备注册树的id
 * @note  该函数的作用是根据设备注册树的注册顺序，映射为core树的键值
 */
static uint16_t core_tree_hash(void* _device_tree)
{
    myassert("the _device_tree is null", _device_tree != NULL);
    RestoreMember(devreg_tree, devreg_tree_t, _device_tree);
    return devreg_tree->device_type;
}


/**
 * @brief 设备注册树的添加函数
 *
 * @param devreg_tree   设备注册树
 * @param device_obj    要注册的对象
 */
static void pf_devreg_tree_add(devreg_tree_t devreg_tree, void* device_obj)
{
    myassert("the devreg_tree is null", devreg_tree != NULL);
    myassert("the device_obj is null", device_obj != NULL);
    RestoreMember(devreg_tree_handle, avl_tree_t*, devreg_tree->devreg_tree_handle);
    int8_t ret = devreg_tree_handle->add(devreg_tree_handle, device_obj);
    myassert("the device is already registered", ret != -3);
}

/**
 * @brief 设备注册树的删除函数
 *
 * @param devreg_tree   设备注册树
 * @param device_obj    要注册的对象
 */
static void pf_devreg_tree_del(devreg_tree_t _devreg_tree, uint16_t device_id)
{
    myassert("the devreg_tree is null", _devreg_tree != NULL);
    myassert("the device_obj is null", _devreg_tree != NULL);
    RestoreMember(devreg_tree_handle, avl_tree_t*, _devreg_tree->devreg_tree_handle);
    devreg_tree_handle->del_node_by_key(devreg_tree_handle, device_id);
}

/**
 * @brief 设备注册树的查找函数
 *
 * @param devreg_tree   设备注册树
 * @param device_id      设备ID
 * @return device_obj_t
 */
static void* pf_devreg_tree_query(devreg_tree_t devreg_tree, uint16_t device_id)
{
    myassert("the devreg_tree is null", devreg_tree != NULL);
    void* found_device_obj = NULL;
    RestoreMember(devreg_tree_handle, avl_tree_t*, devreg_tree->devreg_tree_handle);
    found_device_obj = devreg_tree_handle->query_by_key(devreg_tree_handle, device_id);
    myassert("the device_obj is not found", found_device_obj != NULL);
    return found_device_obj;
}

/**
 * @brief 设备注册树前序遍历
 * 
 * @param devreg_tree 设备注册树
 * @param how_to_visit 遍历方式，由User实现
 */
void pf_devreg_tree_preorder(devreg_tree_t devreg_tree, avl_visit how_to_visit)
{
    myassert("the devreg_tree is null", devreg_tree != NULL);
    RestoreMember(devreg_tree_handle, avl_tree_t*, devreg_tree->devreg_tree_handle);
    devreg_tree_handle->preorder(devreg_tree_handle, how_to_visit);
}

/**
 * @brief 初始化core层
 * @todo  考虑添加中断管理树
 */
void CORE_EXPORT(void)
{
    core_tree = avl_tree_create(sizeof(devreg_tree_t), core_tree_hash, core_tree_destory);
}

/**
 * @brief 设备注册树的注册函数
 *
 * @param device_type
 * @return devreg_tree_t
 * @note  申请设备注册树，并将设备注册树加入到核心树中
 */
devreg_tree_t devreg_tree_create(uint16_t device_type, pf_avl_hash devreg_tree_hash)
{
    avl_tree_t* devreg_tree_handle = avl_tree_create(sizeof(void* ), devreg_tree_hash, NULL);
    myassert("the devreg_tree_handle is null", devreg_tree_handle != NULL);

    ApplayMem(devreg_tree_t, devreg_tree, sizeof(devreg_tree_s));
    devreg_tree->device_type = device_type;
    devreg_tree->devreg_tree_handle = devreg_tree_handle;
    devreg_tree->device_reg = pf_devreg_tree_add;
    devreg_tree->device_del = pf_devreg_tree_del;
    devreg_tree->device_query = pf_devreg_tree_query;
    devreg_tree->device_preorder = pf_devreg_tree_preorder;
    core_tree->add(core_tree, devreg_tree);
    return devreg_tree;
}

devreg_tree_t DevRegTreeFind(uint16_t device_type)
{
    myassert("the core_tree is null", core_tree != NULL);
    return core_tree->query_by_key(core_tree, device_type);
}
