#ifndef FONT_ASSET_FONT_MAP_H
#define FONT_ASSET_FONT_MAP_H

#include <stdint.h>

#define FONT_WIDTH 24
#define FONT_HEIGHT 24
#define FONT_BYTES_PER_GLYPH 72
#define MAIN_FONT_GLYPH_COUNT 22497

#define ASCII_FONT_WIDTH 16
#define ASCII_FONT_HEIGHT 24
#define ASCII_FONT_BYTES_PER_GLYPH 48
#define ASCII_FONT_GLYPH_COUNT 95
#define ASCII_FONT_FIRST 0x20
#define ASCII_FONT_LAST 0x7E
#define FONT_ASSET_MAGIC 0x4D4F5046
#define FONT_ASSET_FORMAT_VERSION 2
#define FONT_BIN_TOTAL_SIZE 2406460
#define FONT_BIN_CHECKSUM_FNV1A32 0x63F85089

typedef struct {
    uint32_t unicode;
    uint32_t offset;
} FontMapEntry;

typedef struct {
    uint32_t code;
    uint32_t unicode;
    uint32_t offset;
} EncodedFontMapEntry;

/*
 * All glyph bitmaps and dictionaries are serialized into the .bin file in little-endian order.
 * Pass the flash base address of that .bin blob into the *_ADDR(base) macros below.
 */
#define GLYPH_BITMAP_OFFSET 0
#define GLYPH_BITMAP_SIZE 1624344
#define GLYPH_BITMAP_COUNT 22592

#define FONT_MAP_OFFSET 1624344
#define FONT_MAP_SIZE 179976
#define FONT_MAP_COUNT 22497

#define ASCII_FONT_MAP_OFFSET 1804320
#define ASCII_FONT_MAP_SIZE 760
#define ASCII_FONT_MAP_COUNT 95

#define UNICODE_DICT_OFFSET 1805080
#define UNICODE_DICT_SIZE 271104
#define UNICODE_DICT_COUNT 22592

#define GB2312_DICT_OFFSET 2076184
#define GB2312_DICT_SIZE 86988
#define GB2312_DICT_COUNT 7249

#define SHIFT_JIS_DICT_OFFSET 2163172
#define SHIFT_JIS_DICT_SIZE 68820
#define SHIFT_JIS_DICT_COUNT 5735

#define BIG5_DICT_OFFSET 2231992
#define BIG5_DICT_SIZE 89256
#define BIG5_DICT_COUNT 7438

#define EUC_KR_DICT_OFFSET 2321248
#define EUC_KR_DICT_SIZE 85212
#define EUC_KR_DICT_COUNT 7101

#define FONT_SECTION_ADDR(base, offset) ((uintptr_t)(base) + (uintptr_t)(offset))
#define GLYPH_BITMAP_ADDR(base) FONT_SECTION_ADDR((base), GLYPH_BITMAP_OFFSET)
#define FONT_MAP_ADDR(base) FONT_SECTION_ADDR((base), FONT_MAP_OFFSET)
#define ASCII_FONT_MAP_ADDR(base) FONT_SECTION_ADDR((base), ASCII_FONT_MAP_OFFSET)
#define UNICODE_DICT_ADDR(base) FONT_SECTION_ADDR((base), UNICODE_DICT_OFFSET)
#define GB2312_DICT_ADDR(base) FONT_SECTION_ADDR((base), GB2312_DICT_OFFSET)
#define SHIFT_JIS_DICT_ADDR(base) FONT_SECTION_ADDR((base), SHIFT_JIS_DICT_OFFSET)
#define BIG5_DICT_ADDR(base) FONT_SECTION_ADDR((base), BIG5_DICT_OFFSET)
#define EUC_KR_DICT_ADDR(base) FONT_SECTION_ADDR((base), EUC_KR_DICT_OFFSET)

#endif
