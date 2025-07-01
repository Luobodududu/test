#ifndef __CONTROLLER_TASK_H__
#define __CONTROLLER_TASK_H__
#ifdef __cplusplus
extern "C" 
#endif
#include "stdint.h"
#include "protocol.h"

#define AS5600_NUM 6

// 消息定义 详见 <<裁判系统串口协议附录>>
#define JUDGE_SYS_INFO_SOF       0xA5                       // 裁判系统信息SOF
#define PC_INFO_SOF              0x5A                       // 小电脑信息SOF  
#define JUDGE_SYS_CONTROLLER_CMD 0x0302                     // 裁判系统命令ID，0x0302
#define MSG_SIZE                sizeof(judge_sys_info_s)    // 裁判系统消息长度，帧头 + 数据 + 帧尾 = 39byte
#define DATA_LEN                sizeof(controller_info_s)   // 自定义控制器信息结构体大小，也就是30字节
#define ENCODER_WORK_MODE       0x00    // 编码器工作模式
#define GYRO_WORK_MODE          0x01    // 陀螺仪工作模式

typedef enum
{
    Y_axis = 0,   // 纵向
    Z_axis = 1,   // 垂直方向
    X_axis = 2,   // 横向
    Yaw,          // Yaw轴
    Pitch,        // Pitch轴
    Roll,         // Roll轴
}as5600_id;

/**
 * @brief 自定义控制器数据结构
 * @memberof work_mode: 自定义控制器工作模式
 * @memberof angle: 自定义控制器角度数据，单位：度，长度为AS5600_NUM，即5个编码器
 * @memberof Reserved: 保留字段
 * @note     将系统命令ID作为数据的一部分，便于打包解包。
 */ 
typedef struct controller_info* controller_task_t;
typedef struct controller_info//AS5600数据包
{
    uint8_t  work_mode;              // 自定义控制器工作模式，历史遗留屎山，使自定义控制器能兼容两种工作模式
    float  angle[AS5600_NUM];        // 自定义控制器角度数据
    uint8_t  Reserved[30 - sizeof(uint8_t) - sizeof(float) * AS5600_NUM];    // 保留字段
} __attribute__((__packed__)) controller_info_s;

#define SEND_TO_JUGDE 0
#define SEND_TO_PC    1

// 自定义控制器的裁判系统串口协议格式，帧头(5byte) + 命令(2byte) + 自定义数据(30byte) + CRC16校验(2byte) = 39byte
// @memberof sys_cmd: 裁判系统命令ID，0x0302
typedef struct judge_sys_info* judge_sys_info_t;
typedef struct judge_sys_info {
    frame_header_t      header;             // 帧头
    uint16_t            sys_cmd;            // 裁判系统命令ID，0x0302
    controller_info_s   controller_info;    // 自定义控制器数据
    uint16_t            crc16;              // CRC16校验
}__attribute__((__packed__)) judge_sys_info_s;

void task(void);

#ifdef __cplusplus

#endif
#endif
