#include "ti_msp_dl_config.h"
#include "bsp.h"
#include "ThisClock.h"

ThisClock clock;

BUZZ buzzer;

void SYS_Init();

int main(void)
{
    SYSCFG_DL_init();
    SYS_Init();
    
    while (1)
    {
        /* 按键处理 */
        Keyboard();

        /* 调用当前模式的处理函数 */
        ThisClock_HandleCurrentMode(&clock);

        /* 闹钟处理 */
        Alarm_SoundControl(&clock.alarm, &clock.basic_clock, &buzzer);
    }
}

void SYS_Init()
{
    // 1s定时器中断使能与启动
    NVIC_EnableIRQ(BASIC_TIM_INST_INT_IRQN);
    DL_Timer_startCounter(BASIC_TIM_INST);

    // 秒表定时器中断使能
    NVIC_EnableIRQ(WATCH_TIM_INST_INT_IRQN);

    // 按键中断使能
    NVIC_EnableIRQ(GPIO_MULTIPLE_GPIOB_INT_IRQN);

    // 动画定时器初始化
    AnimeCtl_TimerInit();

    // 蜂鸣器初始化
    BUZZ_Init(&buzzer);

    // 初始化数字钟实例
    ThisClock_Init(&clock);

    // LED与OLED等外设初始化
    LED_OffAll();
    OLED_Init();
    OLED_Clear();
}

/* 1s定时器中断处理函数 */
void BASIC_TIM_INST_IRQHandler(void)
{
    // 1s定时器驱动时钟更新
    BasicClock_Update(&(clock.basic_clock));
    LED_Toggle(0);
}

/* 秒表定时器中断处理函数 */
void WATCH_TIM_INST_IRQHandler(void)
{
    // 秒表定时器驱动秒表更新
    Watch_Update(&(clock.watch));
}

/* 动画定时器中断处理函数 */
void ANIME_TIM_INST_IRQHandler(void)
{
    // 动画定时器驱动动画更新
    AnimeCtl_cntUpdate();
    LED_On(1);
}

/* 蜂鸣器振动控制定时器中断处理函数 */
void BUZZ_TIM_INST_IRQHandler(void)
{
    BUZZ_buzzCntUpdate(&buzzer);
    if(buzzer.BUZZ_PlayStatus)
        BUZZ_PlayMusic(&buzzer, Ode_to_Joy, 254);
    LED_On(2);
}

/* 音乐播放控制定时器中断处理函数 */
void RING_TIM_INST_IRQHandler(void)
{
    BUZZ_musicCntUpdate(&buzzer,128);
    LED_On(3);
}
/* 按键中断处理函数 */
void GROUP1_IRQHandler(void)
{
    // 禁用中断
    DL_GPIO_disableInterrupt(Keyboard_PORT, KeyUser_User_PIN | VPin[0] | VPin[1] | VPin[2] | VPin[3]);

    // 检查触发中断的组
    if (DL_Interrupt_getPendingGroup(DL_INTERRUPT_GROUP_1) != GPIO_MULTIPLE_GPIOB_INT_IIDX) return;

    // 设置按键状态为有效
    key_valid = 1;
}

/* 按键处理函数 */
void KeyHandler(char key_value)
{
    if (key_value == 0 && !UserKey_Valid())
        return; // 按键无效直接返回

    /* 使用便利封装进行按键分发 */
    ThisClock_HandleKeyForCurrentMode(&clock, key_value);
}
