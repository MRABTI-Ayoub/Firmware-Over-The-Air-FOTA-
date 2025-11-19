#include "crc32.h"

// CRC-32 (IEEE 802.3) polynomial implementation
uint32_t calculateCRC32(const uint8_t *buffer, size_t length) {
  uint32_t crc = 0xFFFFFFFF;
  const uint32_t poly = 0x04C11DB7;

  for (size_t i = 0; i < length; i++) {
    crc ^= (uint32_t)buffer[i];
    for (int bit = 0; bit < 32; bit++) {
      if (crc & 0x80000000) {
        crc = (crc << 1) ^ poly;
      } else {
        crc <<= 1;
      }
    }
  }
  return crc & 0xFFFFFFFF;
}

