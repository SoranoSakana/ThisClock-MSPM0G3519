#include "Alarm.h"

/**
 * @brief 初始化单个闹钟结构体
 * @param alarm_clock 指向ALARM_CLOCK结构体的指针
 */
void Alarm_Clock_Init(ALARM_CLOCK *alarm_clock)
{
	alarm_clock->time.hour = 0;
	alarm_clock->time.minute = 0;
	alarm_clock->time.second = 0;
	alarm_clock->sound_status = ALARM_IDLE;
	alarm_clock->status = ALARM_ON;
	alarm_clock->mode = ALARM_SINGLE;
	alarm_clock->hour12 = 0;
	memset(alarm_clock->weekday, 0, 8);
}

/**
 * @brief 初始化闹钟模块
 * @param alarm 指向Alarm结构体的指针
 */
void Alarm_Init(Alarm *alarm)
{
	alarm->interface = ALARM_PREVIEW;
	alarm->alarm_num = 0;
	alarm->current_alarm = 0;
	alarm->set_item = ALARM_SET_TIME;
	alarm->create = false;
	alarm->set_time_item = ALARM_SET_HOUR;
	alarm->set_digit = 0;
}
/**
 * @brief 生成12小时制下的闹钟时间小时数
 * @param alarm_clock 指向ALARM_CLOCK结构体的指针，用于修改这个闹钟的12小时制时间
 */
void Alarm_Clock_GenHour12(ALARM_CLOCK *alarm_clock)
{
	alarm_clock->hour12 = alarm_clock->time.hour <= 12 ? alarm_clock->time.hour : alarm_clock->time.hour - 12;
	alarm_clock->session = alarm_clock->time.hour < 12 ? SESSION_AM : SESSION_PM;
}

/**
 * @brief 生成闹钟模式中所有闹钟的12小时制下小时数
 * @param alarm 指向Alarm结构体的指针，用于修改所有闹钟的12小时制时间
 */
void Alarm_GenHour12(Alarm *alarm)
{
	for (int i = 0; i < alarm->alarm_num; i++)
		Alarm_Clock_GenHour12(&alarm->alarm_clock[i]);
}

/**
 * @brief 闹钟预览界面显示
 * @param alarm 指向Alarm结构体的指针
 * @param clock 指向BasicClock结构体的指针
 */
