# OLED 显示驱动 - 硬件文档

> **严格遵守工程实际代码编写**。【占位】表示未实现，【待定】表示需要确认。

---

## 硬件配置

### 屏幕规格

| 参数 | 值 |
|------|-----|
| 芯片 | SSD1306 |
| 接口 | SPI (4线) |
| 分辨率 | 128×64 像素 |
| 寻址模式 | 页模式 (8页×128列) |
| 显示模式 | 灰度反色 |

### GPIO 信号定义 (oled.h)

```c
#define OLED_CS_Clr()  DL_GPIO_clearPins(OLED_CS_PORT, OLED_CS_PIN)
#define OLED_CS_Set()  DL_GPIO_setPins(OLED_CS_PORT, OLED_CS_PIN)
#define OLED_RST_Clr() DL_GPIO_clearPins(OLED_RES_PORT, OLED_RES_PIN)
#define OLED_RST_Set() DL_GPIO_setPins(OLED_RES_PORT, OLED_RES_PIN)
#define OLED_DC_Clr()  DL_GPIO_clearPins(OLED_DC_PORT, OLED_DC_PIN)
#define OLED_DC_Set()  DL_GPIO_setPins(OLED_DC_PORT, OLED_DC_PIN)
```

| 信号 | 功能 |
|------|------|
| CS | 片选（低有效） |
| RST | 复位（低有效） |
| DC | 数据/命令选择（高=数据，低=命令） |
| SCLK | SPI时钟 |
| SDIN | SPI数据 |

### 屏幕尺寸常数 (oled.h)

```c
#define Max_Column 128   // 宽度(列)
#define Max_Row 64       // 高度(行)
#define X_WIDTH 128      
#define Y_WIDTH 64       
#define Brightness 0xFF  // 默认亮度
```

---

## 缓冲机制

### 缓冲数组 (oled.c)

```c
// OLED屏幕缓冲数组：128列 × 8页（8×16=64像素高）
// 每个字节代表8个竖向像素，采用页寻址模式
unsigned char OLED_Buffer[8][128];

// 当前写入位置（用于缓冲同步）
static u8 g_OLED_X = 0;  // 当前列（0-127）
static u8 g_OLED_Y = 0;  // 当前页（0-7）
```

| 维度 | 大小 | 说明 |
|------|-----|------|
| 页 | 8 | Y轴分为8页，每页8行像素 |
| 列 | 128 | X轴128列 |
| 总大小 | 1024字节 | 8×128 |

### 缓冲同步原理 (oled.c)

```c
void OLED_WR_Byte(u8 dat, u8 cmd) {
    // 步骤1: 缓冲同步（仅当cmd==OLED_DATA时）
    if(cmd == OLED_DATA && g_OLED_Y < 8 && g_OLED_X < 128) {
        OLED_Buffer[g_OLED_Y][g_OLED_X] = dat;
        g_OLED_X++;
        if(g_OLED_X >= 128) {
            g_OLED_X = 0;
            g_OLED_Y++;
        }
    }
    
    // 步骤2: 向硬件发送
    delay_cycles(30);
    if (cmd) OLED_DC_Set(); else OLED_DC_Clr();
    OLED_CS_Clr();
    DL_SPI_transmitData8(SPI_0_INST, dat);
    delay_cycles(30);
    OLED_CS_Set();
    OLED_DC_Set();
}

void OLED_Set_Pos(unsigned char x, unsigned char y) {
    // 更新写入位置
    g_OLED_X = x;
    g_OLED_Y = y;
    // 发送硬件寻址命令
    OLED_WR_Byte(0xb0 + y, OLED_CMD);
    OLED_WR_Byte(((x & 0xf0) >> 4) | 0x10, OLED_CMD);
    OLED_WR_Byte((x & 0x0f) | 0x01, OLED_CMD);
}
```

**关键**: 缓冲与硬件通过两个基础函数自动同步，高层函数无需关心

---

## API 接口

### 初始化 & 控制

#### `void OLED_spi0_init(void)`

初始化SPI和复位OLED硬件（来自oled.c）:
```c
void OLED_spi0_init(void) {
    delay_ms(100);
    OLED_RST_Set();     // 拉高
    delay_ms(100);
    OLED_RST_Clr();     // 拉低
    delay_ms(100);
    OLED_RST_Set();     // 拉高
}
```

#### `void OLED_Init(void)`

初始化OLED屏幕（SSD1306初始化序列）

**状态**: ✅ 实现（详情见oled.c）

#### `void OLED_Display_On(void)`

