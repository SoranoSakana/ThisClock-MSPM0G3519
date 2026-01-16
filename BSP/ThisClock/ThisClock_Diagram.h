#ifndef THISCLOCK_DIAGRAM_H
#define THISCLOCK_DIAGRAM_H

/*
 * ThisClock_Diagram.h
 * -------------------
 * 文档头文件（仅包含注释示意图），用于清晰展示各结构体之间的层级关系
 * 以及每个结构体相关的方法（函数）和简要说明。
 *
 * 说明：此文件仅为开发文档，不应包含可执行代码。可随意包含在工程中
 * 作为参考，或仅在阅读器（IDE）中查看。
 */

/********************************************************************************************
 *
 *                                    ThisClock
 *                                   (ThisClock)
 *                                        |
 *                                        |-- current_mode : CLOCK_MODE
 *                                        |-- select_mode : SelectMode
 *                                        |        |
 *                                        |        |-- mode_icon[8] : u8* (各模式图标数组)
 *                                        |        |-- preview_mode : CLOCK_MODE (当前预览模式)
 *                                        |        |-- Methods:
 *                                        |           - void SelectMode_Init(SelectMode* select_mode);
 *                                        |           (初始化选择界面，加载图标等)
 *                                        |
 *                                        |-- basic_clock : BasicClock
 *                                                 |
 *                                                 |-- Time (hour, minute, second)
 *                                                 |-- Date (year, month, day, weekday)
 *                                                 |-- Methods:
 *                                                    - void BasicClock_Init(BasicClock* clock, u32 year, u8 month, u8 day, u8 hour, u8 minute, u8 second);
 *                                                      (初始化日期与时间)
 *                                                    - void BasicClock_Update(BasicClock* clock);
 *                                                      (内部计时更新，通常每秒调用)
 *                                                    - void BasicClock_SetTime(BasicClock* clock, u8 hour, u8 minute, u8 second);
 *                                                      (外部设置时分秒)
 *                                                    - void BasicClock_SetDate(BasicClock* clock, u32 year, u8 month, u8 day);
 *                                                      (外部设置年月日)
 *                                                    - void BasicClock_Display(BasicClock* clock);
 *                                                      (负责在显示设备上渲染当前时间/日期)
 *
 *
 * 另外：ThisClock 自身的方法与处理分工说明
 *
 * 1) 初始化与预览控制
 *    - void ThisClock_Init(ThisClock* clock);
 *      (初始化 ThisClock，包括内部 select_mode 与 basic_clock 的初始化)
 *    - void ThisClock_PreviewModeSwitch(ThisClock* clock, MODE_SWITCH_DIR direction);
 *      (在选择界面中切换预览模式)
 *
 * 2) 运行时（Run-time）模式处理（由主循环周期性调用）
 *    - typedef void (*ModeHandler)(ThisClock* clock);
 *      (运行时处理函数签名，接收当前 ThisClock 实例)
 *    - ModeHandler ThisClock_ModeHandlers[MODE_COUNT];
 *      (按模式索引的运行时处理函数数组，例如用于渲染/定期更新)
 *    - void ThisClock_HandleCurrentMode(ThisClock* clock);
 *      (主循环中调用的便捷接口，会执行当前模式的运行时处理函数)
 *    - 示例函数： ThisClock_Mode_Select/ThisClock_Mode_Clock/... (签名：void ThisClock_Mode_X(ThisClock*));
 *
 * 3) 事件驱动（Event-driven）按键处理（由按键中断或轮询触发）
 *    - typedef void (*ModeKeyHandler)(ThisClock* clock, char key_value);
 *      (按键处理函数签名，接收 ThisClock 实例与按键值)
 *    - ModeKeyHandler ThisClock_ModeKeyHandlers[MODE_COUNT];
 *      (按模式索引的按键处理函数数组，用于将按键分派到当前模式)
 *    - void ThisClock_HandleKeyForCurrentMode(ThisClock* clock, char key_value);
 *      (按键事件到达时的便捷接口，内部负责索引并调用对应的模式按键处理函数)
 *    - 示例函数： ThisClock_KeyHandler_Select/ThisClock_KeyHandler_Clock/... (签名：void ThisClock_KeyHandler_X(ThisClock*, char))
 *    - 使用示例：在 `main.c` 的 `KeyHandler` 中直接调用 `ThisClock_HandleKeyForCurrentMode(&clock, key)`。
 *
 * 简短文字说明：
 *  - 为了代码清晰与职责分离，ThisClock 将“周期运行的模式行为”（渲染/刷新/定时逻辑）
 *    与“事件驱动的按键处理”分为两类接口，分别由主循环与按键事件调用；两者均以
 *    模式索引数组的形式组织，便于在 `main` 中以 `current_mode` 快速索引并调用。
 *
 ********************************************************************************************/

#endif /* THISCLOCK_DIAGRAM_H */
