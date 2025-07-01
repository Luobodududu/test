#include "al_encoder.h"
#include "EWMA.h"
typedef struct al_encoder_private* al_encoder_private_t;
typedef struct al_encoder_private  al_encoder_private_s;
struct al_encoder_private
{
    al_encoder_ops_t ops;
    uint8_t status;
    float InitAngle;                //初始角度
    float OriginalAngle;            //原始角度
    float LastOriginalAngle;        //上一次原始角度
    float TotalAngle;               //累计角度
    float LastTotalAngle;           //上一次累计角度
    float EWMA_filteringAngle;           //滤波后角度
    int32_t encoder_turns;          //转数
};

static void _SetInitAngle(al_encoder_t al_encoder, float angle)
{
    RestoreMember(encoder_private, al_encoder_private_t, al_encoder->__private__);
    if(angle > 180)
        angle -= 360;
    else if(angle < -180)
        angle += 360;
    encoder_private->InitAngle = angle;
}

static float _GetTotalAngle(al_encoder_t al_encoder)
{
    RestoreMember(encoder_private, al_encoder_private_t, al_encoder->__private__);
    encoder_private->OriginalAngle = encoder_private->ops->ReadOriginalAngle(al_encoder);
    if(encoder_private->OriginalAngle - encoder_private->LastOriginalAngle > 180)
        encoder_private->encoder_turns--;
    else if(encoder_private->OriginalAngle - encoder_private->LastOriginalAngle < -180)
        encoder_private->encoder_turns++;

    encoder_private->TotalAngle = encoder_private->encoder_turns * 360 
                                    + encoder_private->OriginalAngle
                                    - encoder_private->InitAngle;
    encoder_private->LastOriginalAngle = encoder_private->OriginalAngle;
    return encoder_private->TotalAngle;
}

static float _GetRelateAngle(al_encoder_t al_encoder)
{
    RestoreMember(encoder_private, al_encoder_private_t, al_encoder->__private__);
    encoder_private->OriginalAngle = encoder_private->ops->ReadOriginalAngle(al_encoder);
    if(encoder_private->OriginalAngle - encoder_private->LastOriginalAngle > 180)
        encoder_private->encoder_turns--;
    else if(encoder_private->OriginalAngle - encoder_private->LastOriginalAngle < -180)
        encoder_private->encoder_turns++;
    encoder_private->LastOriginalAngle = encoder_private->OriginalAngle;
    float relate_angle = encoder_private->OriginalAngle - encoder_private->InitAngle;
    return relate_angle;
}

static float _GetfilteringAngle(al_encoder_t al_encoder)//新增加，改动了private和al_encoder结构体
{   
    EWMA Data;
    ewma_init(&Data,0.3);
    RestoreMember(encoder_private, al_encoder_private_t, al_encoder->__private__);
    encoder_private->OriginalAngle = encoder_private->ops->ReadOriginalAngle(al_encoder);
    if(encoder_private->OriginalAngle - encoder_private->LastOriginalAngle > 180)
        encoder_private->encoder_turns--;
    else if(encoder_private->OriginalAngle - encoder_private->LastOriginalAngle < -180)
        encoder_private->encoder_turns++;

    encoder_private->TotalAngle = encoder_private->encoder_turns * 360 
                                    + encoder_private->OriginalAngle
                                    - encoder_private->InitAngle;
    encoder_private->LastOriginalAngle = encoder_private->OriginalAngle;

        encoder_private->EWMA_filteringAngle = ewma_update(&Data,encoder_private->TotalAngle);
        return encoder_private->EWMA_filteringAngle;
}

static uint8_t _GetStatus(al_encoder_t al_encoder)
{
    RestoreMember(encoder_private, al_encoder_private_t, al_encoder->__private__);
    encoder_private->status = encoder_private->ops->CheckSelf(al_encoder);
    return encoder_private->status;
}

static void _Init(al_encoder_t al_encoder)
{
    RestoreMember(encoder_private, al_encoder_private_t, al_encoder->__private__);
    encoder_private->ops->__Init__(al_encoder);
}


void al_encoder_register(al_encoder_t al_encoder, //操作角度
                            al_encoder_ops_t encoder_ops, //操作
                            void* module_encoder_handler, 
                            char* device_name)
{
    ApplayMem(al_encoder_private_t, encoder_private, sizeof(al_encoder_private_s));
    encoder_private->ops = encoder_ops;             //绑定操作函数
    al_encoder->__private__ = encoder_private;      //绑定私有数据？？？？重复绑定？？？
    al_encoder->module_encoder_handler = module_encoder_handler;//绑定模块数据
    /* 绑定方法 */
    al_encoder->__Init__ = _Init;
    al_encoder->GetStatus = _GetStatus;
    al_encoder->GetTotalAngle = _GetTotalAngle;
    al_encoder->SetInitAngle = _SetInitAngle;
    al_encoder->GetRelateAngle = _GetRelateAngle;
    al_encoder->GetfilteringAngle = _GetfilteringAngle;
    al_encoder->GetOrginalAngle = encoder_ops->ReadOriginalAngle;
    ModuleAlRegister(&al_encoder->parent, device_name, al_encoder);
}

al_encoder_t EncoderFind(char* device_name)
{
    module_obj_t encoder_obj = ModuleFind(device_name);
    if(encoder_obj != NULL)
        return (al_encoder_t)(encoder_obj->module_handler);
    else
        return NULL;
}
