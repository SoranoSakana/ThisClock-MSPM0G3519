#include "Setting.h"

/* 设置模式初始化 */
void Setting_Init(Setting *setting, BasicClock *clock)
{
    setting->mode = SETTING_TIME;
    setting->detail = SETTING_PREVIEW;
    setting->set_date = clock->date;
    setting->set_time = clock->time;
    setting->set_item = SET_ITEM_NONE;
    setting->set_digit = 0;
    setting->session = clock->time.hour >= 12 ? SESSION_PM : SESSION_AM;
    setting->hour_12 = clock->time.hour < 12 ? clock->time.hour : clock->time.hour - 12;
}

/* 设置模式预览显示 */
void Setting_PreviewDisplay(Setting *setting, BasicClock *clock)
{

    // 显示界面标题："设置"
    OLED_Show16x16Char(0 * W16, 0, F16X16_SET1, INVERT_NO);
    OLED_Show16x16Char(1 * W16, 0, F16X16_SET2, INVERT_NO);

    // 显示时间设置项："时间设置"
    OLED_Show16x16Char(4 * W16, 2, F16X16_TIME1, INVERT_NO);
    OLED_Show16x16Char(5 * W16, 2, F16X16_TIME2, INVERT_NO);
    OLED_Show16x16Char(6 * W16, 2, F16X16_SET1, INVERT_YES);
    OLED_Show16x16Char(7 * W16, 2, F16X16_SET2, INVERT_YES);

    // 显示日期设置项："日期设置"
    OLED_Show16x16Char(4 * W16, 4, F16X16_DAY, INVERT_NO);
    OLED_Show16x16Char(5 * W16, 4, F16X16_DATE, INVERT_NO);
    OLED_Show16x16Char(6 * W16, 4, F16X16_SET1, INVERT_YES);
    OLED_Show16x16Char(7 * W16, 4, F16X16_SET2, INVERT_YES);

    // 显示时间格式设置项："时间格式"
    OLED_Show16x16Char(1 * W16 + W8, 6, F16X16_TIME1, INVERT_NO);
    OLED_Show16x16Char(2 * W16 + W8, 6, F16X16_TIME2, INVERT_NO);
    OLED_Show16x16Char(3 * W16 + W8, 6, F16X16_FORMAT1, INVERT_NO);
    OLED_Show16x16Char(4 * W16 + W8, 6, F16X16_FORMAT2, INVERT_NO);
    OLED_Show8x16Char(5 * W16 + W8, 6, 10, INVERT_NO); // 显示冒号

    // 显示当前设置项的箭头指示器
    // 根据当前模式在对应行显示右箭头，其他行显示空白
    for (int i = 1; i < SETTING_MAX; i++)
        if (i == setting->mode)
            OLED_Show16x16Char(0, i * 2, F16X16_ARROW_RIGHT, INVERT_NO);
        else
            OLED_Show16x16Char(0, i * 2, F16X16_EMPTY, INVERT_NO);

    // 显示当前选择的时间显示格式
    if (clock->format == FORMAT_24H)
    {
        // 显示24小时制
        OLED_Show8x16Num(6 * W16, 6, 24, 2, INVERT_YES);
        OLED_Show16x16Char(7 * W16, 6, F16X16_TIME1, INVERT_YES);
    }
    else
    {
        // 显示12小时制
        OLED_Show8x16Num(6 * W16, 6, 12, 2, INVERT_YES);
        OLED_Show16x16Char(7 * W16, 6, F16X16_TIME1, INVERT_YES);
    }
}



