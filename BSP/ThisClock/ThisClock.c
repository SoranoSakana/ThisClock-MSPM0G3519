#include "ThisClock.h"

/* 初始化时钟 */
void ThisClock_Init(ThisClock *clock)
{
    /* 初始化选择模式界面 */
    SelectMode_Init(&(clock->select_mode));

    /* 设置初始模式为选择模式 */
    clock->current_mode = MODE_SELECT;

    /* 初始化基本时钟 */
    BasicClock_Init(&(clock->basic_clock), 2025, 12, 31, 23, 59, 52);

    /* 初始化秒表 */
    Watch_Init(&(clock->watch));

    /* 初始化日历 */
    Calendar_Init(&(clock->calendar), 2025, 12);
}

/* 在选择界面切换时钟预览模式 */
void ThisClock_PreviewModeSwitch(ThisClock *clock, ROLL_FLAG direction)
{
    // 接下来要预览的模式
    CLOCK_MODE next_mode;

    // 预览下一个模式
    if (direction == ROLL_DOWN)
    {
        next_mode = clock->select_mode.preview_mode == MODE_SETTING ? MODE_CLOCK : clock->select_mode.preview_mode + 1;
        OLED_RollUpBMP(
            clock->select_mode.mode_icon[clock->select_mode.preview_mode],
            clock->select_mode.mode_icon[next_mode]
        );
        clock->select_mode.preview_mode = next_mode;
    }

    // 预览上一个模式
    else if (direction == ROLL_UP)
    {
        next_mode = clock->select_mode.preview_mode == MODE_CLOCK ? MODE_SETTING : clock->select_mode.preview_mode - 1;
        OLED_RollDownBMP(
            clock->select_mode.mode_icon[next_mode],
            clock->select_mode.mode_icon[clock->select_mode.preview_mode]
        );
        clock->select_mode.preview_mode = next_mode;
    }
}

/* =================== Run-time Mode Handlers (周期 / 主循环调用) =================== */
/* 模式处理函数（按 CLOCK_MODE 顺序） */

/* ----------------------- 选择界面行为 ---------------------- */
void ThisClock_Mode_Select(ThisClock *clock)
{
    // 渲染选择界面
    OLED_DrawBMP(0, 0, 128, 8, clock->select_mode.mode_icon[clock->select_mode.preview_mode], INVERT_NO);
}

/* ----------------------- 基本时钟行为 ---------------------- */
void ThisClock_Mode_Clock(ThisClock *clock)
{
    // 时钟显示
    BasicClock_Display(&(clock->basic_clock));
}

/* ----------------------- 秒表模式行为 ---------------------- */
void ThisClock_Mode_Watch(ThisClock *clock)
{
    // 秒表显示
    if(clock->watch.interface == WATCH_KEEPTIME) // 计时界面
        Watch_KeeptimeDisplay(&(clock->watch));
    else if(clock->watch.interface == WATCH_REC) // 记录界面
        Watch_RecDisplay(&(clock->watch));
}

/* ----------------------- 闹钟模式行为 ---------------------- */
void ThisClock_Mode_Alarm(ThisClock *clock)
{
    // 闹钟模式处理（占位）
}

/* ----------------------- 日历模式行为 ---------------------- */
void ThisClock_Mode_Calendar(ThisClock *clock)
{
    // 日历显示
    if(clock->calendar.interface == CALENDAR_VIEW_DATE)      // 日期视图界面
        Calendar_DateDisplay(&(clock->calendar), &(clock->basic_clock.date));
    else if(clock->calendar.interface == CALENDAR_SKIP_MODE) // 跳转模式界面
        Calendar_SkipModeDisplay(&(clock->calendar));
}

/* ----------------------- 设置模式行为 ---------------------- */
void ThisClock_Mode_Setting(ThisClock *clock)
{
    // 设置界面处理（占位）
}

/* 按 CLOCK_MODE 索引的导出函数数组（可在主循环中直接索引并调用） */
ModeHandler ThisClock_ModeHandlers[MODE_COUNT] = {
    ThisClock_Mode_Select,
    ThisClock_Mode_Clock,
    ThisClock_Mode_Watch,
    ThisClock_Mode_Alarm,
    ThisClock_Mode_Calendar,
    ThisClock_Mode_Setting};

