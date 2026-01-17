#ifndef CALENDAR_H
#define CALENDAR_H

#include "ClockComm.h"

// 日历界面枚举
typedef enum{
    CALENDAR_VIEW_DATE, // 日历视图
    CALENDAR_SKIP_MODE  // 跳转指定月份模式
}CALENDAR_MODE; 

// 日历视图页面状态枚举
typedef enum{
    FIRST_HALF,  // 上半月视图
    SECOND_HALF  // 下半月视图
} CALENDAR_PAGE_MODE;

// 跳转页面选择修改项枚举
typedef enum{
    SKIP_YEAR,
    SKIP_MONTH
}SKIP_SELECT;

// 日期检查结果
typedef enum{
    DATE_OK,
    DATE_YEAR_ERROR,
    DATE_MONTH_ERROR,
    DATE_BOTH_ERROR
}DATE_CHECK_RESULT;

// 日历结构体
typedef struct{
    Date base_date;               // 生成当前日历视图的基日期，每个月一号
    Date skip_date;               // 跳转模式下选择的目标日期
    CALENDAR_MODE interface;      // 当前日历界面
    ROLL_FLAG roll_flag;          // 日历视图翻页标志
    CALENDAR_PAGE_MODE page_mode; // 日历视图页面状态（上半月/下半月）
    SKIP_SELECT skip_select;      // 跳转模式下选择的修改项
    u8 skip_year_digit;           // 跳转模式下年份修改的位数选择
    u8 skip_month_digit;          // 跳转模式下月份修改的位数选择
}Calendar; 

/* 日历模式初始化 */
void Calendar_Init(Calendar* calendar, u32 year, u8 month);

/* 日历基准日期切换*/
void Calendar_SetBaseDate(Calendar* calendar, u32 year, u8 month);

/* 日历视图显示函数 */
void Calendar_DateDisplay(Calendar* calendar, Date* real_date);

/* 日历跳转模式显示函数 */
void Calendar_SkipModeDisplay(Calendar* calendar);

/* 日历跳转模式输入跳转时间 */
void Calendar_SkipModeInput(Calendar* calendar, char key_value);

/* 日历当前显示日期超界判断与处理 */
DATE_CHECK_RESULT Calendar_DateCheck(Date* date);

#endif