void Alarm_PreviewDisplay(Alarm *alarm, BasicClock *clock)
{
	u8 cnt = AnimeCtl_getCnt() / 100 % 10; // 获取动画计数值的百位数(100ms)
	cnt = cnt / 2;						   // 每200ms切换一次动画状态
	u8 d = (cnt - 2 > 0) ? cnt - 2 : 2 - cnt;
	u8 animation_offset = 2 - d;

	// 显示标题："闹钟"
	OLED_Show16x16Char(0 * W16, 0, F16X16_ALARM, INVERT_NO);
	OLED_Show16x16Char(1 * W16, 0, F16X16_CLOCK, INVERT_NO);

	// 显示闹钟列表
	for (int i = 0; i < alarm->alarm_num; i++)
	{
		// 显示闹钟编号
		OLED_Show16x16Char(2 * W16, 2 * (i + 1), i + 1, INVERT_YES);
		// 显示闹钟时间
		switch (clock->format)
		{
		case FORMAT_24H:
			OLED_Show8x16Num(5 * W16 + W8, 2 * (i + 1), alarm->alarm_clock[i].time.hour, 2, INVERT_NO);
			OLED_Show8x16Char(6 * W16 + W8, 2 * (i + 1), 10, INVERT_NO);
			OLED_Show8x16Num(7 * W16, 2 * (i + 1), alarm->alarm_clock[i].time.minute, 2, INVERT_NO);
			break;
		case FORMAT_12H:
			if (alarm->alarm_clock[i].session == SESSION_AM)
			{
				OLED_Show16x16Char(3 * W16 + W8, 2 * (i + 1), F16X16_NOON, INVERT_NO);
				OLED_Show16x16Char(4 * W16 + W8, 2 * (i + 1), F16X16_BEFORE, INVERT_NO);
			}
			else
			{
				OLED_Show16x16Char(3 * W16 + W8, 2 * (i + 1), F16X16_NOON, INVERT_NO);
				OLED_Show16x16Char(4 * W16 + W8, 2 * (i + 1), F16X16_AFTER, INVERT_NO);
			}
			OLED_Show8x16Num(5 * W16 + W8, 2 * (i + 1), alarm->alarm_clock[i].hour12, 2, INVERT_NO);
			OLED_Show8x16Char(6 * W16 + W8, 2 * (i + 1), 10, INVERT_NO);
			OLED_Show8x16Num(7 * W16, 2 * (i + 1), alarm->alarm_clock[i].time.minute, 2, INVERT_NO);
			break;
		}
	}

	// 显示当前选择的闹钟的箭头指示器
	// 根据当前闹钟在对应行显示右箭头，其他行显示空白
	if (alarm->create == false)
		for (int i = 0; i < alarm->alarm_num; i++)
		{
			if (i == alarm->current_alarm && alarm->alarm_num > 0)
				OLED_Show16x16Char(0 * W16, (i + 1) * 2, F16X16_ARROW_RIGHT0 + animation_offset, INVERT_NO);
			else
				OLED_Show16x16Char(0 * W16, (i + 1) * 2, F16X16_EMPTY, INVERT_NO);
		}
	else if (alarm->create == true)
		for (int i = 0; i < alarm->alarm_num; i++)
		{
			OLED_Show16x16Char(1 * W16, (i + 1) * 2, F16X16_EMPTY, INVERT_NO);
		}

	// 显示创建按钮
	if (alarm->create == false)
		OLED_Show16x16Char(2 * W16, 0 * (alarm->alarm_num + 1), F16X16_CREATE, INVERT_NO);
	else if (alarm->create == true)
		OLED_Show16x16Char(2 * W16, 0 * (alarm->alarm_num + 1), F16X16_CREATE, INVERT_YES);
}

/**
 * @brief 闹钟设置界面显示
 * @param alarm 指向Alarm结构体的指针
 */
