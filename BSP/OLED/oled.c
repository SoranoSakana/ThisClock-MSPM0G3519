#include "oled.h"

// OLED屏幕缓冲数组：128列 x 8页（8*16=64像素高）
// 每个字节代表8个竖向像素，采用页寻址模式
unsigned char OLED_Buffer[8][128];

// 当前写入位置（用于缓冲同步）
static u8 g_OLED_X = 0;  // 当前列（0-127）
static u8 g_OLED_Y = 0;  // 当前页（0-7）

void OLED_spi0_init(void)
{

	// SPI1_init();
	//	DL_GPIO_initDigitalOutput(GPIO_GRP_0_CS_IOMUX);

	//	DL_GPIO_initDigitalOutput(GPIO_GRP_0_DC_IOMUX);

	//	//	DL_GPIO_initDigitalOutput(GPIO_GRP_0_D0_IOMUX);

	//	//	DL_GPIO_initDigitalOutput(GPIO_GRP_0_D1_IOMUX);

	//	DL_GPIO_initDigitalOutput(GPIO_GRP_0_RES_IOMUX);

	//	DL_GPIO_clearPins(GPIO_GRP_0_PORT, GPIO_GRP_0_CS_PIN |
	//										   GPIO_GRP_0_DC_PIN |
	//										   //		GPIO_GRP_0_D0_PIN |
	//										   //		GPIO_GRP_0_D1_PIN |
	//										   GPIO_GRP_0_RES_PIN);
	//	DL_GPIO_enableOutput(GPIO_GRP_0_PORT, GPIO_GRP_0_CS_PIN |
	//											  GPIO_GRP_0_DC_PIN |
	//											  //		GPIO_GRP_0_D0_PIN |
	//											  //		GPIO_GRP_0_D1_PIN |
	//											  GPIO_GRP_0_RES_PIN);
	delay_ms(100);
	OLED_RST_Set();
	delay_ms(100);
	OLED_RST_Clr();
	delay_ms(100);
	OLED_RST_Set();
}

// 向SSD1306写入一个字节。
// dat:要写入的数据/命令
// cmd:数据/命令标志 0,表示命令;1,表示数据;
void OLED_WR_Byte(u8 dat, u8 cmd)
{
	// 同步写入缓冲数组（仅当写入数据时）
	if(cmd == OLED_DATA && g_OLED_Y < 8 && g_OLED_X < 128) {
		OLED_Buffer[g_OLED_Y][g_OLED_X] = dat;
		// 列递增，如果超过128则自动换页
		g_OLED_X++;
		if(g_OLED_X >= 128) {
			g_OLED_X = 0;
			g_OLED_Y++;
		}
	}
	delay_cycles(30);

	// 实际写入OLED
	u8 i;
	if (cmd)
		OLED_DC_Set();
	else
		OLED_DC_Clr();
	OLED_CS_Clr();
	//	for (i = 0; i < 8; i++)
	//	{
	//		OLED_SCLK_Clr();
	//		if (dat & 0x80)
	//		{
	//			OLED_SDIN_Set();
	//		}
	//		else
	//			OLED_SDIN_Clr();
	//		OLED_SCLK_Set();
	//		dat <<= 1;
	//	}
	DL_SPI_transmitData8(SPI_0_INST, dat);
	delay_cycles(30);
	OLED_CS_Set();
	OLED_DC_Set();
}

