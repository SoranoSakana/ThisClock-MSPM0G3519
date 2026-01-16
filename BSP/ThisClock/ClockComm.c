#include "ClockComm.h"

/* 每个月的天数数组(非闰年) */
const u8 days_in_month[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};




/* 判断闰年 */
bool isLeapYear(u32 year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

u8 getMonthDay(u32 year, u8 month)
{
    if (month < 1 || month > 12) return 0;
    if (month == 2 && isLeapYear(year)) return 29;
    return days_in_month[month];
}

/* 计算星期几 */
u8 calWeek(u32 year, u8 month, u8 day)
{
    // 基准日为 1900年1月1日，星期一
    u32 total_days = 0;
    for (u32 y = 1900; y < year; y++)
        total_days += isLeapYear(y) ? 366 : 365;
    for (u8 m = 1; m < month; m++)
        total_days += getMonthDay(year, m);
    total_days += day - 1;
    return (total_days) % 7 + 1;
}
