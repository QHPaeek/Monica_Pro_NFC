/*
 * spi_flash.c
 *
 *  Created on: Mar 26, 2026
 *      Author: Qinh
 */
#include "spi_flash.h"

extern SPI_HandleTypeDef hspi1;

#define W25Q_CS_LOW()  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,0)//CS
#define W25Q_CS_HIGH()  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,1)

bool SPI_Flash_Test(){
	uint8_t id[3];
	uint8_t cmd = 0x9F;

	W25Q_CS_LOW();

	HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);
	HAL_SPI_Receive(&hspi1, id, 3, HAL_MAX_DELAY);

	W25Q_CS_HIGH();
//	CDC_Transmit(0, id, 3);
	if((id[0] == 0xef) && (id[1] == 0x40) && (id[2] == 0x18)){
		return true;
	}
	return false;
}

void SPI_Flash_ReadData(uint32_t addr, uint8_t *buf, uint16_t len)
{
    uint8_t cmd[4];

    cmd[0] = 0x03; // READ DATA 指令
    cmd[1] = (addr >> 16) & 0xFF;
    cmd[2] = (addr >> 8) & 0xFF;
    cmd[3] = addr & 0xFF;

    W25Q_CS_LOW();

    if(HAL_SPI_Transmit(&hspi1, cmd, 4, HAL_MAX_DELAY) != HAL_OK)LED_show(128,0,0);
    if(HAL_SPI_Receive(&hspi1, buf, len, HAL_MAX_DELAY) != HAL_OK)LED_show(128,0,0);

    W25Q_CS_HIGH();
}

uint32_t SPI_Flash_Read_INT32(uint32_t addr)
{
    uint8_t cmd[4];
    uint8_t buf[4];
    cmd[0] = 0x03; // READ DATA 指令
    cmd[1] = (addr >> 16) & 0xFF;
    cmd[2] = (addr >> 8) & 0xFF;
    cmd[3] = addr & 0xFF;

    W25Q_CS_LOW();

    if(HAL_SPI_Transmit(&hspi1, cmd, 4, HAL_MAX_DELAY) != HAL_OK)LED_show(128,0,0);
    if(HAL_SPI_Receive(&hspi1, buf, 4, HAL_MAX_DELAY) != HAL_OK)LED_show(128,0,0);

    W25Q_CS_HIGH();
    return ((uint32_t)buf[3] << 24) | ((uint32_t)buf[2] << 16) |
            ((uint32_t)buf[1] << 8)  | (uint32_t)buf[0];
}

void SPI_Flash_GetGlyph(uint32_t addr, uint8_t *buf,uint8_t size){
	SPI_Flash_ReadData(addr,buf,size);
}