void OLED_Set_Pos(unsigned char x, unsigned char y)
{
	// 更新当前写入位置
	g_OLED_X = x;
	g_OLED_Y = y;
	OLED_WR_Byte(0xb0 + y, OLED_CMD);
	OLED_WR_Byte(((x & 0xf0) >> 4) | 0x10, OLED_CMD);
	OLED_WR_Byte((x & 0x0f) | 0x01, OLED_CMD);
}
// 开启OLED显示
void OLED_Display_On(void)
{
	OLED_WR_Byte(0X8D, OLED_CMD); // SET DCDC命令
	OLED_WR_Byte(0X14, OLED_CMD); // DCDC ON
	OLED_WR_Byte(0XAF, OLED_CMD); // DISPLAY ON
}
// 关闭OLED显示
void OLED_Display_Off(void)
{
	OLED_WR_Byte(0X8D, OLED_CMD); // SET DCDC命令
	OLED_WR_Byte(0X10, OLED_CMD); // DCDC OFF
	OLED_WR_Byte(0XAE, OLED_CMD); // DISPLAY OFF
}
// 清屏函数,清完屏,整个屏幕是黑色的!和没点亮一样!!!
void OLED_Clear(void)
{
	u8 i, n;
	// 同时清空缓冲数组
	for(i = 0; i < 8; i++) {
		for(n = 0; n < 128; n++) {
			OLED_Buffer[i][n] = 0x00;
		}
	}
	
	for (i = 0; i < 8; i++)
	{
		OLED_WR_Byte(0xb0 + i, OLED_CMD); // 设置页地址（0~7）
		OLED_WR_Byte(0x02, OLED_CMD);	  // 设置显示位置—列低地址
		OLED_WR_Byte(0x10, OLED_CMD);	  // 设置显示位置—列高地址
		for (n = 0; n < 128; n++)
			OLED_WR_Byte(0, OLED_DATA);
	} // 更新显示
}

// 在指定位置显示一个字符,包括部分字符
// x:0~127
// y:0~63
// mode:0,反白显示;1,正常显示
// size:选择字体 16/12
void OLED_ShowChar(u8 x, u8 y, u8 chr)
{
	unsigned char c = 0, i = 0;
	c = chr - ' '; // 得到偏移后的值
	if (x > Max_Column - 1)
	{
		x = 0;
		y = y + 2;
	}
	if (SIZE == 16)
	{
		OLED_Set_Pos(x, y);
		for (i = 0; i < 8; i++)
			OLED_WR_Byte(F8X16[c * 16 + i], OLED_DATA);
		OLED_Set_Pos(x, y + 1);
		for (i = 0; i < 8; i++)
			OLED_WR_Byte(F8X16[c * 16 + i + 8], OLED_DATA);
	}
	else
	{
		OLED_Set_Pos(x, y + 1);
		for (i = 0; i < 6; i++)
			OLED_WR_Byte(F6x8[c][i], OLED_DATA);
	}
}
// m^n函数
u32 oled_pow(u8 m, u8 n)
{
	u32 result = 1;
	while (n--)
		result *= m;
	return result;
}

// 显示2个数字
// x,y :起点坐标
// len :数字的位数
// size:字体大小
// mode:模式	0,填充模式;1,叠加模式
// num:数值(0~4294967295);
void OLED_ShowNum(u8 x, u8 y, u32 num, u8 len, u8 size2)
{
	u8 t, temp;
	u8 enshow = 0;
	for (t = 0; t < len; t++)
	{
		temp = (num / oled_pow(10, len - t - 1)) % 10;
		if (enshow == 0 && t < (len - 1))
		{
			if (temp == 0)
			{
				OLED_ShowChar(x + (size2 / 2) * t, y, ' ');
				continue;
			}
			else
				enshow = 1;
		}
		OLED_ShowChar(x + (size2 / 2) * t, y, temp + '0');
	}
}

// 显示一个字符号串
void OLED_ShowString(u8 x, u8 y, u8 *chr)
{
	unsigned char j = 0;
	while (chr[j] != '\0')
	{
		OLED_ShowChar(x, y, chr[j]);
		x += 8;
		if (x > 120)
		{
			x = 0;
			y += 2;
		}
		j++;
	}
}

/***********功能描述：显示显示BMP图片128×64起始点坐标(x,y),x的范围0～127，y为页的范围0～7*****************/
void OLED_DrawBMP(unsigned char x0, unsigned char y0, unsigned char x1, unsigned char y1, unsigned char BMP[], u8 invert)
{
	unsigned int j = 0;
	unsigned char x, y;
	unsigned char byte;

	if (y1 % 8 == 0)
		y = y1 / 8;
	else
		y = y1 / 8 + 1;
	for (y = y0; y < y1; y++)
	{
		OLED_Set_Pos(x0, y);
		for (x = x0; x < x1; x++)
		{
			byte = BMP[j++];
			if (invert)
				byte = ~byte;
			OLED_WR_Byte(byte, OLED_DATA);
		}
	}
}