void Alarm_SetDisplay(Alarm *alarm)
{
	u8 cnt = AnimeCtl_getCnt() / 100 % 10; // 获取动画计数值的百位数(100ms)
	cnt = cnt / 2;						   // 每200ms切换一次动画状态
	u8 d = (cnt - 2 > 0) ? cnt - 2 : 2 - cnt;
	u8 animation_offset = 2 - d;

	// 显示当前闹钟编号
	OLED_Show16x16Char(0 * W16, 0, F16X16_ALARM, INVERT_NO);
	OLED_Show16x16Char(0 * W16, 2, F16X16_CLOCK, INVERT_NO);
	OLED_Show16x16Char(0 * W16, 4, alarm->current_alarm + 1, INVERT_NO);

	// 显示闹钟时间设置项："闹钟:时间"
	OLED_Show16x16Char(3 * W16 + W8, 0, F16X16_ALARM, INVERT_NO);
	OLED_Show16x16Char(4 * W16 + W8, 0, F16X16_CLOCK, INVERT_NO);
	OLED_Show8x16Char(5 * W16 + W8, 0, 10, INVERT_NO);
	OLED_Show16x16Char(6 * W16, 0, F16X16_TIME1, INVERT_NO);
	OLED_Show16x16Char(7 * W16, 0, F16X16_TIME2, INVERT_NO);

	// 显示闹钟开关设置项："闹钟:开/关"
	OLED_Show16x16Char(3 * W16 + W8, 2, F16X16_ALARM, INVERT_NO);
	OLED_Show16x16Char(4 * W16 + W8, 2, F16X16_CLOCK, INVERT_NO);
	OLED_Show8x16Char(5 * W16 + W8, 2, 10, INVERT_NO);
	if (alarm->alarm_clock[alarm->current_alarm].status == ALARM_ON)
	{
		OLED_Show16x16Char(6 * W16, 2, F16X16_ON, INVERT_YES);
		OLED_Show16x16Char(7 * W16, 2, F16X16_START, INVERT_YES);
	}
	else if (alarm->alarm_clock[alarm->current_alarm].status == ALARM_OFF)
	{
		OLED_Show16x16Char(6 * W16, 2, F16X16_OFF, INVERT_YES);
		OLED_Show16x16Char(7 * W16, 2, F16X16_CLOSE, INVERT_YES);
	}

	// 显示闹钟模式项："模式:单次/重复"
	OLED_Show16x16Char(3 * W16 + W8, 4, F16X16_MODE, INVERT_NO);
	OLED_Show16x16Char(4 * W16 + W8, 4, F16X16_FORMAT2, INVERT_NO);
	OLED_Show8x16Char(5 * W16 + W8, 4, 10, INVERT_NO);
	if (alarm->alarm_clock[alarm->current_alarm].mode == ALARM_SINGLE)
	{
		OLED_Show16x16Char(6 * W16, 4, F16X16_SINGLE1, INVERT_YES);
		OLED_Show16x16Char(7 * W16, 4, F16X16_SINGLE2, INVERT_YES);
	}
	else
	{
		OLED_Show16x16Char(6 * W16, 4, F16X16_REPEAT1, INVERT_YES);
		OLED_Show16x16Char(7 * W16, 4, F16X16_REPEAT2, INVERT_YES);
	}

	// 仅在闹钟模式为重复时显示闹钟星期设置项："闹钟周期"
	if (alarm->alarm_clock[alarm->current_alarm].mode == ALARM_REPEAT)
	{
		OLED_Show16x16Char(3 * W16 + W8, 6, F16X16_ALARM, INVERT_NO);
		OLED_Show16x16Char(4 * W16 + W8, 6, F16X16_CLOCK, INVERT_NO);
		OLED_Show8x16Char(5 * W16 + W8, 6, 10, INVERT_NO);
		OLED_Show16x16Char(6 * W16, 6, F16X16_WEEK, INVERT_NO);
		OLED_Show16x16Char(7 * W16, 6, F16X16_DATE, INVERT_NO);
	}
	else
	{
		OLED_Show16x16Char(3 * W16 + W8, 6, F16X16_EMPTY, INVERT_NO);
		OLED_Show16x16Char(4 * W16 + W8, 6, F16X16_EMPTY, INVERT_NO);
		OLED_Show8x16Char(5 * W16 + W8, 6, 12, INVERT_NO);
		OLED_Show16x16Char(6 * W16, 6, F16X16_EMPTY, INVERT_NO);
		OLED_Show16x16Char(7 * W16, 6, F16X16_EMPTY, INVERT_NO);
	}

	// 显示删除闹钟设置项："删除"
	if (alarm->set_item != ALARM_SET_DELETE)
		OLED_Show16x16Char(0, 6, F16X16_DELETE, INVERT_NO);
	else
		OLED_Show16x16Char(0, 6, F16X16_DELETE, INVERT_YES);

	// 显示当前设置项的箭头指示器
	// 根据当前模式在对应行显示右箭头，其他行显示空白
	for (int i = 0; i < ALARM_SET_ITEM_MAX; i++)
		if (i == alarm->set_item)
			OLED_Show16x16Char(2 * W16, i * 2, F16X16_ARROW_RIGHT0 + animation_offset, INVERT_NO);
		else
			OLED_Show16x16Char(2 * W16, i * 2, F16X16_EMPTY, INVERT_NO);
}

/**
 * @brief 闹钟时间设置界面显示
 * @param alarm 指向Alarm结构体的指针
 * @param clock 指向BasicClock结构体的指针
 */
