#include "Setting.h"

/**
 * @brief 设置模式初始化
 * @param setting 指向设置结构体的指针，用于存储当前设置状态
 * @param clock 指向基础时钟结构体的指针，用于获取当前时间和日期
 * @return 无返回值
 */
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

/**
 * @brief 设置时间在12小时制下的生成
 * @param setting 指向设置结构体的指针，用于修改当前设置的12小时制时间
 * @param clock 指向基础时钟结构体的指针，用于获取当前时间和日期
 * @return 无返回值
 */
void Setting_GenHour12(Setting *setting, BasicClock *clock)
{
    setting->session = clock->time.hour >= 12 ? SESSION_PM : SESSION_AM;
    setting->hour_12 = clock->time.hour <= 12 ? clock->time.hour : clock->time.hour - 12;
}

/**
 * @brief 设置模式预览显示
 * @param setting 指向设置结构体的指针，用于获取当前设置状态
 * @param clock 指向基础时钟结构体的指针，用于获取当前时间和日期
 * @return 无返回值
 */
void Setting_PreviewDisplay(Setting *setting, BasicClock *clock)
{
    u8 cnt = AnimeCtl_getCnt() / 100 % 10; // 获取动画计数值的百位数(100ms)
    cnt = cnt / 2;                         // 每200ms切换一次动画状态
    u8 d = (cnt - 2 > 0) ? cnt - 2 : 2 - cnt;
    u8 animation_offset = 2 - d;

    // 显示界面标题："设置"
    //OLED_Show16x16Char(0 * W16, 0, F16X16_SET1, INVERT_NO);
    //OLED_Show16x16Char(1 * W16, 0, F16X16_SET2, INVERT_NO);

    
    // 显示时间设置项："时间设置"
    OLED_Show16x16Char(4 * W16, 0, F16X16_TIME1, INVERT_NO);
    OLED_Show16x16Char(5 * W16, 0, F16X16_TIME2, INVERT_NO);
    OLED_Show16x16Char(6 * W16, 0, F16X16_SET1, INVERT_YES);
    OLED_Show16x16Char(7 * W16, 0, F16X16_SET2, INVERT_YES);

    // 显示日期设置项："日期设置"
    OLED_Show16x16Char(4 * W16, 2, F16X16_DAY, INVERT_NO);
    OLED_Show16x16Char(5 * W16, 2, F16X16_DATE, INVERT_NO);
    OLED_Show16x16Char(6 * W16, 2, F16X16_SET1, INVERT_YES);
    OLED_Show16x16Char(7 * W16, 2, F16X16_SET2, INVERT_YES);

    // 显示时间格式设置项："时间格式"
    OLED_Show16x16Char(1 * W16 + W8, 4, F16X16_TIME1, INVERT_NO);
    OLED_Show16x16Char(2 * W16 + W8, 4, F16X16_TIME2, INVERT_NO);
    OLED_Show16x16Char(3 * W16 + W8, 4, F16X16_FORMAT1, INVERT_NO);
    OLED_Show16x16Char(4 * W16 + W8, 4, F16X16_FORMAT2, INVERT_NO);
    OLED_Show8x16Char(5 * W16 + W8, 4, 10, INVERT_NO); // 显示冒号

    // 显示自动保存设置："自动保存"
    OLED_Show16x16Char(1 * W16 + W8, 6, F16X16_AUTO1, INVERT_NO);
    OLED_Show16x16Char(2 * W16 + W8, 6, F16X16_AUTO2, INVERT_NO);
    OLED_Show16x16Char(3 * W16 + W8, 6, F16X16_SAVE1, INVERT_NO);
    OLED_Show16x16Char(4 * W16 + W8, 6, F16X16_SAVE2, INVERT_NO);
    OLED_Show8x16Char(5 * W16 + W8, 6, 10, INVERT_NO); // 显示冒号


    // 显示当前设置项的箭头指示器
    // 根据当前模式在对应行显示右箭头，其他行显示空白
    for (int i = 0; i < SETTING_SAVE; i++)
        if (i + 1 == setting->mode)
            OLED_Show16x16Char(0, i * 2, F16X16_ARROW_RIGHT0 + animation_offset, INVERT_NO);
        else
            OLED_Show16x16Char(0, i * 2, F16X16_EMPTY, INVERT_NO);

    // 显示当前选择的时间显示格式
    if (clock->format == FORMAT_24H)
    {
        // 显示24小时制
        OLED_Show8x16Num(6 * W16, 4, 24, 2, INVERT_YES);
        OLED_Show16x16Char(7 * W16, 4, F16X16_TIME1, INVERT_YES);
    }
    else
    {
        // 显示12小时制
        OLED_Show8x16Num(6 * W16, 4, 12, 2, INVERT_YES);
        OLED_Show16x16Char(7 * W16, 4, F16X16_TIME1, INVERT_YES);
    }

    // 显示当前自动保存设置
    if (enable_flash)
    {
        // 开启
        OLED_Show16x16Char(6 * W16, 6, F16X16_ON, INVERT_YES);
        OLED_Show16x16Char(7 * W16, 6, F16X16_START, INVERT_YES);
    }
    else
    {
        // 关闭
        OLED_Show16x16Char(6 * W16, 6, F16X16_OFF, INVERT_YES);
        OLED_Show16x16Char(7 * W16, 6, F16X16_CLOSE, INVERT_YES);
    }
}