/* 方便调用：执行当前模式对应的处理函数（主循环） */
void ThisClock_HandleCurrentMode(ThisClock *clock)
{
    if (clock == NULL)
        return;
    if (clock->current_mode < MODE_COUNT)
    {
        ModeHandler handler = ThisClock_ModeHandlers[clock->current_mode];
        if (handler)
            handler(clock);
    }
}

/* =================== Event-driven Key Handlers (按键事件处理) =================== */
/* 模式按键处理函数（按 CLOCK_MODE 顺序） */
/* ----------------------- 选择模式按键处理 ---------------------- */
void ThisClock_KeyHandler_Select(ThisClock *clock, char key_value)
{
    switch(key_value)
    {
    case 'A': // 切换上一个预览模式
        ThisClock_PreviewModeSwitch(clock, ROLL_UP);
        break;      
    case 'B': // 切换下一个预览模式
        ThisClock_PreviewModeSwitch(clock, ROLL_DOWN);
        break;
    case 'C': // 确认进入预览模式   
        OLED_Clear();
        clock->current_mode = clock->select_mode.preview_mode;
        break;
    default:
        break;
    }   
}

/* ----------------------- 基本时钟按键处理 ---------------------- */
void ThisClock_KeyHandler_Clock(ThisClock *clock, char key_value)
{
    // BasicClock模式按键处理（占位）
    if (key_value == 'D') // 返回选择模式
        clock->current_mode = MODE_SELECT;
}

/* ----------------------- 秒表模式按键处理 ---------------------- */
void ThisClock_KeyHandler_Watch(ThisClock *clock, char key_value)
{
    if (clock->watch.interface == WATCH_KEEPTIME) // 在计时界面
    {
        switch(key_value)
        {
        case 'A': // 启动/暂停秒表
            Watch_RunStop(&(clock->watch));
            break;
        case 'B': // 重置秒表
            Watch_Reset(&(clock->watch));  
            break;
        case 'C': // 切换到记录界面
            OLED_Clear();
            clock->watch.interface = WATCH_REC;
            break;  
        case 'D': // 返回选择模式
            clock->current_mode = MODE_SELECT;
            break;
        default:
            break;
        }
        // 记录当前时间
        if (UserKey_Valid() && clock->watch.running_state == WATCH_RUN)  
            Watch_Record(&(clock->watch));
    }
    else if (clock->watch.interface == WATCH_REC)      // 在记录界面
    {
        switch(key_value)
        {   
        case 'A': // 切换到上一页记录
            clock->watch.current_page = (clock->watch.current_page + clock->watch.total_pages - 2) % (clock->watch.total_pages) + 1;
            clock->watch.roll_flag = ROLL_DOWN;
            break;  
        case 'B': // 切换到下一页记录
            clock->watch.current_page = (clock->watch.current_page) % (clock->watch.total_pages) + 1;
            clock->watch.roll_flag = ROLL_UP;
            break;
        case 'C': // 切换回计时界面
            OLED_Clear();
            clock->watch.interface = WATCH_KEEPTIME;
            break;
        case 'D': // 返回选择模式
            clock->current_mode = MODE_SELECT;
            break;
        }
        // 删除所有记录
        if (UserKey_Valid())  
        {
            OLED_Clear();
            Watch_DeleteAllRecords(&(clock->watch));
        }
    }
}

/* ----------------------- 闹钟模式按键处理 ---------------------- */
void ThisClock_KeyHandler_Alarm(ThisClock *clock, char key_value)
{
    // Alarm 模式按键处理（占位）
    if (key_value == 'D')
        clock->current_mode = MODE_SELECT;
}

