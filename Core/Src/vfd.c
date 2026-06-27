/*
 * vfd.c
 *
 *  Created on: Mar 25, 2026
 *      Author: Qinh
 */
#include "vfd.h"
#include <stdarg.h>
#include "font_asset.h"

typedef enum {
    ENC_UTF8 = 4,
	ENC_EUC_KR = 3,
    ENC_GB2312= 2,
    ENC_BIG5 = 1,
    ENC_SHIFT_JIS = 0,
} Encoding;

extern uint8_t glyph_buf[72];
char vfd_version[] = "GP1232A";

bool vfd_serial_packet_check(uint8_t *data,uint8_t len){
	if(data[0] != VFD_SERIAL_HEAD){
		return false;
	}
	switch(data[1]){
		case VFD_SERIAL_CMD_WRITE_STATIC_TEXT:
			break;
		case VFD_SERIAL_CMD_BRIGHTNESS:
			break;
		case VFD_SERIAL_CMD_SWITCH:
			break;
		case VFD_SERIAL_CMD_DRAWING:
			break;
		case VFD_SERIAL_CMD_SET_CURSOR:
			break;
		case VFD_SERIAL_CMD_SET_ENCODEING:
			break;
		case VFD_SERIAL_CMD_SET_SCROLL_WINDOWS:
			break;
		case VFD_SERIAL_CMD_SET_SCROLL_SPEED:
			break;
		case VFD_SERIAL_CMD_WRITE_TEXT:
			break;
		case VFD_SERIAL_CMD_GET_VERISON:
			Reader_VFD_SendCommand(vfd_version, 7);
			break;
		case VFD_SERIAL_CMD_SET_ROTATE:
			break;
		default:
			break;
	}
}

//void VFD_printf_static(uint16_t x, uint16_t y, const char *fmt, ...) {
//    char buf[256]; // 缓冲区大小根据需求调整
//    va_list args;
//
//    // 1. 处理格式化字符串 (将 %d, %s 等替换为实际内容)
//    va_start(args, fmt);
//    vsnprintf(buf, sizeof(buf), fmt, args);
//    va_end(args);
//
//    uint16_t cur_x = x + 8;
//    uint16_t cur_y = y + 8;
//    const char *p = buf;
//    uint32_t unicode;
//
//    // 2. 遍历处理后的字符串
//    while (*p != '\0') {
//        // 处理换行符 (可选)
//        if (*p == '\n') {
//            cur_x = x;
//            cur_y += 32; // 32*32 字体，换行加 32
//            p++;
//            continue;
//        }
//
//        // 3. UTF-8 转 Unicode
//        int bytes = utf8_to_unicode(p, &unicode);
//        if (bytes <= 0) {
//            p++; // 跳过非法字节
//            continue;
//        }
//        else if(bytes == 1){
//			uint32_t addr;
//			addr = FontMap_Find(unicode,g_ascii_font_map,ASCII_FONT_GLYPH_COUNT);
//			if (addr == 0xFFFFFFFF){
//				LED_show(128,0,0);
//				return; // 找不到
//			}
//			SPI_Flash_GetGlyph(addr, glyph_buf,48);
//			if(cur_x > 248-12)return;
//			OLED_ShowASCII24(cur_x, cur_y,glyph_buf,0);
//			cur_x += 12;
//		}else{
//			// 4. 查字典
//			uint32_t addr;
//			addr = FontMap_Find(unicode,g_font_map,FONT_GLYPH_COUNT);
//			if (addr == 0xFFFFFFFF){
//				LED_show(128,0,0);
//				return; // 找不到
//			}
//			SPI_Flash_GetGlyph(addr, glyph_buf,72);
//			if(cur_x > 248-24)return;
//			OLED_ShowChinese24(cur_x, cur_y,glyph_buf,0);
//			cur_x += 24;
//        }
//
//        p += bytes; // 移动指针
//    }
//}

/**
 * 将 UTF-8 序列转换为单个 Unicode 码点
 * @param s      指向 UTF-8 字符串的指针
 * @param unicode 输出解析后的 Unicode 码点
 * @return       消耗的字节数 (1-4)，若非法返回 0
 */
