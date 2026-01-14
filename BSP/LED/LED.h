#ifndef LED_H
#define LED_H

#include "ti_msp_dl_config.h"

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


/*--- 1. 定义LED物理连接映射表 ---*/
typedef struct {
    GPIO_Regs *port;  // GPIO端口
    uint32_t pin;      // 引脚号
} LED_Mapping_t;

extern const LED_Mapping_t LED_Map[8];

/*--- 2. LED控制函数 ---*/
// 点亮单个LED
void LED_On(uint8_t led_index);
// 熄灭单个LED  
void LED_Off(uint8_t led_index);
// 切换单个LED状态
void LED_Toggle(uint8_t led_index);
// 熄灭所有LED
void LED_OffAll(void);
// 正反流水函数
void LED_Run(void);
// LED PWM调光函数
void LED_Bright(int led_index, int duty);
// 八灯呼吸
void LED_Breath(int n_200ms);
// 八灯流水呼吸
void LED_Breath2(int n_200ms);
#endif /* LED_H */