// 初始化SSD1306
void OLED_Init(void)
{
	OLED_spi0_init();
	delay_cycles(8000000);
	OLED_WR_Byte(0xAE, OLED_CMD); //--turn off oled panel
	OLED_WR_Byte(0x02, OLED_CMD); //---set low column address
	OLED_WR_Byte(0x10, OLED_CMD); //---set high column address
	OLED_WR_Byte(0x40, OLED_CMD); //--set start line address  Set Mapping RAM Display Start Line (0x00~0x3F)
	OLED_WR_Byte(0x81, OLED_CMD); //--set contrast control register
	OLED_WR_Byte(0xCF, OLED_CMD); // Set SEG Output Current Brightness
	OLED_WR_Byte(0xA1, OLED_CMD); //--Set SEG/Column Mapping     0xa0左右反置 0xa1正常
	OLED_WR_Byte(0xC8, OLED_CMD); // Set COM/Row Scan Direction   0xc0上下反置 0xc8正常
	OLED_WR_Byte(0xA6, OLED_CMD); //--set normal display
	OLED_WR_Byte(0xA8, OLED_CMD); //--set multiplex ratio(1 to 64)
	OLED_WR_Byte(0x3f, OLED_CMD); //--1/64 duty
	OLED_WR_Byte(0xD3, OLED_CMD); //-set display offset	Shift Mapping RAM Counter (0x00~0x3F)
	OLED_WR_Byte(0x00, OLED_CMD); //-not offset
	OLED_WR_Byte(0xd5, OLED_CMD); //--set display clock divide ratio/oscillator frequency
	OLED_WR_Byte(0x80, OLED_CMD); //--set divide ratio, Set Clock as 100 Frames/Sec
	OLED_WR_Byte(0xD9, OLED_CMD); //--set pre-charge period
	OLED_WR_Byte(0xF1, OLED_CMD); // Set Pre-Charge as 15 Clocks & Discharge as 1 Clock
	OLED_WR_Byte(0xDA, OLED_CMD); //--set com pins hardware configuration
	OLED_WR_Byte(0x12, OLED_CMD);
	OLED_WR_Byte(0xDB, OLED_CMD); //--set vcomh
	OLED_WR_Byte(0x40, OLED_CMD); // Set VCOM Deselect Level
	OLED_WR_Byte(0x20, OLED_CMD); //-Set Page Addressing Mode (0x00/0x01/0x02)
	OLED_WR_Byte(0x02, OLED_CMD); //
	OLED_WR_Byte(0x8D, OLED_CMD); //--set Charge Pump enable/disable
	OLED_WR_Byte(0x14, OLED_CMD); //--set(0x10) disable
	OLED_WR_Byte(0xA4, OLED_CMD); // Disable Entire Display On (0xa4/0xa5)
	OLED_WR_Byte(0xA6, OLED_CMD); // Disable Inverse Display On (0xa6/a7)
	OLED_WR_Byte(0xAF, OLED_CMD); //--turn on oled panel

	OLED_WR_Byte(0xAF, OLED_CMD); /*display ON*/
	OLED_Clear();
	OLED_Display_On();
	OLED_Set_Pos(0, 0);
}

/*======================== 各模式会用到的OLED显示函数 ==========================*/

/* 上滑一张图片，只接受128*64的bmp */
void OLED_RollUpBMP(unsigned char bmp_up[], unsigned char bmp_down[])
{
	u8 roll_page = 0;
	for (roll_page = 1; roll_page <= 8; roll_page++)
	{
		for (int y = 0; y < 8; y++)
		{
			OLED_Set_Pos(0, y);
			for (int x = 0; x < 128; x++)
			{
				if (y + roll_page < 8)
					OLED_WR_Byte(bmp_up[x + 128 * (y + roll_page)], OLED_DATA);
				else
					OLED_WR_Byte(bmp_down[x + 128 * ((y + roll_page) % 8)], OLED_DATA);
			}
		}
		delay_ms(75);
	}
}

