#include "ti_msp_dl_config.h"
#include "bsp.h"
#include "oled_bmp.h"
#include "LED.h"
#include "keyboard.h"
#include "ThisClock.h"

ThisClock clock;

int main(void)
{
    SYSCFG_DL_init();
    NVIC_EnableIRQ(BASIC_TIM_INST_INT_IRQN);
    DL_Timer_startCounter(BASIC_TIM_INST);

    NVIC_EnableIRQ(GPIO_MULTIPLE_GPIOB_INT_IRQN);

    ThisClock_Init(&clock);
    LED_OffAll();

    OLED_Init();
    OLED_Clear();
    while (1)
    {
        Keyboard();
        switch (clock.current_mode)
        {
        // 模式选择界面
        case MODE_SELECT:
            OLED_DrawBMP(
                0, 0, 128, 8,
                clock.select_mode.mode_icon[clock.select_mode.preview_mode]
            );
            break;
        // 基础时钟显示界面
        case MODE_CLOCK:
            BasicClock_Display(&(clock.basic_clock));
            break;
        default:
            break;
        }
    }
}

void BASIC_TIM_INST_IRQHandler(void)
{
    // 1s定时器驱动时钟更新
    BasicClock_Update(&(clock.basic_clock));
    LED_Toggle(0);
}

void GROUP1_IRQHandler(void)
{
    // 禁用中断
    DL_GPIO_disableInterrupt(Keyboard_PORT, KeyUser_User_PIN | VPin[0] | VPin[1] | VPin[2] | VPin[3]);

    // 检查触发中断的组
    if (DL_Interrupt_getPendingGroup(DL_INTERRUPT_GROUP_1) != GPIO_MULTIPLE_GPIOB_INT_IIDX) return;

    // 设置按键状态为有效
    key_valid = 1;
}

void KeyHandler(char key_value)
{
    if (key_value == 0)
        return; // 按键无效直接返回

    switch (clock.current_mode)
    {
    case MODE_SELECT:         // 选择模式
        if (key_value == 'A') // 切换上一个预览模式
            ThisClock_PreviewModeSwitch(&clock, SWITCH_UP);
        if (key_value == 'B') // 切换下一个预览模式
            ThisClock_PreviewModeSwitch(&clock, SWITCH_DOWN);
        if (key_value == 'C') // 确认键进入预览模式
        {
            clock.current_mode = clock.select_mode.preview_mode;
            OLED_Clear();
        }
        break;

    default:                  // 其他模式下，按键返回选择模式
        if (key_value == 'D') // 返回键
            clock.current_mode = MODE_SELECT;
        break;
    }
}
