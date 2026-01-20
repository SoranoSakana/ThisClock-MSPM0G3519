#ifndef THISCLOCK_H
#define THISCLOCK_H

#include "bsp.h"
#include "SelectMode.h"
#include "BasicClock.h"
#include "Watch.h"
#include "Alarm.h"
#include "Calendar.h"
#include "Source.h"
#include "Setting.h"

// 时钟结构体
typedef struct{
    CLOCK_MODE current_mode;
    SelectMode select_mode;
    BasicClock basic_clock;
    Watch watch;
    Alarm alarm;
    Calendar calendar;
    Source source;
    Setting setting;
}ThisClock;

/* =================== Run-time Mode Handlers (周期 / 主循环调用) =================== */
/* 模式处理函数类型：按模式索引的回调，接收顶层 ThisClock 实例 */
typedef void (*ModeHandler)(ThisClock* clock);

/* 每个模式对应的处理函数（按 CLOCK_MODE 顺序） */
void ThisClock_Mode_Select(ThisClock* clock);
void ThisClock_Mode_Clock(ThisClock* clock);
void ThisClock_Mode_Watch(ThisClock* clock);
void ThisClock_Mode_Alarm(ThisClock* clock);
void ThisClock_Mode_Calendar(ThisClock* clock);
void ThisClock_Mode_Source(ThisClock* clock);
void ThisClock_Mode_Setting(ThisClock* clock);

/* 按 MODE 索引导出的运行时处理函数数组（在 ThisClock.c 中定义） */
extern ModeHandler ThisClock_ModeHandlers[MODE_COUNT];

/* 方便调用当前模式的处理函数（在主循环中调用） */
void ThisClock_HandleCurrentMode(ThisClock* clock);


/* =================== Event-driven Key Handlers (按键事件分发) =================== */
/* 按模式的按键处理函数类型：接收顶层 ThisClock 实例和按键值 */
typedef void (*ModeKeyHandler)(ThisClock* clock, char key_value);

/* 每个模式对应的按键处理函数（占位） */
void ThisClock_KeyHandler_Select(ThisClock* clock, char key_value);
void ThisClock_KeyHandler_Clock(ThisClock* clock, char key_value);
void ThisClock_KeyHandler_Watch(ThisClock* clock, char key_value);
void ThisClock_KeyHandler_Alarm(ThisClock* clock, char key_value);
void ThisClock_KeyHandler_Calendar(ThisClock* clock, char key_value);
void ThisClock_KeyHandler_Source(ThisClock* clock, char key_value);
void ThisClock_KeyHandler_Setting(ThisClock* clock, char key_value);

/* 按 MODE 索引导出的按键处理数组（在 ThisClock.c 中定义） */
extern ModeKeyHandler ThisClock_ModeKeyHandlers[MODE_COUNT];

/* 方便调用当前模式的按键处理函数（事件到达时调用） */
void ThisClock_HandleKeyForCurrentMode(ThisClock* clock, char key_value);

/* 时钟初始化函数 */
void ThisClock_Init(ThisClock* clock);

/* 在选择界面切换时钟预览模式 */
void ThisClock_PreviewModeSwitch(ThisClock* clock, ROLL_FLAG direction);

/* ================================== FLASH操作 ================================== */

/* Flash读取/写入缓冲区的数据索引*/
typedef enum{
    DATA_HOUR,
    DATA_MINUTE,
    DATA_SECOND,
    DATA_DAY,
    DATA_MONTH,
    DATA_YEAR_HIGH,
    DATA_YEAR_LOW,
    DATA_CHECK,
    DATA_COUNT
}DATA_INDEX;

#define DATA_CHECK_CODE 0xBD

/* 读取FLASH存储的时钟数据 */
bool ThisClock_FlashRead();

/* 写入当前时钟数据到FLASH写入缓冲区 */
void ThisClock_FlashWriteToBuffer(ThisClock *clock);


#endif