/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G351X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G351X
#define CONFIG_MSPM0G3519

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)


#define GPIO_HFXT_PORT                                                     GPIOA
#define GPIO_HFXIN_PIN                                             DL_GPIO_PIN_5
#define GPIO_HFXIN_IOMUX                                         (IOMUX_PINCM10)
#define GPIO_HFXOUT_PIN                                            DL_GPIO_PIN_6
#define GPIO_HFXOUT_IOMUX                                        (IOMUX_PINCM11)
#define CPUCLK_FREQ                                                     80000000



/* Defines for BUZZ_PWM */
#define BUZZ_PWM_INST                                                      TIMG8
#define BUZZ_PWM_INST_IRQHandler                                TIMG8_IRQHandler
#define BUZZ_PWM_INST_INT_IRQN                                  (TIMG8_INT_IRQn)
#define BUZZ_PWM_INST_CLK_FREQ                                             50000
/* GPIO defines for channel 0 */
#define GPIO_BUZZ_PWM_C0_PORT                                              GPIOA
#define GPIO_BUZZ_PWM_C0_PIN                                      DL_GPIO_PIN_26
#define GPIO_BUZZ_PWM_C0_IOMUX                                   (IOMUX_PINCM59)
#define GPIO_BUZZ_PWM_C0_IOMUX_FUNC                  IOMUX_PINCM59_PF_TIMG8_CCP0
#define GPIO_BUZZ_PWM_C0_IDX                                 DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_BUZZ_PWM_C1_PORT                                              GPIOA
#define GPIO_BUZZ_PWM_C1_PIN                                      DL_GPIO_PIN_27
#define GPIO_BUZZ_PWM_C1_IOMUX                                   (IOMUX_PINCM60)
#define GPIO_BUZZ_PWM_C1_IOMUX_FUNC                  IOMUX_PINCM60_PF_TIMG8_CCP1
#define GPIO_BUZZ_PWM_C1_IDX                                 DL_TIMER_CC_1_INDEX



/* Defines for BASIC_TIM */
#define BASIC_TIM_INST                                                   (TIMG7)
#define BASIC_TIM_INST_IRQHandler                               TIMG7_IRQHandler
#define BASIC_TIM_INST_INT_IRQN                                 (TIMG7_INT_IRQn)
#define BASIC_TIM_INST_LOAD_VALUE                                        (9999U)
/* Defines for WATCH_TIM */
#define WATCH_TIM_INST                                                   (TIMG6)
#define WATCH_TIM_INST_IRQHandler                               TIMG6_IRQHandler
#define WATCH_TIM_INST_INT_IRQN                                 (TIMG6_INT_IRQn)
#define WATCH_TIM_INST_LOAD_VALUE                                           (9U)
/* Defines for ANIME_TIM */
#define ANIME_TIM_INST                                                   (TIMG0)
#define ANIME_TIM_INST_IRQHandler                               TIMG0_IRQHandler
#define ANIME_TIM_INST_INT_IRQN                                 (TIMG0_INT_IRQn)
#define ANIME_TIM_INST_LOAD_VALUE                                           (9U)
/* Defines for RING_TIM */
#define RING_TIM_INST                                                    (TIMA1)
#define RING_TIM_INST_IRQHandler                                TIMA1_IRQHandler
#define RING_TIM_INST_INT_IRQN                                  (TIMA1_INT_IRQn)
#define RING_TIM_INST_LOAD_VALUE                                        (24999U)
/* Defines for DA_TIM */
#define DA_TIM_INST                                                      (TIMA0)
#define DA_TIM_INST_IRQHandler                                  TIMA0_IRQHandler
#define DA_TIM_INST_INT_IRQN                                    (TIMA0_INT_IRQn)
#define DA_TIM_INST_LOAD_VALUE                                              (9U)



