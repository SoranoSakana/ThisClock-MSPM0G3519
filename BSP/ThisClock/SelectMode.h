#ifndef SELECTMODE_H
#define SELECTMODE_H

#include "bsp.h"
#include "ClockComm.h"
#include "oled_bmp.h"

// 时钟模式枚举
typedef enum{
    MODE_SELECT,
    MODE_CLOCK,
    MODE_WATCH,
    MODE_ALARM,
    MODE_CALENDAR,
    MODE_SETTING,
    MODE_COUNT
}CLOCK_MODE;

// 模式切换方向枚举
typedef enum{
    SWITCH_UP,
    SWITCH_DOWN
}MODE_SWITCH_DIR;

// 选择模式结构体
typedef struct{
    u8* mode_icon[8];
    CLOCK_MODE preview_mode;
}SelectMode;

void SelectMode_Init(SelectMode* select_mode);

#endif