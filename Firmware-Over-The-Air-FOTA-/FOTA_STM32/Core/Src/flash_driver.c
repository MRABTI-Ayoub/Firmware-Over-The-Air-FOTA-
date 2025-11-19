#include "flash_driver.h"

void flash_erase_app(void)
{
    HAL_FLASH_Unlock();

    FLASH_EraseInitTypeDef erase;
    uint32_t error = 0;

    erase.TypeErase = FLASH_TYPEERASE_SECTORS;
    erase.Sector    = FLASH_SECTOR_2; 
    erase.NbSectors = 6;              
    erase.VoltageRange = FLASH_VOLTAGE_RANGE_3;

    HAL_FLASHEx_Erase(&erase, &error);

    HAL_FLASH_Lock();
}

uint8_t flash_write_block(uint8_t *frame)
{
    uint32_t address = *(uint32_t*)&frame[0];
    uint8_t *data    = &frame[4];

    HAL_FLASH_Unlock();

    for (int i = 0; i < 64; i++)
    {
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_BYTE, address + i, data[i]) != HAL_OK)
        {
            HAL_FLASH_Lock();
            return 0;
        }
    }

    HAL_FLASH_Lock();
    return 1;
}

