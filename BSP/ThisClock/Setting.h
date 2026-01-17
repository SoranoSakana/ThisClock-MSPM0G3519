#ifndef SETTING_H
#define SETTING_H

#include "ClockComm.h"
#include "BasicClock.h"

typedef enum{
    SETTING_TIME = 1,   // 时间设置
    SETTING_DATE,   // 日期设置
    SETTING_FORMAT, // 时间格式设置
    SETTING_MAX     // 最大设置项数
}SETTING_MODE;

typedef enum{
    SETTING_DETAIL_TIME,   // 时间设置详情
    SETTING_DETAIL_DATE,   // 日期设置详情
    SETTING_PREVIEW        // 预览设置
}SETTING_DETAIL;

// 跳转页面选择修改项枚举
typedef enum{
    SET_ITEM_NONE,     // 无选择项
    SET_ITEM_SESSION,  // 12小时制下切换上下午
    SET_ITEM_HOUR,     // 时
    SET_ITEM_MINUTE,   // 分
    SET_ITEM_YEAR,     // 年
    SET_ITEM_MONTH,    // 月
    SET_ITEM_DAY,      // 日
}SET_ITEM;

typedef enum{
    SESSION_AM,
    SESSION_PM
}SESSION;

// 时间异常类型枚举
typedef enum{
    TIME_EXCEPTION_HOUR24,
    TIME_EXCEPTION_HOUR12,
    TIME_EXCEPTION_MINUTE,
    TIME_EXCEPTION_SECOND,
}TIME_EXCEPTION_TYPE; 

typedef struct{
    Date set_date;
    Time set_time;
    SETTING_MODE mode;
    SETTING_DETAIL detail;
    SET_ITEM set_item;
    u8 set_digit;
    SESSION session;
    u8 hour_12;
}Setting;

/* 设置模式初始化 */
void Setting_Init(Setting *setting, BasicClock *clock);

/* 设置模式预览显示 */
void Setting_PreviewDisplay(Setting *setting, BasicClock *clock);

/* 设置模式详情显示 */
void Setting_DetailDisplay(Setting *setting, BasicClock *clock);

/* 输入要设置的时间 */
void Setting_TimeInput(Setting *setting, BasicClock *clock, char key_value);

/* 输入要设置的日期 */
void Setting_DateInput(Setting *setting, BasicClock *clock, char key_value);

/* 检查时间值是否合法 */
bool Setting_TimeExceptionCheck(Setting *setting, BasicClock *clock);

/* 显示时间异常信息 */
void Setting_TimeExceptionInfo(TIME_EXCEPTION_TYPE type);


#endif