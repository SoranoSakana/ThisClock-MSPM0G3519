#ifndef ALARM_H
#define ALARM_H

#include "ClockComm.h"
#include "BasicClock.h"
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
    Time time;                          // 闹钟时间
    ALARM_STATUS status;                // 闹铃启动/关闭状态
    ALARM_SOUND_STATUS sound_status;    // 闹铃响铃状态(响/不响) 
    ALARM_MODE mode;                    // 闹铃响铃模式(单次响/重复响)
    bool weekday[8];                    // 闹钟重复设置(周一至周日)
    u8 hour12;                          // 闹钟时间的小时(12小时制)
    SESSION session;                    // 12小时制上下午标志
}ALARM_CLOCK;

/* 闹钟设置项枚举 */
typedef enum{
    ALARM_SET_TIME,
    ALARM_SET_STATUS,
    ALARM_SET_MODE,
    ALARM_SET_WEEKDAY,
    ALARM_SET_DELETE
}ALARM_SET_ITEM;

/* 闹钟设置项详情枚举 */
typedef enum{
    ALARM_DETAIL_NONE,
    ALARM_DETAIL_TIME,
    ALARM_DETAIL_WEEKDAY
}ALARM_SET_DETAIL;

/* 闹钟时间设置项枚举 */
typedef enum{
    ALARM_SET_HOUR,
    ALARM_SET_MINUTE,
    ALARM_SET_SESSION,
}ALARM_SET_TIME_ITEM;

/* 闹钟模式结构体 */
typedef struct{
    ALARM_INTERFACE interface;                // 当前界面
    ALARM_CLOCK alarm_clock[ALARM_MAX_NUM];   // 闹钟数组
    u8 alarm_num;                             // 当前闹钟数量
    u8 current_alarm;                         // 当前选中的闹钟索引
    ALARM_SET_ITEM set_item;                  // 当前选中的设置项
    ALARM_SET_DETAIL set_detail;              // 当前设置项的详细状态
    bool create;                              // 是否创建新闹钟
    ALARM_SET_TIME_ITEM set_time_item;        // 当前时间设置项
    u8 set_digit;                             // 当前时间设置项的位
    u8 set_weekday;                           // 当前星期设置项
}Alarm;

/* 单个闹钟初始化 */
void Alarm_Clock_Init(ALARM_CLOCK* alarm_clock);

/* 单个闹钟12小时制下小时生成 */
void Alarm_Clock_GenHour12(ALARM_CLOCK* alarm_clock);

/* 生成闹钟模式中所有闹钟的12小时制下小时 */
void Alarm_GenHour12(Alarm* alarm);

/* 闹钟模式初始化 */
void Alarm_Init(Alarm* alarm);  

/* 闹钟预览界面显示 */
void Alarm_PreviewDisplay(Alarm* alarm, BasicClock* clock);

/* 闹钟设置界面显示 */
void Alarm_SetDisplay(Alarm* alarm);

/* 闹钟时间设置界面显示 */
void Alarm_TimeSetDisplay(Alarm* alarm, BasicClock* clock);

/* 闹钟时间设置 */
void Alarm_TimeSet(Alarm* alarm, BasicClock* clock, u8 key_value);

/* 闹钟星期设置界面显示 */
void Alarm_WeekdaySetDisplay(Alarm* alarm, BasicClock* clock);

/* 闹钟星期设置 */
void Alarm_WeekdaySet(Alarm* alarm, u8 key_value);

/* 单个闹钟响铃控制 */
bool Alarm_Clock_Sound(ALARM_CLOCK* alarm_clock, BasicClock* clock);

/* 闹钟响铃控制 */
void Alarm_SoundControl(Alarm* alarm, BasicClock* clock, BUZZ* Buzzer);
#endif