#ifndef BASICCLOCK_H
#define BASICCLOCK_H

#include "ClockComm.h"

typedef enum{
    FORMAT_24H, // 24小时格式
    FORMAT_12H, // 12小时格式
}TIME_FORMAT;

/* 基础时钟结构体 */
typedef struct{
    Time time;
    Date date;
    TIME_FORMAT format;
} BasicClock;

/* 时钟初始化函数 */
void BasicClock_Init(BasicClock* clock, u32 year, u8 month, u8 day, u8 hour, u8 minute, u8 second);
/* 时钟更新时间函数 */
void BasicClock_Update(BasicClock* clock);
/* 时钟设置时间函数 */
void BasicClock_SetTime(BasicClock* clock, u8 hour, u8 minute, u8 second);
/* 时钟设置日期函数 */
void BasicClock_SetDate(BasicClock* clock, u32 year, u8 month, u8 day);

/* 时钟显示函数 */
void BasicClock_Display(BasicClock* clock);

#endif