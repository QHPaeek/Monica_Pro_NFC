/*
 * oled.c
 *
 *  Created on: Jan 12, 2026
 *      Author: Qinh
 */
#include "oled.h"
#include "stdlib.h"
#include "fonts.h"
#include "spi.h"
#include <stdio.h>
#include <stdarg.h>

#define SCREEN_WIDTH 256

uint8_t glyph_buf[72];

//******************************************************************************
//    函数说明：OLED写入一个指令
//    入口数据：dat 数据
//    返回值：  无
//******************************************************************************
void OLED_WR_Bus(uint8_t dat)
{
	uint8_t data = dat;
	OLED_CS_Clr();
	HAL_SPI_Transmit(&hspi3, &data, 1, 10);
	OLED_CS_Set();
}

//******************************************************************************
//    函数说明：OLED写入一个指令
//    入口数据：reg 指令
//    返回值：  无
//******************************************************************************
void OLED_WR_REG(uint8_t reg)
{
	OLED_DC_Clr();
	OLED_WR_Bus(reg);
	OLED_DC_Set();
}

//******************************************************************************
//    函数说明：OLED写入一个数据
//    入口数据：dat 数据
//    返回值：  无
//******************************************************************************
void OLED_WR_Byte(uint8_t dat)
{
  OLED_WR_Bus(dat);
}

//******************************************************************************
//    函数说明：OLED显示列的起始终止地址
//    入口数据：a  列的起始地址
//              b  列的终止地址
//    返回值：  无
//******************************************************************************
void Column_Address(uint16_t a,uint16_t b)//设置列地址
{
	OLED_WR_REG(0x15);       // Set Column Address
	OLED_WR_REG(a);
	OLED_WR_REG(b);
}


//******************************************************************************
//    函数说明：OLED显示行的起始终止地址
//    入口数据：a  行的起始地址
//              b  行的终止地址
//    返回值：  无
//******************************************************************************
void Row_Address(uint16_t a,uint16_t b)
{
	OLED_WR_REG(0x75);       // Row Column Address
	OLED_WR_REG(a);
	OLED_WR_REG(b);
}

void oled_test1(){
	Column_Address(0, 127);
	Row_Address(0, 63);

	OLED_CS_Clr();
	for(int i=0;i<128*64;i++)
	{
	    OLED_WR_Byte(0x00);
	}
	OLED_CS_Set();
}
//******************************************************************************
//    函数说明：OLED清屏显示
//    入口数据：x1,y1 起点坐标
//              x2,y2 结束坐标
//              color 填充的颜色值
//    返回值：  无
//******************************************************************************
void OLED_Fill(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2,uint8_t color)
{
	uint16_t num=(x2-x1)*(y2-y1)/2;
	x1/=2;
	x2/=2;
	Column_Address(x1,x2-1);
	Row_Address(y1,y2-1);
	OLED_CS_Clr();
	while(num)
	{
		OLED_WR_Bus(color);
		num--;
	}
	OLED_CS_Set();
}

//******************************************************************************
//    函数说明：OLED显示字符函数
//    此函数适用范围：字符宽度是2的倍数  字符高度是宽度的2倍
//    入口数据：x,y   起始坐标
//              chr   要写入的字符
//              sizey 字符高度
//    返回值：  无
//******************************************************************************
void OLED_ShowChar(uint16_t x,uint16_t y,uint8_t chr,uint16_t sizey,uint8_t mode)
{
	uint8_t i,j,c,t=4,m,temp,DATA=0;
	uint8_t num;
	x/=2;
	c=chr-' ';
	num=(sizey/16+((sizey%16)?1:0))*sizey;
	Column_Address(x,x+sizey/4-1);
	Row_Address(y,y+sizey-1);
	for(i=0;i<num;i++)
	{
		if(sizey==16)temp=ascii_1608[c][i];//调用8x16字符
//		else if(sizey==24)temp=ascii_2412[c][i];//调用12x24字符
//		else if(sizey==32)temp=ascii_3216[c][i];//调用16x32字符
//		else if(sizey==48)temp=ascii_4824[c][i];//调用24x48字符
		else return;
		if(sizey%16)
		{
			m=sizey/16+1;
			if(i%m) t=2;
			else t=4;
		}
		for(j=0;j<t;j++)
		{
			if(temp&(0x01<<(j*2+0)))
			{
				DATA=0xf0;
			}
			if(temp&(0x01<<(j*2+1)))
			{
				DATA|=0x0f;
			}
			if(mode)
			{
				OLED_WR_Byte(~DATA);
			}else
			{
				OLED_WR_Byte(DATA);
			}
			DATA=0;
		}
	}
}

//******************************************************************************
//    函数说明：OLED显示字符串
//    入口数据：x,y  起始坐标
//              *dp   要写入的字符
//              sizey 字符高度
//              mode  0:正常显示；1：反色显示
//    返回值：  无
//******************************************************************************
void OLED_ShowString(uint16_t x,uint16_t y,uint8_t *dp,uint16_t sizey,uint8_t mode)
{
	while(*dp!='\0')
	{
	  OLED_ShowChar(x,y,*dp,sizey,mode);
		dp++;
		x+=sizey/2;
	}
}


