#include "module_config.h"
#if (USE_AL_ENCODER == 1)
#ifndef __AL_ENCODER_H__
#define __AL_ENCODER_H__

#include "tools.h"
#include "module_manage.h"

/**
 * @brief 编码器抽象, 便于移植不同的编码器
 * @file  al_encoder.h
 */

typedef struct al_encoder* al_encoder_t;
typedef struct al_encoder  al_encoder_s;
struct al_encoder 
{
    module_obj_s parent;                //父类       
    void* __private__;                  //私有数据
    void* module_encoder_handler;       //编码器句柄
    /* API */
    void (*__Init__)(al_encoder_t encoder_this);
    void (*SetInitAngle)(al_encoder_t encoder_this, float angle);
    float(*GetTotalAngle)(al_encoder_t encoder_this);
    float (*GetOrginalAngle)(al_encoder_t encoder_this);
    float (*GetRelateAngle)(al_encoder_t al_encoder);
    float (*GetfilteringAngle)(al_encoder_t al_encoder);
    uint8_t (*GetStatus)(al_encoder_t encoder_this);
};

typedef struct al_encoder_ops* al_encoder_ops_t;
typedef struct al_encoder_ops  al_encoder_ops_s;
struct al_encoder_ops
{
    void (*__Init__)(al_encoder_t encoder_this);
    uint8_t (*CheckSelf)(al_encoder_t encoder_this);
    float (*ReadOriginalAngle)(al_encoder_t encoder_this);
};


void al_encoder_register(al_encoder_t al_encoder, 
                            al_encoder_ops_t encoder_ops, 
                            void* module_encoder_handler, 
                            char* device_name);

al_encoder_t EncoderFind(char* device_name);

#endif
#endif
