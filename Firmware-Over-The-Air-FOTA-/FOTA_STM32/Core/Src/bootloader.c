#include "bootloader.h"

uint8_t rxBuffer[128];

static void bl_send_ack(void)
{
    uint8_t ack = BL_ACK;
    HAL_UART_Transmit(&huart2, &ack, 1, HAL_MAX_DELAY);
}

static void bl_send_nack(void)
{
    uint8_t nack = BL_NACK;
    HAL_UART_Transmit(&huart2, &nack, 1, HAL_MAX_DELAY);
}

void bootloader_process(void)
{
    if (HAL_UART_Receive(&huart2, rxBuffer, 1, 10) == HAL_OK)
    {
        uint8_t length = rxBuffer[0];

        HAL_UART_Receive(&huart2, &rxBuffer[1], length, HAL_MAX_DELAY);

        uint8_t cmd = rxBuffer[1];

        switch (cmd)
        {
            case CMD_READ_CID:
                bl_send_ack();
                uint16_t cid = DBGMCU->IDCODE;
                HAL_UART_Transmit(&huart2, (uint8_t*)&cid, 2, HAL_MAX_DELAY);
            break;

            case CMD_READ_PROTECT:
                bl_send_ack();
                uint8_t level = FLASH->OPTCR;
                HAL_UART_Transmit(&huart2, &level, 1, HAL_MAX_DELAY);
            break;

            case CMD_JUMP_APP:
                bl_send_ack();
                bootloader_jump_to_app();
            break;

            case CMD_FLASH_ERASE:
                bl_send_ack();
                flash_erase_app();
            break;

            case CMD_FLASH_WRITE:
                bl_send_ack();
                flash_write_block(&rxBuffer[2]);
            break;

            default:
                bl_send_nack();
            break;
        }
    }
}

void bootloader_jump_check(void)
{
    uint32_t app_sp = *((volatile uint32_t*)APP_ADDRESS);

    if (app_sp == 0xFFFFFFFF)
        return; // pas d’application

    bootloader_jump_to_app();
}

void bootloader_jump_to_app(void)
{
    uint32_t app_stack = *((volatile uint32_t*)APP_ADDRESS);
    uint32_t app_reset = *((volatile uint32_t*)(APP_ADDRESS + 4));

    void (*app_reset_handler)(void) = (void*)app_reset;

    __set_MSP(app_stack);
    app_reset_handler();
}

