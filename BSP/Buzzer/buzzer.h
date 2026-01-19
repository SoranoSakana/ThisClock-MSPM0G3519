#ifndef BUZZER_H
#define BUZZER_H

#include "ti_msp_dl_config.h"
#include "bsp.h"


#define BUZZ_TIM_Freq 100000

typedef enum{
    N0,
    G3,
    C4,
    D4,
    E4,
    F4,
    G4,
    A4,
    B4
}TONE;

extern const int BUZZ_TONE_TABLE[9];

typedef struct{
    bool BUZZ_PlayStatus;
    TONE BUZZ_CurrentTone;
    int BUZZ_PlayCnt;
}BUZZ;

/**
 * @brief 初始化蜂鸣器
 *
 */
void BUZZ_Init(BUZZ *buzzer);

void BUZZ_PlayOn(BUZZ *buzzer);

void BUZZ_PlayOff(BUZZ *buzzer);

void BUZZ_PlayCntUpdate(BUZZ *buzzer, int music_len);

void BUZZ_TONE(BUZZ*buzzer, TONE tone);

void BUZZ_Play(BUZZ *buzzer, u8 *music, int music_len);



extern u8 Ode_to_Joy[128];

#endif