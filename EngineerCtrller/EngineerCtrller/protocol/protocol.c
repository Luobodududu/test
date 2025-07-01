#include "protocol.h"
#include "string.h"
void ProtocolPackData(uint8_t* msg, uint8_t* data_buf, uint16_t data_len, uint8_t sof) {
// 格式化帧头
    uint16_t frame_len = HEADER_LEN + data_len + TAIL_LEN + 2;
    frame_header_p pFrameHeader = (frame_header_p)msg;
    pFrameHeader->sof = sof;
    pFrameHeader->data_length = data_len;
    if(pFrameHeader->seq++ >= 0xff) pFrameHeader->seq = 0;
// 添加校验码
    append_crc8_check_sum(msg, HEADER_LEN);             // 在帧头后添加crc8校验码(一个字节)
// 添加数据
    memcpy(&msg[HEADER_LEN+2], data_buf, data_len);        // 拷贝数据
// 格式化帧尾
    append_crc16_check_sum(msg, frame_len); // 在数据后添加crc16校验码(两个字节)
}

