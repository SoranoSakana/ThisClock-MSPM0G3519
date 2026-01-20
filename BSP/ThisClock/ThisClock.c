#include "ThisClock.h"

/**
 * @brief 初始化时钟系统
 * @param clock 指向ThisClock结构体的指针
 */
void ThisClock_Init(ThisClock *clock)
{
    /* 初始化选择模式界面 */
    SelectMode_Init(&(clock->select_mode));

    /* 设置初始模式为选择模式 */
    clock->current_mode = MODE_SELECT;

    /* 读取FLASH存储的时间数据 */
    if (ThisClock_FlashRead())
    {
        /* 初始化基本时钟 */
        BasicClock_Init(&(clock->basic_clock),
                        gReadBuffer[DATA_YEAR_HIGH] * 100 + gReadBuffer[DATA_YEAR_LOW],
                        gReadBuffer[DATA_MONTH],
                        gReadBuffer[DATA_DAY],
                        gReadBuffer[DATA_HOUR],
                        gReadBuffer[DATA_MINUTE],
                        gReadBuffer[DATA_SECOND]
        );
        LED_On(6);
    }
    else
    {
        /* 初始化基本时钟 */
        BasicClock_Init(&(clock->basic_clock), 2026, 2, 15, 23, 59, 52);
        LED_On(5);
    }

    /* 初始化秒表 */
    Watch_Init(&(clock->watch));

    /* 初始化日历 */
    Calendar_Init(&(clock->calendar), 2026, 2);

    /* 初始化闹钟 */
    Alarm_Init(&(clock->alarm));

    /* 初始化源输出 */
    Source_Init(&(clock->source));

    /* 初始化设置 */
    Setting_Init(&(clock->setting), &(clock->basic_clock));
}

/**
 * @brief 在选择界面切换时钟预览模式
 * @param clock 指向ThisClock结构体的指针
 * @param direction 滚动方向（ROLL_UP向上滚动，ROLL_DOWN向下滚动）
 */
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
            clock->select_mode.mode_icon[next_mode]);
        clock->select_mode.preview_mode = next_mode;
    }

    // 预览上一个模式
    else if (direction == ROLL_UP)
    {
        next_mode = clock->select_mode.preview_mode == MODE_CLOCK ? MODE_SETTING : clock->select_mode.preview_mode - 1;
        OLED_RollDownBMP(
            clock->select_mode.mode_icon[next_mode],
            clock->select_mode.mode_icon[clock->select_mode.preview_mode]);
        clock->select_mode.preview_mode = next_mode;
    }
}

/* ===========================================================================================
 *
 *
 *                        Run-time Mode Handlers (周期 / 主循环调用)
 *                              模式处理函数（按 CLOCK_MODE 顺序）
 *
 *
 * ============================================================================================ */

/* ----------------------- 选择界面行为 ---------------------- */
/**
 * @brief 处理选择模式下的行为
 * @param clock 指向ThisClock结构体的指针
 */
void ThisClock_Mode_Select(ThisClock *clock)
{
    // 渲染选择界面
    OLED_DrawBMP(0, 0, 128, 8, clock->select_mode.mode_icon[clock->select_mode.preview_mode], INVERT_NO);
}

/* ----------------------- 基本时钟行为 ---------------------- */
/**
 * @brief 处理基本时钟模式下的行为
 * @param clock 指向ThisClock结构体的指针
 */
void ThisClock_Mode_Clock(ThisClock *clock)
{
    // 时钟显示
    BasicClock_Display(&(clock->basic_clock));
}

/* ----------------------- 秒表模式行为 ---------------------- */
/**
 * @brief 处理秒表模式下的行为
 * @param clock 指向ThisClock结构体的指针
 */
void ThisClock_Mode_Watch(ThisClock *clock)
{
    // 秒表显示
    if (clock->watch.interface == WATCH_KEEPTIME) // 计时界面
        Watch_KeeptimeDisplay(&(clock->watch));
    else if (clock->watch.interface == WATCH_REC) // 记录界面
        Watch_RecDisplay(&(clock->watch));
}

/* ----------------------- 闹钟模式行为 ---------------------- */
/**
 * @brief 处理闹钟模式下的行为
 * @param clock 指向ThisClock结构体的指针
 */
