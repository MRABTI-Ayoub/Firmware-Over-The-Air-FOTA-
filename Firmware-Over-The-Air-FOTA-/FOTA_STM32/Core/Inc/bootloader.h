#ifndef BOOTLOADER_H_
#define BOOTLOADER_H_

#include "stm32f4xx_hal.h"
#include "flash_driver.h"
#include "crc32.h"
#include "usart.h"

#define CMD_READ_CID          0x10
#define CMD_READ_PROTECT      0x11
#define CMD_JUMP_APP          0x12
#define CMD_FLASH_ERASE       0x13
#define CMD_FLASH_WRITE       0x14

#define BL_ACK                0xA5
#define BL_NACK               0xAB

#define APP_ADDRESS           0x08008000

void bootloader_process(void);
void bootloader_jump_check(void);
void bootloader_jump_to_app(void);

#endif

