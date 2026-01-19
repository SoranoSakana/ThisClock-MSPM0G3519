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

/* 判断时间是否相等 */
bool isTimeEqual(Time* time1, Time* time2)
{
    return (time1->hour == time2->hour) &&
           (time1->minute == time2->minute) &&
           (time1->second == time2->second);
}

/* 更新数值的通用函数 */
/*
 * 函数功能：根据输入的数字键值更新指定数值的某一位数字
 * 参数说明：
 * - currentValue: 当前数值（如年份2023，月份12等）
 * - totalDigits: 数值总共的位数（如年份为4位，月份为2位）
 * - currentDigitPos: 指向当前正在修改的数字位置的指针（从0开始，0表示最高位）
 * - key_value: 输入的按键值（'0'-'9'的字符）
 * 返回值：更新后的数值
 */
u32 updateDigitValue(u32 currentValue, u8 totalDigits, u8 *currentDigitPos, char key_value) {
    if (key_value < '0' || key_value > '9')
        return currentValue;
    
    u8 digit_pos = (totalDigits - 1) - *currentDigitPos;
    u32 multiplier = oled_pow(10, digit_pos);
    u32 input_digit = (u32)(key_value - '0');
    
    // 更新数值对应位数
    u32 newValue = currentValue -
                   ((currentValue / multiplier) % 10) * multiplier +
                   input_digit * multiplier;
    
    // 移动到下一位
    if (*currentDigitPos < totalDigits - 1)
        (*currentDigitPos)++;
    else
        *currentDigitPos = 0; // 回到第一位
    
    return newValue;
}