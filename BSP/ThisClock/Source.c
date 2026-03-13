#include "Source.h"

/* 初始化源 */
void Source_Init(Source *src)
{
    NVIC_EnableIRQ(DA_TIM_INST_INT_IRQN);
    src->wave_form = SINE_WAVE;
    src->Wave_Amp = 1500;
    src->Wave_Freq = 50;
    src->Wave_Duty = 50;

    src->DA_Value = 0;
    src->DA_Voltage = 0;
    src->gen_cnt = 0;

    src->interface = SOURCE_OUTPUT;
    src->set_item = SOURCE_SET_FORM;

    src->set_digit = 0;
    src->src_status = false;
}

/* 设置源输出波形 */
void Source_InputWaveForm(Source *src, u8 key_value)
{
    if(key_value > '0' && key_value <= '9')
    src->wave_form = (WAVE_FORM)(src->wave_form + 1) % 3;
}

/* 设置源输出幅值 */
void Source_InputAmp(Source *src, u8 key_value)
{
    src->Wave_Amp = updateDigitValue(src->Wave_Amp, 4, &src->set_digit, key_value);
    src->Wave_Amp = src->Wave_Amp > WAVE_AMP_MAX ? WAVE_AMP_MAX : src->Wave_Amp;
    src->Wave_Amp = src->Wave_Amp < WAVE_AMP_MIN ? WAVE_AMP_MIN : src->Wave_Amp;
}
/* 设置源输出频率 */
void Source_InputFreq(Source *src, u8 key_value)
{
    src->Wave_Freq = updateDigitValue(src->Wave_Freq, 3, &src->set_digit, key_value);
    src->Wave_Freq = src->Wave_Freq > WAVE_FREQ_MAX ? WAVE_FREQ_MAX : src->Wave_Freq;
    src->Wave_Freq = src->Wave_Freq < WAVE_FREQ_MIN ? WAVE_FREQ_MIN : src->Wave_Freq;
}

/* 设置源输出占空比 */
void Source_InputDuty(Source *src, u8 key_value)
{
    src->Wave_Duty = updateDigitValue(src->Wave_Duty, 2, &src->set_digit, key_value);
    src->Wave_Duty = src->Wave_Duty > WAVE_DUTY_MAX ? WAVE_DUTY_MAX : src->Wave_Duty;
    src->Wave_Duty = src->Wave_Duty < WAVE_DUTY_MIN ? WAVE_DUTY_MIN : src->Wave_Duty;
}

/* 开启源输出（开启波形控制定时器，开启DA输出） */
void Source_ON(Source *src)
{
    DL_Timer_startCounter(DA_TIM_INST);
    src->src_status = true;
}

/* 关闭源输出（关闭波形控制定时器，关闭DA输出） */
void Source_OFF(Source *src)
{
    DL_Timer_stopCounter(DA_TIM_INST);
    DL_DAC12_output12(DAC0, 0);
    src->src_status = false;
    src->gen_cnt = 0;
    LED_Off(2);
}

/* 源输出（DA输出电压） */
void Source_Output(Source *src)
{
    if (!src->src_status)
        return;
    src->DA_Value = src->DA_Voltage * DA_MAX_VALUE / VREF;
    src->DA_Value = src->DA_Value > DA_MAX_VALUE ? DA_MAX_VALUE : src->DA_Value;
    src->DA_Value = src->DA_Value < 0 ? 0 : src->DA_Value;
    DL_DAC12_output12(DAC0, src->DA_Value);
}

/* 波形生成(在定时器中执行) */
void Source_GenWave(Source *src)
{
    if (!src->src_status)
        return;
    if (src->gen_cnt < GEN_FREQ / src->Wave_Freq)
        src->gen_cnt++;
    else
        src->gen_cnt = 0;
    src->DA_Voltage = Source_GenWaves[src->wave_form](src);
    Source_Output(src);
}

/* 正弦波 */
u32 Source_GenSineWave(Source *src)
{
    u32 div = GEN_FREQ / src->Wave_Freq;
    double phase = 2 * PI * src->gen_cnt / div;
    u32 voltage = src->Wave_Amp * sin(phase) + 1500;
    return voltage;
}

/* 方波 */
u32 Source_GenSquareWave(Source *src)
{
    u32 div = GEN_FREQ / src->Wave_Freq;
    u32 boundary = div * src->Wave_Duty / 100.0;
    u32 voltage = src->gen_cnt < boundary ? src->Wave_Amp : 0;
    return voltage;
}

/* 三角波 */
u32 Source_GenTriangleWave(Source *src)
{
    u32 div = GEN_FREQ / src->Wave_Freq;
    u32 boundary = div * src->Wave_Duty / 100.0;
    u32 voltage = src->gen_cnt < boundary ? src->Wave_Amp * src->gen_cnt * 1.0 / boundary : src->Wave_Amp * (div - src->gen_cnt) * 1.0 / (div - boundary);
    return voltage;
}

Source_genWave Source_GenWaves[WAVE_FORM_MAX] =
    {
        Source_GenSineWave,
        Source_GenSquareWave,
        Source_GenTriangleWave,
};

Source_InputFunc Source_InputFuncs[SOURCE_SET_ITEM_MAX] =
    {
        Source_InputWaveForm,
        Source_InputAmp,
        Source_InputFreq,
        Source_InputDuty,
};

