# ThisClock 应用层 - 完整架构

> 基于实际工程代码，用树状结构清晰展示数据、接口、流程

---

## � 目录

- [📊 数据结构树](#-数据结构树)
  - [ThisClock 完整层级](#thisclock-完整层级)
  - [模式枚举](#模式枚举-clock_mode)
- [🔌 API 接口树](#-api-接口树)
  - [初始化接口](#初始化接口)
  - [主控制接口](#主控制接口)
- [⚙️ 运行流程树](#️-运行流程树)
  - [主函数 → 系统初始化 → 主循环](#主函数--系统初始化--主循环)
  - [中断驱动树](#中断驱动树)
- [🎯 模式处理树](#-模式处理树)
  - [运行时处理](#运行时处理-modehandler-数组)
  - [按键处理](#按键处理-modetkeyhandler-数组)
- [📁 模块详细结构](#-模块详细结构)
  - [BasicClock 模块](#basicclock-模块-数字钟)
  - [Watch 模块](#watch-模块-秒表)
  - [Calendar 模块](#calendar-模块-日历)
  - [SelectMode 模块](#selectmode-模块-模式选择)
  - [Alarm 模块](#alarm-模块-闹钟-占位)
  - [Setting 模块](#setting-模块-设置-占位)
- [模块依赖树](#模块依赖树)
- [🔄 调用关系树](#-调用关系树)
  - [显示更新流程](#显示更新流程)
  - [时间更新流程](#时间更新流程)
  - [秒表计时流程](#秒表计时流程)
- [📋 总体架构概览](#-总体架构概览)
- [💡 关键特性](#-关键特性)
- [📝 快速参考](#-快速参考)
  - [添加新模式的步骤](#添加新模式的步骤)
  - [常见操作](#常见操作)

---

## 📊 数据结构树

### ThisClock 完整层级

```
ThisClock
├─ current_mode : CLOCK_MODE (当前运行模式)
│
├─ select_mode : SelectMode 【占位】
│  └─ 模式选择界面，包含预览模式、图标数据
│
├─ basic_clock : BasicClock (数字钟)
│  ├─ time : Time (时间)
│  │  ├─ hour: 0-23
│  │  ├─ minute: 0-59
│  │  ├─ second: 0-59
│  │  └─ mili_second: 0-999
│  └─ date : Date (日期)
│     ├─ year
│     ├─ month: 1-12
│     ├─ day: 1-31
│     └─ weekday: 1-7
│
├─ watch : Watch (秒表)
│  ├─ time : Time (当前计时)
│  ├─ records[64] : Time (记录数组)
│  ├─ running_state : WATCH_MODE (运行/停止)
│  ├─ interface : WATCH_MODE (计时界面/记录界面)
│  ├─ records_num : u8 (已记录数 0-64)
│  ├─ current_page : u8 (当前页码)
│  ├─ total_pages : u8 (总页数)
│  └─ roll_flag : Watch_RollFlag (翻页动画标志)
│
└─ calendar : Calendar 【占位】
   └─ 日历显示数据
```

### 模式枚举 (CLOCK_MODE)

```
MODE_SELECT   [0] → 模式选择界面
MODE_CLOCK    [1] → 数字钟显示
MODE_WATCH    [2] → 秒表计时
MODE_ALARM    [3] → 闹钟 【占位】
MODE_CALENDAR [4] → 日历显示
MODE_SETTING  [5] → 设置 【占位】
```

---

## 🔌 API 接口树

### 初始化接口

```
ThisClock_Init(clock)
├─ SelectMode_Init() 【占位】
├─ BasicClock_Init(year, month, day, hour, minute, second)
│  └─ 初始值: 2025-12-31 23:59:52
├─ Watch_Init()
└─ Calendar_Init(year, month) 【占位】
```

### 主控制接口

```
ThisClock_HandleCurrentMode(clock)
└─ 执行当前模式的运行时处理 (由主循环周期调用)
   └─ ModeHandler 数组[current_mode]

ThisClock_HandleKeyForCurrentMode(clock, key)
└─ 分发按键事件到当前模式 (由按键中断/轮询触发)
   └─ ModeKeyHandler 数组[current_mode]

ThisClock_PreviewModeSwitch(clock, direction)
├─ SWITCH_DOWN: 向下滚动，显示下一个模式 (带翻页动画)
└─ SWITCH_UP: 向上滚动，显示上一个模式 (带翻页动画)
```

---

## ⚙️ 运行流程树

### 主函数 → 系统初始化 → 主循环

```
main()
├─ SYSCFG_DL_init()
│  └─ 系统时钟配置
│
└─ SYS_Init()
   ├─ 中断配置
   │  ├─ NVIC_EnableIRQ(BASIC_TIM_INST_INT_IRQN) [1秒定时器]
   │  ├─ NVIC_EnableIRQ(WATCH_TIM_INST_INT_IRQN) [秒表定时器]
   │  └─ NVIC_EnableIRQ(GPIO_MULTIPLE_GPIOB_INT_IRQN) [按键中断]
   │
   ├─ 定时器启动
   │  └─ DL_Timer_startCounter(BASIC_TIM_INST)
   │
   ├─ 应用初始化
   │  └─ ThisClock_Init(&clock)
   │
   └─ 外设初始化
      ├─ LED_OffAll()
      ├─ OLED_Init()
      └─ OLED_Clear()

主循环 while(1)
├─ Keyboard()
│  └─ 轮询按键
│     └─ KeyHandler(key) → ThisClock_HandleKeyForCurrentMode()
│
└─ ThisClock_HandleCurrentMode(&clock)
   └─ 执行当前模式的显示/更新
```

### 中断驱动树

```
定时器中断 (异步触发)
│
├─ BASIC_TIM_IRQHandler() [每1秒]
│  ├─ BasicClock_Update(&clock.basic_clock)
│  │  └─ 更新时间 (hour/minute/second)
│  └─ LED_Toggle(0)
│     └─ 闪烁指示灯
│
├─ WATCH_TIM_IRQHandler() [每毫秒]
│  └─ Watch_Update(&clock.watch)
│     └─ 更新秒表计时 (仅当 running_state == WATCH_RUN)
│
└─ GPIO_KeyEvent_IRQHandler() 【待实现】
   └─ 快速按键响应
```

---

## 🎯 模式处理树

### 运行时处理 (ModeHandler 数组)

```
ModeHandler[6] (主循环周期调用)
│
├─ [0] ThisClock_Mode_Select()
│  └─ 显示当前预览的模式图标
│
├─ [1] ThisClock_Mode_Clock()
│  └─ BasicClock_Display(&clock->basic_clock)
│     └─ 显示时间/日期
│
├─ [2] ThisClock_Mode_Watch()
│  ├─ Watch_KeeptimeDisplay() [if interface == WATCH_KEEPTIME]
│  │  └─ 显示计时界面
│  └─ Watch_RecDisplay() [if interface == WATCH_REC]
│     └─ 显示记录浏览界面 (分页)
│
├─ [3] ThisClock_Mode_Alarm() 【占位】
│  └─ 闹钟界面处理
│
├─ [4] ThisClock_Mode_Calendar()
│  ├─ Calendar_DateDisplay() [if interface == CALENDAR_VIEW_DATE]
│  │  └─ 显示日期界面
│  └─ Calendar_SkipModeDisplay() [if interface == CALENDAR_SKIP_MODE]
│     └─ 显示跳转界面
│
└─ [5] ThisClock_Mode_Setting()
   └─ 设置界面处理：调用Setting_PreviewDisplay()或Setting_DetailDisplay()
```

### 按键处理 (ModeKeyHandler 数组)

```
ModeKeyHandler[6] (按键事件触发)
│
├─ [0] ThisClock_KeyHandler_Select()
│  └─ 处理模式选择按键：A键切换上一个预览模式，B键切换下一个预览模式，C键确认进入预览模式
│
├─ [1] ThisClock_KeyHandler_Clock() 【占位】
│  └─ 处理时钟调整按键
│
├─ [2] ThisClock_KeyHandler_Watch()
│  └─ 处理秒表控制按键：A键启停，B键记录，C键翻页，D键返回选择模式
│
├─ [3] ThisClock_KeyHandler_Alarm()
│  └─ 处理闹钟设置按键：D键返回选择模式
│
├─ [4] ThisClock_KeyHandler_Calendar()
│  └─ 处理日历浏览按键：A/B键切换界面，C/D键翻页，其他按键调用Calendar_SkipModeInput()
│
└─ [5] ThisClock_KeyHandler_Setting()
   └─ 处理设置调整按键：A键切换设置项，B键确认设置，C/D键返回选择模式
```

---

## 📁 模块详细结构

### BasicClock 模块 (数字钟)

```
BasicClock
├─ 成员
│  ├─ time : Time (当前时间)
│  │  ├─ hour, minute, second, mili_second
│  │  └─ 范围: 0-23, 0-59, 0-59, 0-999
│  └─ date : Date (当前日期)
│     ├─ year, month, day, weekday
│     └─ 范围: month[1-12], day[1-31], weekday[1-7]
│
└─ API
   ├─ void BasicClock_Init(BasicClock* c, u32 y, u8 mo, u8 d, u8 h, u8 mi, u8 s)
   │  └─ 初始化：设定初始日期时间 (初值: 2025-12-31 23:59:52)
   │
   ├─ void BasicClock_Update(BasicClock* c)
   │  └─ 更新：每秒调用（由 BASIC_TIM_IRQHandler 驱动）
   │     └─ second++, 溢出处理进位到 minute/hour/day
   │
   ├─ void BasicClock_SetTime(BasicClock* c, u8 h, u8 mi, u8 s)
   │  └─ 设置时分秒
   │
   ├─ void BasicClock_SetDate(BasicClock* c, u32 y, u8 m, u8 d)
   │  └─ 设置年月日
   │
   └─ void BasicClock_Display(BasicClock* c)
      └─ 显示：在OLED上显示当前时间/日期
```

### Watch 模块 (秒表)

```
Watch
├─ 成员
│  ├─ time : Time (当前计时)
│  │  └─ hour, minute, second, mili_second
│  │
│  ├─ records[64] : Time (记录数组)
│  │  └─ 保存最多64条按键记录
│  │
│  ├─ running_state : WATCH_MODE (运行状态)
│  │  ├─ WATCH_RUN (2): 正在计时
│  │  └─ WATCH_STOP (3): 已暂停
│  │
│  ├─ interface : WATCH_MODE (当前界面)
│  │  ├─ WATCH_KEEPTIME (0): 计时显示界面
│  │  └─ WATCH_REC (1): 记录浏览界面
│  │
│  ├─ records_num : u8 (已记录数 0-64)
│  ├─ current_page : u8 (当前页码)
│  ├─ total_pages : u8 (总页数)
│  └─ roll_flag : Watch_RollFlag (翻页动画)
│     ├─ ROLL_UP: 向上翻页
│     ├─ ROLL_DOWN: 向下翻页
│     └─ ROLL_DISABLE: 禁用动画
│
└─ API
   ├─ void Watch_Init(Watch* w)
   │  └─ 初始化：清空计时和记录
   │
   ├─ void Watch_Reset(Watch* w)
   │  └─ 重置：清空计时数据，保留记录
   │
   ├─ void Watch_RunStop(Watch* w)
   │  └─ 启停：切换 running_state (RUN ↔ STOP)
   │
   ├─ void Watch_Record(Watch* w)
   │  └─ 记录：保存当前计时到 records[]，增加 records_num
   │
   ├─ void Watch_DeleteAllRecords(Watch* w)
   │  └─ 清记录：records_num = 0
   │
   ├─ void Watch_Update(Watch* w)
   │  └─ 更新：每毫秒调用（由 WATCH_TIM_IRQHandler 驱动）
   │     └─ if (running_state == WATCH_RUN) mili_second++
   │
   ├─ void Watch_KeeptimeDisplay(Watch* w)
   │  └─ 显示计时界面：显示当前的 time
   │
   └─ void Watch_RecDisplay(Watch* w)
      └─ 显示记录界面：分页显示 records[]
```

### Calendar 模块 (日历)

```
Calendar
├─ 成员
│  ├─ base_date : Date (基准日期)
│  ├─ skip_date : Date (跳转目标日期)
│  ├─ interface : CALENDAR_MODE (当前界面)
│  │  ├─ CALENDAR_VIEW_DATE: 日期显示
│  │  └─ CALENDAR_SKIP_MODE: 日期跳转
│  ├─ roll_flag : ROLL_FLAG (滚动动画标志)
│  ├─ page_mode : CALENDAR_PAGE_MODE (日历视图页面状态)
│  ├─ skip_select : SKIP_SELECT (跳转模式下选择的修改项)
│  ├─ skip_year_digit : u8 (跳转模式下年份修改的位数选择)
│  └─ skip_month_digit : u8 (跳转模式下月份修改的位数选择)
│
└─ API
   ├─ void Calendar_Init(Calendar* calendar, u32 year, u8 month)
   │  └─ 初始化：设定基准日期为指定年月
   │
   ├─ void Calendar_SetBaseDate(Calendar* calendar, u32 year, u8 month)
   │  └─ 设置基准日期：切换日历显示的基准日期
   │
   ├─ void Calendar_DateDisplay(Calendar* calendar, Date* real_date)
   │  └─ 显示日期视图：展示当月日历，突出显示当前真实日期
   │
   ├─ void Calendar_SkipModeDisplay(Calendar* calendar)
   │  └─ 显示跳转模式界面：允许用户输入目标年月
   │
   ├─ void Calendar_SkipModeInput(Calendar* calendar, char key_value)
   │  └─ 跳转模式输入：处理用户输入的年月数值
   │
   └─ DATE_CHECK_RESULT Calendar_DateCheck(Date* date)
      └─ 日期检查：验证日期有效性
```

### SelectMode 模块 (模式选择)

```
SelectMode
├─ 成员
│  ├─ mode_icon[8] : u8* (各模式图标数据指针)
│  └─ preview_mode : CLOCK_MODE (当前预览模式)
│
└─ API
   └─ void SelectMode_Init(SelectMode* select_mode)
      └─ 初始化：设置默认预览模式为时钟模式，并加载各模式对应的图标
```

### Alarm 模块 (闹钟)

```
Alarm
├─ 成员
│  └─ （暂无具体成员定义，模块功能待实现）
│
└─ API
   ├─ void Alarm_Init(void)
   │  └─ 初始化：初始化闹钟功能（目前为占位实现，待开发）
   │
   └─ void Alarm_Handle(void)
      └─ 闹钟处理：周期性处理闹钟逻辑（目前为占位实现，待开发）
```

### Setting 模块 (设置)

```
Setting
├─ 成员
│  ├─ set_date : Date (设置的日期)
│  ├─ set_time : Time (设置的时间)
│  ├─ mode : SETTING_MODE (设置模式)
│  │  ├─ SETTING_PREVIEW (0): 预览模式
│  │  ├─ SETTING_DETAIL (1): 详情设置模式
│  │  └─ SETTING_TIME_EXCEPTION (2): 时间异常信息模式
│  ├─ detail : SETTING_DETAIL (详情类型)
│  │  ├─ SETTING_TIME (0): 时间设置
│  │  └─ SETTING_DATE (1): 日期设置
│  ├─ set_item : SET_ITEM (设置项)
│  │  ├─ SET_HOUR (0): 小时
│  │  ├─ SET_MINUTE (1): 分钟
│  │  ├─ SET_YEAR (2): 年
│  │  ├─ SET_MONTH (3): 月
│  │  └─ SET_DAY (4): 日
│  ├─ set_digit : u8 (设置位数)
│  ├─ session : SESSION (上午下午状态)
│  │  ├─ SESSION_AM (0): 上午
│  │  └─ SESSION_PM (1): 下午
│  └─ hour_12 : 12小时制下的小时值
│ 
└─ API
   ├─ void Setting_Init(Setting* setting, BasicClock* clock)
   │  └─ 初始化：设置初始值（当前时间、日期、模式等）
   │
   ├─ void Setting_PreviewDisplay(Setting* setting, BasicClock* clock)
   │  └─ 预览显示：显示设置预览界面
   │
   ├─ void Setting_DetailDisplay(Setting* setting, BasicClock* clock)
   │  └─ 详情显示：显示时间/日期设置详情界面（支持12/24小时制）
   │
   ├─ void Setting_TimeInput(Setting* setting, BasicClock* clock, char key_value)
   │  └─ 时间输入：处理时间设置输入（小时/分钟）
   │
   ├─ void Setting_DateInput(Setting* setting, BasicClock* clock, char key_value)
   │  └─ 日期输入：处理日期设置输入（年/月/日）
   │
   ├─ bool Setting_TimeExceptionCheck(Setting* setting)
      └─ 时间异常检查：验证时间参数的有效性，返回异常类型
```

---

## 📁 模块依赖树

```
ThisClock.h/c (顶层)
│
├─ SelectMode.h/c (模式选择) ✅
│  └─ ClockComm.h (CLOCK_MODE枚举)
│
├─ BasicClock.h/c (数字钟) ✅
│  └─ ClockComm.h (Time/Date)
│
├─ Watch.h/c (秒表) ✅
│  └─ ClockComm.h
│
├─ Calendar.h/c (日历) ✅
│  └─ ClockComm.h
│
├─ Alarm.h/c (闹钟) ✅
│  └─ ClockComm.h
│
└─ Setting.h/c (设置) ✅
   └─ ClockComm.h

外设层:
├─ OLED.h/c (显示驱动) ✅
├─ LED.h/c (LED控制) ✅
├─ Keyboard.h/c (键盘扫描) ✅
└─ Delay.h/c (延迟函数) ✅
```

---

## 🔄 调用关系树

### 显示更新流程

```
OLED_DrawBMP() / OLED_ShowChar() / etc.
│
└─ OLED_WR_Byte(dat, OLED_DATA)
   ├─ 写硬件: DL_SPI_transmitData8()
   └─ 同步缓冲: OLED_Buffer[g_OLED_Y][g_OLED_X] = dat
      └─ 自动递增 g_OLED_X (超过128则换页)

设置位置:
OLED_Set_Pos(x, y)
├─ 更新追踪: g_OLED_X = x, g_OLED_Y = y
└─ 发送地址命令到硬件
```

### 时间更新流程

```
1秒定时器中断
└─ BasicClock_Update()
   ├─ second++
   ├─ 溢出处理: minute++, second=0
   └─ 日期变更逻辑 (月/年变更)

主循环
└─ BasicClock_Display()
   ├─ 格式化时间字符串
   └─ 调用 OLED 显示函数
```

### 秒表计时流程

```
毫秒定时器中断
└─ Watch_Update()
   ├─ if (running_state == WATCH_RUN)
   │  ├─ mili_second++
   │  └─ 溢出处理: second++, minute++, hour++
   └─ if (running_state == WATCH_STOP)
      └─ 无动作

主循环
└─ Watch_KeeptimeDisplay() 或 Watch_RecDisplay()
   └─ 调用 OLED 显示函数
```

---

## 📋 总体架构概览

```
┌─────────────────────────────────────────────┐
│              应用层 (ThisClock)              │
│  ┌──────────────────────────────────────┐   │
│  │    主循环: Keyboard() + ModeHandler  │    │
│  └──────────────────────────────────────┘   │
└─────────────────────────────────────────────┘
           ↓ 实时数据更新 ↑
┌─────────────────────────────────────────────┐
│          业务模块层 (各模式实现)              │
│  ┌──────────────────────────────────────┐   │
│  │ BasicClock | Watch | Calendar | ...  │   │
│  └──────────────────────────────────────┘   │
└─────────────────────────────────────────────┘
           ↓ 显示内容 ↑
┌─────────────────────────────────────────────┐
│          驱动层 (外设接口)                   │
│  ┌──────────────────────────────────────┐   │
│  │    OLED | LED | Keyboard | Delay     │   │
│  └──────────────────────────────────────┘   │
└─────────────────────────────────────────────┘
           ↓ 硬件操作
┌─────────────────────────────────────────────┐
│          硬件 (GPIO/SPI/Timer)              │
└─────────────────────────────────────────────┘
```

---

## 💡 关键特性

| 特性 | 说明 |
|------|------|
| **模式分离** | ModeHandler 和 ModeKeyHandler 分别处理周期性和事件驱动 |
| **缓冲同步** | OLED_Buffer 与硬件自动同步，所有显示通过两个基础函数 |
| **中断驱动** | 时间/秒表由中断更新，主循环仅负责显示 |
| **时钟准确性** | 1秒定时器驱动 BasicClock，保证时间精准 |
| **秒表精度** | 毫秒定时器驱动 Watch，支持精确计时 |

---

## 📝 快速参考

### 添加新模式的步骤

1. 在 CLOCK_MODE 中添加新枚举值
2. 实现 `ThisClock_Mode_X()` 运行时处理函数
3. 实现 `ThisClock_KeyHandler_X()` 按键处理函数
4. 添加到两个数组中：`ThisClock_ModeHandlers[]` 和 `ThisClock_ModeKeyHandlers[]`
5. 在 ThisClock.h 中声明这两个函数

### 常见操作

```c
// 初始化
ThisClock_Init(&clock);

// 主循环中
Keyboard();                           // 按键处理
ThisClock_HandleCurrentMode(&clock);  // 模式处理

// 中断中
BasicClock_Update(&clock.basic_clock); // 1s定时器
Watch_Update(&clock.watch);            // ms定时器
```