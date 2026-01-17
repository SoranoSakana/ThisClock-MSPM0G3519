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
    // Zeller公式
    if (month < 3)
    {
        month += 12;
        year--;
    }
    u8 c = year / 100;
    u8 y = year % 100;
    u8 w = (c / 4 - 2 * c + y + y / 4 + 13 * (month + 1) / 5 + day - 1) % 7;
    return w == 0 ? 7 : w; // 将0转换为7，表示星期天
}
