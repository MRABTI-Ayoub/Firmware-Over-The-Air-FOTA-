#include "main.h"
#include "bootloader.h"
#include "usart.h"
#include "system_clock.h"

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_USART2_UART_Init();

    bootloader_jump_check();

    while (1)
    {
        bootloader_process();
    }
}

