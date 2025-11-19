#include "crc32.h"

uint32_t crc32_compute(uint8_t *data, uint32_t length)
{
    uint32_t crc = 0xFFFFFFFF;
    uint32_t poly = 0x04C11DB7;

    for (uint32_t i = 0; i < length; i++)
    {
        crc ^= (data[i] << 24);
        for (uint8_t b = 0; b < 8; b++)
        {
            if (crc & 0x80000000)
                crc = (crc << 1) ^ poly;
            else
                crc <<= 1;
        }
    }
    return crc;
}

