/**
 * @file       peripheral_config.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/03
 * @brief      Funtion file for NS800RTxxx epwm example peripheral configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/03|create this file.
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
    INPUTXBAR_init();
    EPWMXBAR_init();
    OUTPUTXBAR_init();
    sync_init();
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

    /* OUTPUTXBAR1 -> myOUTPUTXBAR0 Pinmux */
    GPIO_setAnalogMode(GPIO_24, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myOUTPUTXBAR0_OUTPUTXBAR_PIN_CONFIG);
    /* OUTPUTXBAR2 -> myOUTPUTXBAR1 Pinmux */
    GPIO_setAnalogMode(GPIO_25, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myOUTPUTXBAR1_OUTPUTXBAR_PIN_CONFIG);

    /* GPIO31 configuration */
    GPIO_setAnalogMode(GPIO_31, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(GPIO_31_GPIO31);
    GPIO_setPadConfig(GPIO_31, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_31, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_31, GPIO_DIR_MODE_OUT);
    /* GPIO34 configuration */
    GPIO_setAnalogMode(GPIO_34, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(GPIO_34_GPIO34);
    GPIO_setPadConfig(GPIO_34, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_34, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_34, GPIO_DIR_MODE_OUT);
}

/**
 * @brief  EPWM1 Configurations
 */
void EPWM_init(void)
{
    /* EPWM1 configurations */
    EPWM_setClockPrescaler(myEPWM1_BASE, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_2);
    EPWM_setPeriodLoadMode(myEPWM1_BASE, EPWM_PERIOD_DIRECT_LOAD);
    EPWM_setTimeBasePeriod(myEPWM1_BASE, 1999);
    EPWM_setTimeBaseCounter(myEPWM1_BASE, 0);
    EPWM_setTimeBaseCounterMode(myEPWM1_BASE, EPWM_COUNTER_MODE_UP);
    EPWM_disablePhaseShiftLoad(myEPWM1_BASE);
    EPWM_setPhaseShift(myEPWM1_BASE, 0);
    EPWM_setSyncInPulseSource(myEPWM1_BASE, EPWM_SYNC_IN_PULSE_SRC_DISABLE);
    EPWM_enableSyncOutPulseSource(myEPWM1_BASE, EPWM_SYNC_OUT_PULSE_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM1_BASE, EPWM_COUNTER_COMPARE_A, 0);
    EPWM_setCounterCompareShadowLoadMode(myEPWM1_BASE, EPWM_COUNTER_COMPARE_A, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM1_BASE, EPWM_COUNTER_COMPARE_B, 0);
    EPWM_setCounterCompareShadowLoadMode(myEPWM1_BASE, EPWM_COUNTER_COMPARE_B, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareShadowLoadMode(myEPWM1_BASE, EPWM_COUNTER_COMPARE_C, EPWM_COMP_LOAD_ON_CNTR_PERIOD);
    EPWM_setCounterCompareShadowLoadMode(myEPWM1_BASE, EPWM_COUNTER_COMPARE_D, EPWM_COMP_LOAD_ON_CNTR_PERIOD);
    EPWM_enableXCMPMode(myEPWM1_BASE);
    EPWM_allocAXCMP(myEPWM1_BASE, EPWM_XCMP_8_CMPA);
    EPWM_setXCMPRegValue(myEPWM1_BASE, EPWM_XCMP2_ACTIVE, 250);
    EPWM_setXCMPRegValue(myEPWM1_BASE, EPWM_XCMP3_ACTIVE, 500);
    EPWM_setXCMPRegValue(myEPWM1_BASE, EPWM_XCMP4_ACTIVE, 750);
    EPWM_setXCMPRegValue(myEPWM1_BASE, EPWM_XCMP5_ACTIVE, 1000);
    EPWM_setXCMPRegValue(myEPWM1_BASE, EPWM_XCMP6_ACTIVE, 1250);
    EPWM_setXCMPRegValue(myEPWM1_BASE, EPWM_XCMP7_ACTIVE, 1500);
    EPWM_setXCMPRegValue(myEPWM1_BASE, EPWM_XCMP8_ACTIVE, 1750);
    EPWM_setXCMPRegValue(myEPWM1_BASE, EPWM_XTBPRD_ACTIVE, 1999);
    EPWM_setXCMPActionQualifierAction(myEPWM1_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP1);
    EPWM_setXCMPActionQualifierAction(myEPWM1_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP2);
    EPWM_setXCMPActionQualifierAction(myEPWM1_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP3);
    EPWM_setXCMPActionQualifierAction(myEPWM1_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP4);
    EPWM_setXCMPActionQualifierAction(myEPWM1_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP5);
    EPWM_setXCMPActionQualifierAction(myEPWM1_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP6);
    EPWM_setXCMPActionQualifierAction(myEPWM1_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP7);
    EPWM_setXCMPActionQualifierAction(myEPWM1_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP8);
    EPWM_setXMINMAXRegValue(myEPWM1_BASE, EPWM_XMIN_ACTIVE, 300);
    EPWM_setXMINMAXRegValue(myEPWM1_BASE, EPWM_XMAX_ACTIVE, 400);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM1_BASE, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM1_BASE);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM1_BASE, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM1_BASE);
    EPWM_enableTripZoneInterrupt(myEPWM1_BASE, EPWM_TZ_INTERRUPT_CAPEVT);
    EPWM_enableTripOutSource(myEPWM1_BASE, EPWM_TZ_TRIPOUT_CAPEVT);
    EPWM_enableDigitalCompareCounterCapture(myEPWM1_BASE);
    EPWM_enableCaptureInEvent(myEPWM1_BASE);
    EPWM_selectCaptureTripInput(myEPWM1_BASE, EPWM_DC_TRIP_TRIPIN4, EPWM_CAPTURE_INPUT);
    EPWM_enableCaptureTripCombinationInput(myEPWM1_BASE, EPWM_DC_COMBINATIONAL_TRIPIN4, EPWM_CAPTURE_INPUT);
    EPWM_selectCaptureTripInput(myEPWM1_BASE, EPWM_DC_TRIP_TRIPIN4, EPWM_CAPTURE_GATE);
    EPWM_enableCaptureTripCombinationInput(myEPWM1_BASE, EPWM_DC_COMBINATIONAL_TRIPIN4, EPWM_CAPTURE_GATE);
    /* EPWM2 configurations */
    EPWM_setClockPrescaler(myEPWM2_BASE, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_2);
    EPWM_setPeriodLoadMode(myEPWM2_BASE, EPWM_PERIOD_DIRECT_LOAD);
    EPWM_setTimeBasePeriod(myEPWM2_BASE, 1999);
    EPWM_setTimeBaseCounter(myEPWM2_BASE, 0);
    EPWM_setTimeBaseCounterMode(myEPWM2_BASE, EPWM_COUNTER_MODE_UP);
    EPWM_disablePhaseShiftLoad(myEPWM2_BASE);
    EPWM_setPhaseShift(myEPWM2_BASE, 0);
    EPWM_setSyncInPulseSource(myEPWM2_BASE, EPWM_SYNC_IN_PULSE_SRC_DISABLE);
    EPWM_setCounterCompareValue(myEPWM2_BASE, EPWM_COUNTER_COMPARE_A, 0);
    EPWM_setCounterCompareShadowLoadMode(myEPWM2_BASE, EPWM_COUNTER_COMPARE_A, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM2_BASE, EPWM_COUNTER_COMPARE_B, 0);
    EPWM_setCounterCompareShadowLoadMode(myEPWM2_BASE, EPWM_COUNTER_COMPARE_B, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareShadowLoadMode(myEPWM2_BASE, EPWM_COUNTER_COMPARE_C, EPWM_COMP_LOAD_ON_CNTR_PERIOD);
    EPWM_setCounterCompareShadowLoadMode(myEPWM2_BASE, EPWM_COUNTER_COMPARE_D, EPWM_COMP_LOAD_ON_CNTR_PERIOD);
    EPWM_enableXCMPMode(myEPWM2_BASE);
    EPWM_allocAXCMP(myEPWM2_BASE, EPWM_XCMP_8_CMPA);
    EPWM_setXCMPRegValue(myEPWM2_BASE, EPWM_XCMP2_ACTIVE, 250);
    EPWM_setXCMPRegValue(myEPWM2_BASE, EPWM_XCMP3_ACTIVE, 500);
    EPWM_setXCMPRegValue(myEPWM2_BASE, EPWM_XCMP4_ACTIVE, 750);
    EPWM_setXCMPRegValue(myEPWM2_BASE, EPWM_XCMP5_ACTIVE, 1000);
    EPWM_setXCMPRegValue(myEPWM2_BASE, EPWM_XCMP6_ACTIVE, 1250);
    EPWM_setXCMPRegValue(myEPWM2_BASE, EPWM_XCMP7_ACTIVE, 1500);
    EPWM_setXCMPRegValue(myEPWM2_BASE, EPWM_XCMP8_ACTIVE, 1750);
    EPWM_setXCMPRegValue(myEPWM2_BASE, EPWM_XTBPRD_ACTIVE, 1999);
    EPWM_setXCMPActionQualifierAction(myEPWM2_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP1);
    EPWM_setXCMPActionQualifierAction(myEPWM2_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP2);
    EPWM_setXCMPActionQualifierAction(myEPWM2_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP3);
    EPWM_setXCMPActionQualifierAction(myEPWM2_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP4);
    EPWM_setXCMPActionQualifierAction(myEPWM2_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP5);
    EPWM_setXCMPActionQualifierAction(myEPWM2_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP6);
    EPWM_setXCMPActionQualifierAction(myEPWM2_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP7);
    EPWM_setXCMPActionQualifierAction(myEPWM2_BASE, EPWM_XCMP_ACTIVE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_XCMP8);
    EPWM_setXMINMAXRegValue(myEPWM2_BASE, EPWM_XMIN_ACTIVE, 300);
    EPWM_setXMINMAXRegValue(myEPWM2_BASE, EPWM_XMAX_ACTIVE, 600);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM2_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM2_BASE, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM2_BASE);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM2_BASE, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM2_BASE);
    EPWM_enableTripZoneInterrupt(myEPWM2_BASE, EPWM_TZ_INTERRUPT_CAPEVT);
    EPWM_enableTripOutSource(myEPWM2_BASE, EPWM_TZ_TRIPOUT_CAPEVT);
    EPWM_enableDigitalCompareCounterCapture(myEPWM2_BASE);
    EPWM_enableCaptureInEvent(myEPWM2_BASE);
    EPWM_selectCaptureTripInput(myEPWM2_BASE, EPWM_DC_TRIP_TRIPIN5, EPWM_CAPTURE_INPUT);
    EPWM_enableCaptureTripCombinationInput(myEPWM2_BASE, EPWM_DC_COMBINATIONAL_TRIPIN5, EPWM_CAPTURE_INPUT);
    EPWM_selectCaptureTripInput(myEPWM2_BASE, EPWM_DC_TRIP_TRIPIN5, EPWM_CAPTURE_GATE);
    EPWM_enableCaptureTripCombinationInput(myEPWM2_BASE, EPWM_DC_COMBINATIONAL_TRIPIN5, EPWM_CAPTURE_GATE);
}


