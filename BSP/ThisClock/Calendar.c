#include "Calendar.h"

/* 日历初始化 */
void Calendar_Init(Calendar* calendar, u32 year, u8 month)
{
	Calendar_SetBaseDate(calendar, year, month);
	calendar->interface = CALENDAR_VIEW_DATE;
    calendar->roll_flag = ROLL_DISABLE;
    calendar->page_mode = FIRST_HALF;
    calendar->skip_date = calendar->base_date;
    calendar->skip_select = SKIP_YEAR;
    calendar->skip_year_digit = 0;
    calendar->skip_month_digit = 0;
}

/* 日历基准日期切换*/
void Calendar_SetBaseDate(Calendar* calendar, u32 year, u8 month)
{
    calendar->base_date.year = year;
    calendar->base_date.month = month;
    calendar->base_date.day = 1;
    calendar->base_date.weekday = calWeek(calendar->base_date.year, calendar->base_date.month, 1);
}

/* 日历视图显示函数 */
void Calendar_DateDisplay(Calendar* calendar, Date* real_date)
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
    OLED_Show16x16Char(1 * W16, 0, F16X16_SUN, INVERT_NO);    // 显示日历视图头：星期
    OLED_Show8x16Num(0, 0, calendar->base_date.year / 100, 2, INVERT_YES); // 显示年份前两位
    OLED_Show8x16Num(0, 2, calendar->base_date.year % 100, 2, INVERT_YES); // 显示年份后两位
    OLED_Show16x16Char(0, 4, F16X16_EMPTY, INVERT_YES); // 显示“年”字符
    OLED_Show8x16Num(0, 6, calendar->base_date.month, 2, INVERT_YES); // 显示月份

    

    // 显示当前的半月的日历视图
    switch(calendar->page_mode)
    {
    case FIRST_HALF:
        u8 first_place = (calendar->base_date.weekday % 7 + 1);
        for(u8 day = 1; day < second_half_start_day; day++)
        {
            u8 x = ((first_place + day - 2) % 7 + 1) * W16;
            u8 y = 2 * ((first_place + day - 2) / 7 + 1);
            INVERT_MODE eninvert = (real_date ->year == calendar->base_date.year && 
                                    real_date->month == calendar->base_date.month &&
                                    real_date->day == day) ? INVERT_YES : INVERT_NO; // 实际日期反色显示
            OLED_Show8x16Num(x, y, day, 2, eninvert);
        }
        break;
    case SECOND_HALF:
        for(u8 day = second_half_start_day; day <= month_days; day++)
        {
            u8 x = ((day - second_half_start_day) % 7  + 1) * W16;
            u8 y = 2 * ((day - second_half_start_day) / 7 + 1);
            INVERT_MODE eninvert = (real_date ->year == calendar->base_date.year && 
                                    real_date->month == calendar->base_date.month &&
                                    real_date->day == day) ? INVERT_YES : INVERT_NO; // 实际日期反色显示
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
            2,8,
            1*W16, 8*W16
        );
    }
    else if(calendar->roll_flag == ROLL_DOWN) {
        OLED_RollDownPart(
            next_cal,
            current_cal,
            2,8,
            1*W16, 8*W16
        );
    }
    calendar->roll_flag = ROLL_DISABLE; // 重置翻页标志
}

/* 日历跳转模式显示函数 */
void Calendar_SkipModeDisplay(Calendar* calendar)
{
    // 显示跳转模式界面
    OLED_Show16x16Char(7*W16, 2, F16X16_YEAR, INVERT_NO); // 显示“年”字符
    OLED_Show16x16Char(7*W16, 4, F16X16_MONTH, INVERT_NO); // 显示“月”字符

    // 显示当前正在修改的选项
    u8 t, temp;
    switch(calendar->skip_select)
    {
    case SKIP_YEAR:
        OLED_Show16x16Char(1*W16, 2, F16X16_ARROW_RIGHT, INVERT_NO); // 显示箭头
	    for (t = 0; t < 4; t++)
	    {
		    temp = (calendar->skip_date.year / oled_pow(10, 3 - t)) % 10;
            INVERT_MODE eninvert = (t == calendar->skip_year_digit) ? INVERT_YES : INVERT_NO; // 选中位反色显示
		    OLED_Show16x16Char(2*W16 + W16 * t, 2, (u8)temp, eninvert);
	    }
        OLED_Show16x16Char(1*W16, 4, F16X16_EMPTY, INVERT_NO); // 清除箭头
        OLED_Show16x16Num(2*W16, 4, calendar->skip_date.month, 2, INVERT_NO);
        break;
    case SKIP_MONTH:
        OLED_Show16x16Char(1*W16, 4, F16X16_ARROW_RIGHT, INVERT_NO); // 显示箭头
        for (t = 0; t < 2; t++)
	    {
		    temp = (calendar->skip_date.month / oled_pow(10, 1 - t)) % 10;
            INVERT_MODE eninvert = (t == calendar->skip_month_digit) ? INVERT_YES : INVERT_NO; // 选中位反色显示
		    OLED_Show16x16Char(2*W16 + W16 * t, 4, (u8)temp, eninvert);
	    }
        OLED_Show16x16Char(1*W16, 2, F16X16_EMPTY, INVERT_NO); // 清除箭头
        OLED_Show16x16Num(2*W16, 2, calendar->skip_date.year, 4, INVERT_NO);
        break;
    default:
        break;
    }
}