/* 源界面显示 */
void Source_Show(Source *src)
{
    if (src->interface == SOURCE_OUTPUT)
    {
        if(src->src_status){
            OLED_Show16x16Num(2* W16, 0, src->DA_Voltage, 4, INVERT_YES);
            OLED_Show16x16Char(0* W16, 0, F16X16_EMPTY, INVERT_YES);
            OLED_Show16x16Char(1* W16, 0, F16X16_EMPTY, INVERT_YES);
            OLED_Show16x16Char(6* W16, 0, F16X16_EMPTY, INVERT_YES);
            OLED_Show16x16Char(7* W16, 0, F16X16_EMPTY, INVERT_YES);
            OLED_DrawBMP(0, 2, 128, 8, bmp_sourceOn, INVERT_YES);
        }
        else{
            OLED_Show16x16Num(2* W16, 0, src->DA_Voltage, 4, INVERT_NO);
            OLED_Show16x16Char(0* W16, 0, F16X16_EMPTY, INVERT_NO);
            OLED_Show16x16Char(1* W16, 0, F16X16_EMPTY, INVERT_NO);
            OLED_Show16x16Char(6* W16, 0, F16X16_EMPTY, INVERT_NO);
            OLED_Show16x16Char(7* W16, 0, F16X16_EMPTY, INVERT_NO);
            OLED_DrawBMP(0, 2, 128, 8, bmp_sourceOff, INVERT_YES);
        }
    }
    else if (src->interface == SOURCE_SET)
    {
        OLED_Show16x16Char(7 * W16, 2, F16X16_MV, INVERT_NO);
        OLED_Show16x16Char(7 * W16, 4, F16X16_HZ, INVERT_NO);
        OLED_Show16x16Char(7 * W16, 6, F16X16_PERCENT, INVERT_NO);
        OLED_Show32x32Char(W32 + W8, 0, F32X32_SRC1, INVERT_YES);
        OLED_Show32x32Char(W32 + W8, 4, F32X32_SRC2, INVERT_YES);

        if(src->set_item == SOURCE_SET_FORM){
            if(src->wave_form == SINE_WAVE){
                OLED_Show16x16Char(6 * W16, 0, F16X16_SI, INVERT_YES);
                OLED_Show16x16Char(7 * W16, 0, F16X16_NE, INVERT_YES);
            }
            else if(src->wave_form == SQUARE_WAVE){
                OLED_Show16x16Char(6 * W16, 0, F16X16_SQ, INVERT_YES);
                OLED_Show16x16Char(7 * W16, 0, F16X16_UA, INVERT_YES);
            }
            else if(src->wave_form == TRIANGLE_WAVE){
                OLED_Show16x16Char(6 * W16, 0, F16X16_TR, INVERT_YES);
                OLED_Show16x16Char(7 * W16, 0, F16X16_AG, INVERT_YES);
            }
        }
        else{
            if(src->wave_form == SINE_WAVE){
                OLED_Show16x16Char(6 * W16, 0, F16X16_SI, INVERT_NO);
                OLED_Show16x16Char(7 * W16, 0, F16X16_NE, INVERT_NO);
            }
            else if(src->wave_form == SQUARE_WAVE){
                OLED_Show16x16Char(6 * W16, 0, F16X16_SQ, INVERT_NO);
                OLED_Show16x16Char(7 * W16, 0, F16X16_UA, INVERT_NO);
            }
            else if(src->wave_form == TRIANGLE_WAVE){
                OLED_Show16x16Char(6 * W16, 0, F16X16_TR, INVERT_NO);
                OLED_Show16x16Char(7 * W16, 0, F16X16_AG, INVERT_NO);
            }
        }

        switch (src->set_item)
        {
        case SOURCE_SET_FORM:
            OLED_Show8x16Num(5 * W16, 2, src->Wave_Amp, 4, INVERT_NO);
            OLED_Show8x16Num(5 * W16 + W8, 4, src->Wave_Freq, 3, INVERT_NO);
            OLED_Show8x16Num(6 * W16, 6, src->Wave_Duty, 2, INVERT_NO);
            
            break;
        case SOURCE_SET_AMP:
            OLED_ShowEdit8x16Num(5 * W16, 2, src->Wave_Amp, 4, src->set_digit);
            OLED_Show8x16Num(5 * W16 + W8, 4, src->Wave_Freq, 3, INVERT_NO);
            OLED_Show8x16Num(6 * W16, 6, src->Wave_Duty, 2, INVERT_NO);
            break;
        case SOURCE_SET_FREQ:
            OLED_Show8x16Num(5 * W16, 2, src->Wave_Amp, 4, INVERT_NO);
            OLED_ShowEdit8x16Num(5 * W16 + W8, 4, src->Wave_Freq, 3, src->set_digit);
            OLED_Show8x16Num(6 * W16, 6, src->Wave_Duty, 2, INVERT_NO);
            break;
        case SOURCE_SET_DUTY:
            OLED_Show8x16Num(5 * W16, 2, src->Wave_Amp, 4, INVERT_NO);
            OLED_Show8x16Num(5 * W16 + W8, 4, src->Wave_Freq, 3, INVERT_NO);
            OLED_ShowEdit8x16Num(6 * W16, 6, src->Wave_Duty, 2, src->set_digit);
            break;
        default:
            break;
        }
    }
}