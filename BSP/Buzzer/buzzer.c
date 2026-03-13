#include "buzzer.h"

const int BUZZ_TONE_TABLE[9] = {
    0,   // TONE_NO
    196, // TONE_G3
    262, // TONE_C4
    294, // TONE_D4
    330, // TONE_E4
    349, // TONE_F4
    392, // TONE_G4
    440, // TONE_A4
    466  // TONE_B4
};

/**
 * @brief 初始化蜂鸣器
 *
 */
void BUZZ_Init(BUZZ *buzzer)
{
    // 使能播放定时器中断
    NVIC_EnableIRQ(RING_TIM_INST_INT_IRQN);
    buzzer->BUZZ_PlayStatus = false;
}

void BUZZ_PlayOn(BUZZ *buzzer)
{
    buzzer->BUZZ_PlayStatus = true;
    buzzer->BUZZ_PlayCnt = 0;
    DL_Timer_startCounter(BUZZ_PWM_INST);
    DL_Timer_startCounter(RING_TIM_INST);
}

void BUZZ_PlayOff(BUZZ *buzzer)
{
    DL_Timer_stopCounter(BUZZ_PWM_INST);
    DL_Timer_stopCounter(RING_TIM_INST);
    AnimeCtl_TimerStop();
    buzzer->BUZZ_PlayCnt = 0;
    buzzer->BUZZ_PlayStatus = false;
    LED_OffAll();
}

void BUZZ_PlayCntUpdate(BUZZ *buzzer, int music_len)
{
    if (!(buzzer->BUZZ_PlayStatus))
        return;
    if (buzzer->BUZZ_PlayCnt >= music_len)
    {
        buzzer->BUZZ_PlayCnt = 0;
        BUZZ_PlayOff(buzzer);
    }
    else
        buzzer->BUZZ_PlayCnt++;
}

void BUZZ_TONE(BUZZ *buzzer, TONE tone)
{
    if (tone == N0)
    {
        DL_Timer_stopCounter(BUZZ_PWM_INST);
        return;
    }
    else
    {
        int load_value = BUZZ_TIM_Freq / BUZZ_TONE_TABLE[tone];
        DL_Timer_setLoadValue(BUZZ_PWM_INST, load_value);
        DL_Timer_startCounter(BUZZ_PWM_INST);
    }
}

void BUZZ_Play(BUZZ *buzzer, u8 *music, int music_len)
{
    if (!(buzzer->BUZZ_PlayStatus))
        return;
    TONE current_tone = music[buzzer->BUZZ_PlayCnt];
    BUZZ_TONE(buzzer, current_tone);
    for (u8 i = 1; i <= 8; i++)
    {
        if (i == current_tone)
            LED_On(i - 1);
        else
            LED_Off(i - 1);
    }
}

u8 Ode_to_Joy[128] = {
    N0, E4, N0, E4, E4, F4, F4, G4, N0, G4, G4, F4, F4, E4, E4, D4, D4,
    C4, N0, C4, C4, D4, D4, E4, N0, E4, E4, E4, D4, D4, D4, D4, N0,
    E4, N0, E4, N0, F4, F4, G4, N0, G4, G4, F4, F4, E4, E4, D4, D4,
    C4, N0, C4, C4, D4, D4, E4, E4, D4, D4, D4, C4, C4, C4, C4, N0,
    D4, N0, D4, D4, E4, E4, C4, C4, D4, D4, E4, F4, E4, E4, C4, C4,
    D4, D4, E4, F4, E4, E4, D4, D4, C4, C4, D4, D4, G3, G3, G3, G3,
    E4, N0, E4, E4, F4, F4, G4, N0, G4, G4, F4, F4, E4, E4, D4, D4,
    C4, N0, C4, C4, D4, D4, E4, E4, D4, D4, D4, C4, C4, C4, C4};