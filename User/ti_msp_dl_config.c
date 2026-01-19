/*
 * Copyright (c) 2023, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.c =============
 *  Configured MSPM0 DriverLib module definitions
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G351X
 *  by the SysConfig tool.
 */

#include "ti_msp_dl_config.h"

DL_TimerG_backupConfig gBASIC_TIMBackup;
DL_TimerG_backupConfig gWATCH_TIMBackup;
DL_TimerA_backupConfig gBUZZ_TIMBackup;
DL_TimerA_backupConfig gRING_TIMBackup;
DL_SPI_backupConfig gSPI_0Backup;

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform any initialization needed before using any board APIs
 */
SYSCONFIG_WEAK void SYSCFG_DL_init(void)
{
    SYSCFG_DL_initPower();
    SYSCFG_DL_GPIO_init();
    /* Module-Specific Initializations*/
    SYSCFG_DL_SYSCTL_init();
    SYSCFG_DL_BASIC_TIM_init();
    SYSCFG_DL_WATCH_TIM_init();
    SYSCFG_DL_ANIME_TIM_init();
    SYSCFG_DL_BUZZ_TIM_init();
    SYSCFG_DL_RING_TIM_init();
    SYSCFG_DL_SPI_0_init();
    /* Ensure backup structures have no valid state */
	gBASIC_TIMBackup.backupRdy 	= false;
	gWATCH_TIMBackup.backupRdy 	= false;
	gBUZZ_TIMBackup.backupRdy 	= false;
	gRING_TIMBackup.backupRdy 	= false;
	gSPI_0Backup.backupRdy 	= false;

}
/*
 * User should take care to save and restore register configuration in application.
 * See Retention Configuration section for more details.
 */
SYSCONFIG_WEAK bool SYSCFG_DL_saveConfiguration(void)
{
    bool retStatus = true;

	retStatus &= DL_TimerG_saveConfiguration(BASIC_TIM_INST, &gBASIC_TIMBackup);
	retStatus &= DL_TimerG_saveConfiguration(WATCH_TIM_INST, &gWATCH_TIMBackup);
	retStatus &= DL_TimerA_saveConfiguration(BUZZ_TIM_INST, &gBUZZ_TIMBackup);
	retStatus &= DL_TimerA_saveConfiguration(RING_TIM_INST, &gRING_TIMBackup);
	retStatus &= DL_SPI_saveConfiguration(SPI_0_INST, &gSPI_0Backup);

    return retStatus;
}


SYSCONFIG_WEAK bool SYSCFG_DL_restoreConfiguration(void)
{
    bool retStatus = true;

	retStatus &= DL_TimerG_restoreConfiguration(BASIC_TIM_INST, &gBASIC_TIMBackup, false);
	retStatus &= DL_TimerG_restoreConfiguration(WATCH_TIM_INST, &gWATCH_TIMBackup, false);
	retStatus &= DL_TimerA_restoreConfiguration(BUZZ_TIM_INST, &gBUZZ_TIMBackup, false);
	retStatus &= DL_TimerA_restoreConfiguration(RING_TIM_INST, &gRING_TIMBackup, false);
	retStatus &= DL_SPI_restoreConfiguration(SPI_0_INST, &gSPI_0Backup);

    return retStatus;
}

SYSCONFIG_WEAK void SYSCFG_DL_initPower(void)
{
    DL_GPIO_reset(GPIOA);
    DL_GPIO_reset(GPIOB);
    DL_GPIO_reset(GPIOC);
    DL_TimerG_reset(BASIC_TIM_INST);
    DL_TimerG_reset(WATCH_TIM_INST);
    DL_TimerG_reset(ANIME_TIM_INST);
    DL_TimerA_reset(BUZZ_TIM_INST);
    DL_TimerA_reset(RING_TIM_INST);
    DL_SPI_reset(SPI_0_INST);

    DL_GPIO_enablePower(GPIOA);
    DL_GPIO_enablePower(GPIOB);
    DL_GPIO_enablePower(GPIOC);
    DL_TimerG_enablePower(BASIC_TIM_INST);
    DL_TimerG_enablePower(WATCH_TIM_INST);
    DL_TimerG_enablePower(ANIME_TIM_INST);
    DL_TimerA_enablePower(BUZZ_TIM_INST);
    DL_TimerA_enablePower(RING_TIM_INST);
    DL_SPI_enablePower(SPI_0_INST);
    delay_cycles(POWER_STARTUP_DELAY);
}