//******************************************************************************
//    函数说明：m^n
//    入口数据：m:底数 n:指数
//    返回值：  result
//******************************************************************************
uint32_t oled_pow(uint8_t m,uint8_t n)
{
	uint32_t result=1;
	while(n--)result*=m;
	return result;
}


//******************************************************************************
//    函数说明：OLED显示变量
//    入口数据：x,y :起点坐标
//              num :要显示的变量
//              len :数字的位数
//              sizey 字符高度
//              mode  0:正常显示；1：反色显示
//    返回值：  无
//******************************************************************************
void OLED_ShowNum(uint16_t x,uint16_t y,uint32_t num,uint8_t len,uint16_t sizey,uint8_t mode)
{
	uint8_t t,temp;
	uint8_t enshow=0;
	for(t=0;t<len;t++)
	{
		temp=(num/oled_pow(10,len-t-1))%10;
		if(enshow==0&&t<(len-1))
		{
			if(temp==0)
			{
				OLED_ShowChar(x+(sizey/2)*t,y,' ',sizey,mode);
				continue;
			}else enshow=1;

		}
	 	OLED_ShowChar(x+(sizey/2)*t,y,temp+'0',sizey,mode);
	}
}


//******************************************************************************
//    函数说明：显示单色图片
//    入口数据：x,y :起点坐标
//              length 图片长度
//              width  图片宽度
//              BMP[] :要显示图片
//              mode  0:正常显示；1：反色显示
//    返回值：  无
//******************************************************************************
void OLED_DrawSingleBMP(uint16_t x,uint16_t y,uint16_t length,uint16_t width,const uint8_t BMP[],uint8_t mode)
{
	uint8_t k,DATA=0;
	uint16_t i,num;
	length=(length/8+((length%8)?1:0))*8;
	num=length*width/8;
	x/=2;
	length/=2;
	Column_Address(x,x+length-1);
	Row_Address(y,y+width-1);
	for(i=0;i<num;i++)
	{
		for(k=0;k<4;k++)
		{
			if(BMP[i]&(0x01<<(k*2+0)))
			{
				DATA=0xf0;
			}
			if(BMP[i]&(0x01<<(k*2+1)))
			{
				DATA|=0x0f;
			}
			if(mode)
			{
				OLED_WR_Byte(~DATA);
			}else
			{
				OLED_WR_Byte(DATA);
			}
			DATA=0;
		}
	}
}

void OLED_ShowChinese32(uint16_t x, uint16_t y, uint8_t *glyph, uint8_t mode)
{
    uint8_t i, j;
    uint8_t temp;
    uint8_t DATA;

    x /= 2;

    Column_Address(x, x + 16 - 1);   // 32像素宽 → 16字节
    Row_Address(y, y + 32 - 1);

    for(i = 0; i < 128; i++)   // 32x32 = 128字节
    {
        temp = glyph[i];

        for(j = 0; j < 8; j += 2)
        {
            DATA = 0;

            if(temp & (0x80 >> j))
                DATA |= 0xF0;   // 高像素

            if(temp & (0x80 >> (j+1)))
                DATA |= 0x0F;   // 低像素

            if(mode)
                OLED_WR_Byte(~DATA);
            else
                OLED_WR_Byte(DATA);
        }
    }
}

void OLED_ShowChinese24(uint16_t x, uint16_t y, uint8_t *glyph, uint8_t mode)
{
    uint16_t i;
    uint8_t j, temp, DATA;

    // SSD1322 每 1 个地址对应 2 个像素 (4-bit 灰度)
    // 24 像素宽需要 12 个地址单位
    uint16_t x_start = x / 2;
    uint16_t x_end = x_start + 12 - 1;

    Column_Address(x_start, x_end);
    Row_Address(y, y + 24 - 1);

    // 24*24 像素的字模，每行占用 24位=3字节，总共 24行 * 3字节 = 72字节
    for(i = 0; i < 72; i++)
    {
        temp = glyph[i];

        // 处理当前字节的 8 个位，将其转为 4 个 OLED 显存字节 (每字节存2个像素)
        for(j = 0; j < 8; j += 2)
        {
            DATA = 0;

            // 检查当前位是否需要打点
            if(temp & (0x80 >> j))
                DATA |= 0xF0;   // 像素 1 (高 4 位)

            // 检查下一位是否需要打点
            if(temp & (0x80 >> (j+1)))
                DATA |= 0x0F;   // 像素 2 (低 4 位)

            // 颜色模式处理 (反色)
            if(mode)
                OLED_WR_Byte(~DATA);
            else
                OLED_WR_Byte(DATA);
        }
    }
}

