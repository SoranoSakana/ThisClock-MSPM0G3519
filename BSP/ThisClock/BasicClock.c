#include "BasicClock.h"
#include "ClockComm.h"

/**
 * @brief 时钟初始化函数
 * @param clock 指向基础时钟结构体的指针，用于存储时钟状态
 * @param year 年份值
 * @param month 月份值
 * @param day 日期值
 * @param hour 小时值
 * @param minute 分钟值
 * @param second 秒值
 * @return 无返回值
 */
void BasicClock_Init(BasicClock *clock, u32 year, u8 month, u8 day, u8 hour, u8 minute, u8 second)
{
    // 1s定时器中断使能与启动
    NVIC_EnableIRQ(BASIC_TIM_INST_INT_IRQN);
    DL_Timer_startCounter(BASIC_TIM_INST);
    BasicClock_SetDate(clock, year, month, day);
    BasicClock_SetTime(clock, hour, minute, second);
    clock->time.mili_second = 0;
    clock->format = FORMAT_24H; // 初始化格式为24小时制

    // 计算星期几
    clock->date.weekday = calWeek(year, month, day);
}

/**
 * @brief 时钟更新时间函数
 * @param clock 指向基础时钟结构体的指针，用于更新时钟的时间状态
 * @return 无返回值
 */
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

/**
 * @brief 时钟设置时间函数
 * @param clock 指向基础时钟结构体的指针，用于设置时钟的时间
 * @param hour 小时值
 * @param minute 分钟值
 * @param second 秒值
 * @return 无返回值
 */
void BasicClock_SetTime(BasicClock *clock, u8 hour, u8 minute, u8 second)
{
    clock->time.hour = hour;
    clock->time.minute = minute;
    clock->time.second = second;
    clock->time.mili_second = 0;
}

/**
 * @brief 时钟设置日期函数
 * @param clock 指向基础时钟结构体的指针，用于设置时钟的日期
 * @param year 年份值
 * @param month 月份值
 * @param day 日期值
 * @return 无返回值
 */
void BasicClock_SetDate(BasicClock *clock, u32 year, u8 month, u8 day)
{
    clock->date.year = year;
    clock->date.month = month;
    clock->date.day = day;
    clock->date.weekday = calWeek(year, month, day);
}

/**
 * @brief 时钟显示函数
 * @param clock 指向基础时钟结构体的指针，用于获取要显示的时间和日期信息
 * @return 无返回值
 */
void BasicClock_Display(BasicClock *clock)
{
    // 显示时间部分（大字体显示）
    switch(clock->format)
    {
    case FORMAT_24H:
        // 显示小时：使用16x32大字体，位置(1*W16, 2)，显示2位数
        OLED_Show16x32Num(1*W16, 2, clock->time.hour, 2, INVERT_YES);
        // 显示"公历"：使用16x16字体，位置(0*W16, 0)
        OLED_Show16x16Char(0*W16, 0, F16X16_COMM, INVERT_NO); // "公"
        OLED_Show16x16Char(1*W16, 0, F16X16_CLD, INVERT_NO); // "历"
        OLED_Show16x16Char(2*W16, 0, F16X16_EMPTY, INVERT_NO); // "  "（空格）
        break;
    case FORMAT_12H:
        // 显示小时：使用16x32大字体，位置(1*W16, 2)，显示2位数
        u8 hour_12 = clock->time.hour <= 12 ? clock->time.hour : clock->time.hour % 12;
        my_F16x16_CharIdx hour_12_idx = (clock->time.hour < 12) ? F16X16_BEFORE : F16X16_AFTER;
        OLED_Show16x32Num(1*W16, 2, hour_12, 2, INVERT_YES);
        // 显示AM/PM：使用16x16字体，位置(2*W16, 0)
        OLED_Show16x16Char(0*W16, 0, F16X16_NOON, INVERT_NO); // "午"   
        OLED_Show16x16Char(1*W16, 0, hour_12_idx, INVERT_NO); // "前/后"   
        OLED_Show16x16Char(2*W16, 0, F16X16_EMPTY, INVERT_NO); // "  "（空格）
        break;
    }
    
    // 显示时和分之间的冒号：使用16x32字体，位置(3*W16, 2)，字符索引10表示冒号
    OLED_Show16x32Char(3*W16, 2, 10, INVERT_YES); // 冒号
    // 显示分钟：使用16x32大字体，位置(4*W16, 2)，显示2位数
    OLED_Show16x32Num(4*W16, 2, clock->time.minute, 2, INVERT_YES);
    // 显示分和秒之间的冒号：使用8x16字体，位置(6*W16, 4)，字符索引10表示冒号
    OLED_Show8x16Char(6*W16, 4, 10, INVERT_YES); // 冒号
    // 显示秒：使用8x16字体，位置(6*W16 + W8, 4)，显示2位数
    OLED_Show8x16Num(6*W16 + W8, 4, clock->time.second, 2, INVERT_YES);

    // 填充空格
    OLED_Show16x32Char(0*W16, 2, 12, INVERT_YES); // "  "（空格）
    OLED_Show8x16Char(7*W16 + W8, 4, 12, INVERT_YES); // "  "（空格）
    for(int i = 0; i < 4; i++)
    OLED_Show8x16Char(6*W16 + i*W8, 2, 12, INVERT_YES); // "  "（空格）
    

    // 计算星期几的字符索引
    // clock->date.weekday值为1-7，F16X16_MON=10，所以需要-1来对齐
    u8 week = clock->date.weekday + F16X16_MON - 1;
    
    // 显示日期和周几部分（小字体显示）
    
    // 显示年份：使用16x16字体，位置(3*W16, 0)，显示4位数
    OLED_Show16x16Num(3*W16, 0, clock->date.year, 4, INVERT_NO); //四位年份
    // 显示"年"字：使用16x16字体，位置(7*W16, 0)
    OLED_Show16x16Char(7*W16, 0, F16X16_YEAR, INVERT_NO); // "年"

    // 显示星期：使用16x16字体，位置(0*W16, 6)
    OLED_Show16x16Char(0*W16, 6, F16X16_WEEK, INVERT_NO); // "周"
    // 显示星期几：使用16x16字体，位置(1*W16, 6)
    OLED_Show16x16Char(1*W16, 6, (my_F16x16_CharIdx)week, INVERT_NO); // "几"
    // 显示月份：使用16x16字体，位置(2*W16, 6)，显示2位数
    OLED_Show16x16Num(2*W16, 6, clock->date.month, 2, INVERT_NO); //两位月份
    // 显示"月"字：使用16x16字体，位置(4*W16, 6)
    OLED_Show16x16Char(4*W16, 6, F16X16_MONTH, INVERT_NO); // "月"
    // 显示日期：使用16x16字体，位置(5*W16, 6)，显示2位数
    OLED_Show16x16Num(5*W16, 6, clock->date.day, 2, INVERT_NO); //两位日期
    // 显示"日"字：使用16x16字体，位置(7*W16, 6)
    OLED_Show16x16Char(7*W16, 6, F16X16_DAY, INVERT_NO);  // "日"
}