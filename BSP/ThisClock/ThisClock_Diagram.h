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
 * 另外：ThisClock 自身的方法
 *    - void ThisClock_Init(ThisClock* clock);
 *      (初始化 ThisClock，包括内部 select_mode 与 basic_clock 的初始化)
 *    - void ThisClock_PreviewModeSwitch(ThisClock* clock, MODE_SWITCH_DIR direction);
 *      (在选择界面中切换预览模式)
 *
 * 简短文字说明：
 *  - ThisClock 为顶层组合体（聚合模式选择与基础时钟），通过 current_mode 控制当前
 *    显示与交互模式；在 MODE_SELECT 时，用户通过 SelectMode 选择不同模式，并可预览；
 *    在 MODE_CLOCK（或其他时钟相关模式）时，BasicClock 提供时间日期数据与显示功能。
 *
 ********************************************************************************************/

#endif /* THISCLOCK_DIAGRAM_H */