/* 下滑一张图片，只接受128*64的bmp */
void OLED_RollDownBMP(unsigned char bmp_up[], unsigned char bmp_down[])
{
	u8 roll_page = 8;
	for (roll_page = 8; roll_page >= 1; roll_page--)
	{
		for (int y = 0; y < 8; y++)
		{
			OLED_Set_Pos(0, y);
			for (int x = 0; x < 128; x++)
			{
				if (y + roll_page - 1 < 8)
					OLED_WR_Byte(bmp_up[x + 128 * (y + roll_page - 1)], OLED_DATA);
				else
					OLED_WR_Byte(bmp_down[x + 128 * ((y + roll_page - 1) % 8)], OLED_DATA);
			}
		}
		delay_ms(75);
	}
}

/* 屏幕部分页上滑，只接受128*64的bmp */
void OLED_RollUpPart(unsigned char bmp_up[], unsigned char bmp_down[], u8 start_page, u8 end_page, u8 start_x, u8 end_x)
{
	// 超限检查
	if(start_page >= end_page || start_x >= end_x)
		return;
	if(start_page < 0 || start_page > 7 || end_page < 1 || end_page > 8)
		return;
	if(start_x < 0 || start_x > 127 || end_x < 1 || end_x > 128)
		return;


	u8 roll_page = 0;
	for (roll_page = 1; roll_page <= (end_page - start_page); roll_page++)
	{
		for (int y = start_page; y < end_page; y++)
		{
			OLED_Set_Pos(start_x, y);
			for (int x = start_x; x < end_x; x++)
			{
				if (y + roll_page < end_page)
					OLED_WR_Byte(bmp_up[x + 128 * (y + roll_page)], OLED_DATA);
				else
					OLED_WR_Byte(bmp_down[x + 128 * ((y + roll_page) % 8 + start_page)], OLED_DATA);
			}
		}
		delay_ms(75);
	}
}

/* 屏幕部分页下滑，只接受128*64的bmp */
void OLED_RollDownPart(unsigned char bmp_up[], unsigned char bmp_down[], u8 start_page, u8 end_page, u8 start_x, u8 end_x)
{
	// 超限检查
	if(start_page >= end_page || start_x >= end_x)
		return;
	if(start_page < 0 || start_page > 7 || end_page < 1 || end_page > 8)
		return;
	if(start_x < 0 || start_x > 127 || end_x < 1 || end_x > 128)
		return;

	u8 roll_page = 0;
	for(roll_page = 1; roll_page <= (end_page - start_page); roll_page++)
	{
		for (int y = start_page; y < end_page; y++)
		{
			OLED_Set_Pos(start_x, y);
			for (int x = start_x; x < end_x; x++)
			{
				if (y - roll_page < start_page)
					OLED_WR_Byte(bmp_up[x + 128 * ((y - roll_page) + (end_page - start_page))], OLED_DATA);
				else
					OLED_WR_Byte(bmp_down[x + 128 * (y - roll_page)], OLED_DATA);
			}
		}
		delay_ms(75);
	}
}

/* 显示16*32数字函数,x0必须是0和16的倍数且x范围为0~112， y范围为0~4 */
void OLED_Show16x32Char(u8 x0, u8 y0, u8 chr, u8 invert)
{
	// 限位 x0 (u8 无需下界检查)
	if (x0 > 112)
		x0 = 112;
	// 限位 y0
	if (y0 > 4)
		y0 = 4;
	u8 *num_mod = (u8 *)my_F16x32_Char[chr];
	u8 x1 = x0 + W16;
	u8 y1 = y0 + 4;
	u8 num_mod_idx = 0;
	u8 byte;
	for (u8 y = y0; y < y1; y++)
	{
		OLED_Set_Pos(x0, y);
		for (u8 x = x0; x < x1; x++)
		{
			byte = num_mod[num_mod_idx++];
			if (invert)
				byte = ~byte;
			OLED_WR_Byte(byte, OLED_DATA);
		}
	}
}

/* 显示多位16*32数字 */
void OLED_Show16x32Num(u8 x0, u8 y0, u32 num, u8 digit, u8 invert)
{
	u8 t, temp;
	for (t = 0; t < digit; t++)
	{
		temp = (num / oled_pow(10, digit - t - 1)) % 10;
		/* 始终显示每一位（包括前导0） */
		OLED_Show16x32Char(x0 + W16 * t, y0, (u8)temp, invert);
	}
}