void ThisClock_Mode_Alarm(ThisClock *clock)
{
    if (clock->alarm.interface == ALARM_PREVIEW)
        Alarm_PreviewDisplay(&(clock->alarm), &(clock->basic_clock));
    else if (clock->alarm.interface == ALARM_SET && clock->alarm.set_detail == ALARM_DETAIL_NONE)
        Alarm_SetDisplay(&(clock->alarm));
    else if (clock->alarm.interface == ALARM_SET && clock->alarm.set_detail == ALARM_DETAIL_TIME)
        Alarm_TimeSetDisplay(&(clock->alarm), &(clock->basic_clock));
    else if (clock->alarm.interface == ALARM_SET && clock->alarm.set_detail == ALARM_DETAIL_WEEKDAY)
        Alarm_WeekdaySetDisplay(&(clock->alarm), &(clock->basic_clock));
}

/* ----------------------- 日历模式行为 ---------------------- */
/**
 * @brief 处理日历模式下的行为
 * @param clock 指向ThisClock结构体的指针
 */
void ThisClock_Mode_Calendar(ThisClock *clock)
{
    // 日历显示
    if (clock->calendar.interface == CALENDAR_VIEW_DATE) // 日期视图界面
        Calendar_DateDisplay(&(clock->calendar), &(clock->basic_clock.date));
    else if (clock->calendar.interface == CALENDAR_SKIP_MODE) // 跳转模式界面
        Calendar_SkipModeDisplay(&(clock->calendar));
}

/* ----------------------- 源模式行为 ---------------------- */
/**
 * @brief 处理源模式下的行为
 * @param clock 指向ThisClock结构体的指针
 */
void ThisClock_Mode_Source(ThisClock *clock)
{
    // 源输出显示
    Source_Show(&(clock->source));

    // 源输出
    Source_Output(&(clock->source));
}

/* ----------------------- 设置模式行为 ---------------------- */
/**
 * @brief 处理设置模式下的行为
 * @param clock 指向ThisClock结构体的指针
 */
void ThisClock_Mode_Setting(ThisClock *clock)
{
    if (clock->setting.detail == SETTING_PREVIEW)
        Setting_PreviewDisplay(&(clock->setting), &(clock->basic_clock));
    else
        Setting_DetailDisplay(&(clock->setting), &(clock->basic_clock));
}

/* 按 CLOCK_MODE 索引的导出函数数组（可在主循环中直接索引并调用） */
ModeHandler ThisClock_ModeHandlers[MODE_COUNT] = {
    ThisClock_Mode_Select,
    ThisClock_Mode_Clock,
    ThisClock_Mode_Watch,
    ThisClock_Mode_Alarm,
    ThisClock_Mode_Calendar,
    ThisClock_Mode_Source,
    ThisClock_Mode_Setting};

/**
 * @brief 执行当前模式对应的处理函数（主循环）
 * @param clock 指向ThisClock结构体的指针
 */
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

/* ===========================================================================================
 *
 *
 *                        Event-driven Key Handlers (按键事件处理)
 *                              模式按键处理函数（按 CLOCK_MODE 顺序）
 *
 *
 * ============================================================================================ */

/**
 * @brief 处理选择模式下的按键事件
 * @param clock 指向ThisClock结构体的指针
 * @param key_value 按键值 ('A': 上一个预览模式, 'B': 下一个预览模式, 'C': 确认进入预览模式, 'D': 返回选择模式)
 */
