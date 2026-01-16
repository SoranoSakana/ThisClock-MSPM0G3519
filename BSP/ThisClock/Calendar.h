#ifndef CALENDAR_H
#define CALENDAR_H

#include "ClockComm.h"

typedef enum{
    CALENDAR_VIEW_DATE, // 日历视图
    CALENDAR_SKIP_MODE  // 跳转指定月份模式
}CALENDAR_MODE; // 日历界面枚举

typedef struct{
    Date base_date; // 生成当前日历视图的基日期，每个月一号
    CALENDAR_MODE interface;  // 当前日历界面
}Calendar;

/* 日历模式初始化 */
void Calendar_Init(Calendar* calendar, u32 year, u8 month);

/* 日历基准日期切换*/
void Calendar_SetBaseDate(Calendar* calendar, u32 year, u8 month);

/* 日历视图显示函数 */
void Calendar_DateDisplay(Calendar* calendar);

/* 日历跳转模式显示函数 */
void Calendar_SkipModeDisplay(Calendar* calendar);

#endif

