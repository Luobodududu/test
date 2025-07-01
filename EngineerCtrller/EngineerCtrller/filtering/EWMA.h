#ifndef __EWMA_H__
#define __EWMA_H__

#ifdef __cplusplus
extern "C" {
#endif

/**
 * EWMA (指数加权移动平均) 滤波器结构
 * 用于实现对数据的平滑滤波处理
 */
typedef struct {
    double alpha;       // 权重系数，范围 [0,1]
    double current_ewma; // 当前EWMA值
    int initialized;    // 是否已经初始化的标志
} EWMA;

/**
 * 初始化EWMA滤波器
 * @param ewma 指向EWMA结构体的指针
 * @param alpha 权重系数，控制历史数据和新数据的权重分配
 */
void ewma_init(EWMA *ewma, double alpha);

/**
 * 更新EWMA滤波器并返回当前估计值
 * @param ewma 指向EWMA结构体的指针
 * @param new_value 新的输入数据值
 * @return 当前的EWMA估计值
 */
double ewma_update(EWMA *ewma, double new_value);

/**
 * 重置EWMA滤波器到初始状态
 * @param ewma 指向EWMA结构体的指针
 */
void ewma_reset(EWMA *ewma);


#ifdef __cplusplus
}
#endif
#endif
