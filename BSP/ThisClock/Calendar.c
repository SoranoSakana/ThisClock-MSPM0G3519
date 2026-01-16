#include "Calendar.h"


void Calendar_Init(Calendar* calendar, u32 year, u8 month)
{
	Calendar_SetBaseDate(calendar, year, month);
	calendar->interface = CALENDAR_VIEW_DATE;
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
   
}

/* 日历跳转模式显示函数 */
void Calendar_SkipModeDisplay(Calendar* calendar)
{
    
}