#include "stdint.h"
#include "spi.h"
#include "tim.h"
#include "fonts.h"
#include <stdarg.h>

#define LCD_DC_H()   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET)
#define LCD_DC_L()   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET)

#define LCD_CS_H()   HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_SET)
#define LCD_CS_L()   HAL_GPIO_WritePin(GPIOC, GPIO_PIN_9, GPIO_PIN_RESET)

#define LCD_RST_H()  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_SET)
#define LCD_RST_L()  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_RESET)

#ifdef SOFT_SPI

#define LCD_SCLK_H() HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, GPIO_PIN_SET)
#define LCD_SCLK_L() HAL_GPIO_WritePin(GPIOC, GPIO_PIN_10, GPIO_PIN_RESET)

#define LCD_MOSI_H() HAL_GPIO_WritePin(GPIOC, GPIO_PIN_12, GPIO_PIN_SET)
#define LCD_MOSI_L() HAL_GPIO_WritePin(GPIOC, GPIO_PIN_12, GPIO_PIN_RESET)

static void LCD_WriteByte(uint8_t data, uint8_t isData)
{
    if(isData) LCD_DC_H();
    else LCD_DC_L();

    LCD_CS_L();

    for(int i=0;i<8;i++)
    {
        (data & 0x80) ? LCD_MOSI_H() : LCD_MOSI_L();
        LCD_SCLK_H();
        LCD_SCLK_L();
        data <<= 1;
    }

    LCD_CS_H();
}
#else

extern SPI_HandleTypeDef hspi3;

static void LCD_WriteByte(uint8_t data, uint8_t isData)
{
    if (isData) LCD_DC_H();
    else        LCD_DC_L();

    LCD_CS_L();

    HAL_SPI_Transmit(&hspi3, &data, 1, 10);  // 发送 1 字节

    LCD_CS_H();
}
#endif

void transfer_command_lcd(uint8_t data){
	LCD_WriteByte(data,0);
}

void transfer_data_lcd(uint8_t data){
	LCD_WriteByte(data,1);
}

void LED_BackLight(uint8_t data){
	TIM2->CCR1 = data;
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
}

void LCD_Init(void)
{
    LCD_RST_L();
    HAL_Delay(20);
    LCD_RST_H();
    HAL_Delay(20);
    LED_BackLight(64);
    LCD_WriteByte(0xE2, 0);  // reset
    LCD_WriteByte(0xA4, 0);  // normal display
    LCD_WriteByte(0xA6, 0);  // normal display
    LCD_WriteByte(0x84, 0);  // all on disable
    LCD_WriteByte(0xA0, 0);  // frame rate

    LCD_WriteByte(0xEA, 0);  // bias 1/8
    LCD_WriteByte(0xC4, 0);  // MX=1,MY=0
    LCD_WriteByte(0x40, 0);  // start line 0

    LCD_WriteByte(0x81, 0);  // set contrast
    LCD_WriteByte(0x8A, 0);  // EV=8.5V

    LCD_WriteByte(0xF1, 0);
    LCD_WriteByte(0x3F, 0);

    LCD_WriteByte(0xF2, 0);
    LCD_WriteByte(0x0F, 0);

    LCD_WriteByte(0xF3, 0);
    LCD_WriteByte(0x3F, 0);

    LCD_WriteByte(0x85, 0); // partial enable

    LCD_WriteByte(0xAF, 0); // display ON

    LCD_Clear();
}
void LCD_Clear(void)
{
    for(uint8_t page=0; page<8; page++)
    {
        LCD_WriteByte(0xB0 | page, 0);
        LCD_WriteByte(0x00, 0);
        LCD_WriteByte(0x10, 0);

        for(int i=0;i<192;i++)
            LCD_WriteByte(0x00, 1);
    }
}
void LCD_FullOn(void)
{
    for(uint8_t page=0; page<8; page++)
    {
        LCD_WriteByte(0xB0 | page, 0);
        LCD_WriteByte(0x00, 0);
        LCD_WriteByte(0x10, 0);

        for(int i=0;i<192;i++)
            LCD_WriteByte(0xFF, 1);
    }
}

void draw_char_8x16(unsigned char page, unsigned char column, unsigned char *font)
{
    unsigned char i;

    // 第一页
    LCD_WriteByte(0xb0 + page,0);
    LCD_WriteByte(0x10 + ((column >> 4) & 0x0F),0);
    LCD_WriteByte(column & 0x0F,0);
    for (i = 0; i < 8; i++)
    	LCD_WriteByte(font[i],1);

    // 第二页（8~15 行）
    LCD_WriteByte(0xb0 + page + 1,0);
    LCD_WriteByte(0x10 + ((column >> 4) & 0x0F),0);
    LCD_WriteByte(column & 0x0F,0);
    for (i = 0; i < 8; i++)
    	LCD_WriteByte(font[8 + i],1);
}

void display_graphic_5x7(uint8_t page,uint8_t column,uint8_t *dp)
{
	uint8_t page_address;
	uint8_t column_address_L,column_address_H;
	page_address = 0xb0+page-1;
//
//	LCD_RST_L();

	column_address_L =(column&0x0f);
	column_address_H =((column>>4)&0x0f)+0x10;

	transfer_command_lcd(page_address); 		/*Set Page Address*/
	transfer_command_lcd(column_address_H);	/*Set MSB of column Address*/
	transfer_command_lcd(column_address_L);	/*Set LSB of column Address*/

	for (uint8_t i = 0;i<5;i++)
	{
		transfer_data_lcd(dp[i]);
	}
	transfer_data_lcd(0);
//	LCD_RST_H();
//
}

void lcd_draw_char_5x7(uint8_t page, uint8_t column, char c)
{
	uint8_t n;
    if(c < 32 || c > 127){
    	n = 0;
    }else{
    	memcpy(&n, &c, 1);
    }
    display_graphic_5x7(page, column, font5x7[n - 32]);
}

//void lcd_draw_string_5x7(uint8_t page, uint8_t col, const char* str)
//{
//	LCD_Clear();
//	uint8_t len = strlen(str);
//	uint8_t column = col;
//    for(uint8_t i = 0;i<len;i++){
//        lcd_draw_char_5x7(page, column, str[i]);
//        column += 6; // 每个字符占 6 列
//    }
//}

void lcd_draw_string_5x7(uint8_t page, uint8_t col, const char *fmt, ...) {
	LCD_Clear();
    static char buffer[256];
    va_list args;
    va_start(args, fmt);
    vsprintf(buffer, fmt, args);
    va_end(args);
	uint8_t len = strlen(buffer);
	uint8_t column = col;
    for(uint8_t i = 0;i<len;i++){
        lcd_draw_char_5x7(page, column, buffer[i]);
        column += 6; // 每个字符占 6 列
    }
}
//void lcd_draw_string_5x7(uint8_t page, uint8_t column, const char* str)
//{
//    while(*str)
//    {
//        lcd_draw_char_5x7(page, column, *str);
//        column += 6; // 每个字符占 6 列
//        str++;
//    }
//}


