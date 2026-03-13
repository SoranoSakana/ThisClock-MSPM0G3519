/**
 * @file AnimeCtl.h
 * @brief 动画控制模块头文件
 * @author 
 * @date 
 */

#ifndef __ANIMECTL_H__
#define __ANIMECTL_H__

#include "ti_msp_dl_config.h"
#include "bsp.h"

/** @brief 动画计时用的计数器 */
extern int anime_ctl_cnt;

/**
 * @brief 初始化动画定时器
 *
 * 该函数初始化用于动画控制的定时器，
 * 启用中断并重置计数器。
 */
void AnimeCtl_TimerInit(void);

/**
 * @brief 启动动画定时器
 *
 * 该函数启动用于动画控制的定时器。
 */
void AnimeCtl_TimerStart(void);

/**
 * @brief 停止动画定时器
 *
 * 该函数停止用于动画控制的定时器。
 */
void AnimeCtl_TimerStop(void);

/**
 * @brief 更新动画计数器
 *
 * 该函数增加动画计数器的值，当达到1000时将其重置，
 * 为动画提供循环计数。
 */
void AnimeCtl_cntUpdate(void);

/**
 * @brief 获取动画计数器值
 *
 * 该函数返回当前动画计数器的值。
 *
 * @return 当前动画计数器的值
 */
int AnimeCtl_getCnt(void);

#endif