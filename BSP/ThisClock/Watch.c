#include "Watch.h"

/**
 * @brief 秒表初始化
 * @param watch 指向Watch结构体的指针，用于存储秒表相关信息
 * @return 无返回值
 */
void Watch_Init(Watch* watch)
{
    // 秒表定时器中断使能
    NVIC_EnableIRQ(WATCH_TIM_INST_INT_IRQN);
    watch->records_num = 0;
    watch->running_state = WATCH_STOP;
    watch->interface = WATCH_KEEPTIME;
    watch->roll_flag = ROLL_DISABLE;
    Watch_Reset(watch);
}

/**
 * @brief 秒表复位
 * @param watch 指向Watch结构体的指针，用于存储秒表相关信息
 * @return 无返回值
 */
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
    watch->current_page = 0;
    watch->total_pages = 0;
}

/**
 * @brief 秒表启停
 * @param watch 指向Watch结构体的指针，用于存储秒表相关信息
 * @return 无返回值
 */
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

/**
 * @brief 秒表记录
 * @param watch 指向Watch结构体的指针，用于存储秒表相关信息
 * @return 无返回值
 */
void Watch_Record(Watch* watch)
{
    if(watch->records_num < MAX_REC) {
        watch->records[watch->records_num] = watch->time;
        watch->records_num++;
        watch->total_pages = (watch->records_num + 3) / 4; // 每页显示4条记录
        watch->current_page = 1; // 自动切换到第一页
    }
    else {
        // 记录已满则覆盖记录，删除最早的一条记录
        for(int i = 0; i < MAX_REC - 1; i++) {
            watch->records[i] = watch->records[i + 1];
        }
        watch->records[MAX_REC - 1] = watch->time;
    }
}

/**
 * @brief 秒表删除所有记录
 * @param watch 指向Watch结构体的指针，用于存储秒表相关信息
 * @return 无返回值
 */
void Watch_DeleteAllRecords(Watch* watch)
{
    watch->records_num = 0;
    watch->current_page = 0;
    watch->total_pages = 0;
}

/**
 * @brief 秒表更新
 * @param watch 指向Watch结构体的指针，用于存储秒表相关信息
 * @return 无返回值
 */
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

/**
 * @brief 单次记录显示
 * @param watch 指向Watch结构体的指针，用于存储秒表相关信息
 * @param index 要显示的记录索引
 * @param y 显示位置的y坐标
 * @return 无返回值
 */
void Watch_ShowSingleRec( Watch* watch, u8 index, u8 y)
{
    if(index >= watch->records_num) return; // 索引越界

    Time* rec = &(watch->records[index]);
    OLED_Show8x16Num(0*W8, y, index + 1, 2, INVERT_YES); // 显示记录编号
    OLED_Show8x16Num(3*W8, y, rec->hour, 2, INVERT_NO);
    OLED_Show8x16Char(5*W8, y, 10, INVERT_NO); // 显示冒号
    OLED_Show8x16Num(6*W8, y, rec->minute, 2, INVERT_NO);
    OLED_Show8x16Char(8*W8, y, 10, INVERT_NO); // 显示冒号
    OLED_Show8x16Num(9*W8, y, rec->second, 2, INVERT_NO);
    OLED_Show8x16Char(11*W8, y, 11, INVERT_NO); // 显示点
    OLED_Show8x16Num(12*W8, y, rec->mili_second, 3, INVERT_NO);
}

/**
 * @brief 秒表显示计时
 * @param watch 指向Watch结构体的指针，用于存储秒表相关信息
 * @return 无返回值
 */
void Watch_KeeptimeDisplay(Watch* watch)
{

    // 显示当前秒表计时
    OLED_Show8x16Num(0, 0, watch->time.hour, 2, INVERT_NO);
    OLED_Show8x16Char(2*W8, 0, 10, INVERT_NO); // 显示冒号
    OLED_Show8x16Num(3*W8, 0, watch->time.minute, 2, INVERT_NO);
    OLED_Show8x16Char(5*W8, 0, 10, INVERT_NO); // 显示冒号

    OLED_Show16x32Num(1*W16, 2, watch->time.second, 2, INVERT_NO);
    OLED_Show16x32Char(3*W16, 2, 11, INVERT_NO); // 显示点
    OLED_Show16x32Num(4*W16, 2, watch->time.mili_second, 3, INVERT_NO);   
    Watch_ShowSingleRec(watch, watch->records_num - 1, 6); // 显示最新记录 

    LED_On(2);
   
}

/**
 * @brief 秒表显示记录
 * @param watch 指向Watch结构体的指针，用于存储秒表相关信息
 * @return 无返回值
 */
void Watch_RecDisplay(Watch* watch)
{
    // 仅用于翻页动画
    u8 current_page[128*8] = {0};  // 用于存储当前页的显示内容
    u8 next_page[128*8] = {0};     // 用于存储下一页的显示内容

    if(watch->records_num == 0) {
        OLED_Show32x32Char(W16, 2, F32X32_NONE, INVERT_NO); // 显示“无”字符
        OLED_Show32x32Char(W16 + W32, 2, F32X32_REC1, INVERT_NO); // 显示“记”字符
        OLED_Show32x32Char(W16 + 2*W32, 2, F32X32_REC2, INVERT_NO); // 显示“录”字符
        return;
    }
    // 计算当前页的记录索引范围
    u8 start_index = (watch->current_page - 1) * 4;
    u8 end_index = start_index + 4;
    if(end_index > watch->records_num) {
        end_index = watch->records_num;
    }

    // 保存当前页的记录为一张bmp
    if(watch->roll_flag == ROLL_UP || watch->roll_flag == ROLL_DOWN){
        memcpy(current_page, OLED_Buffer, sizeof(OLED_Buffer));
        OLED_Clear();  // 清屏以准备翻页动画
    }
    
    // 更新或显示当前页记录
    for(u8 i = start_index; i < end_index; i++) {
        Watch_ShowSingleRec(watch, i, (i - start_index) * 2);
    }

    // 保存下一页的记录为一张bmp
    if(watch->roll_flag == ROLL_UP || watch->roll_flag == ROLL_DOWN)
        memcpy(next_page, OLED_Buffer, sizeof(OLED_Buffer));
  

    if(watch->roll_flag == ROLL_DISABLE)
        return;
    // 执行翻页动画
    else if(watch->roll_flag == ROLL_UP) {
        OLED_RollUpBMP(current_page, next_page);
    }
    else if(watch->roll_flag == ROLL_DOWN) {
        OLED_RollDownBMP(next_page, current_page);
    }

    watch->roll_flag = ROLL_DISABLE; // 重置翻页标志
}