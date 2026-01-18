#ifndef OLED_H
#define OLED_H

#define OLED_CMD 0  // 写命令
#define OLED_DATA 1 // 写数据
#define OLED_MODE 0

#include "bsp.h"
#include "ti_msp_dl_config.h"
#include "oled_font.h"
#include "oled_bmp.h"


//-----------------OLED端口定义----------------
// 要是SPI名字设的不一样在这改下就行,例如下面这样

///* Port definition for Pin Group GPIO_GRP_0 */
//#define GPIO_GRP_0_PORT (GPIOB)

//#define GPIO_GRP_0_CS_PIN (DL_GPIO_PIN_6)
//#define GPIO_GRP_0_CS_IOMUX (IOMUX_PINCM23)

//#define GPIO_GRP_0_DC_PIN (DL_GPIO_PIN_7)
//#define GPIO_GRP_0_DC_IOMUX (IOMUX_PINCM24)

//#define GPIO_GRP_0_RES_PIN (DL_GPIO_PIN_1)
//#define GPIO_GRP_0_RES_IOMUX (IOMUX_PINCM13)

///* Defines for D0: GPIOB.9 with pinCMx 26 on package pin 23 */
//#define GPIO_GRP_0_D0_PIN (DL_GPIO_PIN_9)
//#define GPIO_GRP_0_D0_IOMUX (IOMUX_PINCM26)
///* Defines for D1: GPIOB.8 with pinCMx 25 on package pin 22 */
//#define GPIO_GRP_0_D1_PIN (DL_GPIO_PIN_8)
//#define GPIO_GRP_0_D1_IOMUX (IOMUX_PINCM25)

#define OLED_CS_Clr() DL_GPIO_clearPins(OLED_CS_PORT, OLED_CS_PIN)
#define OLED_CS_Set() DL_GPIO_setPins(OLED_CS_PORT, OLED_CS_PIN)

#define OLED_RST_Clr() DL_GPIO_clearPins(OLED_RES_PORT, OLED_RES_PIN)
#define OLED_RST_Set() DL_GPIO_setPins(OLED_RES_PORT, OLED_RES_PIN)

#define OLED_DC_Clr() DL_GPIO_clearPins(OLED_DC_PORT, OLED_DC_PIN)
#define OLED_DC_Set() DL_GPIO_setPins(OLED_DC_PORT, OLED_DC_PIN)

//#define OLED_SCLK_Clr() DL_GPIO_clearPins(GPIOB, GPIO_GRP_0_D0_PIN)
//#define OLED_SCLK_Set() DL_GPIO_setPins(GPIOB, GPIO_GRP_0_D0_PIN)

//#define OLED_SDIN_Clr() DL_GPIO_clearPins(GPIOB, GPIO_GRP_0_D1_PIN)
//#define OLED_SDIN_Set() DL_GPIO_setPins(GPIOB, GPIO_GRP_0_D1_PIN)
// OLED模式设置
// 0:4线串行模式
// 1:并行8080模式

#define SIZE 16
#define XLevelL 0x02
#define XLevelH 0x10
#define Max_Column 128
#define Max_Row 64
#define Brightness 0xFF
#define X_WIDTH 128
#define Y_WIDTH 64

typedef enum{
    INVERT_NO = 0,
    INVERT_YES = 1
}INVERT_MODE;

// OLED屏幕缓冲数组：128列 x 8页，保存当前屏幕显示内容
// 每个字节代表8个竖向像素，采用页寻址模式
extern unsigned char OLED_Buffer[8][128];

// OLED控制用函数
void OLED_spi0_init(void);
void OLED_WR_Byte(u8 dat, u8 cmd);
void OLED_Display_On(void);
void OLED_Display_Off(void);
void OLED_Init(void);
void OLED_Clear(void);
void OLED_DrawPoint(u8 x, u8 y, u8 t);
void OLED_Fill(u8 x1, u8 y1, u8 x2, u8 y2, u8 dot);
void OLED_ShowChar(u8 x, u8 y, u8 chr);
void OLED_ShowNum(u8 x, u8 y, u32 num, u8 len, u8 size2);
void OLED_ShowString(u8 x, u8 y, u8 *p);
void OLED_Set_Pos(unsigned char x, unsigned char y);
void OLED_DrawBMP(unsigned char x0, unsigned char y0, unsigned char x1, unsigned char y1, unsigned char BMP[], u8 invert);

// m^n函数
u32 oled_pow(u8 m, u8 n);


/* 选择模式界面用到的显示函数 */
void OLED_RollUpBMP(unsigned char bmp_up[], unsigned char bmp_down[]);
void OLED_RollDownBMP(unsigned char bmp_up[], unsigned char bmp_down[]);

/* 屏幕部分页上滑，只接受128*64的bmp */
void OLED_RollUpPart(unsigned char bmp_up[], unsigned char bmp_down[], u8 start_page, u8 end_page, u8 start_x, u8 end_x);

/* 屏幕部分页下滑，只接受128*64的bmp */
void OLED_RollDownPart(unsigned char bmp_up[], unsigned char bmp_down[], u8 start_page, u8 end_page, u8 start_x, u8 end_x);

/* 显示16*32数字或字符函数,x0必须是0和16的倍数且x范围为0~112， y范围为0~4 */
void OLED_Show16x32Char(u8 x0, u8 y0, u8 chr, u8 invert);

/* 显示多位16*32数字 */
void OLED_Show16x32Num(u8 x0, u8 y0, u32 num, u8 digit, u8 invert);

/* 显示16*16汉字与数字函数,x0必须是0和16的倍数且x范围为0~112， y范围为0~6 */
void OLED_Show16x16Char(u8 x0, u8 y0, my_F16x16_CharIdx char_idx, u8 invert);

/* 显示多位16*16数字 */
void OLED_Show16x16Num(u8 x0, u8 y0, u32 num, u8 digit, u8 invert);

/* 显示8*16数字或字符函数,x0必须是0和16的倍数且x范围为0~120， y范围为0~6 */
void OLED_Show8x16Char(u8 x0, u8 y0, u8 chr, u8 invert);

/* 显示多位8*16数字 */
void OLED_Show8x16Num(u8 x0, u8 y0, u32 num, u8 digit, u8 invert);

/* 显示32*32数字或字符函数,x0必须是0和16的倍数且x范围为0~96， y范围为0~4 */
void OLED_Show32x32Char(u8 x0, u8 y0, my_F32x32_CharIdx char_idx, u8 invert);

/* 显示多位数字并反白当前编辑位 - 16x32字体 */
void OLED_ShowEdit16x32Num(u8 x0, u8 y0, u32 num, u8 digit, u8 current_digit);

/* 显示多位数字并反白当前编辑位 - 16x16字体 */
void OLED_ShowEdit16x16Num(u8 x0, u8 y0, u32 num, u8 digit, u8 current_digit);

/* 显示多位数字并反白当前编辑位 - 8x16字体 */
void OLED_ShowEdit8x16Num(u8 x0, u8 y0, u32 num, u8 digit, u8 current_digit);

// OLED缓冲读写接口
// 获取缓冲中指定位置的字节
u8 OLED_ReadBuffer(u8 page, u8 col);
// 直接写入缓冲（不更新硬件）
void OLED_WriteBuffer(u8 page, u8 col, u8 dat);
// 获取整个缓冲的指针
unsigned char* OLED_GetBuffer(void);


#endif