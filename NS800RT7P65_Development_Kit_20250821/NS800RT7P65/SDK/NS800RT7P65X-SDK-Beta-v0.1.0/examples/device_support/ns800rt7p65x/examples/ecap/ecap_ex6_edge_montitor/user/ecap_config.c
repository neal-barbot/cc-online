/**
 * @file       ecap_config.c
 * @author     shizqun
 * @version    v1.0.0
 * @date       2025/03/18
 * @brief      Funtion file for NS800RTxxx ECAP module configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|shizequn|2025/03/18|create this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "ecap_config.h"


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
 * @brief   Peripheral Configurations
 */
void Peripheral_init(void)
{
    ECAP_init();
    INPUTXBAR_init();
    EPWM_init();
    // EPWMXBAR_init();
    GPIO_init();
    // SYNC_init();
}

/**
 * @brief   GPIO Configurations
 */
void GPIO_init (void)
{
    /* Configure GPIO0/1 as ePWM1A/1B */
    GPIO_setAnalogMode(GPIO_0, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_0, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(GPIO_0_EPWM1_A);

    GPIO_setAnalogMode(GPIO_1, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_1, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(GPIO_1_EPWM1_B);
    /* Configure GPIO 16 as eCAP input. */
    GPIO_setAnalogMode(GPIO_16, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(GPIO_16_GPIO16);
    GPIO_setPadConfig(GPIO_16, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_16, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_16, GPIO_DIR_MODE_IN);
}

/**
* @brief   ECAP Configurations
*/
void ECAP_init (void)
{
    /* Disable ,clear all capture flags and interrupts. */
    ECAP_disableInterrupt(myECAP,
                          (ECAP_ECEINT_CEVT1_M | ECAP_ECEINT_CEVT2_M | ECAP_ECEINT_CEVT3_M | ECAP_ECEINT_CEVT4_M |
                           ECAP_ECEINT_CTROVF_M | ECAP_ECEINT_CTREQPRD_M | ECAP_ECEINT_CTREQCMP_M));
    ECAP_clearInterrupt(myECAP, (ECAP_ECCLR_CEVT1_M | ECAP_ECCLR_CEVT2_M | ECAP_ECCLR_CEVT3_M | ECAP_ECCLR_CEVT4_M |
                                 ECAP_ECCLR_CTROVF_M | ECAP_ECCLR_CTRPRD_M | ECAP_ECCLR_CTRCMP_M));
    /* Disables time stamp capture. */
    ECAP_disableTimeStampCapture(myECAP);
    /* Stops Time stamp counter. */
    ECAP_stopCounter(myECAP);
    /* Sets eCAP in Capture mode. */
    ECAP_enableCaptureMode(myECAP);
    /* Sets the capture mode. */
    ECAP_setCaptureMode(myECAP, ECAP_CONTINUOUS_CAPTURE_MODE, ECAP_EVENT_4);   // or ECAP_EVENT_2
    /* Sets the Capture event prescaler. */
    ECAP_setEventPrescaler(myECAP, 0U);
    /* Sets the Capture event polarity. */
    ECAP_setEventPolarity(myECAP, ECAP_EVENT_1, ECAP_EVNT_RISING_EDGE); // ECAP_EVNT_RISING_EDGE
    ECAP_setEventPolarity(myECAP, ECAP_EVENT_2, ECAP_EVNT_FALLING_EDGE);  // ECAP_EVNT_FALLING_EDGE
    ECAP_setEventPolarity(myECAP, ECAP_EVENT_3, ECAP_EVNT_RISING_EDGE);
    ECAP_setEventPolarity(myECAP, ECAP_EVENT_4, ECAP_EVNT_FALLING_EDGE);
    /* Configure counter reset on events. */
    ECAP_disableCounterResetOnEvent(myECAP, ECAP_EVENT_1);
    ECAP_disableCounterResetOnEvent(myECAP, ECAP_EVENT_2);
    // ECAP_enableCounterResetOnEvent(myECAP, ECAP_EVENT_2);
    ECAP_disableCounterResetOnEvent(myECAP, ECAP_EVENT_3);
    ECAP_disableCounterResetOnEvent(myECAP, ECAP_EVENT_4);
    // ECAP_enableCounterResetOnEvent(myECAP, ECAP_EVENT_4);
    /* Select eCAP input. */
    ECAP_selectECAPInput(myECAP, ECAP_INPUT_XBAR_INPUT7);
    /* Sets a phase shift value count. */
    ECAP_setPhaseShiftCount(myECAP, 0U);
    /* Enable counter loading with phase shift value. */
    ECAP_enableLoadCounter(myECAP);
    /* Configures Sync out signal mode. */
    ECAP_setSyncOutMode(myECAP, ECAP_SYNC_OUT_DISABLED);
    /* Configures emulation mode. */
    ECAP_setEmulationMode(myECAP, ECAP_EMULATION_STOP);
    /* Set up the source for sync-in pulse.. */
    ECAP_setSyncInPulseSource(myECAP, ECAP_SYNC_IN_PULSE_SRC_SYNCOUT_EPWM1);
    /* Starts Time stamp counter for myECAP. */
    ECAP_startCounter(myECAP);
    /* Enables time stamp capture for myECAP. */
    ECAP_enableTimeStampCapture(myECAP);
    /* Re-arms the eCAP module for myECAP. */
    ECAP_reArm(myECAP);
    /* Enables interrupt source for myECAP0. */
    ECAP_enableInterrupt(myECAP, ( ECAP_ECEINT_CEVT4_M | ECAP_ECEINT_MUNIT1ERROREVT1EN_M));

    //-----------------Signal Monitoring--------------------//

    ECAP_enableSignalMonitoringUnit(myECAP, ECAP_MONITORING_UNIT_1);
    ECAP_selectMonitoringType(myECAP, ECAP_MONITORING_UNIT_1, ECAP_MUNIT_MONITOR_RISE_EDGE);    // or ECAP_MUNIT_MONITOR_FALL_EDGE
}

/**
 * @brief   INPUTXBAR Configurations
 */
void INPUTXBAR_init (void)
{
    myINPUTXBARINPUT0_init();
}

/**
 * @brief   INPUTXBAR7 Configurations
 */
void myINPUTXBARINPUT0_init (void)
{
    XBAR_setInputPin(XBAR, myINPUTXBARINPUT0_INPUT, myINPUTXBARINPUT0_SOURCE);
}

/**
 * @brief   SYNC Scheme Configurations
 */
void SYNC_init(void)
{
    // SYSCON_UNLOCK;
    // SYSCON_setSynCoutSel(SYSCON, 7, 1, SYSCON_SYNCOUTSEL_EPWM1);
    // SYSCON_setSocAOutCyc(SYSCON, 7);
    // SYSCON_setEpwmSocAEn(SYSCON, SYSCON_EPWM1SOCAEN, true);
    // SYSCON_setSocAOE(SYSCON, true);
    // SYSCON_LOCK;
}

/**
 * @brief   EPWM Configurations
 */
void EPWM_init (void)
{
    SYSCON_UNLOCK;
    /* Disable sync(Freeze clock to PWM as well) */
    SYSCON_setTbClkSync(SYSCON, DISABLE);

    EPWM_setClockPrescaler(myEPWM, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_2);
    EPWM_setTimeBasePeriod(myEPWM, 4000);
    EPWM_setTimeBaseCounter(myEPWM, 0);
    EPWM_setTimeBaseCounterMode(myEPWM, EPWM_COUNTER_MODE_UP_DOWN);
//    EPWM_disablePhaseShiftLoad(myEPWM);
    EPWM_enablePhaseShiftLoad(myEPWM);
    EPWM_setPhaseShift(myEPWM, 0);
    EPWM_setCounterCompareValue(myEPWM, EPWM_COUNTER_COMPARE_A, 2000);

    EPWM_setCounterCompareShadowLoadMode(myEPWM, EPWM_COUNTER_COMPARE_A, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM, EPWM_COUNTER_COMPARE_B, 2000);
    EPWM_setCounterCompareShadowLoadMode(myEPWM, EPWM_COUNTER_COMPARE_B, EPWM_COMP_LOAD_ON_CNTR_ZERO);

    EPWM_setActionQualifierAction(myEPWM, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);

    EPWM_setActionQualifierAction(myEPWM, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);

    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM);
    EPWM_setTripZoneAction(myEPWM, EPWM_TZ_ACTION_EVENT_DCAEVT1, EPWM_TZ_ACTION_LOW);
    EPWM_enableTripZoneSignals(myEPWM, EPWM_TZ_SIGNAL_DCAEVT1);
    EPWM_setTripZoneDigitalCompareEventCondition(myEPWM, EPWM_TZ_DC_OUTPUT_A1, EPWM_TZ_EVENT_DCXH_HIGH);
    EPWM_setDigitalCompareEventSyncMode(myEPWM, EPWM_DC_MODULE_A, EPWM_DC_EVENT_1, EPWM_DC_EVENT_INPUT_NOT_SYNCED);

    EPWM_setCountModeAfterSync(myEPWM, EPWM_COUNT_MODE_UP_AFTER_SYNC);
    EPWM_enableSyncOutPulseSource(myEPWM, EPWM_SYNC_OUT_PULSE_ON_CNTR_ZERO);

    /* Enable sync and clock to PWM */
    SYSCON_setTbClkSync(SYSCON, ENABLE);;
    SYSCON_LOCK;
}

/**
 * @brief   EPWMXBAR Configurations
 */
void EPWMXBAR_init (void)
{
    // XBAR_setEPWMMuxConfig(XBAR, myEPWMXBAR0, XBAR_EPWM_MUX32_ECAP1_TRIPOUT);
    // XBAR_enableEPWMMux(XBAR, myEPWMXBAR0, XBAR_MUX32);
}