/**
 * @brief  INPUT XBAR configurations
 */
void INPUTXBAR_init(void)
{
    XBAR_setInputPin(myINPUTXBARBASE, myINPUTXBARINPUT0_INPUT, myINPUTXBARINPUT0_SOURCE);
    XBAR_lockInput(myINPUTXBARBASE, myINPUTXBARINPUT0_INPUT);
    XBAR_setInputPin(myINPUTXBARBASE, myINPUTXBARINPUT1_INPUT, myINPUTXBARINPUT1_SOURCE);
    XBAR_lockInput(myINPUTXBARBASE, myINPUTXBARINPUT1_INPUT);
}

/**
 * @brief  OUTPUT XBAR configurations
 */
void OUTPUTXBAR_init(void)
{
    XBAR_setOutputLatchMode(myOUTPUTXBARBASE, myOUTPUTXBAR0, false);
    XBAR_invertOutputSignal(myOUTPUTXBARBASE, myOUTPUTXBAR0, false);

    /* Mux configuration */
    XBAR_setOutputMuxConfig(myOUTPUTXBARBASE, myOUTPUTXBAR0, XBAR_OUT_MUX32_EPWM1_TRIPOUT);
    XBAR_enableOutputMux(myOUTPUTXBARBASE, myOUTPUTXBAR0, XBAR_MUX32);

    XBAR_setOutputLatchMode(myOUTPUTXBARBASE, myOUTPUTXBAR1, false);
    XBAR_invertOutputSignal(myOUTPUTXBARBASE, myOUTPUTXBAR1, false);

    /* Mux configuration */
    XBAR_setOutputMuxConfig(myOUTPUTXBARBASE, myOUTPUTXBAR1, XBAR_OUT_MUX33_EPWM2_TRIPOUT);
    XBAR_enableOutputMux(myOUTPUTXBARBASE, myOUTPUTXBAR1, XBAR_MUX33);
}

/**
 * @brief  EPWM XBAR configurations
 */
void EPWMXBAR_init(void)
{
    XBAR_setEPWMMuxConfig(myEPWMXBARABASE, XBAR_TRIPA4, XBAR_EPWM_MUX01_INPUTXBAR1_INPUT1);
    XBAR_enableEPWMMux(myEPWMXBARABASE, XBAR_TRIPA4, XBAR_MUX01);
    XBAR_setEPWMMuxConfig(myEPWMXBARABASE, XBAR_TRIPA5, XBAR_EPWM_MUX03_INPUTXBAR1_INPUT2);
    XBAR_enableEPWMMux(myEPWMXBARABASE, XBAR_TRIPA5, XBAR_MUX03);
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
    /* Enable the TBCTR=ZERO event to set the EPWM2SYNCOUT signal. */
    EPWM_enableSyncOutPulseSource(EPWM2, EPWM_SYNC_OUT_PULSE_ON_CNTR_ZERO);

}






