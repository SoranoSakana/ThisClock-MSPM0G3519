#include "buzzer.h"

int BUZZ_vibrate_cnt = 0;

/**
 * @brief 初始化蜂鸣器
 * 
 */
void BUZZ_Init(void)
{
    // 使能蜂鸣器定时器中断
    NVIC_EnableIRQ(BUZZ_TIM_INST_INT_IRQN);
}

/**
 * @brief 更新蜂鸣器振动计数
 * 
 */
void BUZZ_cntUpdate(void);
{
    if(BUZZ_vibrate_cnt < BUZZ_TIM_Freq)
        BUZZ_vibrate_cnt++;
    else 
        BUZZ_vibrate_cnt = 0;
}

/**
 * @brief 开启蜂鸣器定时器
 * 
 */
void BUZZ_ON(void);
{
    DL_Timer_startCounter(BUZZ_TIM_INST);
}

/**
 * @brief 关闭蜂鸣器定时器
 * 
 */         
void BUZZ_OFF(void)
{
    DL_Timer_stopCounter(BUZZ_TIM_INST);
}

/**
 * @brief 蜂鸣器发声
 * 
 */
void BUZZ_Sound(void)
{
    // 拉低蜂鸣器引脚
    DL_GPIO_clearPins(BUZZ_PORT, BUZZ_Buzzer_PIN);
}

/**
 * @brief 蜂鸣器空闲
 * 
 */
void BUZZ_Idle(void)
{
    // 拉高蜂鸣器引脚
    DL_GPIO_setPins(BUZZ_PORT, BUZZ_Buzzer_PIN);
}

/**
 * @brief 播放音符
 * 
 * @param tone 音符频率
 */
void BUZZ_PlayNote(int tone, u8 loudness)
{
    int div = BUZZ_TIM_Freq / tone;
    int cnt = BUZZ_vibrate_cnt % div;
    int boundary = div * loudness / 255.0;
    if(cnt < boundary)
        BUZZ_Sound();
    else
        BUZZ_Idle();
}