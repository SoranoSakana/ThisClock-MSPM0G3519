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
    int BUZZ_vibrate_cnt;
    int BUZZ_music_cnt;
    bool BUZZ_PlayStatus;
    TONE BUZZ_CurrentTone;
}BUZZ;

/**
 * @brief 初始化蜂鸣器
 *
 */
void BUZZ_Init(BUZZ *buzzer);

/**
 * @brief 更新蜂鸣器振动计数
 *
 */
void BUZZ_buzzCntUpdate(BUZZ *buzzer);

/**
 * @brief 开启蜂鸣器定时器
 *
 */
void BUZZ_ON(void);

/**
 * @brief 关闭蜂鸣器定时器
 *
 */
void BUZZ_OFF(void);

/**
 * @brief 蜂鸣器发声
 *
 */
void BUZZ_Sound(void);

/**
 * @brief 蜂鸣器空闲
 *
 */
void BUZZ_Idle(void);

/**
 * @brief 更新蜂鸣器音乐计数
 *
 */
void BUZZ_musicCntUpdate(BUZZ *buzzer, int music_len);

/**
 * @brief 播放音符
 *
 * @param loudness 音符响度0-255
 */
void BUZZ_PlayNote(BUZZ *buzzer, u8 loudness);

/**
 * @brief 播放音乐
 *
 * @param music 音乐乐谱数组
 * @param loudness 音乐响度0-255
 */
void BUZZ_PlayMusic(BUZZ *buzzer, u8 *music, u8 loudness);

void BUZZ_PlayON(void);

void BUZZ_PlayOFF(void);

extern u8 Ode_to_Joy[128];

#endif