#include "BasicClock.h"

/***************************** **** 工具数据结构&函数 **********************************/

// 每个月的天数数组(非闰年)
const u8 days_in_month[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};


/* 判断是否为闰年 */
bool isLeapYear(u32 year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}


/* 返回每月最大天数 */
u8 getMonthDay(u32 year, u8 month)
{
    if (month < 1 || month > 12) return 0;
    else
    {
        if (month == 2 && isLeapYear(year))
            return 29;
        else
            return days_in_month[month];
    }
}


/* 计算星期几 */
u8 calWeek(u32 year, u8 month, u8 day)
{
    // 基准日为 2000年1月1日，星期六
    u32 total_days = 0;
    u32 i;

    // 计算年份差
    for (i = 2000; i < year; i++)
        total_days += isLeapYear(i) ? 366 : 365;

    // 计算月份差
    for (i = 1; i < month; i++)
        total_days += getMonthDay(year, i);

    // 加上当前月份的天数
    total_days += day - 1;

    return (total_days + 5) % 7 + 1;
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
    clock->date.weekday = calWeek(year, month, day);
}


/* 时钟更新时间函数 */
void BasicClock_Update(BasicClock *clock)
{
    // 更新时间
    if (++(clock->time.second) < 60) return;
    clock->time.second = 0;
    if (++(clock->time.minute) < 60) return;
    clock->time.minute = 0;
    if (++(clock->time.hour) < 24) return;
    clock->time.hour = 0;
    // 更新日期
    if (++(clock->date.day) <= getMonthDay(clock->date.year, clock->date.month))
    {
        clock->date.weekday = calWeek(clock->date.year, clock->date.month, clock->date.day); 
        return;
    }                                                                   
    clock->date.day = 1;                                                                  // 更新星期几
    clock->date.weekday = calWeek(clock->date.year, clock->date.month, clock->date.day);  // 更新星期几
    if (++(clock->date.month) <= 12)  return;
    clock->date.month = 1;                                                                // 更新月份
    clock->date.year++;                                                                   // 更新年份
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

/* 时钟显示函数 */
void BasicClock_Display(BasicClock* clock)
{
        OLED_ShowNum(0, 0, clock->time.hour, 2, 16);
        OLED_ShowChar(32, 0, ':');
        OLED_ShowNum(48, 0, clock->time.minute, 2, 16);
        OLED_ShowChar(80, 0, ':');
        OLED_ShowNum(96, 0, clock->time.second, 2, 16);
        OLED_ShowNum(0, 2, clock->date.year, 4, 16);
        OLED_ShowChar(32, 2, '-');
        OLED_ShowNum(48, 2, clock->date.month, 2, 16);
        OLED_ShowChar(64, 2, '-');
        OLED_ShowNum(80, 2, clock->date.day, 2, 16);  
        OLED_ShowChar(4, 4, 'W');
        OLED_ShowNum(16, 4, clock->date.weekday, 1, 16);
}