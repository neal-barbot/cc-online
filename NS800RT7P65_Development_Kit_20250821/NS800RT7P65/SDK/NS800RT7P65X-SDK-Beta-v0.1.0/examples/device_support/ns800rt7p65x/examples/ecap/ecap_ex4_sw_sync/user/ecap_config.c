/**
 * @file       ecap_config.c
 * @author     Alex-J
 * @version    v1.0.1
 * @date       2025/05/28
 * @brief      Funtion file for NS800RTxxx ECAP module configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|shizequn|2025/03/18|create this file.
 * v1.0.1|Alex-J|2025/05/28|modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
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
 * @brief   ECAP Configurations
 */
void ECAP_init(void)
{
    INPUTXBAR_init();
    myECAP1_init();
    myECAP2_init();
    myECAP3_init();
    GPIO_init();
}

/**
 * @brief   GPIO Configurations
 */
void GPIO_init(void)
{
    /* Configure GPIO 16 as eCAP input. */
    GPIO_setAnalogMode(GPIO_16, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(GPIO_16_GPIO16);
    GPIO_setPadConfig(GPIO_16, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_16, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_16, GPIO_DIR_MODE_IN);
}

/**
* @brief   ECAP1 Configurations
*/
void myECAP1_init(void)
{
    /* Disables time stamp capture. */
    ECAP_disableTimeStampCapture(myECAP1);
    /* Stops Time stamp counter. */
    ECAP_stopCounter(myECAP1);
    /* Sets eCAP in Capture mode. */
    ECAP_enableCaptureMode(myECAP1);
    /* Sets the capture mode. */
    ECAP_setCaptureMode(myECAP1, ECAP_ONE_SHOT_CAPTURE_MODE, ECAP_EVENT_4);
    /* Sets the Capture event prescaler. */
    ECAP_setEventPrescaler(myECAP1, 0U);
    /* Sets the Capture event polarity. */
    ECAP_setEventPolarity(myECAP1, ECAP_EVENT_1, ECAP_EVNT_FALLING_EDGE);
    ECAP_setEventPolarity(myECAP1, ECAP_EVENT_2, ECAP_EVNT_RISING_EDGE);
    ECAP_setEventPolarity(myECAP1, ECAP_EVENT_3, ECAP_EVNT_FALLING_EDGE);
    ECAP_setEventPolarity(myECAP1, ECAP_EVENT_4, ECAP_EVNT_RISING_EDGE);
    /* Configure counter reset on events. */
    ECAP_enableCounterResetOnEvent(myECAP1, ECAP_EVENT_1);
    ECAP_enableCounterResetOnEvent(myECAP1, ECAP_EVENT_2);
    ECAP_enableCounterResetOnEvent(myECAP1, ECAP_EVENT_3);
    ECAP_enableCounterResetOnEvent(myECAP1, ECAP_EVENT_4);
    /* Select eCAP input. */
    ECAP_selectECAPInput(myECAP1,ECAP_INPUT_XBAR_INPUT7);
    /* Sets a phase shift value count. */
    ECAP_setPhaseShiftCount(myECAP1,0U);
    /* Enable counter loading with phase shift value. */
    ECAP_enableLoadCounter(myECAP1);
    /* Load time stamp counter. */
    ECAP_loadCounter(myECAP1);
    /* Configures Sync out signal mode. */
    ECAP_setSyncOutMode(myECAP1,ECAP_SYNC_OUT_SYNCI);
    /* Configures emulation mode. */
    ECAP_setEmulationMode(myECAP1,ECAP_EMULATION_STOP);
    /* Set up the source for sync-in pulse.. */
    ECAP_setSyncInPulseSource(myECAP1, ECAP_SYNC_IN_PULSE_SRC_DISABLE);
    /* Starts Time stamp counter for myECAP1. */
    ECAP_startCounter(myECAP1);
    /* Enables time stamp capture for myECAP1. */
    ECAP_enableTimeStampCapture(myECAP1);
    /* Re-arms the eCAP module for myECAP1. */
    ECAP_reArm(myECAP1);
}

/**
* @brief   ECAP2 Configurations
*/
void myECAP2_init(void)
{
    /* Disables time stamp capture. */
    ECAP_disableTimeStampCapture(myECAP2);
    /* Stops Time stamp counter. */
    ECAP_stopCounter(myECAP2);
    /* Sets eCAP in Capture mode. */
    ECAP_enableCaptureMode(myECAP2);
    /* Sets the capture mode. */
    ECAP_setCaptureMode(myECAP2, ECAP_ONE_SHOT_CAPTURE_MODE, ECAP_EVENT_4);
    /* Sets the Capture event prescaler. */
    ECAP_setEventPrescaler(myECAP2, 0U);
    /* Sets the Capture event polarity. */
    ECAP_setEventPolarity(myECAP2, ECAP_EVENT_1, ECAP_EVNT_FALLING_EDGE);
    ECAP_setEventPolarity(myECAP2, ECAP_EVENT_2, ECAP_EVNT_RISING_EDGE);
    ECAP_setEventPolarity(myECAP2, ECAP_EVENT_3, ECAP_EVNT_FALLING_EDGE);
    ECAP_setEventPolarity(myECAP2, ECAP_EVENT_4, ECAP_EVNT_RISING_EDGE);
    /* Configure counter reset on events. */
    ECAP_enableCounterResetOnEvent(myECAP2, ECAP_EVENT_1);
    ECAP_enableCounterResetOnEvent(myECAP2, ECAP_EVENT_2);
    ECAP_enableCounterResetOnEvent(myECAP2, ECAP_EVENT_3);
    ECAP_enableCounterResetOnEvent(myECAP2, ECAP_EVENT_4);
    /* Select eCAP input. */
    ECAP_selectECAPInput(myECAP2, ECAP_INPUT_XBAR_INPUT7);
    /* Sets a phase shift value count. */
    ECAP_setPhaseShiftCount(myECAP2, 0U);
    /* Enable counter loading with phase shift value. */
    ECAP_enableLoadCounter(myECAP2);
    /* Configures Sync out signal mode. */
    ECAP_setSyncOutMode(myECAP2, ECAP_SYNC_OUT_SYNCI);
    /* Configures emulation mode. */
    ECAP_setEmulationMode(myECAP2, ECAP_EMULATION_STOP);
    /* Set up the source for sync-in pulse.. */
    ECAP_setSyncInPulseSource(myECAP2, ECAP_SYNC_IN_PULSE_SRC_DISABLE);
    /* Starts Time stamp counter for myECAP2. */
    ECAP_startCounter(myECAP2);
    /* Enables time stamp capture for myECAP2. */
    ECAP_enableTimeStampCapture(myECAP2);
    /* Re-arms the eCAP module for myECAP2. */
    ECAP_reArm(myECAP2);
}

/**
* @brief   ECAP3 Configurations
*/
void myECAP3_init(void)
{
    /* Disable ,clear all capture flags and interrupts. */
    ECAP_disableInterrupt(myECAP3,
                          (ECAP_ECEINT_CEVT1_M | ECAP_ECEINT_CEVT2_M | ECAP_ECEINT_CEVT3_M | ECAP_ECEINT_CEVT4_M |
                           ECAP_ECEINT_CTROVF_M | ECAP_ECEINT_CTREQPRD_M | ECAP_ECEINT_CTREQCMP_M));
    ECAP_clearInterrupt(myECAP3, (ECAP_ECCLR_CEVT1_M | ECAP_ECCLR_CEVT2_M | ECAP_ECCLR_CEVT3_M | ECAP_ECCLR_CEVT4_M |
                                  ECAP_ECCLR_CTROVF_M | ECAP_ECCLR_CTRPRD_M | ECAP_ECCLR_CTRCMP_M));
    /* Disables time stamp capture. */
    ECAP_disableTimeStampCapture(myECAP3);
    /* Stops Time stamp counter. */
    ECAP_stopCounter(myECAP3);
    /* Sets eCAP in Capture mode. */
    ECAP_enableCaptureMode(myECAP3);
    /* Sets the capture mode. */
    ECAP_setCaptureMode(myECAP3, ECAP_ONE_SHOT_CAPTURE_MODE, ECAP_EVENT_4);
    /* Sets the Capture event prescaler. */
    ECAP_setEventPrescaler(myECAP3, 0U);
    /* Sets the Capture event polarity. */
    ECAP_setEventPolarity(myECAP3, ECAP_EVENT_1, ECAP_EVNT_FALLING_EDGE);
    ECAP_setEventPolarity(myECAP3, ECAP_EVENT_2, ECAP_EVNT_RISING_EDGE);
    ECAP_setEventPolarity(myECAP3, ECAP_EVENT_3, ECAP_EVNT_FALLING_EDGE);
    ECAP_setEventPolarity(myECAP3, ECAP_EVENT_4, ECAP_EVNT_RISING_EDGE);
    /* Configure counter reset on events. */
    ECAP_enableCounterResetOnEvent(myECAP3, ECAP_EVENT_1);
    ECAP_enableCounterResetOnEvent(myECAP3, ECAP_EVENT_2);
    ECAP_enableCounterResetOnEvent(myECAP3, ECAP_EVENT_3);
    ECAP_enableCounterResetOnEvent(myECAP3, ECAP_EVENT_4);
    /* Select eCAP input. */
    ECAP_selectECAPInput(myECAP3, ECAP_INPUT_XBAR_INPUT7);
    /* Sets a phase shift value count. */
    ECAP_setPhaseShiftCount(myECAP3, 0U);
    /* Enable counter loading with phase shift value. */
    ECAP_enableLoadCounter(myECAP3);
    /* Configures Sync out signal mode. */
    ECAP_setSyncOutMode(myECAP3, ECAP_SYNC_OUT_SYNCI);
    /* Configures emulation mode. */
    ECAP_setEmulationMode(myECAP3, ECAP_EMULATION_STOP);
    /* Set up the source for sync-in pulse.. */
    ECAP_setSyncInPulseSource(myECAP3, ECAP_SYNC_IN_PULSE_SRC_DISABLE);
    /* Starts Time stamp counter for myECAP3. */
    ECAP_startCounter(myECAP3);
    /* Enables time stamp capture for myECAP3. */
    ECAP_enableTimeStampCapture(myECAP3);
    /* Re-arms the eCAP module for myECAP3. */
    ECAP_reArm(myECAP3);
    /* Enables interrupt source for myECAP3. */
    ECAP_enableInterrupt(myECAP3, ECAP_ECEINT_CEVT4_M);
}

/**
 * @brief   INPUTXBAR Configurations
 */
void INPUTXBAR_init(void)
{
    myINPUTXBARINPUT0_init();
}

/**
 * @brief   INPUTXBAR7 Configurations
 */
void myINPUTXBARINPUT0_init(void)
{
    XBAR_setInputPin(XBAR, myINPUTXBARINPUT0_INPUT, myINPUTXBARINPUT0_SOURCE);
}