/* 设置模式详情显示 */
void Setting_DetailDisplay(Setting *setting, BasicClock *clock)
{
    // 显示具体设置项的详细界面
    switch (setting->mode)
    {
    case SETTING_TIME:
        // 显示时间设置界面标题："时间设置"
        OLED_Show16x16Char(0 * W16, 0, F16X16_TIME1, INVERT_NO);
        OLED_Show16x16Char(1 * W16, 0, F16X16_TIME2, INVERT_NO);
        OLED_Show16x16Char(2 * W16, 0, F16X16_SET1, INVERT_NO);
        OLED_Show16x16Char(3 * W16, 0, F16X16_SET2, INVERT_NO);

        // 显示当前设置的时间
        if (clock->format == FORMAT_24H)
        {
            // 显示当前正在修改的选项
            u8 t, temp;
            switch (setting->set_item)
            {
            case SET_ITEM_NONE:
                // 如果没有选择任何设置项，则默认显示当前时间
                // 显示小时（非编辑状态）
                OLED_Show16x32Num(2 * W16, 2, setting->set_time.hour, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(4 * W16, 2, 10, INVERT_NO);
                // 显示分钟（非编辑状态）
                OLED_Show16x32Num(5 * W16, 2, setting->set_time.minute, 2, INVERT_NO);
                break;
            case SET_ITEM_HOUR:
                // 显示小时，使用16x32大字体
                // 分别显示小时的十位和个位
                for (t = 0; t < 2; t++)
                {
                    // 计算当前位的数字值
                    temp = (setting->set_time.hour / oled_pow(10, 1 - t)) % 10;
                    // 当前编辑位反色显示，非编辑位正常显示
                    INVERT_MODE eninvert = (t == setting->set_digit) ? INVERT_YES : INVERT_NO;
                    OLED_Show16x32Char(2 * W16 + W16 * t, 2, (u8)temp, eninvert);
                }
                // 显示时间分隔符冒号
                OLED_Show16x32Char(4 * W16, 2, 10, INVERT_NO);
                // 显示分钟（非编辑状态）
                OLED_Show16x32Num(5 * W16, 2, setting->set_time.minute, 2, INVERT_NO);
                break;

            case SET_ITEM_MINUTE:
                // 显示分钟，使用16x32大字体
                // 分别显示分钟的十位和个位
                for (t = 0; t < 2; t++)
                {
                    // 计算当前位的数字值
                    temp = (setting->set_time.minute / oled_pow(10, 1 - t)) % 10;
                    // 当前编辑位反色显示，非编辑位正常显示
                    INVERT_MODE eninvert = (t == setting->set_digit) ? INVERT_YES : INVERT_NO;
                    OLED_Show16x32Char(5 * W16 + W16 * t, 2, (u8)temp, eninvert);
                }
                // 显示时间分隔符冒号
                OLED_Show16x32Char(4 * W16, 2, 10, INVERT_NO);
                // 显示小时（非编辑状态）
                OLED_Show16x32Num(2 * W16, 2, setting->set_time.hour, 2, INVERT_NO);
                break;
            }
        }

        else if (clock->format == FORMAT_12H)
        {
            // 显示当前正在修改的选项
            u8 t, temp;
            switch (setting->set_item)
            {
            case SET_ITEM_NONE:
                // 显示小时（非编辑状态）
                OLED_Show16x32Num(2 * W16, 2, setting->hour_12, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(4 * W16, 2, 10, INVERT_NO);
                // 显示分钟（非编辑状态）
                OLED_Show16x32Num(5 * W16, 2, setting->set_time.minute, 2, INVERT_NO);
                // 显示上午/下午标识
                if (setting->session == SESSION_AM)
                {
                    OLED_Show16x16Char(0 * W16, 4, F16X16_NOON, INVERT_NO);   // 显示"午"
                    OLED_Show16x16Char(1 * W16, 4, F16X16_BEFORE, INVERT_NO); // 显示"前"（上午）
                }
                else
                {
                    OLED_Show16x16Char(0 * W16, 4, F16X16_NOON, INVERT_NO);  // 显示"午"
                    OLED_Show16x16Char(1 * W16, 4, F16X16_AFTER, INVERT_NO); // 显示"后"（下午）
                }
                break;
            case SET_ITEM_SESSION:
                // 显示小时（非编辑状态）
                OLED_Show16x32Num(2 * W16, 2, setting->hour_12, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(4 * W16, 2, 10, INVERT_NO);
                // 显示分钟（非编辑状态）
                OLED_Show16x32Num(5 * W16, 2, setting->set_time.minute, 2, INVERT_NO);
                // 显示上午/下午标识（可编辑状态）
                if (setting->session == SESSION_AM)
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
            case SET_ITEM_HOUR:
                // 显示小时，使用16x32大字体
                // 分别显示小时的十位和个位
                for (t = 0; t < 2; t++)
                {
                    // 计算当前位的数字值
                    temp = (setting->hour_12 / oled_pow(10, 1 - t)) % 10;
                    // 当前编辑位反色显示，非编辑位正常显示
                    INVERT_MODE eninvert = (t == setting->set_digit) ? INVERT_YES : INVERT_NO;
                    OLED_Show16x32Char(2 * W16 + W16 * t, 2, (u8)temp, eninvert);
                }
                // 显示时间分隔符冒号
                OLED_Show16x32Char(4 * W16, 2, 10, INVERT_NO);
                // 显示分钟（非编辑状态）
                OLED_Show16x32Num(5 * W16, 2, setting->set_time.minute, 2, INVERT_NO);
                // 显示上午/下午标识
                if (setting->session == SESSION_AM)
                {
                     OLED_Show16x16Char(0 * W16, 4, F16X16_NOON, INVERT_NO);   // 显示"午"
                    OLED_Show16x16Char(1 * W16, 4, F16X16_BEFORE, INVERT_NO); // 显示"前"（上午）
                }
                else
                {
                    OLED_Show16x16Char(0 * W16, 4, F16X16_NOON, INVERT_NO);  // 显示"午"
                    OLED_Show16x16Char(1 * W16, 4, F16X16_AFTER, INVERT_NO); // 显示"后"（下午）
                }
                break;

            case SET_ITEM_MINUTE:
                // 显示小时（非编辑状态）
                OLED_Show16x32Num(2 * W16, 2, setting->hour_12, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(4 * W16, 2, 10, INVERT_NO);
                // 显示分钟，使用16x32大字体
                // 分别显示分钟的十位和个位
                for (t = 0; t < 2; t++)
                {
                    // 计算当前位的数字值
                    temp = (setting->set_time.minute / oled_pow(10, 1 - t)) % 10;
                    // 当前编辑位反色显示，非编辑位正常显示
                    INVERT_MODE eninvert = (t == setting->set_digit) ? INVERT_YES : INVERT_NO;
                    OLED_Show16x32Char(5 * W16 + W16 * t, 2, (u8)temp, eninvert);
                }
                // 显示上午/下午标识
                if (setting->session == SESSION_AM)
                {
                     OLED_Show16x16Char(0 * W16, 4, F16X16_NOON, INVERT_NO);   // 显示"午"
                    OLED_Show16x16Char(1 * W16, 4, F16X16_BEFORE, INVERT_NO); // 显示"前"（上午）
                }
                else
                {
                    OLED_Show16x16Char(0 * W16, 4, F16X16_NOON, INVERT_NO);  // 显示"午"
                    OLED_Show16x16Char(1 * W16, 4, F16X16_AFTER, INVERT_NO); // 显示"后"（下午）
                }
                break;
            default:
                break;
            }
        }
        break;

    case SETTING_DATE:
        // 显示日期设置界面标题："日期设置"
        OLED_Show16x16Char(0 * W16, 0, F16X16_DAY, INVERT_NO);
        OLED_Show16x16Char(1 * W16, 0, F16X16_DATE, INVERT_NO);
        OLED_Show16x16Char(2 * W16, 0, F16X16_SET1, INVERT_NO);
        OLED_Show16x16Char(3 * W16, 0, F16X16_SET2, INVERT_NO);

        // 显示当前设置的日期
        // 如果没有选择任何设置项，则默认显示当前日期
        if (setting->set_item == SET_ITEM_NONE)
        {
            // 显示年份（非编辑状态）- 使用16x16字符，从上到下排列
            OLED_Show16x16Char(7 * W16, 2, F16X16_YEAR, INVERT_NO);              // 显示"年"字符
            OLED_Show16x16Num(2 * W16, 2, setting->set_date.year, 4, INVERT_NO); // 显示年份

            // 显示月份（非编辑状态）
            OLED_Show16x16Char(7 * W16, 4, F16X16_MONTH, INVERT_NO);              // 显示"月"字符
            OLED_Show16x16Num(2 * W16, 4, setting->set_date.month, 2, INVERT_NO); // 显示月份

            // 显示日（非编辑状态）
            OLED_Show16x16Char(7 * W16, 6, F16X16_DAY, INVERT_NO);              // 显示"日"字符
            OLED_Show16x16Num(2 * W16, 6, setting->set_date.day, 2, INVERT_NO); // 显示日
        }

        // 显示当前正在修改的选项
        u8 t, temp;
        switch (setting->set_item)
        {
        case SET_ITEM_YEAR:
            // 显示年份，使用16x16字符，从上到下排列
            // 显示"年"字符
            OLED_Show16x16Char(7 * W16, 2, F16X16_YEAR, INVERT_NO);
            // 分别显示年份的每一位
            for (t = 0; t < 4; t++)
            {
                // 计算当前位的数字值
                temp = (setting->set_date.year / oled_pow(10, 3 - t)) % 10;
                // 当前编辑位反色显示，非编辑位正常显示
                INVERT_MODE eninvert = (t == setting->set_digit) ? INVERT_YES : INVERT_NO;
                OLED_Show16x16Char(2 * W16 + W16 * t, 2, (my_F16x16_CharIdx)temp, eninvert);
            }

            // 显示月份（非编辑状态）
            OLED_Show16x16Char(7 * W16, 4, F16X16_MONTH, INVERT_NO);
            OLED_Show16x16Num(2 * W16, 4, setting->set_date.month, 2, INVERT_NO);

            // 显示日（非编辑状态）
            OLED_Show16x16Char(7 * W16, 6, F16X16_DAY, INVERT_NO);
            OLED_Show16x16Num(2 * W16, 6, setting->set_date.day, 2, INVERT_NO);
            break;

        case SET_ITEM_MONTH:
            // 显示年份（非编辑状态）
            OLED_Show16x16Char(7 * W16, 2, F16X16_YEAR, INVERT_NO);
            OLED_Show16x16Num(2 * W16, 2, setting->set_date.year, 4, INVERT_NO);

            // 显示月份，使用16x16字符，从上到下排列
            // 显示"月"字符
            OLED_Show16x16Char(7 * W16, 4, F16X16_MONTH, INVERT_NO);
            // 分别显示月份的每一位
            for (t = 0; t < 2; t++)
            {
                // 计算当前位的数字值
                temp = (setting->set_date.month / oled_pow(10, 1 - t)) % 10;
                // 当前编辑位反色显示，非编辑位正常显示
                INVERT_MODE eninvert = (t == setting->set_digit) ? INVERT_YES : INVERT_NO;
                OLED_Show16x16Char(2 * W16 + W16 * t, 4, (my_F16x16_CharIdx)temp, eninvert);
            }

            // 显示日（非编辑状态）
            OLED_Show16x16Char(7 * W16, 6, F16X16_DAY, INVERT_NO);
            OLED_Show16x16Num(2 * W16, 6, setting->set_date.day, 2, INVERT_NO);
            break;

        case SET_ITEM_DAY:
            // 显示年份（非编辑状态）
            OLED_Show16x16Char(7 * W16, 2, F16X16_YEAR, INVERT_NO);
            OLED_Show16x16Num(2 * W16, 2, setting->set_date.year, 4, INVERT_NO);

            // 显示月份（非编辑状态）
            OLED_Show16x16Char(7 * W16, 4, F16X16_MONTH, INVERT_NO);
            OLED_Show16x16Num(2 * W16, 4, setting->set_date.month, 2, INVERT_NO);

            // 显示日，使用16x16字符，从上到下排列
            // 显示"日"字符
            OLED_Show16x16Char(7 * W16, 6, F16X16_DAY, INVERT_NO);
            // 分别显示日的每一位
            for (t = 0; t < 2; t++)
            {
                // 计算当前位的数字值
                temp = (setting->set_date.day / oled_pow(10, 1 - t)) % 10;
                // 当前编辑位反色显示，非编辑位正常显示
                INVERT_MODE eninvert = (t == setting->set_digit) ? INVERT_YES : INVERT_NO;
                OLED_Show16x16Char(2 * W16 + W16 * t, 6, (my_F16x16_CharIdx)temp, eninvert);
            }
            break;
        }
        break;
    }
}

/* 输入要设置的时间 */
void Setting_TimeInput(Setting *setting, BasicClock *clock, char key_value)
{
    switch (key_value)
    {
    case 'A': // 切换设置项
        // 根据时间格式决定可设置的项
        if (clock->format == FORMAT_24H)
        {
            // 24小时制：可设置小时和分钟
            // 递增设置项，如果超过分钟则回到小时
            if (setting->set_item == SET_ITEM_NONE)
                setting->set_item = SET_ITEM_HOUR;
            else if (++setting->set_item > SET_ITEM_MINUTE)
                setting->set_item = SET_ITEM_HOUR;

            setting->set_digit = 0; // 重置当前设置位
        }
        else if (clock->format == FORMAT_12H)
        {
            // 12小时制：可设置小时、分钟和上午/下午
            // 递增设置项，如果超过上午/下午则回到小时
            if (setting->set_item == SET_ITEM_NONE)
                setting->set_item = SET_ITEM_SESSION;
            else if (++setting->set_item > SET_ITEM_MINUTE)
                setting->set_item = SET_ITEM_SESSION;

            setting->set_digit = 0; // 重置当前设置位
        }
        break;
    case 'B': // 确认设置
        // 只有在有选择项时才执行确认操作
        if (setting->set_item != SET_ITEM_NONE)
        {
            // 根据时间格式设置时间
            if (clock->format == FORMAT_24H)
            {
                
            }
            else if (clock->format == FORMAT_12H)
            {
                // 12小时制：根据上午/下午设置时间
                setting->set_time.hour = setting->session == SESSION_AM ? setting->hour_12 : setting->hour_12 % 12 + 12;
            }
            // 设置秒（固定为0）
            setting->set_time.second = 0;
            if(!Setting_TimeExceptionCheck(setting, clock))
                // 设置时间到时钟
                BasicClock_SetTime(clock, setting->set_time.hour, setting->set_time.minute, setting->set_time.second);
            else
            {
                OLED_Clear();
                delay_ms(1000);
            }
            
            setting->set_item = SET_ITEM_NONE; // 重置设置项为无选择状态
            setting->set_digit = 0;            // 重置当前设置位
        }
        break;
    default:
        // 处理数字输入
        if (key_value < '0' || key_value > '9')
            return;
        // 解析输入的数字字符为整数
        int digit = key_value - '0';
        // 根据当前设置项更新设置的时间值
        switch (clock->format)
        {
        case FORMAT_24H: // 24小时制下的数字输入处理
            if (setting->set_item == SET_ITEM_HOUR)
            {
                u8 digit_pos = 1 - setting->set_digit;
                u32 multiplier = oled_pow(10, digit_pos);
                u32 input_digit = (u32)(key_value - '0');
                // 更新小时对应位数
                setting->set_time.hour = setting->set_time.hour -
                                         ((setting->set_time.hour / multiplier) % 10) * multiplier +
                                         input_digit * multiplier;
                // 移动到下一位
                if (setting->set_digit < 1)
                    setting->set_digit++;
                else
                    setting->set_digit = 0; // 回到第一位
            }
            else if (setting->set_item == SET_ITEM_MINUTE)
            {
                u8 digit_pos = 1 - setting->set_digit;
                u32 multiplier = oled_pow(10, digit_pos);
                u32 input_digit = (u32)(key_value - '0');
                // 更新分钟对应位数
                setting->set_time.minute = setting->set_time.minute -
                                           ((setting->set_time.minute / multiplier) % 10) * multiplier +
                                           input_digit * multiplier;
                // 移动到下一位
                if (setting->set_digit < 1)
                    setting->set_digit++;
                else
                    setting->set_digit = 0; // 回到第一位
            }
            break;
        case FORMAT_12H:
            // 12小时制下的数字输入处理
            if (setting->set_item == SET_ITEM_HOUR)
            {
                u8 digit_pos = 1 - setting->set_digit;
                u32 multiplier = oled_pow(10, digit_pos);
                u32 input_digit = (u32)(key_value - '0');
                // 更新小时对应位数
                setting->hour_12 = setting->hour_12 -
                                         ((setting->hour_12 / multiplier) % 10) * multiplier +
                                         input_digit * multiplier;
                // 移动到下一位
                if (setting->set_digit < 1)
                    setting->set_digit++;
                else
                    setting->set_digit = 0; // 回到第一位
            }
            else if (setting->set_item == SET_ITEM_MINUTE)
            {
                u8 digit_pos = 1 - setting->set_digit;
                u32 multiplier = oled_pow(10, digit_pos);
                u32 input_digit = (u32)(key_value - '0');
                // 更新分钟对应位数
                setting->set_time.minute = setting->set_time.minute -
                                           ((setting->set_time.minute / multiplier) % 10) * multiplier +
                                           input_digit * multiplier;
                // 移动到下一位
                if (setting->set_digit < 1)
                    setting->set_digit++;
                else
                    setting->set_digit = 0; // 回到第一位
            }
            else if (setting->set_item == SET_ITEM_SESSION)
                setting->session = setting->session == SESSION_AM ? SESSION_PM : SESSION_AM;
            break;
        }
        break;
    }
}

/* 输入要设置的日期 */
void Setting_DateInput(Setting *setting, BasicClock *clock, char key_value)
{
    switch (key_value)
    {
    case 'A': // 切换设置项
        // 日期设置：可设置年、月和日
        // 递增设置项，如果超过日则回到年
        if (setting->set_item == SET_ITEM_NONE)
            setting->set_item = SET_ITEM_YEAR;
        else if (++setting->set_item > SET_ITEM_DAY)
            setting->set_item = SET_ITEM_YEAR;

        setting->set_digit = 0; // 重置当前设置位
        break;
    case 'B': // 确认设置
        // 只有在有选择项时才执行确认操作
        if (setting->set_item != SET_ITEM_NONE)
        {

            BasicClock_SetDate(clock, setting->set_date.year, setting->set_date.month, setting->set_date.day);
            setting->set_item = SET_ITEM_NONE; // 重置设置项为无选择状态
            setting->set_digit = 0;            // 重置当前设置位
        }
        break;
    default:
        // 处理数字输入
        if (key_value < '0' || key_value > '9')
            return;
        // 解析输入的数字字符为整数
        int digit = key_value - '0';
        // 根据当前设置项更新设置的日期值
        switch (setting->set_item)
        {
        case SET_ITEM_YEAR: // 年份设置下的数字输入处理
        {
            u8 digit_pos = 3 - setting->set_digit;
            u32 multiplier = oled_pow(10, digit_pos);
            u32 input_digit = (u32)(key_value - '0');
            // 更新年份对应位数
            setting->set_date.year = setting->set_date.year -
                                     ((setting->set_date.year / multiplier) % 10) * multiplier +
                                     input_digit * multiplier;
            // 移动到下一位
            if (setting->set_digit < 3)
                setting->set_digit++;
            else
                setting->set_digit = 0; // 回到第一位
        }
        break;
        case SET_ITEM_MONTH: // 月份设置下的数字输入处理
        {
            u8 digit_pos = 1 - setting->set_digit;
            u32 multiplier = oled_pow(10, digit_pos);
            u32 input_digit = (u32)(key_value - '0');
            // 更新月份对应位数
            setting->set_date.month = setting->set_date.month -
                                      ((setting->set_date.month / multiplier) % 10) * multiplier +
                                      input_digit * multiplier;
            // 移动到下一位
            if (setting->set_digit < 1)
                setting->set_digit++;
            else
                setting->set_digit = 0; // 回到第一位
        }
        break;
        case SET_ITEM_DAY: // 日期设置下的数字输入处理
        {
            u8 digit_pos = 1 - setting->set_digit;
            u32 multiplier = oled_pow(10, digit_pos);
            u32 input_digit = (u32)(key_value - '0');
            // 更新日期对应位数
            setting->set_date.day = setting->set_date.day -
                                    ((setting->set_date.day / multiplier) % 10) * multiplier +
                                    input_digit * multiplier;
            // 移动到下一位
            if (setting->set_digit < 1)
                setting->set_digit++;
            else
                setting->set_digit = 0; // 回到第一位
        }
        break;
        default:
            break;
        }
        break;
    }
}


/* 检查时间值是否合法 */
bool Setting_TimeExceptionCheck(Setting *setting, BasicClock *clock)
{
    // 检查小时是否合法 
    switch(clock->format)
    {
    case FORMAT_24H:
        if (setting->set_time.hour > 23 || setting->set_time.hour < 0)
            return 1; // 不合法
        break;
    case FORMAT_12H:
        if(setting->session == SESSION_AM && (setting->hour_12 > 11 || setting->hour_12 < 0))
            return 1; // 不合法
        else if(setting->session == SESSION_PM && (setting->hour_12 > 12 || setting->hour_12 < 1))
            return 1; // 不合法
        break;
    default:
        break;
    }
     
    // 检查分钟是否合法 (0-59)
    if (setting->set_time.minute > 59 || setting->set_time.minute < 0) 
        return 1; // 不合法
    
    // 检查秒是否合法 (0-59)
    if (setting->set_time.second > 59 || setting->set_time.second < 0) 
        return 1; // 不合法
    
    
    // 毫秒通常不需要检查，但如果需要可以添加 (0-999)
    // if (setting->set_time.mili_second > 999) {
    //     return 1; // 不合法
    // }
    
    // 所有检查都通过，时间合法
    return 0;
}

/* 显示时间异常信息 */
void Setting_TimeExceptionInfo(TIME_EXCEPTION_TYPE type);