启用显示:
```c
OLED_WR_Byte(0X8D, OLED_CMD);  // SET DCDC
OLED_WR_Byte(0X14, OLED_CMD);  // DCDC ON
OLED_WR_Byte(0XAF, OLED_CMD);  // DISPLAY ON
```

#### `void OLED_Display_Off(void)`

关闭显示

#### `void OLED_Clear(void)`

清屏（来自oled.c）:
```c
void OLED_Clear(void) {
    // 步骤1: 清空缓冲
    for(i = 0; i < 8; i++)
        for(n = 0; n < 128; n++)
            OLED_Buffer[i][n] = 0x00;
    
    // 步骤2: 清空硬件（写1024个0x00，自动同步缓冲）
    for (i = 0; i < 8; i++) {
        OLED_WR_Byte(0xb0 + i, OLED_CMD);
        OLED_WR_Byte(0x02, OLED_CMD);
        OLED_WR_Byte(0x10, OLED_CMD);
        for (n = 0; n < 128; n++)
            OLED_WR_Byte(0, OLED_DATA);
    }
}
```

### 位置设置

#### `void OLED_Set_Pos(unsigned char x, unsigned char y)`

设置显示位置（页寻址）

- `x`: 列地址 (0-127)
- `y`: 页地址 (0-7，每页8行)

### 绘制函数

| 函数名 | 参数 | 说明 |
|--------|------|------|
| `OLED_DrawPoint(x, y, t)` | x(0-127), y(0-63), t(0/1) | 绘制单点 |
| `OLED_Fill(x1, y1, x2, y2, dot)` | 坐标, dot(0x00/0xFF) | 填充矩形 |
| `OLED_DrawBMP(x0, y0, x1, y1, BMP[], invert)` | 坐标, BMP数据, invert(YES/NO) | 显示位图 |

**实现状态**: ✅ 基础函数实现，参考oled.c源代码

### 字符显示

#### `void OLED_ShowChar(u8 x, u8 y, u8 chr)`

显示8×16字符（来自oled.c）:
```c
// 使用字体库 F8X16 显示字符
// 分两行显示（每行8像素）
```

#### `void OLED_ShowNum(u8 x, u8 y, u32 num, u8 len, u8 size2)`

显示多位数字

- `len`: 数字位数
- `size2`: 字体尺寸标记

#### `void OLED_ShowString(u8 x, u8 y, u8 *p)`

显示字符串

### 大号字符显示

#### `void OLED_Show16x32Char(u8 x0, u8 y0, u8 chr, u8 invert)`

显示16×32大号字符

- `x0`: 必须是16的倍数，0-112
- `y0`: 页地址 0-4
- `invert`: 反色模式

#### `void OLED_Show16x32Num(u8 x0, u8 y0, u32 num, u8 digit, u8 invert)`

显示16×32大号数字

### 汉字显示

#### `void OLED_Show16x16Char(u8 x0, u8 y0, my_F16x16_CharIdx char_idx, u8 invert)`

显示16×16汉字

- `x0`: 必须是16的倍数，0-112
- `y0`: 页地址 0-6

### 动画函数

#### `void OLED_RollUpBMP(unsigned char bmp_up[], unsigned char bmp_down[])`

向上翻页动画

**应用**: ThisClock.c 中向下切换模式时使用

#### `void OLED_RollDownBMP(unsigned char bmp_up[], unsigned char bmp_down[])`

向下翻页动画

**应用**: ThisClock.c 中向上切换模式时使用

---

## 常量定义 (oled.h)

```c
#define OLED_CMD 0   // 写命令
#define OLED_DATA 1  // 写数据

typedef enum {
    INVERT_NO  = 0,  // 正常显示
    INVERT_YES = 1   // 反色显示
} INVERT_MODE;
```

---

## 初始化流程 (main.c)

```c
void SYS_Init() {
    // ...
    OLED_Init();   // 初始化屏幕
    OLED_Clear();  // 清屏
    // 现在可以显示内容
}
```

---

## 使用示例

### 清屏并显示文本

```c
OLED_Clear();
OLED_Set_Pos(0, 0);
OLED_ShowChar(0, 0, 'H');
OLED_ShowChar(8, 0, 'i');
```

### 显示大号数字

```c
OLED_Show16x32Num(0, 0, 12, 2, INVERT_NO);  // 显示"12"
```

### 显示位图

```c
OLED_DrawBMP(0, 0, 128, 8, mode_icon_data, INVERT_NO);
```

---

## 占位 & 待实现

| 项目 | 状态 |
|------|------|
| OLED_ReadBuffer() | 【占位】 |
| OLED_WriteBuffer() | 【占位】 |
| OLED_GetBuffer() | 【占位】 |
| 完整字体库 | 【待定】 |