SYSCONFIG_WEAK void SYSCFG_DL_GPIO_init(void)
{

    DL_GPIO_initPeripheralAnalogFunction(GPIO_HFXIN_IOMUX);
    DL_GPIO_initPeripheralAnalogFunction(GPIO_HFXOUT_IOMUX);

    DL_GPIO_initPeripheralOutputFunction(
        GPIO_SPI_0_IOMUX_SCLK, GPIO_SPI_0_IOMUX_SCLK_FUNC);
    DL_GPIO_initPeripheralOutputFunction(
        GPIO_SPI_0_IOMUX_PICO, GPIO_SPI_0_IOMUX_PICO_FUNC);

    DL_GPIO_initDigitalInputFeatures(KEYUSER_User_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalOutput(BUZZ_Buzzer_IOMUX);

    DL_GPIO_initDigitalOutputFeatures(LED_L1_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutputFeatures(LED_L2_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutputFeatures(LED_L3_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutputFeatures(LED_L4_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutputFeatures(LED_L5_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutputFeatures(LED_L6_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutputFeatures(LED_L7_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutputFeatures(LED_L8_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutputFeatures(KEYBOARD_H1_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutputFeatures(KEYBOARD_H2_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutputFeatures(KEYBOARD_H3_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutputFeatures(KEYBOARD_H4_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalInputFeatures(KEYBOARD_V1_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(KEYBOARD_V2_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(KEYBOARD_V3_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(KEYBOARD_V4_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(SWITCH_SW1_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(SWITCH_SW2_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(SWITCH_SW3_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(SWITCH_SW4_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(SWITCH_SW5_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(SWITCH_SW6_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(SWITCH_SW7_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(SWITCH_SW8_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalOutput(OLED_RES_IOMUX);

    DL_GPIO_initDigitalOutput(OLED_DC_IOMUX);

    DL_GPIO_initDigitalOutputFeatures(OLED_CS_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_clearPins(GPIOA, LED_L1_PIN |
		LED_L2_PIN);
    DL_GPIO_enableOutput(GPIOA, LED_L1_PIN |
		LED_L2_PIN);
    DL_GPIO_clearPins(GPIOB, LED_L3_PIN |
		LED_L4_PIN |
		LED_L5_PIN |
		LED_L6_PIN |
		KEYBOARD_H1_PIN |
		KEYBOARD_H2_PIN |
		KEYBOARD_H3_PIN |
		KEYBOARD_H4_PIN |
		OLED_RES_PIN);
    DL_GPIO_setPins(GPIOB, BUZZ_Buzzer_PIN);
    DL_GPIO_enableOutput(GPIOB, BUZZ_Buzzer_PIN |
		LED_L3_PIN |
		LED_L4_PIN |
		LED_L5_PIN |
		LED_L6_PIN |
		KEYBOARD_H1_PIN |
		KEYBOARD_H2_PIN |
		KEYBOARD_H3_PIN |
		KEYBOARD_H4_PIN |
		OLED_RES_PIN);
    DL_GPIO_setUpperPinsPolarity(GPIOB, DL_GPIO_PIN_31_EDGE_FALL |
		DL_GPIO_PIN_20_EDGE_FALL |
		DL_GPIO_PIN_24_EDGE_FALL |
		DL_GPIO_PIN_25_EDGE_FALL |
		DL_GPIO_PIN_27_EDGE_FALL);
    DL_GPIO_clearInterruptStatus(GPIOB, KEYUSER_User_PIN |
		KEYBOARD_V1_PIN |
		KEYBOARD_V2_PIN |
		KEYBOARD_V3_PIN |
		KEYBOARD_V4_PIN);
    DL_GPIO_enableInterrupt(GPIOB, KEYUSER_User_PIN |
		KEYBOARD_V1_PIN |
		KEYBOARD_V2_PIN |
		KEYBOARD_V3_PIN |
		KEYBOARD_V4_PIN);
    DL_GPIO_clearPins(GPIOC, LED_L7_PIN |
		LED_L8_PIN |
		OLED_DC_PIN |
		OLED_CS_PIN);
    DL_GPIO_enableOutput(GPIOC, LED_L7_PIN |
		LED_L8_PIN |
		OLED_DC_PIN |
		OLED_CS_PIN);

}


static const DL_SYSCTL_SYSPLLConfig gSYSPLLConfig = {
    .inputFreq              = DL_SYSCTL_SYSPLL_INPUT_FREQ_32_48_MHZ,
	.rDivClk2x              = 1,
	.rDivClk1               = 0,
	.rDivClk0               = 0,
	.enableCLK2x            = DL_SYSCTL_SYSPLL_CLK2X_DISABLE,
	.enableCLK1             = DL_SYSCTL_SYSPLL_CLK1_DISABLE,
	.enableCLK0             = DL_SYSCTL_SYSPLL_CLK0_ENABLE,
	.sysPLLMCLK             = DL_SYSCTL_SYSPLL_MCLK_CLK0,
	.sysPLLRef              = DL_SYSCTL_SYSPLL_REF_HFCLK,
	.qDiv                   = 3,
	.pDiv                   = DL_SYSCTL_SYSPLL_PDIV_1
};
SYSCONFIG_WEAK void SYSCFG_DL_SYSCTL_init(void)
{

	//Low Power Mode is configured to be SLEEP0
    DL_SYSCTL_setBORThreshold(DL_SYSCTL_BOR_THRESHOLD_LEVEL_0);
    DL_SYSCTL_setFlashWaitState(DL_SYSCTL_FLASH_WAIT_STATE_2);

    
	DL_SYSCTL_setSYSOSCFreq(DL_SYSCTL_SYSOSC_FREQ_BASE);
	/* Set default configuration */
	DL_SYSCTL_disableHFXT();
	DL_SYSCTL_disableSYSPLL();
    DL_SYSCTL_setHFCLKSourceHFXTParams(DL_SYSCTL_HFXT_RANGE_32_48_MHZ,10, false);
    DL_SYSCTL_configSYSPLL((DL_SYSCTL_SYSPLLConfig *) &gSYSPLLConfig);
    DL_SYSCTL_setULPCLKDivider(DL_SYSCTL_ULPCLK_DIV_2);
    DL_SYSCTL_setHFCLKDividerForMFPCLK(DL_SYSCTL_HFCLK_MFPCLK_DIVIDER_10);
    DL_SYSCTL_enableMFCLK();
    DL_SYSCTL_enableMFPCLK();
	DL_SYSCTL_setMFPCLKSource(DL_SYSCTL_MFPCLK_SOURCE_HFCLK);
    DL_SYSCTL_setMCLKSource(SYSOSC, HSCLK, DL_SYSCTL_HSCLK_SOURCE_SYSPLL);
    /* INT_GROUP1 Priority */
    NVIC_SetPriority(GPIOB_INT_IRQn, 1);

}



/*
 * Timer clock configuration to be sourced by MFCLK /  (1000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   10000 Hz = 1000000 Hz / (4 * (99 + 1))
 */
static const DL_TimerG_ClockConfig gBASIC_TIMClockConfig = {
    .clockSel    = DL_TIMER_CLOCK_MFCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_4,
    .prescale    = 99U,
};

/*
 * Timer load value (where the counter starts from) is calculated as (timerPeriod * timerClockFreq) - 1
 * BASIC_TIM_INST_LOAD_VALUE = (1 * 10000 Hz) - 1
 */
static const DL_TimerG_TimerConfig gBASIC_TIMTimerConfig = {
    .period     = BASIC_TIM_INST_LOAD_VALUE,
    .timerMode  = DL_TIMER_TIMER_MODE_PERIODIC,
    .startTimer = DL_TIMER_STOP,
};

SYSCONFIG_WEAK void SYSCFG_DL_BASIC_TIM_init(void) {

    DL_TimerG_setClockConfig(BASIC_TIM_INST,
        (DL_TimerG_ClockConfig *) &gBASIC_TIMClockConfig);

    DL_TimerG_initTimerMode(BASIC_TIM_INST,
        (DL_TimerG_TimerConfig *) &gBASIC_TIMTimerConfig);
    DL_TimerG_enableInterrupt(BASIC_TIM_INST , DL_TIMERG_INTERRUPT_ZERO_EVENT);
	NVIC_SetPriority(BASIC_TIM_INST_INT_IRQN, 0);
    DL_TimerG_enableClock(BASIC_TIM_INST);





}

/*
 * Timer clock configuration to be sourced by MFCLK /  (1000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   10000 Hz = 1000000 Hz / (4 * (99 + 1))
 */
static const DL_TimerG_ClockConfig gWATCH_TIMClockConfig = {
    .clockSel    = DL_TIMER_CLOCK_MFCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_4,
    .prescale    = 99U,
};

/*
 * Timer load value (where the counter starts from) is calculated as (timerPeriod * timerClockFreq) - 1
 * WATCH_TIM_INST_LOAD_VALUE = (1 ms * 10000 Hz) - 1
 */
static const DL_TimerG_TimerConfig gWATCH_TIMTimerConfig = {
    .period     = WATCH_TIM_INST_LOAD_VALUE,
    .timerMode  = DL_TIMER_TIMER_MODE_PERIODIC,
    .startTimer = DL_TIMER_STOP,
};

SYSCONFIG_WEAK void SYSCFG_DL_WATCH_TIM_init(void) {

    DL_TimerG_setClockConfig(WATCH_TIM_INST,
        (DL_TimerG_ClockConfig *) &gWATCH_TIMClockConfig);

    DL_TimerG_initTimerMode(WATCH_TIM_INST,
        (DL_TimerG_TimerConfig *) &gWATCH_TIMTimerConfig);
    DL_TimerG_enableInterrupt(WATCH_TIM_INST , DL_TIMERG_INTERRUPT_ZERO_EVENT);
	NVIC_SetPriority(WATCH_TIM_INST_INT_IRQN, 3);
    DL_TimerG_enableClock(WATCH_TIM_INST);





}

/*
 * Timer clock configuration to be sourced by MFCLK /  (1000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   10000 Hz = 1000000 Hz / (4 * (99 + 1))
 */
static const DL_TimerG_ClockConfig gANIME_TIMClockConfig = {
    .clockSel    = DL_TIMER_CLOCK_MFCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_4,
    .prescale    = 99U,
};

/*
 * Timer load value (where the counter starts from) is calculated as (timerPeriod * timerClockFreq) - 1
 * ANIME_TIM_INST_LOAD_VALUE = (1 ms * 10000 Hz) - 1
 */
static const DL_TimerG_TimerConfig gANIME_TIMTimerConfig = {
    .period     = ANIME_TIM_INST_LOAD_VALUE,
    .timerMode  = DL_TIMER_TIMER_MODE_PERIODIC,
    .startTimer = DL_TIMER_STOP,
};

SYSCONFIG_WEAK void SYSCFG_DL_ANIME_TIM_init(void) {

    DL_TimerG_setClockConfig(ANIME_TIM_INST,
        (DL_TimerG_ClockConfig *) &gANIME_TIMClockConfig);

    DL_TimerG_initTimerMode(ANIME_TIM_INST,
        (DL_TimerG_TimerConfig *) &gANIME_TIMTimerConfig);
    DL_TimerG_enableInterrupt(ANIME_TIM_INST , DL_TIMERG_INTERRUPT_ZERO_EVENT);
	NVIC_SetPriority(ANIME_TIM_INST_INT_IRQN, 3);
    DL_TimerG_enableClock(ANIME_TIM_INST);





}

/*
 * Timer clock configuration to be sourced by MFCLK /  (1000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   1000000 Hz = 1000000 Hz / (4 * (0 + 1))
 */
static const DL_TimerA_ClockConfig gBUZZ_TIMClockConfig = {
    .clockSel    = DL_TIMER_CLOCK_MFCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_4,
    .prescale    = 0U,
};

/*
 * Timer load value (where the counter starts from) is calculated as (timerPeriod * timerClockFreq) - 1
 * BUZZ_TIM_INST_LOAD_VALUE = (10us * 1000000 Hz) - 1
 */
static const DL_TimerA_TimerConfig gBUZZ_TIMTimerConfig = {
    .period     = BUZZ_TIM_INST_LOAD_VALUE,
    .timerMode  = DL_TIMER_TIMER_MODE_PERIODIC,
    .startTimer = DL_TIMER_STOP,
};

SYSCONFIG_WEAK void SYSCFG_DL_BUZZ_TIM_init(void) {

    DL_TimerA_setClockConfig(BUZZ_TIM_INST,
        (DL_TimerA_ClockConfig *) &gBUZZ_TIMClockConfig);

    DL_TimerA_initTimerMode(BUZZ_TIM_INST,
        (DL_TimerA_TimerConfig *) &gBUZZ_TIMTimerConfig);
    DL_TimerA_enableInterrupt(BUZZ_TIM_INST , DL_TIMERA_INTERRUPT_ZERO_EVENT);
	NVIC_SetPriority(BUZZ_TIM_INST_INT_IRQN, 3);
    DL_TimerA_enableClock(BUZZ_TIM_INST);





}

/*
 * Timer clock configuration to be sourced by MFCLK /  (1000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   10000 Hz = 1000000 Hz / (4 * (99 + 1))
 */
static const DL_TimerA_ClockConfig gRING_TIMClockConfig = {
    .clockSel    = DL_TIMER_CLOCK_MFCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_4,
    .prescale    = 99U,
};

/*
 * Timer load value (where the counter starts from) is calculated as (timerPeriod * timerClockFreq) - 1
 * RING_TIM_INST_LOAD_VALUE = (250 ms * 10000 Hz) - 1
 */
static const DL_TimerA_TimerConfig gRING_TIMTimerConfig = {
    .period     = RING_TIM_INST_LOAD_VALUE,
    .timerMode  = DL_TIMER_TIMER_MODE_PERIODIC,
    .startTimer = DL_TIMER_STOP,
};

SYSCONFIG_WEAK void SYSCFG_DL_RING_TIM_init(void) {

    DL_TimerA_setClockConfig(RING_TIM_INST,
        (DL_TimerA_ClockConfig *) &gRING_TIMClockConfig);

    DL_TimerA_initTimerMode(RING_TIM_INST,
        (DL_TimerA_TimerConfig *) &gRING_TIMTimerConfig);
    DL_TimerA_enableInterrupt(RING_TIM_INST , DL_TIMERA_INTERRUPT_ZERO_EVENT);
	NVIC_SetPriority(RING_TIM_INST_INT_IRQN, 3);
    DL_TimerA_enableClock(RING_TIM_INST);





}


static const DL_SPI_Config gSPI_0_config = {
    .mode        = DL_SPI_MODE_CONTROLLER,
    .frameFormat = DL_SPI_FRAME_FORMAT_MOTO3_POL0_PHA0,
    .parity      = DL_SPI_PARITY_NONE,
    .dataSize    = DL_SPI_DATA_SIZE_8,
    .bitOrder    = DL_SPI_BIT_ORDER_MSB_FIRST,
};

static const DL_SPI_ClockConfig gSPI_0_clockConfig = {
    .clockSel    = DL_SPI_CLOCK_BUSCLK,
    .divideRatio = DL_SPI_CLOCK_DIVIDE_RATIO_1
};

SYSCONFIG_WEAK void SYSCFG_DL_SPI_0_init(void) {
    DL_SPI_setClockConfig(SPI_0_INST, (DL_SPI_ClockConfig *) &gSPI_0_clockConfig);

    DL_SPI_init(SPI_0_INST, (DL_SPI_Config *) &gSPI_0_config);

    /* Configure Controller mode */
    /*
     * Set the bit rate clock divider to generate the serial output clock
     *     outputBitRate = (spiInputClock) / ((1 + SCR) * 2)
     *     10000000 = (80000000)/((1 + 3) * 2)
     */
    DL_SPI_setBitRateSerialClockDivider(SPI_0_INST, 3);
    /* Set RX and TX FIFO threshold levels */
    DL_SPI_setFIFOThreshold(SPI_0_INST, DL_SPI_RX_FIFO_LEVEL_1_2_FULL, DL_SPI_TX_FIFO_LEVEL_1_2_EMPTY);

    /* Enable module */
    DL_SPI_enable(SPI_0_INST);
}

