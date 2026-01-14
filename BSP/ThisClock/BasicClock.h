#ifndef BASICCLOCK_H
#define BASICCLOCK_H
#define u8 unsigned char

#include "bsp.h"

/* 时间结构体 */
typedef struct{
    u8 hour;    // 小时
    u8 minute;  // 分钟
    u8 second;  // 秒
}Time;

/* 日期结构体 */
typedef struct{
    u32 year;           // 年
    u8 month;           // 月
    u8 day;             // 日
    u8 weekday;         // 星期几
}Date;

/* 基础时钟结构体 */
typedef struct{
    Time time;
    Date date;
}BasicClock;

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