/* 显示16*16汉字与数字函数,x0必须是0和16的倍数且x范围为0~112， y范围为0~6 */
void OLED_Show16x16Char(u8 x0, u8 y0, my_F16x16_CharIdx char_idx, u8 invert)
{
	// 限位 x0 (u8 无需下界检查)
	if (x0 > 112)
		x0 = 112;
	// 限位 y0
	if (y0 > 6)
		y0 = 6;
	u8 *num_mod = (u8 *)my_F16x16_Char[char_idx];
	u8 x1 = x0 + W16;
	u8 y1 = y0 + 2;
	u8 num_mod_idx = 0;
	u8 byte;
	for (u8 y = y0; y < y1; y++)
	{
		OLED_Set_Pos(x0, y);
		for (u8 x = x0; x < x1; x++)
		{
			byte = num_mod[num_mod_idx++];
			if (invert)
				byte = ~byte;
			OLED_WR_Byte(byte, OLED_DATA);
		}
	}
}

/* 显示多位16*16数字 */
void OLED_Show16x16Num(u8 x0, u8 y0, u32 num, u8 digit, u8 invert)
{
	// 限位 x0 (u8 无需下界检查)
	if (x0 > 112)
		x0 = 112;
	// 限位 y0
	if (y0 > 6)
		y0 = 6;
	// 超出显示宽度的位数直接截断为能容纳的最大位数
	{
		u8 max_digits = (Max_Column - x0) / W16;
		if (digit > max_digits)
			digit = max_digits;
	}

	u8 t, temp;
	u8 enshow = 0;
	u8 fill_byte = invert ? 0xFF : 0x00;
	for (t = 0; t < digit; t++)
	{
		temp = (num / oled_pow(10, digit - t - 1)) % 10;
		if (enshow == 0 && t < (digit - 1))
		{
			if (temp == 0)
			{
				// 前导0 -> 清空或填充对应16x16区域（对每页一次性写入 W16 个字节）
				for (u8 py = y0; py < y0 + 2; py++)
				{
					OLED_Set_Pos(x0 + W16 * t, py);
					for (u8 i = 0; i < W16; i++)
						OLED_WR_Byte(fill_byte, OLED_DATA);
				}
				continue;
			}
			else
				enshow = 1;
		}
		// 显示数字
		OLED_Show16x16Char(x0 + W16 * t, y0, (my_F16x16_CharIdx)temp, invert);
	}
}

/* 显示8*16数字函数,x0必须是0和16的倍数且x范围为0~120， y范围为0~6 */
void OLED_Show8x16Char(u8 x0, u8 y0, u8 chr, u8 invert)
{
	// 限位 x0 (u8 无需下界检查)
	if (x0 > 120)
		x0 = 120;
	// 限位 y0
	if (y0 > 6)
		y0 = 6;
	u8 *num_mod = (u8 *)my_F8x16_Char[chr];
	u8 x1 = x0 + W8;
	u8 y1 = y0 + 2;
	u8 num_mod_idx = 0;
	u8 byte;
	for (u8 y = y0; y < y1; y++)
	{
		OLED_Set_Pos(x0, y);
		for (u8 x = x0; x < x1; x++)
		{
			byte = num_mod[num_mod_idx++];
			if (invert)
				byte = ~byte;
			OLED_WR_Byte(byte, OLED_DATA);
		}
	}
}

/* 显示多位8*16数字 */
void OLED_Show8x16Num(u8 x0, u8 y0, u32 num, u8 digit, u8 invert)
{
	u8 t, temp;
	for (t = 0; t < digit; t++)
	{
		temp = (num / oled_pow(10, digit - t - 1)) % 10;
		/* 始终显示每一位（包括前导0） */
		OLED_Show8x16Char(x0 + W8 * t, y0, (u8)temp, invert);
	}
}

/* 显示32*32数字或字符函数,x0必须是0和16的倍数且x范围为0~96， y范围为0~4 */
void OLED_Show32x32Char(u8 x0, u8 y0, my_F32x32_CharIdx char_idx, u8 invert)
{
	// 限位 x0 (u8 无需下界检查)
	if (x0 > 96)
		x0 = 96;
	// 限位 y0
	if (y0 > 4)
		y0 = 4;
	u8 *num_mod = (u8 *)my_F32x32_Char[char_idx];
	u8 x1 = x0 + W32;
	u8 y1 = y0 + 4;
	u8 num_mod_idx = 0;
	u8 byte;
	for (u8 y = y0; y < y1; y++)
	{
		OLED_Set_Pos(x0, y);
		for (u8 x = x0; x < x1; x++)
		{
			byte = num_mod[num_mod_idx++];
			if (invert)
				byte = ~byte;
			OLED_WR_Byte(byte, OLED_DATA);
		}
	}
}

