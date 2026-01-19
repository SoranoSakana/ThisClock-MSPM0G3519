#ifndef CLOCKCOMM_H
#define CLOCKCOMM_H

#include "bsp.h"

/* 常用时间/日期结构体 */
typedef struct {
    u8 hour;         // 小时
    u8 minute;       // 分钟
    u8 second;       // 秒
    u32 mili_second; // 毫秒
} Time;

typedef struct {
    u32 year;   // 年
    u8 month;   // 月
    u8 day;     // 日
    u8 weekday; // 星期几 (1..7)
} Date;

/* 翻页动画的标志 */
typedef enum{
    ROLL_UP,
    ROLL_DOWN,
    ROLL_DISABLE
}ROLL_FLAG;

/* 12小时制上下午标志 */
typedef enum{
    SESSION_AM,
    SESSION_PM
}SESSION;


/* 工具函数 */
bool isLeapYear(u32 year);
u8 getMonthDay(u32 year, u8 month);
u8 calWeek(u32 year, u8 month, u8 day);
bool isTimeEqual(Time* time1, Time* time2);

/* 更新数值的通用函数 */
u32 updateDigitValue(u32 currentValue, u8 totalDigits, u8 *currentDigitPos, char key_value);

#endif
