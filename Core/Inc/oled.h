/*
 * oled.h
 *
 *  Created on: Jan 12, 2026
 *      Author: Qinh
 */

#ifndef INC_OLED_H_
#define INC_OLED_H_

#include "stdint.h"

#define USE_HORIZONTAL 0  //设置显示方向 0：正向显示；1：旋转180度显示

//SCL=SCLK
//SDA=MOSI
//RES=RES
//DC=DC
//CS=CS
//-----------------OLED端口定义----------------

#define OLED_RES_Clr()  HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3,0)//RES
#define OLED_RES_Set()  HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3,1)

#define OLED_DC_Clr()  HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4,0)//DC
#define OLED_DC_Set()  HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4,1)

#define OLED_CS_Clr()  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_9,0)//CS
#define OLED_CS_Set()  HAL_GPIO_WritePin(GPIOC,GPIO_PIN_9,1)

//显示屏功能函数
void OLED_WR_REG(uint8_t reg);//写入一个指令
void OLED_WR_Byte(uint8_t dat);//写入一个数据
void Column_Address(uint16_t a,uint16_t b);//设置列地址
void Row_Address(uint16_t a,uint16_t b);//设置行地址
void OLED_Fill(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2,uint8_t color);//填充函数
void OLED_ShowChinese(uint16_t x,uint16_t y,uint8_t *s,uint16_t sizey,uint8_t mode);//显示汉字串
void OLED_ShowChinese16x16(uint16_t x,uint16_t y,uint8_t *s,uint16_t sizey,uint8_t mode);//显示16x16汉字
void OLED_ShowChinese24x24(uint16_t x,uint16_t y,uint8_t *s,uint16_t sizey,uint8_t mode);//显示24x24汉字
void OLED_ShowChinese32x32(uint16_t x,uint16_t y,uint8_t *s,uint16_t sizey,uint8_t mode);//显示32x32汉字
void OLED_ShowChar(uint16_t x,uint16_t y,uint8_t chr,uint16_t sizey,uint8_t mode);//显示单个字符
void OLED_ShowString(uint16_t x,uint16_t y,uint8_t *dp,uint16_t sizey,uint8_t mode);//显示字符串
void OLED_ShowNum(uint16_t x,uint16_t y,uint32_t num,uint8_t len,uint16_t sizey,uint8_t mode);//显示整数变量
void OLED_DrawBMP(uint16_t x,uint16_t y,uint16_t length,uint16_t width,const uint8_t BMP[],uint8_t mode);//显示灰度图片
void OLED_DrawSingleBMP(uint16_t x,uint16_t y,uint16_t length,uint16_t width,const uint8_t BMP[],uint8_t mode);//显示单色图片
void OLED_Init(void);

#endif /* INC_OLED_H_ */
