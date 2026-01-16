#ifndef WATCH_H
#define WATCH_H

#include "ClockComm.h"

#define MAX_REC 64


// 秒表子状态（界面）
typedef enum{
    WATCH_KEEPTIME, // 秒表计时界面
    WATCH_REC,      // 秒表记录界面
    WATCH_RUN,      // 秒表运行状态
    WATCH_STOP,     // 秒表停止状态
}WATCH_MODE;

// 秒表翻页标志
typedef enum{
    ROLL_UP,
    ROLL_DOWN,
    ROLL_DISABLE
}Watch_RollFlag;

typedef struct{
    Time time;                   // 当前秒表计时  
    Time records[MAX_REC];       // 秒表保存记录
    WATCH_MODE running_state;    // 秒表运行状态
    WATCH_MODE interface;        // 当前秒表界面
    u8 records_num;              // 秒表保存的记录数量
    u8 current_page;             // 当前显示的记录页数
    u8 total_pages;              // 总记录页数
    Watch_RollFlag roll_flag;    // 翻页标志
}Watch;

/* 秒表初始化 */
void Watch_Init(Watch* watch);

/* 秒表复位 */
void Watch_Reset(Watch* watch);

/* 秒表启停 */
void Watch_RunStop(Watch* watch);

/* 秒表记录 */
void Watch_Record(Watch* watch);

/* 秒表删除所有记录 */
void Watch_DeleteAllRecords(Watch* watch);

/* 秒表更新 */
void Watch_Update(Watch* watch);

/* 秒表显示 */
void Watch_KeeptimeDisplay(Watch* watch);
void Watch_RecDisplay(Watch* watch);

#endif