/* 日历跳转模式输入跳转时间 */
void Calendar_SkipModeInput(Calendar* calendar, char key_value)
{
    switch(calendar->skip_select)
    {
    case SKIP_YEAR:
        if(key_value >= '0' && key_value <= '9')
        {
            u8 digit_pos = 3 - calendar->skip_year_digit;
            u32 multiplier = oled_pow(10, digit_pos);
            u32 input_digit = (u32)(key_value - '0');
            // 更新年份的对应位数
            calendar->skip_date.year = calendar->skip_date.year - 
                                        ((calendar->skip_date.year / multiplier) % 10) * multiplier + 
                                        input_digit * multiplier;
            // 移动到下一位
            if(calendar->skip_year_digit < 3)
                calendar->skip_year_digit++;
            else
                calendar->skip_year_digit = 0; // 回到第一位
            // 年份超界处理
            if (calendar->skip_date.year < 1600 || calendar->skip_date.year > 9999)
            {
                if(calendar->skip_date.year < 1600)
                    calendar->skip_date.year = 1600;
                else
                    calendar->skip_date.year = 9999;
            }
                
        }
        break;
    case SKIP_MONTH:
        if(key_value >= '0' && key_value <= '9')
        {
            u8 digit_pos = 1 - calendar->skip_month_digit;
            u32 multiplier = oled_pow(10, digit_pos);
            u32 input_digit = (u32)(key_value - '0');
            // 更新月份的对应位数
            calendar->skip_date.month = calendar->skip_date.month - 
                                        ((calendar->skip_date.month / multiplier) % 10) * multiplier + 
                                        input_digit * multiplier;
            // 移动到下一位
            if(calendar->skip_month_digit < 1)
                calendar->skip_month_digit++;
            else
                calendar->skip_month_digit = 0; // 回到第一位

            // 月份超界处理
            if (calendar->skip_date.month < 1 || calendar->skip_date.month > 12)
            {
                if(calendar->skip_date.month < 1)
                    calendar->skip_date.month = 1;
                else
                    calendar->skip_date.month = 12;
            }
        }
       
        break;
    }
}

/* 日期超界处理 */
DATE_CHECK_RESULT Calendar_DateCheck(Date* date)
{
    DATE_CHECK_RESULT month_check_result = DATE_OK;
    DATE_CHECK_RESULT year_check_result = DATE_OK;
    // 检查月份是否超界（1 - 12）
    if(date->month < 1)
    {
        date->month = 12;
        date->year--;
        month_check_result = DATE_MONTH_ERROR;
    }
    else if(date->month > 12)
    {
        date->month = 1;
        date->year++;
        month_check_result = DATE_MONTH_ERROR;
    }

    // 检查年份是否超界（1600 - 9999）
    if(date->year < 1600)
    {
        date->year = 9999;
        year_check_result = DATE_YEAR_ERROR;
    }
    else if(date->year > 9999)
    {
        date->year = 1600;
        year_check_result = DATE_YEAR_ERROR;
    }

    // 返回检查结果
    if(month_check_result == DATE_MONTH_ERROR && year_check_result == DATE_YEAR_ERROR)
        return DATE_BOTH_ERROR;
    else if(month_check_result == DATE_MONTH_ERROR)
        return DATE_MONTH_ERROR;
    else if(year_check_result == DATE_YEAR_ERROR)
        return DATE_YEAR_ERROR;
    else
        return DATE_OK;
}