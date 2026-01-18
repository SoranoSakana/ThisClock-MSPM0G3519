#ifndef ALARM_H
#define ALARM_H

#include "ClockComm.h"
#define ALARM_MAX_NUM 3
#define ALARM_SET_ITEM_MAX 4

/* 闹铃状态枚举(响/不响) */
typedef enum{
    ALARM_IDLE,
    ALARM_SOUND
}ALARM_SOUND_STATUS;

/* 闹铃启动/关闭状态 */
typedef enum{
    ALARM_OFF,
    ALARM_ON
}ALARM_STATUS;

/* 闹铃响铃模式枚举(单响/重复响) */
typedef enum{
    ALARM_SINGLE,
    ALARM_REPEAT,
}ALARM_MODE;

/* 闹钟模式界面枚举 */
typedef enum{
    ALARM_PREVIEW,
    ALARM_SET,
}ALARM_INTERFACE;

/* 单个闹铃结构体 */
typedef struct{
    Time time;
    ALARM_STATUS status;
    ALARM_SOUND_STATUS sound_status;
    ALARM_MODE mode;
    bool weekday[8];
}ALARM_CLOCK;

/* 闹钟设置项枚举 */
typedef enum{
    ALARM_TIME,
    ALARM_STATUS,
    ALARM_MODE,
    ALARM_WEEKDAY,
}ALARM_SET_ITEM;

/* 闹钟设置项详情枚举 */
typedef enum{
    ALARM_DETAIL_NONE,
    ALARM_DETAIL_TIME,
    ALARM_DETAIL_WEEKDAY
}ALARM_SET_DETAIL;

/* 闹钟模式结构体 */
typedef struct{
    ALARM_INTERFACE interface;                // 当前界面
    ALARM_CLOCK alarm_clock[ALARM_MAX_NUM];   // 闹钟数组
    u8 alarm_num;                             // 当前闹钟数量
    u8 current_alarm;                         // 当前选中的闹钟索引
    ALARM_SET_ITEM set_item;                  // 当前选中的设置项
    ALARM_SET_DETAIL set_detail;              // 当前设置项的详细状态
    u8 current_alarm_hour12;                  // 当前选中的闹钟时间(12小时制)
}Alarm;

/* 单个闹钟初始化 */
void Alarm_Clock_Init(ALARM_CLOCK* alarm_clock);

/* 闹钟模式初始化 */
void Alarm_Init(Alarm* alarm);

/* 闹钟预览界面显示 */
void Alarm_PreviewDisplay(Alarm* alarm);

/* 闹钟设置界面显示 */
void Alarm_SetDisplay(Alarm* alarm);

/* 闹钟时间设置界面显示 */
void Alarm_TimeSetDisplay(Alarm* alarm, BasicClock* clock);

/* 闹钟时间设置 */
void Alarm_TimeSet(Alarm* alarm, u8 key_value);

/* 闹钟星期设置界面显示 */
void Alarm_WeekdaySetDisplay(Alarm* alarm);

/* 闹钟星期设置 */
void Alarm_WeekdaySet(Alarm* alarm, u8 key_value);

#endif