#include "BasicClock.h"

/***************************** **** 工具数据结构&函数 **********************************/

#include "BasicClock.h"
#include "ClockComm.h"

/* 时钟初始化函数 */
void BasicClock_Init(BasicClock *clock, u32 year, u8 month, u8 day, u8 hour, u8 minute, u8 second)
{
    BasicClock_SetDate(clock, year, month, day);
    BasicClock_SetTime(clock, hour, minute, second);
    clock->time.mili_second = 0;

    // 计算星期几
    clock->date.weekday = calWeek(year, month, day);
}

/* 时钟更新时间函数 */
void BasicClock_Update(BasicClock *clock)
{
    if(++(clock->time.second) < 60) return;
    clock->time.second = 0;
    if (++(clock->time.minute) < 60) return;
    clock->time.minute = 0;
    if (++(clock->time.hour) < 24) return;
    clock->time.hour = 0;
    // 更新日期
    clock->date.weekday = (clock->date.weekday % 7) + 1; // 更新星期几
    if (++(clock->date.day) <= getMonthDay(clock->date.year, clock->date.month)) return;
    clock->date.day = 1;                                 // 更新日期                                                                 
    if (++(clock->date.month) <= 12) return;
    clock->date.month = 1;                               // 更新月份
    if(++(clock->date.year) > 9999) 
    clock->date.year = 1600;                             // 更新年份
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
    clock->date.weekday = calWeek(year, month, day);
}

/* 时钟显示函数 */
void BasicClock_Display(BasicClock *clock)
{
    // 显示时间
    OLED_Show16x32Num(1*W16, 2, clock->time.hour, 2, INVERT_NO);
    OLED_Show16x32Num(1*W16, 2, clock->time.hour, 2, INVERT_NO);
    OLED_Show16x32Char(3*W16, 2, 10, INVERT_NO); // 冒号
    OLED_Show16x32Num(4*W16, 2, clock->time.minute, 2, INVERT_NO);
    OLED_Show8x16Char(6*W16, 4, 10, INVERT_NO); // 冒号
    OLED_Show8x16Num(6*W16 + W8, 4, clock->time.second, 2, INVERT_NO);

    u8 week = clock->date.weekday + F16X16_MON - 1;
    // 显示日期和周几
    OLED_Show16x16Char(0*W16, 0, F16X16_COMM, INVERT_NO); // “公”
    OLED_Show16x16Char(1*W16, 0, F16X16_CLD, INVERT_NO); // “历”
    OLED_Show16x16Char(2*W16, 0, F16X16_EMPTY, INVERT_NO); // “  ”
    OLED_Show16x16Num(3*W16, 0, clock->date.year, 4, INVERT_NO); //四位年份
    OLED_Show16x16Char(7*W16, 0, F16X16_YEAR, INVERT_NO); // “年”

    OLED_Show16x16Char(0*W16, 6, F16X16_WEEK, INVERT_NO); // “周”
    OLED_Show16x16Char(1*W16, 6, (my_F16x16_CharIdx)week, INVERT_NO); // “几”
    OLED_Show16x16Num(2*W16, 6, clock->date.month, 2, INVERT_NO); //两位月份
    OLED_Show16x16Char(4*W16, 6, F16X16_MONTH, INVERT_NO); // “月”
    OLED_Show16x16Num(5*W16, 6, clock->date.day, 2, INVERT_NO); //两位日期
    OLED_Show16x16Char(7*W16, 6, F16X16_DAY, INVERT_NO);  // “日”

}