void Alarm_TimeSetDisplay(Alarm *alarm, BasicClock *clock)
{
	ALARM_CLOCK *op_alarm = &alarm->alarm_clock[alarm->current_alarm];

	// 显示标题“闹钟时间设置”
	OLED_Show16x16Char(0 * W16, 0, F16X16_ALARM, INVERT_NO);
	OLED_Show16x16Char(1 * W16, 0, F16X16_CLOCK, INVERT_NO);
	OLED_Show16x16Char(2 * W16, 0, F16X16_TIME1, INVERT_NO);
	OLED_Show16x16Char(3 * W16, 0, F16X16_TIME2, INVERT_NO);
	OLED_Show16x16Char(4 * W16, 0, F16X16_SET1, INVERT_NO);
	OLED_Show16x16Char(5 * W16, 0, F16X16_SET2, INVERT_NO);

	if (clock->format == FORMAT_24H)
	{
		switch (alarm->set_time_item)
		{
		case ALARM_SET_HOUR:
			// 显示小时，使用16x32大字体，当前编辑位反色显示
			OLED_ShowEdit16x32Num(2 * W16, 2, op_alarm->time.hour, 2, alarm->set_digit);
			// 显示时间分隔符冒号
			OLED_Show16x32Char(4 * W16, 2, 10, INVERT_NO);
			// 显示分钟（非编辑状态）
			OLED_Show16x32Num(5 * W16, 2, op_alarm->time.minute, 2, INVERT_NO);
			break;
		case ALARM_SET_MINUTE:
			// 显示分钟，使用16x32大字体，当前编辑位反色显示
			OLED_ShowEdit16x32Num(5 * W16, 2, op_alarm->time.minute, 2, alarm->set_digit);
			// 显示时间分隔符冒号
			OLED_Show16x32Char(4 * W16, 2, 10, INVERT_NO);
			// 显示小时（非编辑状态）
			OLED_Show16x32Num(2 * W16, 2, op_alarm->time.hour, 2, INVERT_NO);
			break;
		default:
			break;
		}
	}
	else if (clock->format == FORMAT_12H)
	{
		// 12小时制时间设置界面
		switch (alarm->set_time_item)
		{
		case ALARM_SET_SESSION:
			// 显示小时（非编辑状态）
			OLED_Show16x32Num(2 * W16, 2, op_alarm->hour12, 2, INVERT_NO);
			// 显示时间分隔符冒号
			OLED_Show16x32Char(4 * W16, 2, 10, INVERT_NO);
			// 显示分钟（非编辑状态）
			OLED_Show16x32Num(5 * W16, 2, op_alarm->time.minute, 2, INVERT_NO);
			// 显示上午/下午标识（可编辑状态）
			if (op_alarm->session == SESSION_AM)
			{
				OLED_Show16x16Char(0 * W16, 4, F16X16_NOON, INVERT_YES);   // 显示"午"
				OLED_Show16x16Char(1 * W16, 4, F16X16_BEFORE, INVERT_YES); // 显示"前"（上午）
			}
			else
			{
				OLED_Show16x16Char(0 * W16, 4, F16X16_NOON, INVERT_YES);  // 显示"午"
				OLED_Show16x16Char(1 * W16, 4, F16X16_AFTER, INVERT_YES); // 显示"后"（下午）
			}
			break;
		case ALARM_SET_HOUR:
			// 显示小时，使用16x32大字体，当前编辑位反色显示
			OLED_ShowEdit16x32Num(2 * W16, 2, op_alarm->hour12, 2, alarm->set_digit);
			// 显示时间分隔符冒号
			OLED_Show16x32Char(4 * W16, 2, 10, INVERT_NO);
			// 显示分钟（非编辑状态）
			OLED_Show16x32Num(5 * W16, 2, op_alarm->time.minute, 2, INVERT_NO);
			// 显示上午/下午标识
			if (op_alarm->session == SESSION_AM)
			{
				OLED_Show16x16Char(0 * W16, 4, F16X16_NOON, INVERT_NO);	  // 显示"午"
				OLED_Show16x16Char(1 * W16, 4, F16X16_BEFORE, INVERT_NO); // 显示"前"（上午）
			}
			else
			{
				OLED_Show16x16Char(0 * W16, 4, F16X16_NOON, INVERT_NO);	 // 显示"午"
				OLED_Show16x16Char(1 * W16, 4, F16X16_AFTER, INVERT_NO); // 显示"后"（下午）
			}
			break;

		case ALARM_SET_MINUTE:
			// 显示小时（非编辑状态）
			OLED_Show16x32Num(2 * W16, 2, op_alarm->hour12, 2, INVERT_NO);
			// 显示时间分隔符冒号
			OLED_Show16x32Char(4 * W16, 2, 10, INVERT_NO);
			// 显示分钟，使用16x32大字体，当前编辑位反色显示
			OLED_ShowEdit16x32Num(5 * W16, 2, op_alarm->time.minute, 2, alarm->set_digit);
			// 显示上午/下午标识
			if (op_alarm->session == SESSION_AM)
			{
				OLED_Show16x16Char(0 * W16, 4, F16X16_NOON, INVERT_NO);	  // 显示"午"
				OLED_Show16x16Char(1 * W16, 4, F16X16_BEFORE, INVERT_NO); // 显示"前"（上午）
			}
			else
			{
				OLED_Show16x16Char(0 * W16, 4, F16X16_NOON, INVERT_NO);	 // 显示"午"
				OLED_Show16x16Char(1 * W16, 4, F16X16_AFTER, INVERT_NO); // 显示"后"（下午）
			}
			break;
		default:
			break;
		}
	}
}

