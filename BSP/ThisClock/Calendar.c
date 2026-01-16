#include "Calendar.h"


void Calendar_Init(Calendar* calendar, u32 year, u8 month)
{
	Calendar_SetBaseDate(calendar, year, month);
	calendar->interface = CALENDAR_VIEW_DATE;
    calendar->roll_flag = ROLL_DISABLE;
    calendar->page_mode = FIRST_HALF;
}

/* 日历基准日期切换*/
void Calendar_SetBaseDate(Calendar* calendar, u32 year, u8 month)
{
    calendar->base_date.year = year;
    calendar->base_date.month = month;
    calendar->base_date.day = 1;
}

/* 日历视图显示函数 */
void Calendar_DateDisplay(Calendar* calendar)
{
    // 计算当月1号是星期几
    calendar->base_date.weekday = calWeek(calendar->base_date.year, calendar->base_date.month, 1);
    
    // 计算下半月起始日期
    u8 second_half_start_day = 21 - calendar->base_date.weekday % 7 + 1;

    // 计算当月天数
    u8 month_days = getMonthDay(calendar->base_date.year, calendar->base_date.month);

    // 仅用于翻页动画
    u8 current_cal[128*8] = {0};  // 用于存储当前日历视图的显示内容
    u8 next_cal[128*8] = {0};     // 用于存储下一日历视图的显示内容

    // 保存当前视图为一张bmp
    if(calendar->roll_flag == ROLL_UP || calendar->roll_flag == ROLL_DOWN){
        memcpy(current_cal, OLED_Buffer, sizeof(OLED_Buffer));
        OLED_Clear();  // 清屏以准备翻页动画
    }

    // 渲染当前日历视图
    for(u8 i = 0; i < 6; i++) 
        OLED_Show16x16Char((i + 2) * W16, 0, F16X16_MON + i, INVERT_NO);
    OLED_Show16x16Char(1 * W16, 0, F16X16_SUN, INVERT_NO); // 显示日历视图头：星期

    // 显示当前半月的日历视图
    switch(calendar->page_mode)
    {
    case FIRST_HALF:
        u8 first_place = (calendar->base_date.weekday % 7 + 1);
        for(u8 day = 0; day < second_half_start_day - 1; day++)
        {
            u8 x = ((first_place + day - 1) % 7 + 1) * W16;
            u8 y = 2 * ((first_place + day - 1) / 7 + 1);
            INVERT_MODE eninvert = (first_place + day - 1) % 2;
            OLED_Show8x16Num(x, y, day + 1, 2, eninvert);
        }
        break;
    case SECOND_HALF:
        for(u8 day = second_half_start_day; day <= month_days; day++)
        {
            u8 x = ((day - second_half_start_day) % 7  + 1) * W16;
            u8 y = 2 * ((day - second_half_start_day) / 7 + 1);
            INVERT_MODE eninvert = (day - second_half_start_day) % 2;
            OLED_Show8x16Num(x, y, day, 2, eninvert);
        }
        break;
    default:
        break;
    }

    // 保存下一视图为一张bmp
    if(calendar->roll_flag == ROLL_UP || calendar->roll_flag == ROLL_DOWN)
        memcpy(next_cal, OLED_Buffer, sizeof(OLED_Buffer));

    // 执行翻页动画
    if(calendar->roll_flag == ROLL_DISABLE)
        return;
    else if(calendar->roll_flag == ROLL_UP) {
        OLED_RollUpPart(
            current_cal,
            next_cal,
            2,8
        );
    }
    else if(calendar->roll_flag == ROLL_DOWN) {
        OLED_RollDownPart(
            next_cal,
            current_cal,
            2,8
        );
    }
    calendar->roll_flag = ROLL_DISABLE; // 重置翻页标志
}

/* 日历跳转模式显示函数 */
void Calendar_SkipModeDisplay(Calendar* calendar)
{
    
}