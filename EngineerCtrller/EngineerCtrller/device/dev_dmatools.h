#ifndef __DEV_DMATOOLS_H__
#define __DEV_DMATOOLS_H__
#ifdef __cplusplus
extern "C" {
#endif

#include "obj.h"

/**
 * @brief DMA管理
 * @file  dev_dmatools.h
 * @note  将DMA抽象出来是一件没必要且有一定难度的事情，
 *        本文件主要用于统一规范所有设备的DMA配置、开启与关闭
 *        将所有和DMA有关的操作统一为发送，接收，M to M，以及对应的开启关闭。
 */

/*Param*/
#define DMA_TX              (0x01 << 0)   // 发送  
#define DMA_RX              (0x01 << 1)   // 接收
#define DMA_OPEN            (0x01 << 2)   // 打开DMA
#define DMA_CLOSE           (0x00 << 2)   // 关闭DMA
/*Param for Dma Dir*/
#define DMA_TX_ENABLE       DMA_TX | DMA_OPEN     // 发送使能
#define DMA_RX_ENABLE       DMA_RX | DMA_OPEN     // 接收使能
#define DMA_TX_CLOSE        DMA_TX | DMA_CLOSE    // 关闭TX DMA
#define DMA_RX_CLOSE        DMA_RX | DMA_CLOSE    // 关闭RX DMA
/*Param for DMA Work Mode */
#define DMA_MTM_ENABLE      (0x01 << 0)   // M to M传输
#define USE_TWO_BUFFER      (0x01 << 1)   // 使用双缓冲区
#define DMA_CIRCLE_ENABLE   (0x01 << 2)   // 循环传输
#define DMA_NORMAL_ENABLE   (0x00 << 2)   // 正常传输

typedef struct dma_control* dma_control_t;
typedef struct dma_control  dma_control_s;
struct dma_control {
    uint16_t             Dma_Mode : 8;  // DMA模式
    uint16_t             Dir : 8;       // DMA方向
    uint8_t*             m_buff;        // 内存地址
    uint8_t*             p_buff;        // 外设地址
    uint16_t             p_buff_size;   // 外设缓存大小
    uint16_t             m_buff_size;   // 内存缓存大小
};



#ifdef __cplusplus
}
#endif
#endif
