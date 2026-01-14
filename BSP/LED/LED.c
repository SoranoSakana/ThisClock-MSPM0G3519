#include "ti_msp_dl_config.h"
#include "delay.h"
#include "LED.h"
#include <math.h>

const LED_Mapping_t LED_Map[8] = {
    {LED_L1_PORT, LED_L1_PIN},
    {LED_L2_PORT, LED_L2_PIN},
    {LED_L3_PORT, LED_L3_PIN},
    {LED_L4_PORT, LED_L4_PIN},
    {LED_L5_PORT, LED_L5_PIN},
    {LED_L6_PORT, LED_L6_PIN},
    {LED_L7_PORT, LED_L7_PIN},
    {LED_L8_PORT, LED_L8_PIN},
};

/*--- LED控制函数 ---*/
// 点亮单个LED
void LED_On(uint8_t led_index)
{
    if (led_index < 8)
    {
        DL_GPIO_clearPins(LED_Map[led_index].port, LED_Map[led_index].pin);
    }
}

// 熄灭单个LED
void LED_Off(uint8_t led_index)
{
    if (led_index < 8)
    {
        DL_GPIO_setPins(LED_Map[led_index].port, LED_Map[led_index].pin);
    }
}

// 切换单个LED状态
void LED_Toggle(uint8_t led_index)
{
    if (led_index < 8)
    {
        DL_GPIO_togglePins(LED_Map[led_index].port, LED_Map[led_index].pin);
    }
}

// 熄灭所有LED
void LED_OffAll(void)
{
    for (int i = 0; i < 8; i++)
    {
        LED_Off(i);
    }
}

// 正反流水函数
void LED_Run(void)
{
    for (int i = 0; i < 8; i++)
    {
        LED_On(i);
        delay_ms(125);
    }
    for (int i = 0; i < 8; i++)
    {
        LED_Off(i);
        delay_ms(125);
    }
    for (int i = 7; i >= 0; i--)
    {
        LED_On(i);
        delay_ms(125);
    }
    for (int i = 7; i >= 0; i--)
    {
        LED_Off(i);
        delay_ms(125);
    }
}

// LED PWM调光函数
void LED_Bright(int led_index, int duty)
{
    int period = 1024;
    int period_us = 1125;
    duty = (duty > period) ? period : duty;
    duty = (duty < 0) ? 0 : duty;
    led_index = (led_index < 8) ? led_index : 0;

    unsigned int on_time_us = (duty * period_us) / period;
    unsigned int off_time_us = period_us - on_time_us;

    // 点亮LED
    LED_On(led_index);
    if (on_time_us > 0)
    {
        delay_us(on_time_us);
    }

    // 熄灭LED
    LED_Off(led_index);
    if (off_time_us > 0)
    {
        delay_us(off_time_us);
    }
}

// 八灯呼吸
void LED_Breath(int n_200ms)
{
    for (int brightness = 1; brightness <= 1024; brightness *= 2)
    {
        int i = 0;
        while (i++ < n_200ms)
            for (int j = 0; j < 8; j++)
                LED_Bright(j, brightness);
    }

    for (int brightness = 1024; brightness >= 1; brightness /= 2)
    {
        int i = 0;
        while (i++ < n_200ms)
            for (int j = 0; j < 8; j++)
                LED_Bright(j, brightness);
    }
}

// 八灯流水呼吸
void LED_Breath2(int n_200ms)
{
    float phase = 0;
    int brightness = 0;
    for (int i = 0; i < 20; i++)
    {
        phase = 3.14 * i / 20.0; 
        float offset = 0;
        float exponential = 0;
        int j = 0;
        while (j++ < n_200ms)
            for (int k = 0; k < 8; k++)
            {
                offset = (3.14 / 8) * k;
                exponential = 10*fabs(sin(phase + offset));
                brightness = (int)(4*pow(2, exponential));
                LED_Bright(k, brightness);
            }
    }
}