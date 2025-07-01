#ifndef __PROTOCOL_H__
#define __PROTOCOL_H__

#include "crc.h"

#define TAIL_LEN     CRC16_SIZE
#define HEADER_LEN   sizeof(frame_header_t)

typedef struct frame_header* frame_header_p;
typedef struct frame_header {
    uint8_t  sof;
    uint16_t data_length;
    uint8_t  seq;
    uint8_t  crc8;
}__attribute__((__packed__)) frame_header_t;


void ProtocolPackData(uint8_t* msg, uint8_t* data_buf, uint16_t data_len, uint8_t sof);


#endif