/**
 * @brief 闹钟时间设置
 * @param alarm 指向Alarm结构体的指针
 * @param key_value 按键值
 */
void Alarm_TimeSet(Alarm *alarm, BasicClock *clock, u8 key_value)
{
	ALARM_CLOCK *op_alarm = &alarm->alarm_clock[alarm->current_alarm];
	switch (key_value)
	{
	case 'A': // 切换设置项
		// 根据时间格式决定可设置的项
		if (clock->format == FORMAT_24H)
		{
			// 24小时制：可设置小时和分钟
			// 递增设置项，如果超过分钟则回到小时
			if (++alarm->set_time_item > ALARM_SET_MINUTE)
				alarm->set_time_item = ALARM_SET_HOUR;
			alarm->set_digit = 0; // 重置当前设置位
		}
		else if (clock->format == FORMAT_12H)
		{
			// 12小时制：可设置小时、分钟和上午/下午
			// 递增设置项，如果超过上午/下午则回到小时
			if (++alarm->set_time_item > ALARM_SET_SESSION)
				alarm->set_time_item = ALARM_SET_HOUR;
			alarm->set_digit = 0; // 重置当前设置位
		}
		break;
	case 'B':

		break;
	default:
		// 处理数字输入
		if (key_value < '0' || key_value > '9')
			return;
		// 根据当前设置项更新设置的时间值
		switch (clock->format)
		{
		case FORMAT_24H: // 24小时制下的数字输入处理
			// 24小时制下的小时输入处理
			if (alarm->set_time_item == ALARM_SET_HOUR)
			{
				// 更新小时值
				op_alarm->time.hour =
					updateDigitValue(op_alarm->time.hour, 2, &(alarm->set_digit), key_value);
				// 检查小时是否合法并修正 24小时制下小时范围0-23
				op_alarm->time.hour =
					(op_alarm->time.hour > 23) ? 23 : op_alarm->time.hour;
			}
			// 24小时制下的分钟输入处理
			else if (alarm->set_time_item == ALARM_SET_MINUTE)
			{
				// 更新分钟值
				op_alarm->time.minute =
					updateDigitValue(op_alarm->time.minute, 2, &(alarm->set_digit), key_value);
				// 检查分钟是否合法并修正 分钟范围0-59
				op_alarm->time.minute =
					(op_alarm->time.minute > 59) ? 59 : op_alarm->time.minute;
			}
			break;
		case FORMAT_12H: // 12小时制下的数字输入处理
			// 12小时制下的小时输入处理
			if (alarm->set_time_item == ALARM_SET_HOUR)
			{
				// 更新12小时制下的小时值
				op_alarm->hour12 =
					updateDigitValue(op_alarm->hour12, 2, &(alarm->set_digit), key_value);
				// 检查12小时制下的小时是否合法并修正
				if (op_alarm->session == SESSION_AM) // AM小时范围0-11
				{
					op_alarm->hour12 =
						(op_alarm->hour12 > 11) ? 11 : op_alarm->hour12;
				}
				else if (op_alarm->session == SESSION_PM) // PM小时范围1-12
				{
					op_alarm->hour12 =
						(op_alarm->hour12 > 12) ? 12 : op_alarm->hour12;
					op_alarm->hour12 =
						(op_alarm->hour12 < 1) ? 1 : op_alarm->hour12;
				}
			}
			// 12小时制下的分钟输入处理
			else if (alarm->set_time_item == ALARM_SET_MINUTE)
			{
				op_alarm->time.minute =
					updateDigitValue(op_alarm->time.minute, 2, &(alarm->set_digit), key_value);
				// 检查分钟是否合法并修正 分钟范围0-59
				op_alarm->time.minute =
					(op_alarm->time.minute > 59) ? 59 : op_alarm->time.minute;
			}
			// 12小时制下的上午/下午输入处理
			else if (alarm->set_time_item == ALARM_SET_SESSION)
			{
				op_alarm->session =
					(op_alarm->session == SESSION_AM) ? SESSION_PM : SESSION_AM;
			}

			// 更新24小时制下的小时值
			op_alarm->time.hour =
				(op_alarm->session == SESSION_AM) ? op_alarm->hour12 : op_alarm->hour12 + 12;
			break;
		}
	}
}