int utf8_to_unicode(const char *s, uint32_t *unicode) {
    unsigned char c = (unsigned char)s[0];

    if (c < 0x80) { // 单字节: 0xxxxxxx (ASCII)
        *unicode = c;
        return 1;
    } else if ((c & 0xE0) == 0xC0) { // 双字节: 110xxxxx 10xxxxxx
        *unicode = ((c & 0x1F) << 6) | (s[1] & 0x3F);
        return 2;
    } else if ((c & 0xF0) == 0xE0) { // 三字节: 1110xxxx 10xxxxxx 10xxxxxx (常用中文字符)
        *unicode = ((c & 0x0F) << 12) | ((s[1] & 0x3F) << 6) | (s[2] & 0x3F);
        return 3;
    } else if ((c & 0xF8) == 0xF0) { // 四字节: 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
        *unicode = ((c & 0x07) << 18) | ((s[1] & 0x3F) << 12) | ((s[2] & 0x3F) << 6) | (s[3] & 0x3F);
        return 4;
    }
    return 0; // 非法字符
}

void VFD_printf(uint16_t x, uint16_t y, const char *fmt, ...) {
    char buf[256];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    uint16_t cur_x = x + 8;
    uint16_t cur_y = y + 8;
    const uint8_t *p = (const uint8_t *)buf;
    uint32_t unicode;

    while (*p != '\0') {
        if (*p == '\n') { cur_x = x + 8; cur_y += 24; p++; continue; }

        uint32_t glyph_addr = 0;
        int bytes = 0;

        if (*p < 0x80) { // ASCII 直接算地址
            glyph_addr = GLYPH_BITMAP_OFFSET + (*p - 0x20) * ASCII_FONT_BYTES_PER_GLYPH;
            bytes = 1;
        } else {
            bytes = utf8_to_unicode((const char *)p, &unicode);
            if (bytes > 0) {
                // 查 Unicode 字典 (8字节条目)
                glyph_addr = FontMap_SPI_Find(unicode, UNICODE_DICT_OFFSET, UNICODE_DICT_COUNT, 12);
            }
        }

        if (glyph_addr != 0) {
            if (bytes == 1) {
                if (cur_x > 248 - 12) break;
                SPI_Flash_ReadData(glyph_addr, glyph_buf, 48);
                OLED_ShowASCII24(cur_x, cur_y, glyph_buf, 0);
                cur_x += 12;
            } else {
                if (cur_x > 248 - 24) break;
                SPI_Flash_ReadData(glyph_addr, glyph_buf, 72);
                OLED_ShowChinese24(cur_x, cur_y, glyph_buf, 0);
                cur_x += 24;
            }
        }
        p += (bytes > 0 ? bytes : 1);
    }
}

/**
 * @param data      编码后的字节数组 (如 GB2312 流)
 * @param len       数组长度
 * @param dict_off  字典偏移 (如 GB2312_DICT_OFFSET)
 * @param dict_cnt  字典条目数 (如 GB2312_DICT_COUNT)
 */
void VFD_ShowEncodedArray(uint16_t x, uint16_t y, const uint8_t *data, uint16_t len, uint32_t dict_off, uint32_t dict_cnt) {
    uint16_t cur_x = x + 8;
    uint16_t cur_y = y + 8;
    uint16_t i = 0;

    while (i < len) {
        uint32_t glyph_addr = 0;
        uint8_t step = 0;

        if (data[i] < 0x80) { // ASCII
            glyph_addr = GLYPH_BITMAP_OFFSET + (data[i] - 0x20) * ASCII_FONT_BYTES_PER_GLYPH;
            step = 1;
        } else if (i + 1 < len) { // 双字节编码
            uint32_t code = (data[i] << 8) | data[i+1];
            // 查对应编码字典 (12字节条目)
            glyph_addr = FontMap_SPI_Find(code, dict_off, dict_cnt, 12);
            step = 2;
        }

        if (glyph_addr != 0) {
            if (step == 1) {
                if (cur_x > 248 - 12) break;
                SPI_Flash_ReadData(glyph_addr, glyph_buf, 48);
                if(data[i]){
                	OLED_ShowASCII24(cur_x, cur_y, glyph_buf, 0);
                }//不显示0x00
                cur_x += 12;
            } else {
                if (cur_x > 248 - 24) break;
                SPI_Flash_ReadData(glyph_addr, glyph_buf, 72);
                OLED_ShowChinese24(cur_x, cur_y, glyph_buf, 0);
                cur_x += 24;
            }
        }
        i += step;
    }
}

