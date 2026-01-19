#include "buzzer.h"


const int BUZZ_TONE_TABLE[9] = {
    0,      // TONE_NO
    196,    // TONE_G3
    262,    // TONE_C4
    294,    // TONE_D4
    330,    // TONE_E4
    349,    // TONE_F4
    392,    // TONE_G4
    440,    // TONE_A4
    466     // TONE_B4
};




/**
 * @brief 初始化蜂鸣器
 * 
 */
void BUZZ_Init(BUZZ *buzzer)
{
    // 使能蜂鸣器定时器中断
    NVIC_EnableIRQ(BUZZ_TIM_INST_INT_IRQN);
    // 使能蜂鸣器音乐播放控制定时器中断
    NVIC_EnableIRQ(RING_TIM_INST_INT_IRQN);
    buzzer->BUZZ_PlayStatus = false;
    buzzer->BUZZ_CurrentTone = N0;
    buzzer->BUZZ_vibrate_cnt = 0;
    buzzer->BUZZ_music_cnt = 0;
}

/**
 * @brief 更新蜂鸣器振动计数
 * 
 */
void BUZZ_buzzCntUpdate(BUZZ *buzzer)
{
    if(buzzer->BUZZ_vibrate_cnt < BUZZ_TIM_Freq)
        buzzer->BUZZ_vibrate_cnt++;
    else 
        buzzer->BUZZ_vibrate_cnt = 0;
}

/**
 * @brief 开启蜂鸣器定时器
 * 
 */
void BUZZ_ON(void)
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
 */
void BUZZ_PlayNote(BUZZ *buzzer, u8 loudness)
{
    int tone = BUZZ_TONE_TABLE[buzzer->BUZZ_CurrentTone]; 
    int div = BUZZ_TIM_Freq / tone;
    int cnt = buzzer->BUZZ_vibrate_cnt % div;
    int boundary = div * loudness / 255.0;
    if(cnt < boundary)
        BUZZ_Sound();
    else
        BUZZ_Idle();
}


/**
 * @brief 更新蜂鸣器音乐计数
 * 
 */
void BUZZ_musicCntUpdate(BUZZ *buzzer, int music_len)
{
    if(buzzer->BUZZ_music_cnt < music_len)
        buzzer->BUZZ_music_cnt++;
    else {
        buzzer->BUZZ_music_cnt = 0;
        BUZZ_PlayOFF();
        buzzer->BUZZ_PlayStatus = false;
        LED_Off(3);
    }
}

/**
 * @brief 播放音乐
 * 
 * @param music 音乐乐谱数组
 * @param loudness 音乐响度0-255
 */
void BUZZ_PlayMusic(BUZZ *buzzer, u8 music[], u8 loudness)
{
    u8* music_ptr = music + buzzer->BUZZ_music_cnt;
    buzzer->BUZZ_CurrentTone = *music_ptr;
    BUZZ_PlayNote(buzzer, loudness);
}   

void BUZZ_PlayON(void)
{
    DL_Timer_startCounter(RING_TIM_INST);
}

void BUZZ_PlayOFF(void)
{
    DL_Timer_stopCounter(RING_TIM_INST);
}

u8 Ode_to_Joy[128] = {
    E4, N0, E4, N0, F4, N0, G4, N0, G4, N0, F4, N0, E4, N0, D4, N0,
    C4, N0, C4, N0, D4, N0, E4, N0, E4, N0, N0, D4, D4, N0, N0, N0,
    E4, N0, E4, N0, F4, N0, G4, N0, G4, N0, F4, N0, E4, N0, D4, N0,
    C4, N0, C4, N0, D4, N0, E4, N0, D4, N0, N0, C4, C4, N0, N0, N0,
    D4, N0, D4, N0, E4, N0, C4, N0, D4, N0, E4, F4, E4, N0, C4, N0,
    D4, N0, E4, F4, E4, N0, D4, N0, C4, N0, D4, N0, G3, N0, N0, N0,
    E4, N0, E4, N0, F4, N0, G4, N0, G4, N0, F4, N0, E4, N0, D4, N0,
    C4, N0, C4, N0, D4, N0, E4, N0, D4, N0, N0, C4, C4, N0, N0, N0
};