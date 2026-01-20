#include "SelectMode.h"

void SelectMode_Init(SelectMode* select_mode)
{
    select_mode->preview_mode = MODE_CLOCK;                     // 默认预览时钟模式
    select_mode->mode_icon[MODE_SELECT] = bmp_empty;            // 设置各模式图标       
    select_mode->mode_icon[MODE_CLOCK] = bmp_clockIcon;         
    select_mode->mode_icon[MODE_WATCH] = bmp_watchIcon;
    select_mode->mode_icon[MODE_ALARM] = bmp_alarmIcon;
    select_mode->mode_icon[MODE_CALENDAR] = bmp_calendarIcon;
    select_mode->mode_icon[MODE_SOURCE] = bmp_sourceIcon;
    select_mode->mode_icon[MODE_SETTING] = bmp_settingIcon;
    select_mode->mode_icon[MODE_COUNT] = bmp_empty;
}