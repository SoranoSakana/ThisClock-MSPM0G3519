#ifndef THISCLOCK_H
#define THISCLOCK_H

#include "SelectMode.h"
#include "BasicClock.h"




// 时钟结构体
typedef struct{
    CLOCK_MODE current_mode;
    SelectMode select_mode;
    BasicClock basic_clock;
}ThisClock;

/* 时钟初始化函数 */
void ThisClock_Init(ThisClock* clock);
void ThisClock_PreviewModeSwitch(ThisClock* clock, MODE_SWITCH_DIR direction);

#endif