/* Defines for SPI_0 */
#define SPI_0_INST                                                         SPI0
#define SPI_0_INST_IRQHandler                                   SPI0_IRQHandler
#define SPI_0_INST_INT_IRQN                                       SPI0_INT_IRQn
#define GPIO_SPI_0_PICO_PORT                                              GPIOB
#define GPIO_SPI_0_PICO_PIN                                       DL_GPIO_PIN_2
#define GPIO_SPI_0_IOMUX_PICO                                   (IOMUX_PINCM15)
#define GPIO_SPI_0_IOMUX_PICO_FUNC                   IOMUX_PINCM15_PF_SPI0_PICO
/* GPIO configuration for SPI_0 */
#define GPIO_SPI_0_SCLK_PORT                                              GPIOB
#define GPIO_SPI_0_SCLK_PIN                                       DL_GPIO_PIN_3
#define GPIO_SPI_0_IOMUX_SCLK                                   (IOMUX_PINCM16)
#define GPIO_SPI_0_IOMUX_SCLK_FUNC                   IOMUX_PINCM16_PF_SPI0_SCLK



/* Port definition for Pin Group KEYUSER */
#define KEYUSER_PORT                                                     (GPIOB)

/* Defines for User: GPIOB.31 with pinCMx 68 on package pin 27 */
// groups represented: ["KEYBOARD","KEYUSER"]
// pins affected: ["V1","V2","V3","V4","User"]
#define GPIO_MULTIPLE_GPIOB_INT_IRQN                            (GPIOB_INT_IRQn)
#define GPIO_MULTIPLE_GPIOB_INT_IIDX            (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define KEYUSER_User_IIDX                                   (DL_GPIO_IIDX_DIO31)
#define KEYUSER_User_PIN                                        (DL_GPIO_PIN_31)
#define KEYUSER_User_IOMUX                                       (IOMUX_PINCM68)
/* Port definition for Pin Group BUZZ */
#define BUZZ_PORT                                                        (GPIOB)

/* Defines for Buzzer: GPIOB.1 with pinCMx 13 on package pin 16 */
#define BUZZ_Buzzer_PIN                                          (DL_GPIO_PIN_1)
#define BUZZ_Buzzer_IOMUX                                        (IOMUX_PINCM13)
/* Defines for L1: GPIOA.14 with pinCMx 36 on package pin 43 */
#define LED_L1_PORT                                                      (GPIOA)
#define LED_L1_PIN                                              (DL_GPIO_PIN_14)
#define LED_L1_IOMUX                                             (IOMUX_PINCM36)
/* Defines for L2: GPIOA.17 with pinCMx 39 on package pin 54 */
#define LED_L2_PORT                                                      (GPIOA)
#define LED_L2_PIN                                              (DL_GPIO_PIN_17)
#define LED_L2_IOMUX                                             (IOMUX_PINCM39)
/* Defines for L3: GPIOB.26 with pinCMx 57 on package pin 76 */
#define LED_L3_PORT                                                      (GPIOB)
#define LED_L3_PIN                                              (DL_GPIO_PIN_26)
#define LED_L3_IOMUX                                             (IOMUX_PINCM57)
/* Defines for L4: GPIOB.28 with pinCMx 65 on package pin 24 */
#define LED_L4_PORT                                                      (GPIOB)
#define LED_L4_PIN                                              (DL_GPIO_PIN_28)
#define LED_L4_IOMUX                                             (IOMUX_PINCM65)
/* Defines for L5: GPIOB.29 with pinCMx 66 on package pin 25 */
#define LED_L5_PORT                                                      (GPIOB)
#define LED_L5_PIN                                              (DL_GPIO_PIN_29)
#define LED_L5_IOMUX                                             (IOMUX_PINCM66)
/* Defines for L6: GPIOB.30 with pinCMx 67 on package pin 26 */
#define LED_L6_PORT                                                      (GPIOB)
#define LED_L6_PIN                                              (DL_GPIO_PIN_30)
#define LED_L6_IOMUX                                             (IOMUX_PINCM67)
/* Defines for L7: GPIOC.6 with pinCMx 84 on package pin 63 */
#define LED_L7_PORT                                                      (GPIOC)
#define LED_L7_PIN                                               (DL_GPIO_PIN_6)
#define LED_L7_IOMUX                                             (IOMUX_PINCM84)
/* Defines for L8: GPIOC.7 with pinCMx 85 on package pin 64 */
#define LED_L8_PORT                                                      (GPIOC)
#define LED_L8_PIN                                               (DL_GPIO_PIN_7)
#define LED_L8_IOMUX                                             (IOMUX_PINCM85)
/* Port definition for Pin Group KEYBOARD */
#define KEYBOARD_PORT                                                    (GPIOB)

