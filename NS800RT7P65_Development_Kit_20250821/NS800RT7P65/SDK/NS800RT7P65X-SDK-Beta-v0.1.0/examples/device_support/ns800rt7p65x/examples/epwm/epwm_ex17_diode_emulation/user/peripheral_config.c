/**
 * @file       peripheral_config.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/17
 * @brief      Funtion file for NS800RTxxx epwm example peripheral configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/17|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "peripheral_config.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/

/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief  peripheral Configurations
 */
void peripheral_init(void)
{
    EPWM_init();
    GPIO_init();
    CMPSS_init();
    sync_init();
    DAC_init();
    OUTPUTXBAR_init();
}

/**
 * @brief  GPIO Configurations
 */
void GPIO_init(void)
{
    /* EPWM1A  GPIO configuration */
    GPIO_setAnalogMode(myEPWM1_EPWMA_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM1_EPWMA_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM1_EPWMA_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM1_EPWMA_GPIO, GPIO_QUAL_SYNC);
    /* EPWM1B  GPIO configuration */
    GPIO_setAnalogMode(myEPWM1_EPWMB_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM1_EPWMB_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM1_EPWMB_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM1_EPWMB_GPIO, GPIO_QUAL_SYNC);
    /* EPWM2A  GPIO configuration */
    GPIO_setAnalogMode(myEPWM2_EPWMA_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM2_EPWMA_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM2_EPWMA_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM2_EPWMA_GPIO, GPIO_QUAL_SYNC);
    /* EPWM2B  GPIO configuration */
    GPIO_setAnalogMode(myEPWM2_EPWMB_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM2_EPWMB_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM2_EPWMB_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM2_EPWMB_GPIO, GPIO_QUAL_SYNC);
    /* EPWM4A  GPIO configuration */
    GPIO_setAnalogMode(myEPWM4_EPWMA_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM4_EPWMA_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM4_EPWMA_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM4_EPWMA_GPIO, GPIO_QUAL_SYNC);
    /* EPWM4B  GPIO configuration */
    GPIO_setAnalogMode(myEPWM4_EPWMB_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM4_EPWMB_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM4_EPWMB_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM4_EPWMB_GPIO, GPIO_QUAL_SYNC);

    /* OUTPUTXBAR1 -> EPWM1_DEACTIVE Pinmux */
    GPIO_setAnalogMode(GPIO_24, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(EPWM1_DEACTIVE_OUTPUTXBAR_PIN_CONFIG);

    /* OUTPUTXBAR2 -> CMPSS_TRIPH Pinmux */
    GPIO_setAnalogMode(GPIO_25, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(CMPSS_TRIPH_OUTPUTXBAR_PIN_CONFIG);

    /* OUTPUTXBAR3 -> CMPSS_TRIPL Pinmux */
    GPIO_setAnalogMode(GPIO_26, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(CMPSS_TRIPL_OUTPUTXBAR_PIN_CONFIG);

    /* OUTPUTXBAR4 -> EPWM4_DEMONTRIP Pinmux */
    GPIO_setAnalogMode(GPIO_15, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(EPWM4_DEMONTRIP_OUTPUTXBAR_PIN_CONFIG);
}

/**
 * @brief  EPWM1 Configurations
 */
void EPWM_init(void)
{
    /* EPWM1 configurations */
    EPWM_setClockPrescaler(myEPWM1_BASE, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_2);
    EPWM_setTimeBasePeriod(myEPWM1_BASE, 1999);
    EPWM_setTimeBaseCounter(myEPWM1_BASE, 0);
    EPWM_setTimeBaseCounterMode(myEPWM1_BASE, EPWM_COUNTER_MODE_UP);
    EPWM_disablePhaseShiftLoad(myEPWM1_BASE);
    EPWM_setPhaseShift(myEPWM1_BASE, 0);
    EPWM_enableSyncOutPulseSource(myEPWM1_BASE, EPWM_SYNC_OUT_PULSE_ON_ALL);
    EPWM_setCounterCompareValue(myEPWM1_BASE, EPWM_COUNTER_COMPARE_A, 1000);
    EPWM_setCounterCompareShadowLoadMode(myEPWM1_BASE, EPWM_COUNTER_COMPARE_A, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM1_BASE, EPWM_COUNTER_COMPARE_B, 1000);
    EPWM_setCounterCompareShadowLoadMode(myEPWM1_BASE, EPWM_COUNTER_COMPARE_B, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM1_BASE, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM1_BASE);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM1_BASE, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM1_BASE);
    EPWM_enableDiodeEmulationMode(myEPWM1_BASE);
    EPWM_selectDiodeEmulationTripSignal(myEPWM1_BASE, EPWM_DE_CHANNEL_A, EPWM_DE_SRC_TRIPH);
    EPWM_selectDiodeEmulationPWMsignal(myEPWM1_BASE, EPWM_DE_CHANNEL_A, EPWM_DE_HIGH);
    EPWM_selectDiodeEmulationPWMsignal(myEPWM1_BASE, EPWM_DE_CHANNEL_B, EPWM_DE_LOW);
    /* EPWM2 configurations */
    EPWM_setClockPrescaler(myEPWM2_BASE, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_2);
    EPWM_setTimeBasePeriod(myEPWM2_BASE, 1999);
    EPWM_setTimeBaseCounter(myEPWM2_BASE, 0);
    EPWM_setTimeBaseCounterMode(myEPWM2_BASE, EPWM_COUNTER_MODE_UP);
    EPWM_disablePhaseShiftLoad(myEPWM2_BASE);
    EPWM_setPhaseShift(myEPWM2_BASE, 0);
    EPWM_enableSyncOutPulseSource(myEPWM2_BASE, EPWM_SYNC_OUT_PULSE_ON_ALL);
    EPWM_setCounterCompareValue(myEPWM2_BASE, EPWM_COUNTER_COMPARE_A, 1000);
    EPWM_setCounterCompareShadowLoadMode(myEPWM2_BASE, EPWM_COUNTER_COMPARE_A, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM2_BASE, EPWM_COUNTER_COMPARE_B, 1000);
    EPWM_setCounterCompareShadowLoadMode(myEPWM2_BASE, EPWM_COUNTER_COMPARE_B, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM2_BASE, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM2_BASE);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM2_BASE, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM2_BASE);
    EPWM_enableDiodeEmulationMode(myEPWM2_BASE);
    EPWM_setDiodeEmulationReentryDelay(myEPWM2_BASE, 250);
    EPWM_selectDiodeEmulationTripSignal(myEPWM2_BASE, EPWM_DE_CHANNEL_A, EPWM_DE_SRC_TRIPH);
    EPWM_selectDiodeEmulationPWMsignal(myEPWM2_BASE, EPWM_DE_CHANNEL_A, EPWM_DE_HIGH);
    EPWM_selectDiodeEmulationPWMsignal(myEPWM2_BASE, EPWM_DE_CHANNEL_B, EPWM_DE_LOW);
    /* EPWM4 configurations */
    EPWM_setClockPrescaler(myEPWM4_BASE, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_2);
    EPWM_setTimeBasePeriod(myEPWM4_BASE, 1999);
    EPWM_setTimeBaseCounter(myEPWM4_BASE, 0);
    EPWM_setTimeBaseCounterMode(myEPWM4_BASE, EPWM_COUNTER_MODE_UP);
    EPWM_disablePhaseShiftLoad(myEPWM4_BASE);
    EPWM_setPhaseShift(myEPWM4_BASE, 0);
    EPWM_enableSyncOutPulseSource(myEPWM4_BASE, EPWM_SYNC_OUT_PULSE_ON_ALL);
    EPWM_setCounterCompareValue(myEPWM4_BASE, EPWM_COUNTER_COMPARE_A, 1000);
    EPWM_setCounterCompareShadowLoadMode(myEPWM4_BASE, EPWM_COUNTER_COMPARE_A, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM4_BASE, EPWM_COUNTER_COMPARE_B, 1000);
    EPWM_setCounterCompareShadowLoadMode(myEPWM4_BASE, EPWM_COUNTER_COMPARE_B, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setActionQualifierAction(myEPWM4_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM4_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM4_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM4_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM4_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM4_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setActionQualifierAction(myEPWM4_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM4_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM4_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM4_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM4_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM4_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM4_BASE, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM4_BASE);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM4_BASE, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM4_BASE);
    EPWM_setTripZoneAction(myEPWM4_BASE, EPWM_TZ_ACTION_EVENT_DCAEVT1, EPWM_TZ_ACTION_DISABLE);
    EPWM_enableTripOutSource(myEPWM4_BASE, EPWM_TZ_TRIPOUT_DCAEVT1);
    EPWM_enableDiodeEmulationMode(myEPWM4_BASE);
    EPWM_enableDiodeEmulationMonitorModeControl(myEPWM4_BASE);
    EPWM_setDiodeEmulationMonitorModeStep(myEPWM4_BASE, EPWM_DE_COUNT_UP, 1);
    EPWM_setDiodeEmulationMonitorModeStep(myEPWM4_BASE, EPWM_DE_COUNT_DOWN, 1);
    EPWM_setDiodeEmulationMonitorCounterThreshold(myEPWM4_BASE, 250);
    EPWM_selectDiodeEmulationTripSignal(myEPWM4_BASE, EPWM_DE_CHANNEL_A, EPWM_DE_SRC_TRIPH);
    EPWM_selectDiodeEmulationPWMsignal(myEPWM4_BASE, EPWM_DE_CHANNEL_A, EPWM_DE_HIGH);
    EPWM_selectDiodeEmulationPWMsignal(myEPWM4_BASE, EPWM_DE_CHANNEL_B, EPWM_DE_LOW);
    EPWM_setTripZoneDigitalCompareEventCondition(myEPWM4_BASE, EPWM_TZ_DC_OUTPUT_A1, EPWM_TZ_EVENT_DCXH_HIGH);
}

void CMPSS_init(void)
{
    /* Select the value for CMP1HPMXSEL. */
    ANASS_selectCMPHPMux(ANASS_CMPHPMUX_SELECT_1, 1U);
    ANASS_selectCMPLPMux(ANASS_CMPLPMUX_SELECT_1, 1U);

    /* Sets the configuration for the high comparator. */
    CMPSS_configHighComparator(CMPSS1, 0U);
    CMPSS_configLowComparator(CMPSS1, 0U);

    /* Sets the configuration for the internal comparator DACs. */
    CMPSS_configHighDAC (CMPSS1, (CMPSS_DACVAL_SYSCLK | CMPSS_DACREF_VDDA | CMPSS_DACSRC_SHDW));
    CMPSS_configLowDAC (CMPSS1, CMPSS_DACSRC_SHDW);

    /* Sets the value of the internal DAC of the high comparator. */
    CMPSS_setDACValueHigh(CMPSS1, 128U);
    CMPSS_setDACValueLow(CMPSS1, 10U);

    CMPSS_selectDEACTIVESource(CMPSS1, CMPSS_EPWM1_Deactive);

    /* Configures the digital filter of the high comparator. */
    CMPSS_configFilterHigh(CMPSS1, 0, 2U, 2U);
    CMPSS_configFilterLow(CMPSS1, 0, 2U, 2U);

    /* Initializes the digital filter of the high comparator. */
    CMPSS_initFilterHigh(CMPSS1);
    CMPSS_initFilterLow(CMPSS1);

    /* Sets the output signal configuration for the high comparator. */
    CMPSS_configOutputsHigh(CMPSS1, (uint16_t)CMPSS_TRIPOUT_FILTER | (uint16_t)CMPSS_TRIP_FILTER);
    CMPSS_configOutputsLow(CMPSS1, (uint16_t)CMPSS_TRIPOUT_FILTER | (uint16_t)CMPSS_TRIP_FILTER);

    /* Sets the comparator hysteresis settings. */
    CMPSS_setHysteresis(CMPSS1, CMPSS_COMPHYS_NONE);

    /* Configures the comparator subsystem's ramp generator. */
    CMPSS_configRampHigh(CMPSS1, CMPSS_RAMP_DIR_DOWN, 0U, 0U, 0U, CMPSS_EPWM2_SYNCPER, ENABLE);
    CMPSS_configRampLow(CMPSS1, CMPSS_RAMP_DIR_DOWN, 0U, 0U, 0U, CMPSS_EPWM2_SYNCPER, ENABLE);

    /* Disables reset of HIGH comparator digital filter output latch on PWMSYNC */
    CMPSS_disableLatchResetOnPWMSYNCHigh(CMPSS1);
    CMPSS_disableLatchResetOnPWMSYNCLow(CMPSS1);

    CMPSS_configBlankingSourceHigh(CMPSS1, CMPSS_EPWM2_BLANK);
    CMPSS_configBlankingSourceLow(CMPSS1, CMPSS_EPWM2_BLANK);
    CMPSS_disableBlankingHigh(CMPSS1);
    CMPSS_disableBlankingLow(CMPSS1);

    /* Configures whether or not the digital filter latches are reset by PWMSYNC */
    CMPSS_configLatchOnPWMSYNC(CMPSS1, DISABLE, DISABLE);

    /* Enables the CMPSS module. */
    CMPSS_enableHighModule(CMPSS1);
}

/**
 * @brief  DAC configurations
 */
void DAC_init(void)
{
    /* Disable DAC and close output function */
    DAC_disableModule(DAC1);
    /* DACVALA load on next SYSCLK. Determines when the DACVALA register is updated with the value from DACVALS */
    DAC_setLoadMode(DAC1, DAC_LOAD_SYSCLK);
    /* DAC delayTime */
    DAC_setDetaDelayTime(DAC1, 0xFF);
    /* DAC SettlingTime */
    DAC_setSettlingTime(DAC1, 0xFF);
    /* DAC SettlingTime */
    DAC_setDacVrefMode(DAC1, DAC_REFSEL_VREFHI);
    /* 0:Internal reference voltage    1:External reference voltage */
    ANASS->ANAREFCTL.BIT.ANAREFSEL = 0;
    /* 0:  1.65V    1:  2.5V */
    ANASS->ANAREFCTL.BIT.ANAREF2P5SEL = 1;
    /* set DAC value is zero */
    DAC_setShadowValue(DAC1, 0x0);
    /* Enable DAC and close output function */
    DAC_enableModule(DAC1);
    /* Delay for buffered DAC to power up */
    Delay_us(5000);
}

/**
 * @brief  OUTPUT XBAR configurations
 */
void OUTPUTXBAR_init(void)
{
    EPWM1_DEACTIVE_init();
    CMPSS_TRIPH_init();
    CMPSS_TRIPL_init();
    EPWM4_DEMONTRIP_init();
}

void EPWM1_DEACTIVE_init(void)
{
    XBAR_setOutputLatchMode(myOUTPUTXBARBASE, EPWM1_DEACTIVE, false);
    XBAR_invertOutputSignal(myOUTPUTXBARBASE, EPWM1_DEACTIVE, false);

    /* Mux configuration */
    XBAR_setOutputMuxConfig(myOUTPUTXBARBASE, EPWM1_DEACTIVE, XBAR_OUT_MUX32_EPWM1_DE_ACTIVE);
    XBAR_enableOutputMux(myOUTPUTXBARBASE, EPWM1_DEACTIVE, XBAR_MUX32);
}
void CMPSS_TRIPH_init(void)
{
    XBAR_setOutputLatchMode(myOUTPUTXBARBASE, CMPSS_TRIPH, false);
    XBAR_invertOutputSignal(myOUTPUTXBARBASE, CMPSS_TRIPH, false);

    /* Mux configuration */
    XBAR_setOutputMuxConfig(myOUTPUTXBARBASE, CMPSS_TRIPH, XBAR_OUT_MUX00_CMPSS1_CTRIPOUTH);
    XBAR_enableOutputMux(myOUTPUTXBARBASE, CMPSS_TRIPH, XBAR_MUX00);
}
void CMPSS_TRIPL_init(void)
{
    XBAR_setOutputLatchMode(myOUTPUTXBARBASE, CMPSS_TRIPL, false);
    XBAR_invertOutputSignal(myOUTPUTXBARBASE, CMPSS_TRIPL, false);

    /* Mux configuration */
    XBAR_setOutputMuxConfig(myOUTPUTXBARBASE, CMPSS_TRIPL, XBAR_OUT_MUX01_CMPSS1_CTRIPOUTL);
    XBAR_enableOutputMux(myOUTPUTXBARBASE, CMPSS_TRIPL, XBAR_MUX01);
}
void EPWM4_DEMONTRIP_init(void)
{
    XBAR_setOutputLatchMode(myOUTPUTXBARBASE, EPWM4_DEMONTRIP, false);
    XBAR_invertOutputSignal(myOUTPUTXBARBASE, EPWM4_DEMONTRIP, false);

    /* Mux configuration */
    XBAR_setOutputMuxConfig(myOUTPUTXBARBASE, EPWM4_DEMONTRIP, XBAR_OUT_MUX35_EPWM4_DE_DEMONTRIP);
    XBAR_enableOutputMux(myOUTPUTXBARBASE, EPWM4_DEMONTRIP, XBAR_MUX35);
}

/**
 * @brief  EPWM SYNC Configurations
 */
void sync_init(void)
{
    /* Enable SYNCOUT output and Select EPWM1SYNCOUT as SYNCOUT */
    SYSCON_UNLOCK;
    SYSCON_setSynCoutSel(SYSCON, 7, 1, SYSCON_SYNCOUTSEL_EPWM1);
    SYSCON_LOCK;
    /* Enable the TBCTR=ZERO event to set the EPWM1SYNCOUT signal. */
    EPWM_enableSyncOutPulseSource(EPWM1, EPWM_SYNC_OUT_PULSE_ON_CNTR_ZERO);
}