void ThisClock_KeyHandler_Select(ThisClock *clock, char key_value)
{
    switch (key_value)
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
        switch (clock->current_mode)
        {
        case MODE_ALARM:
        case MODE_SETTING:
            AnimeCtl_TimerStart();
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
}

/* ----------------------- 基本时钟按键处理 ---------------------- */
/**
 * @brief 处理基本时钟模式下的按键事件
 * @param clock 指向ThisClock结构体的指针
 * @param key_value 按键值 ('D': 返回选择模式)
 */
void ThisClock_KeyHandler_Clock(ThisClock *clock, char key_value)
{
    // BasicClock模式按键处理（占位）
    if (key_value == 'D') // 返回选择模式
        clock->current_mode = MODE_SELECT;
}

/* ----------------------- 秒表模式按键处理 ---------------------- */
/**
 * @brief 处理秒表模式下的按键事件
 * @param clock 指向ThisClock结构体的指针
 * @param key_value 按键值 ('A': 启动/暂停秒表或上一页记录, 'B': 重置秒表或下一页记录, 'C': 切换界面, 'D': 返回选择模式)
 */
void ThisClock_KeyHandler_Watch(ThisClock *clock, char key_value)
{
    if (clock->watch.interface == WATCH_KEEPTIME) // 在计时界面
    {
        switch (key_value)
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
            clock->watch.running_state = WATCH_RUN;
            Watch_RunStop(&(clock->watch));
            break;
        default:
            break;
        }
        // 记录当前时间
        if (UserKey_Valid() && clock->watch.running_state == WATCH_RUN)
            Watch_Record(&(clock->watch));
    }
    else if (clock->watch.interface == WATCH_REC) // 在记录界面
    {
        switch (key_value)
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
            clock->watch.running_state = WATCH_RUN;
            Watch_RunStop(&(clock->watch));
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
/**
 * @brief 处理闹钟模式下的按键事件
 * @param clock 指向ThisClock结构体的指针
 * @param key_value 按键值 ('D': 返回选择模式)
 */
void ThisClock_KeyHandler_Alarm(ThisClock *clock, char key_value)
{
    if (clock->alarm.interface == ALARM_PREVIEW) // 在预览界面
    {
        switch (key_value)
        {
        // 切换上一个闹钟
        case 'A':
            if (clock->alarm.alarm_num > 0)
            {
                if (clock->alarm.current_alarm == 0)
                    clock->alarm.current_alarm = clock->alarm.alarm_num - 1; // 从第0个跳转到最后一个
                else
                    clock->alarm.current_alarm--; // 其他情况直接减1
            }
            else // 没有闹钟时操作无效
            {
            }
            break;
        // 切换下一个闹钟
        case 'B':
            if (clock->alarm.alarm_num > 0)
                clock->alarm.current_alarm = (clock->alarm.current_alarm + 1) % clock->alarm.alarm_num;
            else // 没有闹钟时操作无效
            {
            }
            break;
        // 确认进入设置界面/确认创建新闹钟
        case 'C':
            if (clock->alarm.alarm_num > 0 && clock->alarm.create == false) // 有闹钟时才能进入设置界面
            {
                OLED_Clear();
                clock->alarm.interface = ALARM_SET;
                clock->alarm.set_item = ALARM_SET_TIME;
                clock->alarm.set_detail = ALARM_DETAIL_NONE;
            }
            else if (clock->alarm.create == true)
            {
                OLED_Clear();
                if (clock->alarm.alarm_num < ALARM_MAX_NUM)
                {
                    clock->alarm.create = false;
                    clock->alarm.alarm_num++;
                    clock->alarm.current_alarm = clock->alarm.alarm_num - 1;
                    // 初始化新闹钟
                    Alarm_Clock_Init(&clock->alarm.alarm_clock[clock->alarm.current_alarm]);
                    // 新建闹钟后自动进入设置
                    clock->alarm.interface = ALARM_SET;
                    clock->alarm.set_detail = ALARM_DETAIL_NONE;
                    clock->alarm.set_item = ALARM_SET_TIME;
                }
                else
                {
                    OLED_Show16x16Char(0 * W16, 3, F16X16_EMPTY, INVERT_YES); 
                    OLED_Show16x16Char(1 * W16, 3, F16X16_EMPTY, INVERT_YES); 
                    OLED_Show16x16Char(2 * W16, 3, F16X16_ALARM, INVERT_YES); 
                    OLED_Show16x16Char(3 * W16, 3, F16X16_CLOCK, INVERT_YES); 
                    OLED_Show16x16Char(4 * W16, 3, F16X16_ALREADY, INVERT_YES);
                    OLED_Show16x16Char(5 * W16, 3, F16X16_FULL, INVERT_YES);
                    OLED_Show16x16Char(6 * W16, 3, F16X16_EMPTY, INVERT_YES); 
                    OLED_Show16x16Char(7 * W16, 3, F16X16_EMPTY, INVERT_YES); 
                    delay_ms(1000);
                    OLED_Clear();
                }
            }
            break;
        case 'D': // 返回选择模式
            clock->current_mode = MODE_SELECT;
            AnimeCtl_TimerStop();
            break;
        default:
            break;
        }
        // 新建一个闹钟
        if (UserKey_Valid())
        {
            clock->alarm.create = clock->alarm.create == false ? true : false;
        }
    }
    else if (clock->alarm.interface == ALARM_SET && clock->alarm.set_detail == ALARM_DETAIL_NONE) // 在设置界面
    {
        switch (key_value)
        {
        // 切换到上一个闹钟设置项
        case 'A':
            if (clock->alarm.alarm_clock[clock->alarm.current_alarm].mode == ALARM_SINGLE) // 仅响一次模式下无闹钟在周几响起的选项
                clock->alarm.set_item = (clock->alarm.set_item - 1 < ALARM_SET_TIME) ? ALARM_SET_MODE : clock->alarm.set_item - 1;
            else // 重复模式下有闹钟在周几响起的选项
                clock->alarm.set_item = (clock->alarm.set_item - 1 < ALARM_SET_TIME) ? ALARM_SET_WEEKDAY : clock->alarm.set_item - 1;
            break;
        // 切换到下一个闹钟设置项
        case 'B':
            if (clock->alarm.alarm_clock[clock->alarm.current_alarm].mode == ALARM_SINGLE) // 仅响一次模式下无闹钟在周几响起的选项
                clock->alarm.set_item = (clock->alarm.set_item + 1 > ALARM_SET_MODE) ? ALARM_SET_TIME : clock->alarm.set_item + 1;
            else // 重复模式下有闹钟在周几响起的选项
                clock->alarm.set_item = (clock->alarm.set_item + 1 > ALARM_SET_WEEKDAY) ? ALARM_SET_TIME : clock->alarm.set_item + 1;
            break;
        // 更改/进入具体设置
        case 'C':
            // 设置时间项
            if (clock->alarm.set_item == ALARM_SET_TIME)
            {
                clock->alarm.set_detail = ALARM_DETAIL_TIME;
                OLED_Clear();
            }
            // 设置星期项
            else if (clock->alarm.set_item == ALARM_SET_WEEKDAY)
            {
                clock->alarm.set_detail = ALARM_DETAIL_WEEKDAY;
                OLED_Clear();
            }
            // 设置重复模式
            else if (clock->alarm.set_item == ALARM_SET_MODE)
            {
                clock->alarm.alarm_clock[clock->alarm.current_alarm].mode =
                    (clock->alarm.alarm_clock[clock->alarm.current_alarm].mode == ALARM_SINGLE) ? ALARM_REPEAT : ALARM_SINGLE;
                clock->alarm.set_weekday = 1;
            }
            // 设置闹钟打开/关闭
            else if (clock->alarm.set_item == ALARM_SET_STATUS)
            {
                clock->alarm.alarm_clock[clock->alarm.current_alarm].status =
                    (clock->alarm.alarm_clock[clock->alarm.current_alarm].status == ALARM_OFF) ? ALARM_ON : ALARM_OFF;
            }
            else if (clock->alarm.set_item == ALARM_SET_DELETE)
            {
                // 删除当前闹钟
                if (clock->alarm.alarm_num > 0)
                {
                    clock->alarm.alarm_num--;
                    // 依次移动后续闹钟到当前位置
                    for (int i = clock->alarm.current_alarm; i < clock->alarm.alarm_num; i++)
                        clock->alarm.alarm_clock[i] = clock->alarm.alarm_clock[i + 1];
                    // 更新当前闹钟索引
                    if (clock->alarm.current_alarm >= clock->alarm.alarm_num)
                        clock->alarm.current_alarm = clock->alarm.alarm_num - 1;
                }
                // 重置设置项为时间项
                clock->alarm.set_item = ALARM_SET_TIME;
                clock->alarm.set_detail = ALARM_DETAIL_TIME;
                // 提示用户删除成功

                // 回到闹钟预览界面
                OLED_Clear();
                clock->alarm.interface = ALARM_PREVIEW;
            }
            break;
        // 保存当前设置并返回预览界面
        case 'D':
            OLED_Clear();
            clock->alarm.interface = ALARM_PREVIEW;
            clock->alarm.set_detail = ALARM_DETAIL_NONE;
            clock->alarm.set_item = ALARM_SET_TIME;
            break;
        default:
            break;
        }
        // 转到删除当前闹钟选项
        if (UserKey_Valid())
            clock->alarm.set_item = clock->alarm.set_item == ALARM_SET_DELETE ? ALARM_SET_TIME : ALARM_SET_DELETE;
    }
    else if (clock->alarm.interface == ALARM_SET && clock->alarm.set_detail == ALARM_DETAIL_TIME) // 在设置时间项界面
    {
        Alarm_TimeSet(&clock->alarm, &clock->basic_clock, key_value);
        if (key_value == 'C') // 返回闹钟设置界面
        {
            OLED_Clear();
            clock->alarm.set_detail = ALARM_DETAIL_NONE;
            clock->alarm.set_item = ALARM_SET_TIME;
            clock->alarm.set_time_item = ALARM_SET_HOUR;
            clock->alarm.set_digit = 0;
        }
        else if (key_value == 'D') // 退出闹钟设置模式
        {
            OLED_Clear();
            clock->alarm.set_detail = ALARM_DETAIL_NONE;
            clock->alarm.interface = ALARM_PREVIEW;
            clock->alarm.set_item = ALARM_SET_TIME;
        }
    }
    else if (clock->alarm.interface == ALARM_SET && clock->alarm.set_detail == ALARM_DETAIL_WEEKDAY) // 在设置星期项界面
    {
        Alarm_WeekdaySet(&clock->alarm, key_value);
        if (key_value == 'C') // 返回闹钟设置界面
        {
            OLED_Clear();
            clock->alarm.set_detail = ALARM_DETAIL_NONE;
            clock->alarm.set_item = ALARM_SET_WEEKDAY;
            clock->alarm.set_weekday = 1;
        }
        else if (key_value == 'D') // 退出闹钟设置模式
        {
            OLED_Clear();
            clock->alarm.set_detail = ALARM_DETAIL_NONE;
            clock->alarm.interface = ALARM_PREVIEW;
            clock->alarm.set_item = ALARM_SET_WEEKDAY;
        }
    }
}

/* ----------------------- 日历模式按键处理 ---------------------- */
/**
 * @brief 处理日历模式下的按键事件
 * @param clock 指向ThisClock结构体的指针
 * @param key_value 按键值 ('A': 切换月份或修改项, 'B': 确认跳转或切换月份, 'C': 进入跳转模式或返回日期视图, 'D': 返回选择模式)
 */
void ThisClock_KeyHandler_Calendar(ThisClock *clock, char key_value)
{
    if (clock->calendar.interface == CALENDAR_VIEW_DATE) // 在日期视图界面
    {
        switch (key_value)
        {
        case 'A': // 切换到上一个月/上半月
            clock->calendar.roll_flag = ROLL_DOWN;
            // 如果是下半月则切换到上半月，且月份不变
            if (clock->calendar.page_mode == SECOND_HALF)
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
            if (clock->calendar.page_mode == FIRST_HALF)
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
            Calendar_SetBaseDate(&(clock->calendar), clock->basic_clock.date.year, clock->basic_clock.date.month);
            clock->calendar.interface = CALENDAR_VIEW_DATE;
            clock->calendar.roll_flag = ROLL_DOWN;
            clock->calendar.page_mode = FIRST_HALF;
            clock->current_mode = MODE_SELECT;
            break;
        default:
            break;
        }
        if (UserKey_Valid()) // 跳转回当前月份的日历视图
        {
            OLED_Clear();
            Calendar_SetBaseDate(&(clock->calendar), clock->basic_clock.date.year, clock->basic_clock.date.month);
            clock->calendar.page_mode = FIRST_HALF;
            clock->calendar.roll_flag = ROLL_DOWN;
        }
    }
    else if (clock->calendar.interface == CALENDAR_SKIP_MODE) // 在跳转模式界面
    {
        switch (key_value)
        {
        case 'A': // 切换修改项（年/月）
            if (clock->calendar.skip_select == SKIP_YEAR)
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
            Calendar_SetBaseDate(&(clock->calendar), clock->basic_clock.date.year, clock->basic_clock.date.month);
            clock->calendar.interface = CALENDAR_VIEW_DATE;
            clock->calendar.roll_flag = ROLL_DOWN;
            clock->calendar.page_mode = FIRST_HALF;
            clock->current_mode = MODE_SELECT;
            break;
        default:
            break;
            // 输入跳转时间
        }
        Calendar_SkipModeInput(&(clock->calendar), key_value);
    }
}

/* ----------------------- 源模式按键处理 ---------------------- */
/**
 * @brief 处理源模式下的按键事件
 * @param clock 指向ThisClock结构体的指针
 */
void ThisClock_KeyHandler_Source(ThisClock *clock, char key_value)
{
    if(clock->source.interface == SOURCE_OUTPUT)
        switch(key_value)
        {
        case 'B':// 开启/关闭源输出
            if(clock->source.src_status)
                Source_OFF(&(clock->source));
            else
                Source_ON(&(clock->source));
            break;
        case 'C':// 切换到波形参数设置界面
            clock->source.interface = SOURCE_SET;
            clock->source.set_item = SOURCE_SET_FORM;
            clock->source.set_digit = 0;
            OLED_Clear();
            break;
        case 'D': //返回选择模式
            clock->current_mode = MODE_SELECT;
            clock->source.interface = SOURCE_OUTPUT;
            Source_OFF(&(clock->source));
            OLED_Clear();
            break;
        default:
            break;
        }
    else if(clock->source.interface == SOURCE_SET)
    {
        switch(key_value)
        {
        case 'A': // 切换到上一设置项（波形/幅值/频率/占空比）
            if(clock->source.set_item == SOURCE_SET_FORM)
                clock->source.set_item = SOURCE_SET_DUTY;
            else
                clock->source.set_item--;
            clock->source.set_digit = 0;
            break;
        case 'B': // 切换到下一设置项（波形/幅值/频率/占空比）
            if (++(clock->source.set_item) >= SOURCE_SET_ITEM_MAX)
                clock->source.set_item = SOURCE_SET_FORM;
            clock->source.set_digit = 0;
            break;
        case 'C': // 返回输出查看界面
        case 'D':
            clock->source.interface = SOURCE_OUTPUT;
            OLED_Clear();
            break;
        default:
            break;
        }
        Source_InputFuncs[clock->source.set_item](&(clock->source), key_value);
    }
}

/* ------------------------- 设置模式按键处理 -------------------------- */
/**
 * @brief 处理设置模式下的按键事件
 * @param clock 指向ThisClock结构体的指针
 * @param key_value 按键值 ('A': 切换设置项, 'B': 切换设置项, 'C': 进入设置详情或返回预览, 'D': 退出设置模式)
 */
void ThisClock_KeyHandler_Setting(ThisClock *clock, char key_value)
{
    if (clock->setting.detail == SETTING_PREVIEW) // 在预览设置界面
    {
        switch (key_value)
        {
        // 切换到上一设置项（日期/时间/格式/自动保存）
        case 'A':
            if (--(clock->setting.mode) < SETTING_TIME)
                clock->setting.mode = SETTING_MAX - 1;
            break;
        // 切换到下一设置项（日期/时间/格式/自动保存）
        case 'B':
            if (++(clock->setting.mode) >= SETTING_MAX)
                clock->setting.mode = SETTING_TIME;
            break;
        // 进入设置详情/更改设置
        case 'C':
            // 进入时间设置详情界面
            if (clock->setting.mode == SETTING_TIME)
            {
                clock->setting.detail = SETTING_DETAIL_TIME;
                clock->setting.set_time = clock->basic_clock.time;
                clock->setting.set_item = SET_ITEM_NONE;
                OLED_Clear();
            }
            // 进入日期设置详情界面
            else if (clock->setting.mode == SETTING_DATE)
            {
                clock->setting.detail = SETTING_DETAIL_DATE;
                clock->setting.set_date = clock->basic_clock.date;
                OLED_Clear();
            }
            // 切换时间格式（24小时制/12小时制）
            else if (clock->setting.mode == SETTING_FORMAT)
            {
                clock->basic_clock.format = (clock->basic_clock.format == FORMAT_24H) ? FORMAT_12H : FORMAT_24H;
                Setting_GenHour12(&(clock->setting), &(clock->basic_clock));
                Alarm_GenHour12(&(clock->alarm));
            }
            // 切换自动保存设置（开启/关闭）
            else if (clock->setting.mode == SETTING_SAVE)
            {
                enable_flash = enable_flash ==true ? false : true;
            }
            break;
        case 'D': // 返回选择模式
            OLED_Clear();
            clock->current_mode = MODE_SELECT;
            clock->setting.detail = SETTING_PREVIEW;
            AnimeCtl_TimerStop();
            break;
        default:
            break;
        }
    }
    else
    { // 在设置详情界面
        switch (clock->setting.detail)
        {
        case SETTING_DETAIL_TIME: // 在时间设置详情界面
            Setting_TimeInput(&(clock->setting), &(clock->basic_clock), key_value);
            break;
        case SETTING_DETAIL_DATE: // 在日期设置详情界面
            Setting_DateInput(&(clock->setting), &(clock->basic_clock), key_value);
            break;
        default:
            break;
        }
        if (key_value == 'C') // 返回预览设置界面
        {
            OLED_Clear();
            clock->setting.detail = SETTING_PREVIEW;
            clock->setting.set_item = SET_ITEM_NONE;
        }
        else if (key_value == 'D') // 退出设置模式
        {
            OLED_Clear();
            clock->setting.detail = SETTING_PREVIEW;
            clock->current_mode = MODE_SELECT;
            Calendar_SetBaseDate(&(clock->calendar), clock->basic_clock.date.year, clock->basic_clock.date.month);
            AnimeCtl_TimerStop();
        }
    }
}

/* ------------------------ 按 CLOCK_MODE 索引的按键处理数组（事件分发使用）------------------------ */
ModeKeyHandler ThisClock_ModeKeyHandlers[MODE_COUNT] = {
    ThisClock_KeyHandler_Select,
    ThisClock_KeyHandler_Clock,
    ThisClock_KeyHandler_Watch,
    ThisClock_KeyHandler_Alarm,
    ThisClock_KeyHandler_Calendar,
    ThisClock_KeyHandler_Source,
    ThisClock_KeyHandler_Setting};

/**
 * @brief 执行当前模式对应的按键处理函数（按键事件）
 * @param clock 指向ThisClock结构体的指针
 * @param key_value 按键值
 */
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

/* ===========================================================================================
 *
 *
 *                                           FLASH操作
 *
 *
 *
 * ============================================================================================ */

/**
 * @brief 读取FLASH存储的时钟数据
 * @param clock 指向ThisClock结构体的指针
 * @return true 读取有效
 * @return false 读取无效
 */
bool ThisClock_FlashRead()
{
    // 验证 MAIN_BASE_ADDRESS 是否在主闪存范围内，防止越界读取导致总线错误
    uint32_t mainFlashKB = DL_FactoryRegion_getMAINFlashSize();
    uint32_t mainFlashStart = FLASHCTL_BANK0_ADDRESS;
    uint32_t mainFlashEnd = mainFlashStart + mainFlashKB * 1024U;
    if (MAIN_BASE_ADDRESS < mainFlashStart || (MAIN_BASE_ADDRESS + DATA_COUNT) > mainFlashEnd) {
        // 地址非法，标记无效并返回
        Flash_Valid = false;
        return false;
    }

    Flash_Read(MAIN_BASE_ADDRESS, gReadBuffer, DATA_COUNT);
    // 检查校验位
    if (gReadBuffer[DATA_CHECK] != DATA_CHECK_CODE) {
        Flash_Valid = false;
        return false; // 校验位错误
    }
    Flash_Valid = true;
    return true;      // FLASH数据有效
}

void ThisClock_FlashWriteToBuffer(ThisClock *clock)
{
    // 写入校验位
    Flash_WriteByteToBuffer(DATA_CHECK, DATA_CHECK_CODE);
    // 写入数据到写入缓冲区
    Flash_WriteByteToBuffer(DATA_YEAR_HIGH, clock->basic_clock.date.year / 100);
    Flash_WriteByteToBuffer(DATA_YEAR_LOW, clock->basic_clock.date.year % 100);
    Flash_WriteByteToBuffer(DATA_MONTH, clock->basic_clock.date.month);
    Flash_WriteByteToBuffer(DATA_DAY, clock->basic_clock.date.day);
    Flash_WriteByteToBuffer(DATA_HOUR, clock->basic_clock.time.hour);
    Flash_WriteByteToBuffer(DATA_MINUTE, clock->basic_clock.time.minute);
    Flash_WriteByteToBuffer(DATA_SECOND, clock->basic_clock.time.second);
}