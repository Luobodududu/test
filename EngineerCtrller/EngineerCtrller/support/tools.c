#include "tools.h"

void deal_func(char* discription, char* file, int line, deal_type_e deal_type)
{
    uint8_t flag = 1;

    do
    {
        if(flag) 
        {
            flag ^= 1;
            printf("failed: %s\r\n, file: %s, line: %d\r\n", discription, file, line);
        }
    } while (deal_type);
}