/**
 * @brief 闹钟星期设置界面显示
 * @param alarm 指向Alarm结构体的指针
 */
void Alarm_WeekdaySetDisplay(Alarm *alarm, BasicClock *clock)
{
	u8 cnt = AnimeCtl_getCnt() / 100 % 10; // 获取动画计数值的百位数(100ms)
	cnt = cnt / 2;						   // 每200ms切换一次动画状态
	u8 d = (cnt - 2 > 0) ? cnt - 2 : 2 - cnt;
	u8 animation_offset = 2 - d;

	ALARM_CLOCK *op_alarm = &alarm->alarm_clock[alarm->current_alarm];
	// 显示标题"闹钟响铃于:"
	OLED_Show16x16Char(0 * W16, 0, F16X16_ALARM, INVERT_NO);
	OLED_Show16x16Char(1 * W16, 0, F16X16_CLOCK, INVERT_NO);
	OLED_Show16x16Char(2 * W16, 0, F16X16_SOUND, INVERT_NO);
	OLED_Show16x16Char(3 * W16, 0, F16X16_RING, INVERT_NO);
	OLED_Show16x16Char(4 * W16, 0, F16X16_AT, INVERT_NO);
	OLED_Show8x16Char(5 * W16, 0, 10, INVERT_NO);

	// 根据当前闹钟响起在星期几来显示
	INVERT_MODE eninvert = (op_alarm->weekday[7] ? INVERT_YES : INVERT_NO);
	my_F16x16_CharIdx enarrow = (alarm->set_weekday == 7 ? (F16X16_ARROW_DOWN0 + animation_offset) : F16X16_EMPTY);
	OLED_Show16x16Char(1 * W16, 2, enarrow, INVERT_NO);
	OLED_Show16x16Char(1 * W16, 4, F16X16_WEEK, eninvert);
	OLED_Show16x16Char(1 * W16, 6, F16X16_SUN, eninvert);

	for (int i = 1; i <= 6; i++)
	{
		INVERT_MODE eninvert = (op_alarm->weekday[i] ? INVERT_YES : INVERT_NO);
		my_F16x16_CharIdx enarrow = (alarm->set_weekday == i ? (F16X16_ARROW_DOWN0 + animation_offset) : F16X16_EMPTY);
		OLED_Show16x16Char((i + 1) * W16, 2, enarrow, INVERT_NO);
		OLED_Show16x16Char((i + 1) * W16, 4, F16X16_WEEK, eninvert);
		OLED_Show16x16Char((i + 1) * W16, 6, (my_F16x16_CharIdx)(F16X16_MON + i - 1), eninvert);
	}
}

