#ifndef __SOURCE_H__
#define __SOURCE_H__

#include "bsp.h"
#include "ClockComm.h"
#include "ti_msp_dl_config.h"
#include <math.h>

#define VREF            3347
#define GEN_FREQ        10000
#define DA_MAX_VALUE    4095
#define DA_VOLTAGE_MAX  3300
#define DA_VOLTAGE_MIN  0
#define WAVE_AMP_MAX    1500
#define WAVE_AMP_MIN    0
#define WAVE_FREQ_MAX   300
#define WAVE_FREQ_MIN   10
#define WAVE_DUTY_MAX   100
#define WAVE_DUTY_MIN   0

#define PI              3.14159265358979323846 

typedef enum{
    SINE_WAVE,
    SQUARE_WAVE,
    TRIANGLE_WAVE,
    WAVE_FORM_MAX
}WAVE_FORM;

typedef enum{
    SOURCE_SET_FORM,            // 设置波形类型
    SOURCE_SET_AMP,             // 设置波形幅值    
    SOURCE_SET_FREQ,            // 设置波形频率
    SOURCE_SET_DUTY,            // 设置波形占空比
    SOURCE_SET_ITEM_MAX
}SOURCE_SET_ITEM;

typedef enum{
    SOURCE_OUTPUT,
    SOURCE_SET
}SOURCE_INTERFACE;

typedef struct{
    WAVE_FORM wave_form;        // 波形类型
    u32 Wave_Amp;               // 波形幅值
    u32 Wave_Freq;              // 波形频率
    u8 Wave_Duty;               // 波形占空比
    
    u32 DA_Voltage;             // DA输出电压(mV)
    u32 DA_Value;               // DA转换值

    SOURCE_INTERFACE interface; // 当前界面
    SOURCE_SET_ITEM set_item;   // 当前设置项

    u32 gen_cnt;                // 波形生成计数器

    u8 set_digit;               // 当前设置项的当前数字
    bool src_status;            // 源输出状态
}Source;

/* 初始化源 */
void Source_Init(Source *src);

/* 设置源输出波形 */
void Source_InputWaveForm(Source *src, u8 key_value);

/* 设置源输出幅值 */
void Source_InputAmp(Source *src, u8 key_value);

/* 设置源输出频率 */
void Source_InputFreq(Source *src, u8 key_value);

/* 设置源输出占空比 */
void Source_InputDuty(Source *src, u8 key_value);

/* 开启源输出（开启波形控制定时器，开启DA输出） */
void Source_ON(Source *src);

/* 关闭源输出（关闭波形控制定时器，关闭DA输出） */
void Source_OFF(Source *src);

/* 源输出（DA输出电压） */
void Source_Output(Source *src);

/* 波形生成(在定时器中执行) */
void Source_GenWave(Source *src);

/* 源界面显示 */
void Source_Show(Source *src);

/* 正弦波 */
u32 Source_GenSineWave(Source *src);

/* 方波 */
u32 Source_GenSquareWave(Source *src);

/* 三角波 */
u32 Source_GenTriangleWave(Source *src);    


typedef u32 (*Source_genWave)(Source *src);
extern Source_genWave Source_GenWaves[WAVE_FORM_MAX];

typedef void (*Source_InputFunc)(Source *src, u8 key_value);
extern Source_InputFunc Source_InputFuncs[SOURCE_SET_ITEM_MAX];




#endif