/**
 * @brief 设置模式详情显示
 * @param setting 指向设置结构体的指针，用于获取当前设置状态
 * @param clock 指向基础时钟结构体的指针，用于获取当前时间和日期
 * @return 无返回值
 */
void Setting_DetailDisplay(Setting *setting, BasicClock *clock)
{
    // 主要功能：显示具体设置项的详细界面
    switch (setting->mode)
    {
    /* ==================== 时间设置模块 ==================== */
    case SETTING_TIME:
        // 显示时间设置界面标题："时间设置"
        OLED_Show16x16Char(0 * W16, 0, F16X16_TIME1, INVERT_NO);
        OLED_Show16x16Char(1 * W16, 0, F16X16_TIME2, INVERT_NO);
        OLED_Show16x16Char(2 * W16, 0, F16X16_SET1, INVERT_NO);
        OLED_Show16x16Char(3 * W16, 0, F16X16_SET2, INVERT_NO);

        // 根据时间格式（24小时制或12小时制）显示相应界面
        if (clock->format == FORMAT_24H)
        {
            // 24小时制时间设置界面
            u8 t, temp;
            switch (setting->set_item)
            {
            case SET_ITEM_NONE:
                // 如果没有选择任何设置项，则默认显示当前时间
                // 显示小时（非编辑状态）
                OLED_Show16x32Num(0 * W16, 2, setting->set_time.hour, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(2 * W16, 2, 10, INVERT_NO);
                // 显示分钟（非编辑状态）
                OLED_Show16x32Num(3 * W16, 2, setting->set_time.minute, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(5 * W16, 2, 10, INVERT_NO);
                // 显示秒（非编辑状态）
                OLED_Show16x32Num(6 * W16, 2, setting->set_time.second, 2, INVERT_NO);
                break;
            case SET_ITEM_HOUR:
                // 显示小时，当前编辑位反色显示
                OLED_ShowEdit16x32Num(0 * W16, 2, setting->set_time.hour, 2, setting->set_digit);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(2 * W16, 2, 10, INVERT_NO);
                // 显示分钟（非编辑状态）
                OLED_Show16x32Num(3 * W16, 2, setting->set_time.minute, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(5 * W16, 2, 10, INVERT_NO);
                // 显示秒（非编辑状态）
                OLED_Show16x32Num(6 * W16, 2, setting->set_time.second, 2, INVERT_NO);
                break;

            case SET_ITEM_MINUTE:
                // 显示小时（非编辑状态）
                OLED_Show16x32Num(0 * W16, 2, setting->set_time.hour, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(2 * W16, 2, 10, INVERT_NO);
                // 显示分钟，使用16x32大字体，当前编辑位反色显示
                OLED_ShowEdit16x32Num(3 * W16, 2, setting->set_time.minute, 2, setting->set_digit);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(5 * W16, 2, 10, INVERT_NO);
                // 显示秒（非编辑状态）
                OLED_Show16x32Num(6 * W16, 2, setting->set_time.second, 2, INVERT_NO);
                break;
            case SET_ITEM_SECOND:
                // 显示小时（非编辑状态）
                OLED_Show16x32Num(0 * W16, 2, setting->set_time.hour, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(2 * W16, 2, 10, INVERT_NO);
                // 显示分钟（非编辑状态）
                OLED_Show16x32Num(3 * W16, 2, setting->set_time.minute, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(5 * W16, 2, 10, INVERT_NO);
                // 显示秒（可编辑状态）
                OLED_ShowEdit16x32Num(6 * W16, 2, setting->set_time.second, 2, setting->set_digit);
                break;
            default:
                break;
            }
        }

        else if (clock->format == FORMAT_12H)
        {
            // 12小时制时间设置界面
            switch (setting->set_item)
            {
            case SET_ITEM_NONE:
                // 显示小时（非编辑状态）
                OLED_Show16x32Num(0 * W16, 2, setting->hour_12, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(2 * W16, 2, 10, INVERT_NO);
                // 显示分钟（非编辑状态）
                OLED_Show16x32Num(3 * W16, 2, setting->set_time.minute, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(5 * W16, 2, 10, INVERT_NO);
                // 显示秒（非编辑状态）
                OLED_Show16x32Num(6 * W16, 2, setting->set_time.second, 2, INVERT_NO);
                // 显示上午/下午标识
                if (setting->session == SESSION_AM)
                {
                    OLED_Show16x16Char(6 * W16, 0, F16X16_NOON, INVERT_NO);   // 显示"午"
                    OLED_Show16x16Char(7 * W16, 0, F16X16_BEFORE, INVERT_NO); // 显示"前"（上午）
                }
                else
                {
                    OLED_Show16x16Char(6 * W16, 0, F16X16_NOON, INVERT_NO);  // 显示"午"
                    OLED_Show16x16Char(7 * W16, 0, F16X16_AFTER, INVERT_NO); // 显示"后"（下午）
                }
                break;
            case SET_ITEM_SESSION:
                // 显示小时（非编辑状态）
                OLED_Show16x32Num(0 * W16, 2, setting->hour_12, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(2 * W16, 2, 10, INVERT_NO);
                // 显示分钟（非编辑状态）
                OLED_Show16x32Num(3 * W16, 2, setting->set_time.minute, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(5 * W16, 2, 10, INVERT_NO);
                // 显示秒（非编辑状态）
                OLED_Show16x32Num(6 * W16, 2, setting->set_time.second, 2, INVERT_NO);
                // 显示上午/下午标识（可编辑状态）
                if (setting->session == SESSION_AM)
                {
                    OLED_Show16x16Char(6 * W16, 0, F16X16_NOON, INVERT_YES);   // 显示"午"
                    OLED_Show16x16Char(7 * W16, 0, F16X16_BEFORE, INVERT_YES); // 显示"前"（上午）
                }
                else
                {
                    OLED_Show16x16Char(6 * W16, 0, F16X16_NOON, INVERT_YES);  // 显示"午"
                    OLED_Show16x16Char(7 * W16, 0, F16X16_AFTER, INVERT_YES); // 显示"后"（下午）
                }
                break;
            case SET_ITEM_HOUR:
                // 显示小时（编辑状态）
                OLED_ShowEdit16x32Num(0 * W16, 2, setting->hour_12, 2, setting->set_digit);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(2 * W16, 2, 10, INVERT_NO);
                // 显示分钟（非编辑状态）
                OLED_Show16x32Num(3 * W16, 2, setting->set_time.minute, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(5 * W16, 2, 10, INVERT_NO);
                // 显示秒（非编辑状态）
                OLED_Show16x32Num(6 * W16, 2, setting->set_time.second, 2, INVERT_NO);
                // 显示上午/下午标识
                if (setting->session == SESSION_AM)
                {
                    OLED_Show16x16Char(6 * W16, 0, F16X16_NOON, INVERT_NO);   // 显示"午"
                    OLED_Show16x16Char(7 * W16, 0, F16X16_BEFORE, INVERT_NO); // 显示"前"（上午）
                }
                else
                {
                    OLED_Show16x16Char(6 * W16, 0, F16X16_NOON, INVERT_NO);  // 显示"午"
                    OLED_Show16x16Char(7 * W16, 0, F16X16_AFTER, INVERT_NO); // 显示"后"（下午）
                }
                break;

            case SET_ITEM_MINUTE:
                // 显示小时（非编辑状态）
                OLED_Show16x32Num(0 * W16, 2, setting->hour_12, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(2 * W16, 2, 10, INVERT_NO);
                // 显示分钟（编辑状态）
                OLED_ShowEdit16x32Num(3 * W16, 2, setting->set_time.minute, 2, setting->set_digit);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(5 * W16, 2, 10, INVERT_NO);
                // 显示秒（非编辑状态）
                OLED_Show16x32Num(6 * W16, 2, setting->set_time.second, 2, INVERT_NO);
                // 显示上午/下午标识
                if (setting->session == SESSION_AM)
                {
                    OLED_Show16x16Char(6 * W16, 0, F16X16_NOON, INVERT_NO);   // 显示"午"
                    OLED_Show16x16Char(7 * W16, 0, F16X16_BEFORE, INVERT_NO); // 显示"前"（上午）
                }
                else
                {
                    OLED_Show16x16Char(6 * W16, 0, F16X16_NOON, INVERT_NO);  // 显示"午"
                    OLED_Show16x16Char(7 * W16, 0, F16X16_AFTER, INVERT_NO); // 显示"后"（下午）
                }
                break;
            case SET_ITEM_SECOND:
                // 显示小时（非编辑状态）
                OLED_Show16x32Num(0 * W16, 2, setting->hour_12, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(2 * W16, 2, 10, INVERT_NO);
                // 显示分钟（非编辑状态）
                OLED_Show16x32Num(3 * W16, 2, setting->set_time.minute, 2, INVERT_NO);
                // 显示时间分隔符冒号
                OLED_Show16x32Char(5 * W16, 2, 10, INVERT_NO);
                // 显示秒（编辑状态）
                OLED_ShowEdit16x32Num(6 * W16, 2, setting->set_time.second, 2, setting->set_digit);
                // 显示上午/下午标识
                if (setting->session == SESSION_AM)
                {
                    OLED_Show16x16Char(6 * W16, 0, F16X16_NOON, INVERT_NO);   // 显示"午"
                    OLED_Show16x16Char(7 * W16, 0, F16X16_BEFORE, INVERT_NO); // 显示"前"（上午）
                }
                else
                {
                    OLED_Show16x16Char(6 * W16, 0, F16X16_NOON, INVERT_NO);  // 显示"午"
                    OLED_Show16x16Char(7 * W16, 0, F16X16_AFTER, INVERT_NO); // 显示"后"（下午）
                }
                break;
            default:
                break;
            }
        }
        break;

    /* ==================== 日期设置模块 ==================== */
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
            // 显示年份，当前编辑位反色显示
            OLED_ShowEdit16x16Num(2 * W16, 2, setting->set_date.year, 4, setting->set_digit);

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
            // 显示月份，当前编辑位反色显示
            OLED_ShowEdit16x16Num(2 * W16, 4, setting->set_date.month, 2, setting->set_digit);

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
            // 显示日，当前编辑位反色显示
            OLED_ShowEdit16x16Num(2 * W16, 6, setting->set_date.day, 2, setting->set_digit);
            break;
        }
        break;
    }
}

/**
 * @brief 输入要设置的时间
 * @param setting 指向设置结构体的指针，用于存储当前设置状态
 * @param clock 指向基础时钟结构体的指针，用于获取当前时间格式等信息
 * @param key_value 输入的按键值，用于确定用户操作（如'A'切换设置项，'B'确认设置，数字键输入数值）
 * @return 无返回值
 */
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
            else if (++setting->set_item > SET_ITEM_SECOND)
                setting->set_item = SET_ITEM_HOUR;

            setting->set_digit = 0; // 重置当前设置位
        }
        else if (clock->format == FORMAT_12H)
        {
            // 12小时制：可设置小时、分钟和上午/下午
            // 递增设置项，如果超过上午/下午则回到小时
            if (setting->set_item == SET_ITEM_NONE)
                setting->set_item = SET_ITEM_SESSION;
            else if (++setting->set_item > SET_ITEM_SECOND)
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
            if (!Setting_TimeExceptionCheck(setting, clock))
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
        // 根据当前设置项更新设置的时间值
        switch (clock->format)
        {
        case FORMAT_24H: // 24小时制下的数字输入处理
            // 24小时制下的小时输入处理
            if (setting->set_item == SET_ITEM_HOUR)
            {
                // 更新小时值
                setting->set_time.hour = updateDigitValue(setting->set_time.hour, 2, &(setting->set_digit), key_value);
                // 检查小时是否合法并修正 24小时制下小时范围0-23
                setting->set_time.hour = setting->set_time.hour > 23 ? 23 : setting->set_time.hour;
            }
            // 24小时制下的分钟输入处理
            else if (setting->set_item == SET_ITEM_MINUTE)
            {
                // 更新分钟值
                setting->set_time.minute = updateDigitValue(setting->set_time.minute, 2, &(setting->set_digit), key_value);
                // 检查分钟是否合法并修正 分钟范围0-59
                setting->set_time.minute = setting->set_time.minute > 59 ? 59 : setting->set_time.minute;
            }
            // 24小时制下的秒输入处理
            else if (setting->set_item == SET_ITEM_SECOND)
            {
                // 更新秒值
                setting->set_time.second = updateDigitValue(setting->set_time.second, 2, &(setting->set_digit), key_value);
                // 检查秒是否合法并修正 秒范围0-59
                setting->set_time.second = setting->set_time.second > 59 ? 59 : setting->set_time.second;
            }
            break;
        case FORMAT_12H: // 12小时制下的数字输入处理
            // 12小时制下的小时输入处理
            if (setting->set_item == SET_ITEM_HOUR)
            {
                // 更新12小时制下的小时值
                setting->hour_12 = updateDigitValue(setting->hour_12, 2, &(setting->set_digit), key_value);
                // 检查12小时制下的小时是否合法并修正
                if (setting->session == SESSION_AM) // AM小时范围0-11
                {
                    setting->hour_12 = setting->hour_12 > 11 ? 11 : setting->hour_12;
                }
                else if (setting->session == SESSION_PM) // PM小时范围1-12
                {
                    setting->hour_12 = setting->hour_12 > 12 ? 12 : setting->hour_12;
                    setting->hour_12 = setting->hour_12 < 1 ? 1 : setting->hour_12;
                }
            }
            // 12小时制下的分钟输入处理
            else if (setting->set_item == SET_ITEM_MINUTE)
            {
                setting->set_time.minute = updateDigitValue(setting->set_time.minute, 2, &(setting->set_digit), key_value);
                // 检查分钟是否合法并修正 分钟范围0-59
                setting->set_time.minute = setting->set_time.minute > 59 ? 59 : setting->set_time.minute;
            }
            // 12小时制下的秒输入处理
            else if (setting->set_item == SET_ITEM_SECOND)
            {
                // 更新秒值
                setting->set_time.second = updateDigitValue(setting->set_time.second, 2, &(setting->set_digit), key_value);
                // 检查秒是否合法并修正 秒范围0-59
                setting->set_time.second = setting->set_time.second > 59 ? 59 : setting->set_time.second;
            }
            // 12小时制下的上午/下午输入处理
            else if (setting->set_item == SET_ITEM_SESSION)
                setting->session = setting->session == SESSION_AM ? SESSION_PM : SESSION_AM;
            break;
        }
    }
}

/**
 * @brief 输入要设置的日期
 * @param setting 指向设置结构体的指针，用于存储当前设置状态
 * @param clock 指向基础时钟结构体的指针，用于获取当前时间等信息
 * @param key_value 输入的按键值，用于确定用户操作（如'A'切换设置项，'B'确认设置，数字键输入数值）
 * @return 无返回值
 */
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

        // 根据当前设置项更新设置的日期值
        switch (setting->set_item)
        {
        // 年份设置下的数字输入处理
        case SET_ITEM_YEAR:
            // 更新年份值
            setting->set_date.year = updateDigitValue(setting->set_date.year, 4, &(setting->set_digit), key_value);
            // 检查年份是否合法并修正 年份范围1900-2100
            setting->set_date.year = setting->set_date.year < 1600 ? 1600 : setting->set_date.year;
            break;
        // 月份设置下的数字输入处理
        case SET_ITEM_MONTH:
            // 更新月份值
            setting->set_date.month = updateDigitValue(setting->set_date.month, 2, &(setting->set_digit), key_value);
            // 初步检查月份是否超限并自动修正 月份范围1-12
            setting->set_date.month = setting->set_date.month > 12 ? 12 : setting->set_date.month;
            // 根据当前已设置的年份和日期检查月份是否合法，若不合法则给出错误信息
            if (setting->set_date.day > getMonthDay(setting->set_date.year, setting->set_date.month))
            {
                // 给出错误提示
                // 先显示错误的月份
                u8 temp, t;
                for (t = 0; t < 2; t++)
                {
                    // 计算当前位的数字值
                    temp = (setting->set_date.month / oled_pow(10, 1 - t)) % 10;
                    // 当前编辑位反色显示，非编辑位正常显示
                    INVERT_MODE eninvert = (t == setting->set_digit) ? INVERT_YES : INVERT_NO;
                    OLED_Show16x16Char(2 * W16 + W16 * t, 4, (my_F16x16_CharIdx)temp, eninvert);
                }
                delay_ms(500);
                OLED_Show32x32Char(0 * W32, 2, F32X32_BAR, 0);
                OLED_Show32x32Char(1 * W32, 2, F32X32_ERROR1, 0);
                OLED_Show32x32Char(2 * W32, 2, F32X32_ERROR2, 0);
                OLED_Show32x32Char(3 * W32, 2, F32X32_BAR, 0);

                // 自动修正日期为该月的最大日期
                setting->set_date.day = getMonthDay(setting->set_date.year, setting->set_date.month);
                delay_ms(1000);
                OLED_Clear();
            }
            break;
        // 日期设置下的数字输入处理
        case SET_ITEM_DAY:
            // 更新日期值
            setting->set_date.day = updateDigitValue(setting->set_date.day, 2, &(setting->set_digit), key_value);
            // 根据当前已经设置的年份和月份检查日期是否合法并自动修正 日期范围1-31
            setting->set_date.day = setting->set_date.day > getMonthDay(setting->set_date.year, setting->set_date.month) ? getMonthDay(setting->set_date.year, setting->set_date.month) : setting->set_date.day;
            setting->set_date.day = setting->set_date.day < 1 ? 1 : setting->set_date.day;
            break;
        default:
            break;
        }
        break;
    }
}

/**
 * @brief 检查时间值是否合法
 * @param setting 指向设置结构体的指针，用于获取当前设置的时间值
 * @param clock 指向基础时钟结构体的指针，用于获取当前时间格式等信息
 * @return 返回布尔值，true表示时间不合法，false表示时间合法
 */
bool Setting_TimeExceptionCheck(Setting *setting, BasicClock *clock)
{
    // 检查小时是否合法
    switch (clock->format)
    {
    case FORMAT_24H:
        if (setting->set_time.hour > 23 || setting->set_time.hour < 0)
            return 1; // 不合法
        break;
    case FORMAT_12H:
        if (setting->session == SESSION_AM && (setting->hour_12 > 11 || setting->hour_12 < 0))
            return 1; // 不合法
        else if (setting->session == SESSION_PM && (setting->hour_12 > 12 || setting->hour_12 < 1))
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
    /*
    // 检查毫秒是否合法 (0-999)
    if (setting->set_time.mili_second > 999)
        return 1; // 不合法
    */

    // 所有检查都通过，时间合法
    return 0;
}