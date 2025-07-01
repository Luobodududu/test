#include "controller_task.h"
#include "al_encoder.h"
#include "SerialDbg.h"
#include "SysDelay.h"

#define DEBUG 1

/* 
    对于APP层来说，原则上应该调用模块 / 模块抽象层的接口，不得跨层调用设备层的接口，以确保程序的解耦性。
    当前的模块抽象层比较鸡肋，仅做了接口的抽象，不涉及更复杂的操作，但是对于可能频繁迭代更换的模块(
    如电机、编码器等)，仍然推荐使用模块抽象层接口，以减少APP的改动。
 */

/**
 * @brief 编码器的模块抽象层接口例程
 * @note  本例程主要实现：使用同一个编码器抽象接口，分别驱动AS5600和MT6816编码器
 */

int8_t JudgeSys_PC_SendData(uint8_t* judge_sys_info, uint8_t* data_buf, uint16_t data_len, uint8_t send_to);

controller_info_s controller_info = {
    .work_mode = ENCODER_WORK_MODE,
    .angle = {0.0f},
};

// 变量定义
judge_sys_info_s judge_sys_info = {
    .header.sof = JUDGE_SYS_INFO_SOF,
    .sys_cmd = JUDGE_SYS_CONTROLLER_CMD,
};

void task(void)
{  
    uint8_t status[AS5600_NUM] = {0};
    char* encoder_name[AS5600_NUM] = 
    {
        "Y_axis",       // 关节1
        "Z_axis",       // 关节2
        "X_axis",       // 抬升            
        "Yaw",          
        "Pitch",  
        "Roll",         
    };
    float InitAngle[AS5600_NUM] = {
        0.0f,
        143.8f,
        212.8f,
        21.7f,
        144.9f,
        35.5f,   
    };
// 定义对象
    al_encoder_t encoder[AS5600_NUM];
    Serial_dbg_s utest_serial_dbg;
    
// 对象初始化
    if(SerialDbgInit(&utest_serial_dbg, "Debugger") != 0) {
        myassert("SerialDbgInit fail!", 0);
    }

    for(uint8_t i = 0; i < AS5600_NUM; i++)//遍历设置初始角
    {
        encoder[i] = EncoderFind(encoder_name[i]);
        if(encoder[i] != NULL)
        {
            encoder[i]->__Init__(encoder[i]);
            status[i] = encoder[i]->GetStatus(encoder[i]);
            encoder[i]->SetInitAngle(encoder[i],InitAngle[i]);
        }
        else
        {
            myassert("encoder find fail!", 0);
        }  
    }


    utest_serial_dbg.ops.Write(&utest_serial_dbg, (uint8_t*)"HelloWorld!", strlen("HelloWorld!"));
    for( ; ; )
    {
        for(uint8_t i = 0;i < AS5600_NUM; i++)
        {           
            controller_info.angle[i] = encoder[i]->GetfilteringAngle(encoder[i]);
        }
// 打包后数据
        JudgeSys_PC_SendData((uint8_t*)&judge_sys_info, (uint8_t*)&controller_info, DATA_LEN, SEND_TO_JUGDE);
        utest_serial_dbg.ops.Write(&utest_serial_dbg, (uint8_t*)&judge_sys_info, MSG_SIZE);
        Delay_ms(33);

        /* 消除编译器警告 */
        (void)status;
    }
}

int8_t JudgeSys_PC_SendData(uint8_t* judge_sys_info, uint8_t* data_buf, uint16_t data_len, uint8_t send_to)
{
    frame_header_p pFrameHeader = (frame_header_p)judge_sys_info;
    if(send_to == SEND_TO_JUGDE) 
        pFrameHeader->sof = JUDGE_SYS_INFO_SOF;
    else if (send_to == SEND_TO_PC)
        pFrameHeader->sof = PC_INFO_SOF;
    else 
        return -1;
    ProtocolPackData(judge_sys_info, data_buf, data_len, pFrameHeader->sof);
    return 0;
}