#ifndef BUZZER_H
#define BUZZER_H

#include "ti_msp_dl_config.h"

/* Port definition for Pin Group BUZZ */
#define BUZZ_PORT                                                        (GPIOA)

/* Defines for Buzzer: GPIOA.0 with pinCMx 1 on package pin 1 */
#define BUZZ_Buzzer_PIN                                          (DL_GPIO_PIN_0)
#define BUZZ_Buzzer_IOMUX                                         (IOMUX_PINCM1)

#define BUZZ_TIM_Freq    1000000

#define G3               196
#define C4               262
#define D4               294
#define E4               330
#define F4               349
#define G4               392
#define A4               440
#define B4               466

extern int BUZZ_vibrate_cnt; 

/**
 * @brief 初始化蜂鸣器
 * 
 */
void BUZZ_Init(void);

/**
 * @brief 更新蜂鸣器振动计数
 * 
 */
void BUZZ_cntUpdate(void);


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
 * @brief 播放音符
 * 
 * @param tone 音符频率
 * @param loudness 音符响度0-255
 */
void BUZZ_PlayNote(int tone, u8 loudness);

#endif