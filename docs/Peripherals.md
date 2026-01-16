# 外设驱动 - LED、键盘、延迟

> **严格遵守工程实际代码编写**。【占位】表示未实现，【待定】表示需确认。

---

## LED 模块 (LED.h/c)

### 硬件映射

```c
typedef struct {
    GPIO_Regs *port;   // GPIO端口
    uint32_t pin;      // 引脚号
} LED_Mapping_t;

extern const LED_Mapping_t LED_Map[8];  // LED映射表
```

| LED编号 | 端口 | 引脚 |
|--------|------|------|
| L1 | GPIOA | 14 |
| L2 | GPIOA | 17 |
| L3 | GPIOB | 26 |
| L4 | GPIOB | 28 |
| L5 | GPIOB | 29 |
| L6 | GPIOB | 30 |
| L7 | GPIOC | 6 |
| L8 | GPIOC | 7 |

### API 函数

#### `void LED_On(uint8_t led_index)`

点亮LED (0-7)

#### `void LED_Off(uint8_t led_index)`

熄灭LED (0-7)

#### `void LED_Toggle(uint8_t led_index)`

切换LED状态

**应用**: 在 BASIC_TIM_IRQHandler 中用于闪烁指示灯
```c
void BASIC_TIM_INST_IRQHandler(void) {
    BasicClock_Update(&(clock.basic_clock));
    LED_Toggle(0);  // 每秒闪烁L1
}
```

#### `void LED_OffAll(void)`

关闭所有LED

**应用**: SYS_Init() 中调用

#### `void LED_Run(void)`

流水灯效果

**状态**: 【占位】 实现待定

#### `void LED_Bright(int led_index, int duty)`

PWM调光，duty (0-100)

**状态**: 【占位】

#### `void LED_Breath(int n_200ms)`

所有LED呼吸效果

**状态**: 【占位】

#### `void LED_Breath2(int n_200ms)`

LED流水呼吸效果

**状态**: 【占位】

---

## 键盘模块 (keyboard.h/c)

### 硬件配置

#### 行选择 (H1-H4)

| 引脚 | GPIO | 功能 |
|------|------|------|
| H1 | GPIOB.6 | 行0 |
| H2 | GPIOB.7 | 行1 |
| H3 | GPIOB.8 | 行2 |
| H4 | GPIOB.9 | 行3 |

#### 列输入 (V1-V4)

| 引脚 | GPIO | 功能 |
|------|------|------|
| V1 | GPIOB.20 | 列0 |
| V2 | GPIOB.24 | 列1 |
| V3 | GPIOB.25 | 列2 |
| V4 | GPIOB.27 | 列3 |

#### 用户按键

| 引脚 | GPIO | 功能 |
|------|------|------|
| User | GPIOB.31 | 用户自定义 |

### 数据结构

```c
extern int HPin[4];           // 行引脚数组
extern int VPin[4];           // 列引脚数组
extern char KeyValue[16];     // 按键值表 (4×4)
extern int key_valid;         // 按键有效标志
```

### API 函数

#### `char Scan_Keyboard(void)`

扫描键盘矩阵

**返回**: 0 (无按键) 或按键值 (1-16)

**原理**: 
1. 依次拉低行(H1-H4)
2. 读取列状态(V1-V4)
3. 返回对应的KeyValue

#### `char Get_Key(int row, int col)`

根据行列位置获取按键值

**返回**: KeyValue[row*4+col]

#### `int Get_Columns(void)`

拉低当前行后读取列状态

**返回**: 列状态位掩码

#### `int Read_Column(int col)`

读取指定列状态

**返回**: 0/1

#### `void Lower_Row(int row)`

拉低指定行

#### `void Lower_All_Rows(void)`

拉低所有行

#### `void Restore_Rows(void)`

恢复所有行拉高

#### `int UserKey_Valid(void)`

判断User按键是否按下

**返回**: 0/1

#### `int Get_Idx(char key)`

根据按键值获取索引

#### `void Keyboard(void)`

按键处理函数（主循环中调用）

**应用** (main.c):
```c
while (1) {
    Keyboard();                           // 按键轮询
    ThisClock_HandleCurrentMode(&clock);  // 模式处理
}
```

#### `void KeyHandler(char key_value)`

具体的按键处理逻辑

**实现**: 由 ThisClock_HandleKeyForCurrentMode() 负责

### 中断处理

**占位**: GPIO_KeyEvent_IRQHandler() 【待实现】

---

## 延迟模块 (delay.h/c)

### API 函数

#### `void delay_ms(u32 ms)`

毫秒级延迟

**应用示例** (oled.c):
```c
void OLED_spi0_init(void) {
    delay_ms(100);    // 初始化延迟
    OLED_RST_Set();
    delay_ms(100);    // RST脉宽
    OLED_RST_Clr();
    delay_ms(100);    // 复位延迟
    OLED_RST_Set();
}
```

#### `void delay_cycles(u32 cycles)`

CPU周期级延迟

**应用示例** (oled.c):
```c
void OLED_WR_Byte(u8 dat, u8 cmd) {
    delay_cycles(30);        // 写前延迟
    // ... 写入逻辑 ...
    delay_cycles(30);        // 写后延迟
}
```

---

## 中断配置 (main.c/SYS_Init)

```c
void SYS_Init() {
    // 中断使能
    NVIC_EnableIRQ(BASIC_TIM_INST_INT_IRQN);       // 1秒定时器
    DL_Timer_startCounter(BASIC_TIM_INST);
    NVIC_EnableIRQ(WATCH_TIM_INST_INT_IRQN);       // 秒表定时器
    NVIC_EnableIRQ(GPIO_MULTIPLE_GPIOB_INT_IRQN);  // 按键中断
    
    // 初始化外设
    LED_OffAll();      // LED初始化
    OLED_Init();       // OLED初始化
    OLED_Clear();      // 清屏
}
```

### 定时器中断

#### 1秒定时器 (BASIC_TIM_IRQHandler)

```c
void BASIC_TIM_INST_IRQHandler(void) {
    BasicClock_Update(&(clock.basic_clock));  // 更新时钟
    LED_Toggle(0);                             // 指示灯
}
```

#### 秒表定时器 (WATCH_TIM_IRQHandler)

```c
void WATCH_TIM_INST_IRQHandler(void) {
    Watch_Update(&(clock.watch));  // 更新秒表
}
```

### GPIO按键中断

**占位**: 【待实现】 GPIO_KeyEvent_IRQHandler()

---

## 外设初始化顺序 (main.c)

```
main()
 └─ SYS_Init()
     ├─ 中断配置
     │  ├─ NVIC_EnableIRQ(...) ×3
     │  └─ DL_Timer_startCounter(BASIC_TIM_INST)
     │
     ├─ 应用初始化
     │  └─ ThisClock_Init(&clock)
     │
     └─ 外设初始化
        ├─ LED_OffAll()
        ├─ OLED_Init()
        └─ OLED_Clear()
```

---

## 占位 & 待实现

| 项目 | 状态 | 说明 |
|------|------|------|
| LED_Run() | 【占位】 | 流水灯实现 |
| LED_Bright() | 【占位】 | PWM调光 |
| LED_Breath() | 【占位】 | 呼吸灯 |
| LED_Breath2() | 【占位】 | 流水呼吸 |
| GPIO_KeyEvent_IRQHandler() | 【占位】 | 按键中断处理 |
| KeyValue[] 按键映射 | 【待定】 | 需根据实际电路确认 |

