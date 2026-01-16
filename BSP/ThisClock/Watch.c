#include "Watch.h"

/* 秒表初始化 */
void Watch_Init(Watch* watch)
{
    watch->records_num = 0;
    watch->running_state = WATCH_STOP;
    watch->interface = WATCH_KEEPTIME;
    Watch_Reset(watch);
}

/* 秒表复位 */
void Watch_Reset(Watch* watch)
{
    // 清零秒表计时
    watch->time.hour = 0;
    watch->time.minute = 0;
    watch->time.second = 0;
    watch->time.mili_second = 0;

    // 清除所有记录
    for(int i = 0; i < watch->records_num; i++) {
        watch->records[i].hour = 0;
        watch->records[i].minute = 0;
        watch->records[i].second = 0;
    }
    watch->records_num = 0;
}

/* 秒表启停 */
void Watch_RunStop(Watch* watch)
{
    if(watch->running_state == WATCH_RUN) {
        watch->running_state = WATCH_STOP;     // 更改秒表状态为停止
        DL_Timer_stopCounter(WATCH_TIM_INST);  // 停止秒表定时器
    }
    else if(watch->running_state == WATCH_STOP) {
        watch->running_state = WATCH_RUN;        // 更改秒表状态为运行
        DL_Timer_startCounter(WATCH_TIM_INST);  // 启动秒表定时器
    }
}

/* 秒表记录 */
void Watch_Record(Watch* watch)
{
    if(watch->records_num < MAX_REC) {
        watch->records[watch->records_num] = watch->time;
        watch->records_num++;
    }
    else {
        // 如果记录已满，可以选择覆盖最早的记录或忽略
        // 这里选择忽略新的记录
    }
}

/* 秒表更新 */
void Watch_Update(Watch* watch)
{
    if(++(watch->time.mili_second) < 1000) return;
    watch->time.mili_second = 0;
    if (++(watch->time.second) < 60) return;
    watch->time.second = 0;
    if (++(watch->time.minute) < 60) return;
    watch->time.minute = 0;
    if (++(watch->time.hour) < 100) return; // 假设秒表小时不超过99小时
    watch->time.hour = 0;
}

/* 秒表显示 */
void Watch_Display(Watch* watch)
{
    if(watch->interface == WATCH_KEEPTIME) {
        // 显示当前秒表计时
        OLED_Watch_ShowTime(0, 2, watch->time.hour, 2);
        OLED_Show16x32Num(2*W16, 2, 10); // 显示冒号
        OLED_Watch_ShowTime(3*W16, 2, watch->time.minute, 2);
        OLED_Show16x32Num(5*W16, 2, 10); // 显示冒号
        OLED_Watch_ShowTime(6*W16, 2, watch->time.second, 2);
        LED_On(2);
    }
    else if(watch->interface == WATCH_REC) {
        // 显示秒表记录
        OLED_Clear();
        LED_Off(2);
    }
}

