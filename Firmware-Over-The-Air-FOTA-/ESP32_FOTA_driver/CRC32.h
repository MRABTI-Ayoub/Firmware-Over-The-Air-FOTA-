#ifndef CRC32_H
#define CRC32_H

#include <stdint.h>
#include <stddef.h>

uint32_t calculateCRC32(const uint8_t *buffer, size_t length);

#endif // CRC32_H
