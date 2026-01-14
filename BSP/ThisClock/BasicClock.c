#include "BasicClock.h"

/***************************** **** 工具数据结构&函数 **********************************/

// 每个月的天数数组(非闰年)
const u8 days_in_month[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

/* 判断是否为闰年 */
bool is_leap_year(u32 year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

/* 计算星期几 */
u8 calculate_weekday(u32 year, u8 month, u8 day)
{
    // 基准日为 2000年1月1日，星期六
    u32 total_days = 0;
    u32 i;

    // 计算年份差
    for(i = 2000; i < year; i++)
        total_days += is_leap_year(i) ? 366 : 365;

    // 计算月份差
    for(i = 1; i < month; i++)
        total_days += days_in_month[i];

    // 加上当前月份的天数
    total_days += day - 1;

    return (total_days + 5) % 7;
}

/******************************** BasicClock“成员”函数 ********************************/

/* 时钟初始化函数 */
void BasicClock_Init(BasicClock *clock, u32 year, u8 month, u8 day, u8 hour, u8 minute, u8 second)
{
    clock->date.year = year;
    clock->date.month = month;
    clock->date.day = day;
    clock->time.hour = hour;
    clock->time.minute = minute;
    clock->time.second = second;

    // 计算星期几
    clock->date.weekday = calculate_weekday(year, month, day);
}

/* 时钟更新时间函数 */
void BasicClock_Update(BasicClock *clock)
{
    // 更新时间
    if(++(clock->time.second) < 60) return;
    clock->time.second = 0;
    if(++(clock->time.minute) < 60) return;
    clock->time.minute = 0;
    if(++(clock->time.hour) < 24) return;
    clock->time.hour = 0;

    // 先判断闰年情况
    u8  month_max_days;
    u8  month_leap_flag = 0;
    month_leap_flag = is_leap_year(clock->date.year) && (clock->date.month == 2);
    month_max_days = month_leap_flag ? 28 : days_in_month[clock->date.month];
    
    // 更新日期，天数加一
    if(++(clock->date.day) <= month_max_days) 
    {
        // 更新星期几
        clock->date.weekday = calculate_weekday(clock->date.year, clock->date.month, clock->date.day);
        return;
    }
    clock->date.day = 1;

    // 更新星期几
    clock->date.weekday = calculate_weekday(clock->date.year, clock->date.month, clock->date.day);

    // 更新月份
    if(++(clock->date.month) <= 12) return;
    clock->date.month = 1;

    // 更新年份
    clock->date.year++;
}

/* 时钟设置时间函数 */
void BasicClock_SetTime(BasicClock *clock, u8 hour, u8 minute, u8 second)
{
    clock->time.hour = hour;
    clock->time.minute = minute;
    clock->time.second = second;
}

/* 时钟设置日期函数 */
void BasicClock_SetDate(BasicClock *clock, u32 year, u8 month, u8 day)
{
    clock->date.year = year;
    clock->date.month = month;
    clock->date.day = day;
}