void OLED_ShowASCII24(uint16_t x, uint16_t y, uint8_t *glyph, uint8_t mode)
{
    uint16_t i;
    uint8_t j, temp, DATA;

    // 16 像素宽 → 8 个地址单位（每地址2像素）
    uint16_t x_start = x / 2;
    uint16_t x_end = x_start + 8 - 1;

    Column_Address(x_start, x_end);
    Row_Address(y, y + 24 - 1);

    // 16×24 点阵：每行 16bit = 2字节，总共 24行 → 48字节
    for(i = 0; i < 48; i++)
    {
        temp = glyph[i];

        // 每个字节 8bit → 转换为 4 个 OLED 数据（每个数据2像素）
        for(j = 0; j < 8; j += 2)
        {
            DATA = 0;

            // 高像素
            if(temp & (0x80 >> j))
                DATA |= 0xF0;

            // 低像素
            if(temp & (0x80 >> (j + 1)))
                DATA |= 0x0F;

            // 反色处理
            if(mode)
                OLED_WR_Byte(~DATA);
            else
                OLED_WR_Byte(DATA);
        }
    }
}

void OLED_DrawChar(uint16_t x, uint16_t y, uint32_t unicode)
{
    uint32_t addr;

    addr = FontMap_Find(unicode);
    if (addr == 0xFFFFFFFF){
    	LED_show(128,0,0);
        return; // 找不到
    }

    SPI_Flash_GetGlyph(addr, glyph_buf);
    OLED_ShowChinese32(x, y, glyph_buf,0);
}



void OLED_Init(void)
{
	OLED_RES_Clr();//复位
	HAL_Delay(10);
	OLED_RES_Set();


	OLED_WR_REG(0xFD);
	OLED_WR_REG(0x12);

	OLED_WR_REG(0xAE);

	OLED_WR_REG(0x15);
	OLED_WR_REG(0X00); //Start column Address
	OLED_WR_REG(0X7F); //End column Address

	OLED_WR_REG(0X75); //Set Row Address
	OLED_WR_REG(0X00); //Start Row Address
	OLED_WR_REG(0X3F); //End Row Address

	OLED_WR_REG(0X81); //Set contrast
	OLED_WR_REG(0x7F);

	OLED_WR_REG(0XA0); //Set Remap
	if(USE_HORIZONTAL==0){
		OLED_WR_REG(0Xc3);
	}else{
		OLED_WR_REG(0X52);
	}
	OLED_WR_REG(0XA1); //Set Display Start Line
	OLED_WR_REG(0X00);

	OLED_WR_REG(0XA2); //Set Display Offset
	OLED_WR_REG(0X00);

	OLED_WR_REG(0XA4); //Normal Display

	OLED_WR_REG(0XA8); //Set Multiplex Ratio
	OLED_WR_REG(0X3F);

	OLED_WR_REG(0XAB); //Set VDD regulator
	OLED_WR_REG(0X01); //Regulator Enable

	OLED_WR_REG(0XAD); //External /Internal IREF Selection
	OLED_WR_REG(0X02);

	OLED_WR_REG(0XB1); //Set Phase Length
	OLED_WR_REG(0X22);

	OLED_WR_REG(0XB3); //Display clock Divider
	OLED_WR_REG(0XA0);

	OLED_WR_REG(0XB6); //Set Second precharge Period
	OLED_WR_REG(0X04);

	OLED_WR_REG(0XB9); //Set Linear LUT

	OLED_WR_REG(0XBc); //Set pre-charge voltage level
	OLED_WR_REG(0X1F); //0.5*Vcc

	OLED_WR_REG(0XBD); //Pre-charge voltage capacitor Selection
	OLED_WR_REG(0X01);

	OLED_WR_REG(0XBE); //Set cOM deselect voltage level
	OLED_WR_REG(0X05); //0.82*Vcc


	OLED_WR_REG(0XAF); //Display ON
}

void OLED_Display_Off(void)
{
    OLED_WR_REG(0xAE); // Display OFF
}

void OLED_Display_On(void)
{
    OLED_WR_REG(0xAF); // Display ON
}

void OLED_Printf(uint16_t x, uint16_t y, const char *format, ...)
{
    char buf[128];
    va_list args;

    va_start(args, format);
    vsnprintf(buf, sizeof(buf), format, args);
    va_end(args);

    OLED_ShowString(x, y, (uint8_t *)buf, 16, 0);
}

#define SCR_WIDTH  256
#define CHAR_WIDTH   8

void OLED_PrintfCenter(uint16_t y, const char *format, ...)
{
    char buf[256];
    va_list args;

    va_start(args, format);
    vsnprintf(buf, sizeof(buf), format, args);
    va_end(args);

    uint16_t pixel_w = (uint16_t)strlen(buf) * CHAR_WIDTH;
    uint16_t x = (pixel_w >= SCR_WIDTH) ? 0 : (SCR_WIDTH - pixel_w) / 2;

    OLED_ShowString(x, y, (uint8_t *)buf, 16, 0);
}