/**
 * @brief 闹钟星期设置
 * @param alarm 指向Alarm结构体的指针
 * @param key_value 按键值
 */
void Alarm_WeekdaySet(Alarm *alarm, u8 key_value)
{
	ALARM_CLOCK *op_alarm = &alarm->alarm_clock[alarm->current_alarm];
	switch (key_value)
	{
	// 切换选择星期几
	case 'A':
		alarm->set_weekday = (alarm->set_weekday == 7) ? 1 : alarm->set_weekday + 1;
		break;
	// 切换选择星期几的状态
	case 'B':
		op_alarm->weekday[alarm->set_weekday] = !op_alarm->weekday[alarm->set_weekday];
		break;
	}
	// 选择的星期几状态全部为有效/无效
	if (UserKey_Valid())
	{
		static bool all_weekday_set_valid = false;
		all_weekday_set_valid = !all_weekday_set_valid;
		if (all_weekday_set_valid)
			memset(op_alarm->weekday, 0, sizeof(op_alarm->weekday));
		else
			memset(op_alarm->weekday, 1, sizeof(op_alarm->weekday));
	}
}

/**
 * @brief 单个闹钟响铃控制
 * @param alarm_clock 指向ALARM_CLOCK结构体的指针
 * @return true 闹钟应该响铃
 * @return false 闹钟不该响铃
 */
bool Alarm_Clock_Sound(ALARM_CLOCK *alarm_clock, BasicClock *clock)
{
	// 检查闹钟是否已启用
	if (alarm_clock->status == ALARM_OFF)
		return false;

	// 若已启用检查闹钟时间是否与当前时间相等
	if (!isTimeEqual(&alarm_clock->time, &clock->time))
		return false;

	// 若时间相等检查闹钟模式
	// 若为单次模式则直接响铃
	if (alarm_clock->mode == ALARM_SINGLE)
	{
		alarm_clock->sound_status = ALARM_SOUND;
		// 并把闹钟状态设置为关闭
		alarm_clock->status = ALARM_OFF;
		return true;
	}
	// 若为循环模式则检查是否在闹钟设置的星期几
	else if (alarm_clock->mode == ALARM_REPEAT)
	{
		if (!(alarm_clock->weekday[clock->date.weekday]))
			return false;
		return true;
		alarm_clock->sound_status = ALARM_SOUND;
	}
}

/**
 * @brief 闹钟响铃控制
 * @param alarm 指向Alarm结构体的指针
 */
void Alarm_SoundControl(Alarm *alarm, BasicClock *clock, BUZZ *buzzer)
{

	if (buzzer->BUZZ_PlayStatus)
	{
		u8 cnt = AnimeCtl_getCnt() / 100 % 10; // 获取动画计数值的百位数(100ms)
		cnt = cnt / 2;						   // 每200ms切换一次动画状态
		u8 d = (cnt - 2 > 0) ? cnt - 2 : 2 - cnt;
		u8 animation_offset = 2 - d;
		OLED_Show32x32Char(0 * W32, 2, F32X32_BELL0 + animation_offset, INVERT_YES);
		OLED_Show16x32Char(2 * W16, 2, 12, INVERT_YES);
		OLED_Show16x32Num(3 * W16, 2, alarm->alarm_clock[alarm->current_alarm].time.hour, 2, INVERT_YES);
		OLED_Show16x32Char(5 * W16, 2, 10, INVERT_YES);
		OLED_Show16x32Num(6 * W16, 2, alarm->alarm_clock[alarm->current_alarm].time.minute, 2, INVERT_YES);
	}
	else if(!buzzer->BUZZ_PlayStatus)
	{
		AnimeCtl_TimerStop();
	}
	
	// 检查是否有闹钟需要响铃
	u8 cnt = 0;
	for (int i = 0; i < alarm->alarm_num; i++)
	{
		if (Alarm_Clock_Sound(&alarm->alarm_clock[i], clock))
			cnt++;
	}
	if (cnt == 0)
		return;

	// 若有闹钟需要响铃则准备响铃
	AnimeCtl_TimerStart();
	BUZZ_PlayOn(buzzer);
}