/* ----------------------- 日历模式按键处理 ---------------------- */
void ThisClock_KeyHandler_Calendar(ThisClock *clock, char key_value)
{
    if(clock->calendar.interface == CALENDAR_VIEW_DATE) // 在日期视图界面
    {
        switch(key_value)
        {
        case 'A': // 切换到上一个月/上半月
            clock->calendar.roll_flag = ROLL_DOWN;
            // 如果是下半月则切换到上半月，且月份不变
            if(clock->calendar.page_mode== SECOND_HALF) 
                clock->calendar.page_mode = FIRST_HALF;
            else // 否则切换到上一个月的下半月
            {
                clock->calendar.base_date.month--;
                Calendar_DateCheck(&(clock->calendar.base_date));
                clock->calendar.page_mode = SECOND_HALF;
            } 
            break;      
        case 'B': // 切换到下一个月/下半月
           clock->calendar.roll_flag = ROLL_UP;
            // 如果是上半月则切换到下半月，且月份不变
            if(clock->calendar.page_mode== FIRST_HALF) 
                clock->calendar.page_mode = SECOND_HALF;
            else // 否则切换到下一个月的上半月
            {
                clock->calendar.base_date.month++;
                Calendar_DateCheck(&(clock->calendar.base_date));
                clock->calendar.page_mode = FIRST_HALF;
            } 
            break;
        case 'C': // 进入跳转模式
            OLED_Clear();
            clock->calendar.interface = CALENDAR_SKIP_MODE;
             // 初始化跳转模式
            clock->calendar.skip_date = clock->calendar.base_date;
            clock->calendar.skip_select = SKIP_YEAR;
            clock->calendar.skip_year_digit = 0;
            clock->calendar.skip_month_digit = 0;
            break;  
        case 'D': // 返回选择模式
            clock->current_mode = MODE_SELECT;
            break;
        default:
            break;
        }   
        if (UserKey_Valid())  // 跳转回当前月份的日历视图
        {
            OLED_Clear();
            Calendar_SetBaseDate(&(clock->calendar), clock->basic_clock.date.year, clock->basic_clock.date.month);
            clock->calendar.page_mode = FIRST_HALF;
            clock->calendar.roll_flag = ROLL_DOWN;
        }

    }
    else if(clock->calendar.interface == CALENDAR_SKIP_MODE) // 在跳转模式界面
    {
        switch(key_value)
        {
        case 'A': // 切换修改项（年/月）
            if(clock->calendar.skip_select == SKIP_YEAR)
                clock->calendar.skip_select = SKIP_MONTH;
            else
                clock->calendar.skip_select = SKIP_YEAR;
            break;
        case 'B': // 确认跳转到指定年份和月份 
            OLED_Clear();
            Calendar_SetBaseDate(&(clock->calendar), clock->calendar.skip_date.year, clock->calendar.skip_date.month);
            clock->calendar.interface = CALENDAR_VIEW_DATE;
            clock->calendar.roll_flag = ROLL_DOWN;
            clock->calendar.page_mode = FIRST_HALF;
            break;
        case 'C': // 返回日期视图界面
            OLED_Clear();
            clock->calendar.interface = CALENDAR_VIEW_DATE;
            break;  
        case 'D': // 返回选择模式
            clock->current_mode = MODE_SELECT;
            break;
        default:
            break;
        }   
        // 输入跳转时间
        Calendar_SkipModeInput(&(clock->calendar), key_value);
    }
}

/* ----------------------- 设置模式按键处理 ---------------------- */
void ThisClock_KeyHandler_Setting(ThisClock *clock, char key_value)
{
    // Setting 模式按键处理（占位）
    if (key_value == 'D')
        clock->current_mode = MODE_SELECT;
}

/* 按 CLOCK_MODE 索引的按键处理数组（事件分发使用） */
ModeKeyHandler ThisClock_ModeKeyHandlers[MODE_COUNT] = {
    ThisClock_KeyHandler_Select,
    ThisClock_KeyHandler_Clock,
    ThisClock_KeyHandler_Watch,
    ThisClock_KeyHandler_Alarm,
    ThisClock_KeyHandler_Calendar,
    ThisClock_KeyHandler_Setting};

/* 方便调用：执行当前模式对应的按键处理函数（按键事件） */
void ThisClock_HandleKeyForCurrentMode(ThisClock *clock, char key_value)
{
    if (clock == NULL)
        return; // 时钟结构体为空直接返回
    if (key_value == 0 && !UserKey_Valid())
        return; // 按键无效且用户键也未按下则直接返回

    // 调用当前模式的按键处理函数
    if (clock->current_mode < MODE_COUNT)
    {
        ModeKeyHandler kh = ThisClock_ModeKeyHandlers[clock->current_mode];
        if (kh)
        {
            kh(clock, key_value);
            return;
        }
    }

    // 回退：没有对应按键处理时把 'D' 当作返回键
    if (key_value == 'D')
        clock->current_mode = MODE_SELECT;
}
