#include "Alarm.h"

void Alarm_Clock_Init(ALARM_CLOCK *alarm_clock)
{
	alarm_clock->time.hour = 0;
	alarm_clock->time.minute = 0;
	alarm_clock->time.second = 0;
	alarm_clock->current_alarm_hour12 = 0;
	alarm_clock->sound_status = ALARM_IDLE;
	alarm_clock->status = ALARM_ON;
	alarm_clock->mode = ALARM_SINGLE;
	memset(alarm_clock->weekday, 0, 8);
}

/* 闹钟模式初始化 */
void Alarm_Init(Alarm *alarm)
{
	alarm->interface = ALARM_PREVIEW;
	alarm->alarm_num = 0;
	alarm->current_alarm = 0;
	alarm->set_item = ALARM_TIME;
}

/* 闹钟预览界面显示 */
void Alarm_PreviewDisplay(Alarm *alarm)
{
	// 显示当前闹钟编号

	// 显示闹钟时间设置项："闹钟时间"

	// 显示闹钟开关设置项："闹钟："

	// 显示闹钟模式项："模式："

	// 仅在闹钟模式为重复时显示闹钟星期设置项："星期："

	// 显示当前设置项的箭头指示器
	// 根据当前模式在对应行显示右箭头，其他行显示空白
	for (int i = 0; i < ALARM_SET_ITEM_MAX; i++)
		if (i == alarm->set_item)
			OLED_Show16x16Char(1 * W16, i * 2, F16X16_ARROW_RIGHT, INVERT_NO);
		else
			OLED_Show16x16Char(1 * W16, i * 2, F16X16_EMPTY, INVERT_NO);
}

/* 闹钟设置界面显示 */
void Alarm_SetDisplay(Alarm *alarm)
{
}

/* 闹钟时间设置界面显示 */
void Alarm_TimeSetDisplay(Alarm *alarm, BasicClock *clock)
{
}

/* 闹钟时间设置 */
void Alarm_TimeSet(Alarm *alarm, u8 key_value)
{
}

/* 闹钟星期设置界面显示 */
void Alarm_WeekdaySetDisplay(Alarm *alarm)
{
}

/* 闹钟星期设置 */
void Alarm_WeekdaySet(Alarm *alarm, u8 key_value)
{
}