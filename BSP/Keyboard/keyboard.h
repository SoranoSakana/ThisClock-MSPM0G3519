#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "ti_msp_dl_config.h"
#include "LED.h"

/* Port definition for Pin Group KEYUSER */
#define KeyUser_PORT                                                     (GPIOB)
/* Port definition for Pin Group KEYBOARD */
#define Keyboard_PORT                                                    (GPIOB)
/* Defines for User: GPIOB.31 with pinCMx 68 on package pin 27 */
// groups represented: ["KEYBOARD","KEYUSER"]
// pins affected: ["V1","V2","V3","V4","User"]
#define GPIO_MULTIPLE_GPIOB_INT_IRQN                            (GPIOB_INT_IRQn)
#define GPIO_MULTIPLE_GPIOB_INT_IIDX            (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define KeyUser_User_IIDX                                   (DL_GPIO_IIDX_DIO31)
#define KeyUser_User_PIN                                        (DL_GPIO_PIN_31)
#define KeyUser_User_IOMUX                                       (IOMUX_PINCM68)
/* Defines for H1: GPIOB.6 with pinCMx 23 on package pin 30 */
#define Keyboard_H1_PIN                                          (DL_GPIO_PIN_6)
#define Keyboard_H1_IOMUX                                        (IOMUX_PINCM23)
/* Defines for H2: GPIOB.7 with pinCMx 24 on package pin 31 */
#define Keyboard_H2_PIN                                          (DL_GPIO_PIN_7)
#define Keyboard_H2_IOMUX                                        (IOMUX_PINCM24)
/* Defines for H3: GPIOB.8 with pinCMx 25 on package pin 32 */
#define Keyboard_H3_PIN                                          (DL_GPIO_PIN_8)
#define Keyboard_H3_IOMUX                                        (IOMUX_PINCM25)
/* Defines for H4: GPIOB.9 with pinCMx 26 on package pin 33 */
#define Keyboard_H4_PIN                                          (DL_GPIO_PIN_9)
#define Keyboard_H4_IOMUX                                        (IOMUX_PINCM26)
/* Defines for V1: GPIOB.20 with pinCMx 48 on package pin 67 */
#define Keyboard_V1_IIDX                                    (DL_GPIO_IIDX_DIO20)
#define Keyboard_V1_PIN                                         (DL_GPIO_PIN_20)
#define Keyboard_V1_IOMUX                                        (IOMUX_PINCM48)
/* Defines for V2: GPIOB.24 with pinCMx 52 on package pin 71 */
#define Keyboard_V2_IIDX                                    (DL_GPIO_IIDX_DIO24)
#define Keyboard_V2_PIN                                         (DL_GPIO_PIN_24)
#define Keyboard_V2_IOMUX                                        (IOMUX_PINCM52)
/* Defines for V3: GPIOB.25 with pinCMx 56 on package pin 75 */
#define Keyboard_V3_IIDX                                    (DL_GPIO_IIDX_DIO25)
#define Keyboard_V3_PIN                                         (DL_GPIO_PIN_25)
#define Keyboard_V3_IOMUX                                        (IOMUX_PINCM56)
/* Defines for V4: GPIOB.27 with pinCMx 58 on package pin 77 */
#define Keyboard_V4_IIDX                                    (DL_GPIO_IIDX_DIO27)
#define Keyboard_V4_PIN                                         (DL_GPIO_PIN_27)
#define Keyboard_V4_IOMUX                                        (IOMUX_PINCM58)


extern int HPin[4];          
extern int VPin[4];
extern char KeyValue[16];
extern int key_valid;


// 拉低指定行，其他行拉高
void Lower_Row(int row);
// 拉低所有行
void Lower_All_Rows(void);
// 恢复所有行拉高
void Restore_Rows(void);
// 读取拉低的列
int Get_Columns(void);
// 读取指定单列
int Read_Column(int col);
// 获取按键值，未按下返回0
char Get_Key(int row, int col);
// 根据按键值获取键索引
int Get_Idx(char key);
// 键盘扫描函数，返回按下的键值，未按下返回0
char Scan_Keyboard(void);
// 判断是否是UserKey按下
int UserKey_Valid(void);

/***** 使用中断时的处理 *****/

// 按键有效时处理函数
void Keyboard();

// 针对按键有效时的具体操作
void KeyHandler(char key_value);

//   中断矩阵键盘使用说明：
//   1.在main.c中包含 keyboard.h 与 keyboard.c
//   2.配置好矩阵键盘使用的八个GPIO口（输入/出、上拉、启用中断、下降沿）
//   3.在main.c的main函数中直接调用函数 KeyBoard() 
//   4.在main.c中main函数下添加函数定义 void KeyHandler(char key_value)，
//     在里面具体编写想要按键按下时对应的操作（就像写中断处理函数一样），其接收的参数是当前按下的按键对应的字符
//   5.最后在main.c中按照下列格式编写按键中断处理函数：


/* 按键中断处理 */
/*

void GROUP1_IRQHandler(void)
{
    // 禁用中断
    DL_GPIO_disableInterrupt(Keyboard_PORT, KeyUser_User_PIN | VPin[0] | VPin[1] | VPin[2] | VPin[3]);

    // 检查触发中断的组
    if (DL_Interrupt_getPendingGroup(DL_INTERRUPT_GROUP_1) != GPIO_MULTIPLE_GPIOB_INT_IIDX)
    
    // 设置按键状态为有效
    key_valid = 1;
}
    
*/



#endif