#include "ThisClock.h"

/* 初始化时钟 */
void ThisClock_Init(ThisClock* clock)
{
    /* 初始化选择模式界面 */
    SelectMode_Init(&(clock->select_mode));

    /* 设置初始模式为选择模式 */
    clock->current_mode = MODE_SELECT;

    /* 初始化基本时钟 */
    BasicClock_Init(&(clock->basic_clock), 2026, 1, 14, 12, 0, 0);
}

/* 在选择界面切换时钟预览模式 */
void ThisClock_PreviewModeSwitch(ThisClock* clock, MODE_SWITCH_DIR direction)
{
    // 接下来要预览的模式
    CLOCK_MODE next_mode; 

    // 预览下一个模式
    if (direction == SWITCH_DOWN)
    {
        next_mode = clock->select_mode.preview_mode == MODE_SETTING ? 
                MODE_CLOCK : clock->select_mode.preview_mode + 1;
        OLED_RollUpBMP(
            clock->select_mode.mode_icon[clock->select_mode.preview_mode],
            clock->select_mode.mode_icon[next_mode]
        );
        clock->select_mode.preview_mode = next_mode;
        
    }

    // 预览上一个模式
    else if (direction == SWITCH_UP)
    {
        next_mode = clock->select_mode.preview_mode == MODE_CLOCK ? 
                MODE_SETTING : clock->select_mode.preview_mode - 1;
        OLED_RollDownBMP(
            clock->select_mode.mode_icon[next_mode],
            clock->select_mode.mode_icon[clock->select_mode.preview_mode]
        );
        clock->select_mode.preview_mode = next_mode;
    }
}