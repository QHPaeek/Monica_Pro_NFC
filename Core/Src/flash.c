 /* flash.c
 * Ported from STM32F072 to STM32F401
 * Author: Qinh
 */

#include <stdint.h>
#include <string.h>
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_flash.h"
#include "stm32f4xx_hal_flash_ex.h"
#include "flash.h"

#define FLASH_SECTOR_TARGET     FLASH_SECTOR_5
#define FLASH_TARGET_ADDR       0x08020000   // Sector 5 start
#define TARGET_OFFSET (128*1024 - 16)   // 128KB - 16 = 131056

FlashData Flash;

const uint8_t default_setting[5] = {0xf0,0xff,0xfe,0x7f,0xfe};


/* 写入 16 字节（4 个 uint32_t） */
void flash_write(uint32_t data[4])
{
    HAL_FLASH_Unlock();

    FLASH_EraseInitTypeDef erase;
    uint32_t SectorError = 0;

    erase.TypeErase    = FLASH_TYPEERASE_SECTORS;
    erase.Sector       = FLASH_SECTOR_TARGET;
    erase.NbSectors    = 1;
    erase.VoltageRange = FLASH_VOLTAGE_RANGE_3;  // F401 通常用 RANGE_3

    HAL_FLASHEx_Erase(&erase, &SectorError);

    /* 写入四个 32bit */
    for (int i = 0; i < 4; i++)
    {
        HAL_FLASH_Program(
            FLASH_TYPEPROGRAM_WORD,
            FLASH_TARGET_ADDR + TARGET_OFFSET + i * 4,
            data[i]
        );
    }

    HAL_FLASH_Lock();
}

/* 读取 16 字节 */
void flash_read(uint8_t* data)
{
    memcpy(
        data,
        (void*)(FLASH_TARGET_ADDR + TARGET_OFFSET),
        16
    );
}