/* Defines for H1: GPIOB.6 with pinCMx 23 on package pin 30 */
#define KEYBOARD_H1_PIN                                          (DL_GPIO_PIN_6)
#define KEYBOARD_H1_IOMUX                                        (IOMUX_PINCM23)
/* Defines for H2: GPIOB.7 with pinCMx 24 on package pin 31 */
#define KEYBOARD_H2_PIN                                          (DL_GPIO_PIN_7)
#define KEYBOARD_H2_IOMUX                                        (IOMUX_PINCM24)
/* Defines for H3: GPIOB.8 with pinCMx 25 on package pin 32 */
#define KEYBOARD_H3_PIN                                          (DL_GPIO_PIN_8)
#define KEYBOARD_H3_IOMUX                                        (IOMUX_PINCM25)
/* Defines for H4: GPIOB.9 with pinCMx 26 on package pin 33 */
#define KEYBOARD_H4_PIN                                          (DL_GPIO_PIN_9)
#define KEYBOARD_H4_IOMUX                                        (IOMUX_PINCM26)
/* Defines for V1: GPIOB.20 with pinCMx 48 on package pin 67 */
#define KEYBOARD_V1_IIDX                                    (DL_GPIO_IIDX_DIO20)
#define KEYBOARD_V1_PIN                                         (DL_GPIO_PIN_20)
#define KEYBOARD_V1_IOMUX                                        (IOMUX_PINCM48)
/* Defines for V2: GPIOB.24 with pinCMx 52 on package pin 71 */
#define KEYBOARD_V2_IIDX                                    (DL_GPIO_IIDX_DIO24)
#define KEYBOARD_V2_PIN                                         (DL_GPIO_PIN_24)
#define KEYBOARD_V2_IOMUX                                        (IOMUX_PINCM52)
/* Defines for V3: GPIOB.25 with pinCMx 56 on package pin 75 */
#define KEYBOARD_V3_IIDX                                    (DL_GPIO_IIDX_DIO25)
#define KEYBOARD_V3_PIN                                         (DL_GPIO_PIN_25)
#define KEYBOARD_V3_IOMUX                                        (IOMUX_PINCM56)
/* Defines for V4: GPIOB.27 with pinCMx 58 on package pin 77 */
#define KEYBOARD_V4_IIDX                                    (DL_GPIO_IIDX_DIO27)
#define KEYBOARD_V4_PIN                                         (DL_GPIO_PIN_27)
#define KEYBOARD_V4_IOMUX                                        (IOMUX_PINCM58)
/* Defines for SW1: GPIOB.0 with pinCMx 12 on package pin 15 */
#define SWITCH_SW1_PORT                                                  (GPIOB)
#define SWITCH_SW1_PIN                                           (DL_GPIO_PIN_0)
#define SWITCH_SW1_IOMUX                                         (IOMUX_PINCM12)
/* Defines for SW2: GPIOA.4 with pinCMx 9 on package pin 12 */
#define SWITCH_SW2_PORT                                                  (GPIOA)
#define SWITCH_SW2_PIN                                           (DL_GPIO_PIN_4)
#define SWITCH_SW2_IOMUX                                          (IOMUX_PINCM9)
/* Defines for SW3: GPIOA.3 with pinCMx 8 on package pin 11 */
#define SWITCH_SW3_PORT                                                  (GPIOA)
#define SWITCH_SW3_PIN                                           (DL_GPIO_PIN_3)
#define SWITCH_SW3_IOMUX                                          (IOMUX_PINCM8)
/* Defines for SW4: GPIOA.2 with pinCMx 7 on package pin 10 */
#define SWITCH_SW4_PORT                                                  (GPIOA)
#define SWITCH_SW4_PIN                                           (DL_GPIO_PIN_2)
#define SWITCH_SW4_IOMUX                                          (IOMUX_PINCM7)
/* Defines for SW5: GPIOA.31 with pinCMx 6 on package pin 7 */
#define SWITCH_SW5_PORT                                                  (GPIOA)
#define SWITCH_SW5_PIN                                          (DL_GPIO_PIN_31)
#define SWITCH_SW5_IOMUX                                          (IOMUX_PINCM6)
/* Defines for SW6: GPIOA.30 with pinCMx 5 on package pin 5 */
#define SWITCH_SW6_PORT                                                  (GPIOA)
#define SWITCH_SW6_PIN                                          (DL_GPIO_PIN_30)
#define SWITCH_SW6_IOMUX                                          (IOMUX_PINCM5)
/* Defines for SW7: GPIOA.29 with pinCMx 4 on package pin 4 */
#define SWITCH_SW7_PORT                                                  (GPIOA)
#define SWITCH_SW7_PIN                                          (DL_GPIO_PIN_29)
#define SWITCH_SW7_IOMUX                                          (IOMUX_PINCM4)
/* Defines for SW8: GPIOA.28 with pinCMx 3 on package pin 3 */
#define SWITCH_SW8_PORT                                                  (GPIOA)
#define SWITCH_SW8_PIN                                          (DL_GPIO_PIN_28)
#define SWITCH_SW8_IOMUX                                          (IOMUX_PINCM3)
/* Defines for RES: GPIOB.23 with pinCMx 51 on package pin 70 */
#define OLED_RES_PORT                                                    (GPIOB)
#define OLED_RES_PIN                                            (DL_GPIO_PIN_23)
#define OLED_RES_IOMUX                                           (IOMUX_PINCM51)
/* Defines for DC: GPIOC.8 with pinCMx 86 on package pin 65 */
#define OLED_DC_PORT                                                     (GPIOC)
#define OLED_DC_PIN                                              (DL_GPIO_PIN_8)
#define OLED_DC_IOMUX                                            (IOMUX_PINCM86)
/* Defines for CS: GPIOC.9 with pinCMx 87 on package pin 66 */
#define OLED_CS_PORT                                                     (GPIOC)
#define OLED_CS_PIN                                              (DL_GPIO_PIN_9)
#define OLED_CS_IOMUX                                            (IOMUX_PINCM87)



/* Defines for DAC12 */
#define DAC12_IRQHandler                                         DAC0_IRQHandler
#define DAC12_INT_IRQN                                           (DAC0_INT_IRQn)
#define GPIO_DAC12_OUT_PORT                                                GPIOA
#define GPIO_DAC12_OUT_PIN                                        DL_GPIO_PIN_15
#define GPIO_DAC12_IOMUX_OUT                                     (IOMUX_PINCM37)
#define GPIO_DAC12_IOMUX_OUT_FUNC                   IOMUX_PINCM37_PF_UNCONNECTED


/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_BUZZ_PWM_init(void);
void SYSCFG_DL_BASIC_TIM_init(void);
void SYSCFG_DL_WATCH_TIM_init(void);
void SYSCFG_DL_ANIME_TIM_init(void);
void SYSCFG_DL_RING_TIM_init(void);
void SYSCFG_DL_DA_TIM_init(void);
void SYSCFG_DL_SPI_0_init(void);

void SYSCFG_DL_DAC12_init(void);

bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
