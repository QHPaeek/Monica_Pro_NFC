///*
// * st7525.c
// *
// *  Created on: Dec 3, 2025
// *      Author: Qinh
// */
//#include "stdint.h"
//#include "spi.h"
//
//#define LCD_DC_GPIO_Port GPIOB
//#define LCD_DC_Pin	GPIO_PIN_4
//#define LCD_CS_GPIO_Port GPIOC
//#define LCD_CS_Pin GPIO_PIN_9
//#define LCD_RESET_GPIO_Port GPIOB
//#define LCD_RESET_Pin GPIO_PIN_3
//
//#define LCD_CS_LOW()    HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, GPIO_PIN_RESET)
//#define LCD_CS_HIGH()   HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, GPIO_PIN_SET)
//#define LCD_DC_LOW()    HAL_GPIO_WritePin(LCD_DC_GPIO_Port, LCD_DC_Pin, GPIO_PIN_RESET)
//#define LCD_DC_HIGH()   HAL_GPIO_WritePin(LCD_DC_GPIO_Port, LCD_DC_Pin, GPIO_PIN_SET)
//#define LCD_RESET_LOW() HAL_GPIO_WritePin(LCD_RESET_GPIO_Port, LCD_RESET_Pin, GPIO_PIN_RESET)
//#define LCD_RESET_HIGH() HAL_GPIO_WritePin(LCD_RESET_GPIO_Port, LCD_RESET_Pin, GPIO_PIN_SET)
//
//extern SPI_HandleTypeDef hspi3;
//
///* 写指令到 LCD 模块*/
//void transfer_command_lcd(int data1)
//{
//	uint8_t b = (uint8_t)(data1 & 0xFF);
//	LCD_DC_LOW();
//	/* 发送一个字节 */
//	HAL_SPI_Transmit(&hspi3, &b, 1, HAL_MAX_DELAY);
//}
//
///* 写数据到 LCD 模块*/
//void transfer_data_lcd(int data1)
//{
//	uint8_t b = (uint8_t)(data1 & 0xFF);
//	LCD_DC_HIGH();
//	HAL_SPI_Transmit(&hspi3, &b, 1, HAL_MAX_DELAY);
//}
//
///* 延时 单位：毫秒 */
//void delay(int n_ms)
//{
//	HAL_Delay((uint32_t)n_ms);
//}
//
///*LCD模块初始化*/
//void initial_lcd()
//{
//		LCD_CS_LOW();
//		LCD_RESET_LOW();        /*低电平复位*/
//		delay(20);
//		LCD_RESET_HIGH();
//		delay(20);
//
//		transfer_command_lcd(0xe2);    //command reset
//		transfer_command_lcd(0xa4);    //set all pixel on 像素全部打开
//		transfer_command_lcd(0xa6);    //正常显示
//		transfer_command_lcd(0x84);    //全部显示模式
//		transfer_command_lcd(0xa0);    //set frame rate 76fps
//
//		transfer_command_lcd(0xea);    //set bias 1/8
//		transfer_command_lcd(0xc4);    //MX=1, MY=0,c4
//		transfer_command_lcd(0x40);    //scroll line 卷动地址 SL 0
//
//		transfer_command_lcd(0x81);    //电源设置
//		transfer_command_lcd(0x8a);    //electronic volume mode set,EV=8.5V
//
//		transfer_command_lcd(0xf1);    //Set COM End
//		transfer_command_lcd(0x3f);    //63end
//
//		transfer_command_lcd(0xf2);    //Set Partial Start Address
//		transfer_command_lcd(0x0f);    //seg15
//		transfer_command_lcd(0xf3);    //Set Partial END Address
//		transfer_command_lcd(0x3f);    //seg63
//		transfer_command_lcd(0x85);    //Partial screen mode enable
//
//		transfer_command_lcd(0xb0);    //set page address=0
//		transfer_command_lcd(0x10);    //set column address=0
//		transfer_command_lcd(0x00);    //set column address=0
//
//		transfer_command_lcd(0xaf);    //display on
//
//		LCD_CS_HIGH();
//}
//
//void lcd_address_1(char page,char column)
//{
//
//	transfer_command_lcd(0xb0 + column);   /*设置页地址*/
//	transfer_command_lcd((((page+2) & 0xf0) >> 4) | 0x10);	/*设置列地址的高4位*/
//	transfer_command_lcd(((page+0)& 0x0f) | 0x00);	/*设置列地址的低4位*/
//}
//
///*全屏清屏*/
//void clear_screen()
//{
//	unsigned char i,j;
//	LCD_CS_LOW();
//	for(i=0;i<8;i++)
//	{
//		transfer_command_lcd(0xb0+i);
//		transfer_command_lcd(0x00);
//		transfer_command_lcd(0x10);
//		for(j=0;j<192;j++)
//		{
//		  	transfer_data_lcd(0x00);
//		}
//	}
//		LCD_CS_HIGH();
//}
//
///*全屏*/
//void clear_screen_on()
//{
//	unsigned char i,j;
//	LCD_CS_LOW();
//	for(i=0;i<8;i++)
//	{
//		transfer_command_lcd(0xb0+i);
//		transfer_command_lcd(0x00);
//		transfer_command_lcd(0x10);
//		for(j=0;j<192;j++)
//		{
//		  	transfer_data_lcd(0xff);
//		}
//	}
//		LCD_CS_HIGH();
//}
//
////void display_string_5x7(uchar y,uchar x,uchar *text)
////{
////	unsigned char i= 0;
////	unsigned char addrHigh,addrMid,addrLow ;
////	while((text[i]>0x00))
////	{
////
////		if((text[i]>=0x20) &&(text[i]<=0x7e))
////		{
////			unsigned char fontbuf[8];
////			fontaddr = (text[i]- 0x20);
////			fontaddr = (unsigned long)(fontaddr*8);
////			fontaddr = (unsigned long)(fontaddr+0x3bfc0);
////			addrHigh = (fontaddr&0xff0000)>>16;
////			addrMid = (fontaddr&0xff00)>>8;
////			addrLow = fontaddr&0xff;
////
////			get_n_bytes_data_from_ROM(addrHigh,addrMid,addrLow,fontbuf,8);/*取8个字节的数据，存到"fontbuf[32]"*/
////
////			display_graphic_5x7(y,x,fontbuf);/*显示5x7的ASCII字到LCD上，y为页地址，x为列地址，fontbuf[]为数据*/
////			i+=1;
////			x+=6;
////		}
////		else
////		i++;
////	}
////
////
////
////}
//
//void ST7525_test(){
//		LCD_CS_LOW();
//		initial_lcd();
//		while(1){
//			clear_screen_on();
//					delay(1000);
//					clear_screen();
//					delay(1000);
//		}
//
//}
