#ifndef OLED_FONT_H
#define OLED_FONT_H

#define W32 32
#define W16 16
#define W8 8

extern const unsigned char my_F8x8_Char[][8];

typedef enum{
    F32X32_NONE,   // "无"
    F32X32_REC1,   // "记"
    F32X32_REC2,   // "录"
    F32X32_ERROR1, // "错"
    F32X32_ERROR2, // "误"
    F32X32_BAR,    // "——"
    F32X32_BELL0,   // 闹铃标志
    F32X32_BELL1,   // 闹铃标志
    F32X32_BELL2,   // 闹铃标志
    F32X32_SRC1,  
    F32X32_SRC2
} my_F32x32_CharIdx;
extern const unsigned char my_F32x32_Char[][8*16];

extern const unsigned char my_F8x16_Char[][16];

extern const unsigned char my_F16x32_Char[][4 * 16];

typedef enum{
    F16X16_MON = 10,// "一"
    F16X16_TUE,     // "一"
    F16X16_WED,     // "三"
    F16X16_THR,     // "四"
    F16X16_FRI,     // "五"
    F16X16_SAT,     // "六"
    F16X16_SUN,     // "日"
    F16X16_YEAR,    // "年"
    F16X16_MONTH,   // "月"
    F16X16_WEEK,    // "周"
    F16X16_COMM,    // "公"
    F16X16_CLD,     // "历"
    F16X16_NOON,    // "午"
    F16X16_BEFORE,  // "前"
    F16X16_AFTER,   // "后"
    F16X16_TIME1,   // "时"
    F16X16_TIME2,   // "间"
    F16X16_DATE,    // "期"
    F16X16_FORMAT1, // "格"
    F16X16_FORMAT2, // "式"
    F16X16_SET1,    // "设"
    F16X16_SET2,    // "定"
    F16X16_ALARM,   // "鬧"
    F16X16_CLOCK,   // "钟"
    F16X16_MODE,    // "模"
    F16X16_SINGLE1, // "單"
    F16X16_SINGLE2, // "次"
    F16X16_REPEAT1, // "重"
    F16X16_REPEAT2, // "複"
    F16X16_ON,      // "开"
    F16X16_START,   // "启"
    F16X16_OFF,     // "关"
    F16X16_CLOSE,   // "闭"
    F16X16_SOUND,   // "响"
    F16X16_RING,    // "铃"
    F16X16_AT   ,   // "於"
    F16X16_ALREADY, // "已"
    F16X16_FULL,    // "满"
    F16X16_AUTO1,   // "自"
    F16X16_AUTO2,   // "动"
    F16X16_SAVE1,   // "保"
    F16X16_SAVE2,   // "存"
    F16X16_CREATE,  // "创建"
    F16X16_DELETE,  // "删除"
    F16X16_ARROW_RIGHT0,
    F16X16_ARROW_RIGHT1, // ">>"
    F16X16_ARROW_RIGHT2,
    F16X16_ARROW_DOWN0,
    F16X16_ARROW_DOWN1,
    F16X16_ARROW_DOWN2,
    F16X16_CALENDAR_BASE = 59,
    F16X16_CALENDAR_END = F16X16_CALENDAR_BASE + 31,
    F16X16_HZ,      // "Hz"
    F16X16_MV,      // "mV"
    F16X16_PERCENT, // "%"
    F16X16_SI,
    F16X16_NE,
    F16X16_SQ,
    F16X16_UA,
    F16X16_TR,
    F16X16_AG,
    F16X16_BAR,     
    F16X16_EMPTY,
    F16X16_DAY = F16X16_SUN
} my_F16x16_CharIdx;
extern const unsigned char my_F16x16_Char[][2 * 16];

extern const unsigned char F6x8[][6];

extern const unsigned char F8X16[];

#endif