/* 显示多位数字并反白当前编辑位 - 16x32字体 */
void OLED_ShowEdit16x32Num(u8 x0, u8 y0, u32 num, u8 digit, u8 current_digit)
{
    u8 t, temp;
    for (t = 0; t < digit; t++)
    {
        temp = (num / oled_pow(10, digit - t - 1)) % 10;
        // 当前编辑位反色显示，非编辑位正常显示
        INVERT_MODE eninvert = (t == current_digit) ? INVERT_YES : INVERT_NO;
        OLED_Show16x32Char(x0 + W16 * t, y0, (u8)temp, eninvert);
    }
}

/* 显示多位数字并反白当前编辑位 - 16x16字体 */
void OLED_ShowEdit16x16Num(u8 x0, u8 y0, u32 num, u8 digit, u8 current_digit)
{
    // 限位 x0 (u8 无需下界检查)
    if (x0 > 112)
        x0 = 112;
    // 限位 y0
    if (y0 > 6)
        y0 = 6;
    // 超出显示宽度的位数直接截断为能容纳的最大位数
    {
        u8 max_digits = (Max_Column - x0) / W16;
        if (digit > max_digits)
            digit = max_digits;
    }

    u8 t, temp;
    u8 enshow = 0;
    u8 fill_byte_normal = 0x00;
    u8 fill_byte_invert = 0xFF;
    
    for (t = 0; t < digit; t++)
    {
        temp = (num / oled_pow(10, digit - t - 1)) % 10;
        if (enshow == 0 && t < (digit - 1))
        {
            if (temp == 0)
            {
                // 前导0 -> 清空或填充对应16x16区域（对每页一次性写入 W16 个字节）
                INVERT_MODE eninvert = (t == current_digit) ? INVERT_YES : INVERT_NO;
                u8 fill_byte = eninvert ? fill_byte_invert : fill_byte_normal;
                
                for (u8 py = y0; py < y0 + 2; py++)
                {
                    OLED_Set_Pos(x0 + W16 * t, py);
                    for (u8 i = 0; i < W16; i++)
                        OLED_WR_Byte(fill_byte, OLED_DATA);
                }
                continue;
            }
            else
                enshow = 1;
        }
        // 显示数字，当前编辑位反色显示
        INVERT_MODE eninvert = (t == current_digit) ? INVERT_YES : INVERT_NO;
        OLED_Show16x16Char(x0 + W16 * t, y0, (my_F16x16_CharIdx)temp, eninvert);
    }
}

/* 显示多位数字并反白当前编辑位 - 8x16字体 */
void OLED_ShowEdit8x16Num(u8 x0, u8 y0, u32 num, u8 digit, u8 current_digit)
{
    u8 t, temp;
    for (t = 0; t < digit; t++)
    {
        temp = (num / oled_pow(10, digit - t - 1)) % 10;
        // 当前编辑位反色显示，非编辑位正常显示
        INVERT_MODE eninvert = (t == current_digit) ? INVERT_YES : INVERT_NO;
        OLED_Show8x16Char(x0 + W8 * t, y0, (u8)temp, eninvert);
    }
}

/* ============================= OLED缓冲读写接口 ============================= */

// 获取缓冲中指定位置的字节
u8 OLED_ReadBuffer(u8 page, u8 col)
{
	if(page >= 8 || col >= 128)
		return 0;
	return OLED_Buffer[page][col];
}

// 直接写入缓冲（不更新硬件）
void OLED_WriteBuffer(u8 page, u8 col, u8 dat)
{
	if(page >= 8 || col >= 128)
		return;
	OLED_Buffer[page][col] = dat;
}

// 获取整个缓冲的指针（用于批量读取）
unsigned char* OLED_GetBuffer(void)
{
	return (unsigned char*)OLED_Buffer;
}