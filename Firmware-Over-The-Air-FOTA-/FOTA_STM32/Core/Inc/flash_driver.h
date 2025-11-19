#ifndef FLASH_DRIVER_H_
#define FLASH_DRIVER_H_

#include "stm32f4xx_hal.h"

#define APP_START_ADDR  0x08008000

void flash_erase_app(void);
uint8_t flash_write_block(uint8_t *frame);

#endif

