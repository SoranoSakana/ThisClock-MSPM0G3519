#ifndef OLED_FONT_H
#define OLED_FONT_H

#define W16 16
#define W8 8


extern const unsigned char my_F8x16_Number[][16];
extern const unsigned char my_F16x32_Number[][4 * 16];
typedef enum{
    F16X16_MON = 10,
    F16X16_THU,
    F16X16_WED,
    F16X16_THR,
    F16X16_FRI,
    F16X16_SAT,
    F16X16_SUN,
    F16X16_YEAR,
    F16X16_MONTH,
    F16X16_WEEK,
    F16X16_COMM, // "公"
    F16X16_REC,  // "历"
    F16X16_BAR,
    F16X16_EMPTY,
    F16X16_DAY = F16X16_SUN
} my_F16x16_CharIdx;
extern const unsigned char my_F16x16_Char[][2 * 16];
extern const unsigned char F6x8[][6];
extern const unsigned char F8X16[];

#endif
