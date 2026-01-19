/**
 * @file AnimeCtl.c
 * @brief 动画控制模块实现
 * @author 
 * @date 
 */

#include "AnimeCtl.h"

/** @brief 动画计时用的全局计数器 */
int anime_ctl_cnt = 0;

/**
 * @brief 初始化动画定时器
 *
 * 该函数初始化用于动画控制的定时器，
 * 启用中断并重置计数器。
 */
void AnimeCtl_TimerInit(void)
{
    NVIC_EnableIRQ(ANIME_TIM_INST_INT_IRQN);
    anime_ctl_cnt = 0;
}

/**
 * @brief 启动动画定时器
 *
 * 该函数启动用于动画控制的定时器。
 */
void AnimeCtl_TimerStart(void)
{
    DL_TimerA_startCounter(ANIME_TIM_INST);
}

/**
 * @brief 停止动画定时器
 *
 * 该函数停止用于动画控制的定时器。
 */
void AnimeCtl_TimerStop(void)
{
    DL_TimerA_stopCounter(ANIME_TIM_INST);
}

/**
 * @brief 更新动画计数器
 *
 * 该函数增加动画计数器的值，当达到1000时将其重置，
 * 为动画提供循环计数。
 */
void AnimeCtl_cntUpdate(void)
{
    anime_ctl_cnt++;
    if (anime_ctl_cnt >= 1000)
    {
        anime_ctl_cnt = 0;
    }
}

/**
 * @brief 获取动画计数器值
 *
 * 该函数返回当前动画计数器的值。
 *
 * @return 当前动画计数器的值
 */
int AnimeCtl_getCnt(void)
{
    return anime_ctl_cnt;
}