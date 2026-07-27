/**
 * @file       ecap_config.c
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/05/14
 * @brief      Funtion file for NS800RTxxx ECAP module configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/05/14|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "ecap_config.h"
#include "system_NS800RT7xxx.h"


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
    GPIO_init();
    myECAP1_init();
    OUTPUTXBAR_init();
}

/**
 * @brief   GPIO Configurations
 */
void GPIO_init(void)
{
    /* GPIO16 -> Input */
    GPIO_setPinConfig(GPIO_16_GPIO16);
    GPIO_setAnalogMode(myGPIO16, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(myGPIO16, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myGPIO16, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(myGPIO16, GPIO_DIR_MODE_IN);
}

/**
 * @brief   ECAP1 Configurations
 */
void myECAP1_init(void)
{
    /* Disable ,clear all capture flags and interrupts. */
    ECAP_disableInterrupt(myECAP1,
                          (ECAP_ECEINT_CEVT1_M | ECAP_ECEINT_CEVT2_M | ECAP_ECEINT_CEVT3_M | ECAP_ECEINT_CEVT4_M |
                           ECAP_ECEINT_CTROVF_M | ECAP_ECEINT_CTREQPRD_M | ECAP_ECEINT_CTREQCMP_M));
    ECAP_clearInterrupt(myECAP1, (ECAP_ECCLR_CEVT1_M | ECAP_ECCLR_CEVT2_M | ECAP_ECCLR_CEVT3_M | ECAP_ECCLR_CEVT4_M |
                                  ECAP_ECCLR_CTROVF_M | ECAP_ECCLR_CTRPRD_M | ECAP_ECCLR_CTRCMP_M));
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
    /* Configure counter reset on events */
    ECAP_enableCounterResetOnEvent(myECAP1, ECAP_EVENT_1);
    ECAP_enableCounterResetOnEvent(myECAP1, ECAP_EVENT_2);
    ECAP_enableCounterResetOnEvent(myECAP1, ECAP_EVENT_3);
    ECAP_enableCounterResetOnEvent(myECAP1, ECAP_EVENT_4);
    /* Select eCAP input. */
    ECAP_selectECAPInput(myECAP1, ECAP_INPUT_XBAR_INPUT7);
    /* Sets a phase shift value count. */
    ECAP_setPhaseShiftCount(myECAP1, 0U);
    /* Enable counter loading with phase shift value. */
    ECAP_enableLoadCounter(myECAP1);
    /* Configures Sync out signal mode. */
    ECAP_setSyncOutMode(myECAP1, ECAP_SYNC_OUT_SYNCI);
    /* Configures emulation mode. */
    ECAP_setEmulationMode(myECAP1, ECAP_EMULATION_STOP);
    /* Set up the source for sync-in pulse.. */
    ECAP_setSyncInPulseSource(myECAP1, ECAP_SYNC_IN_PULSE_SRC_DISABLE);
    /* Starts Time stamp counter for myECAP0. */
    ECAP_startCounter(myECAP1);
    /* Enables time stamp capture for myECAP0. */
    ECAP_enableTimeStampCapture(myECAP1);
    /* Re-arms the eCAP module for myECAP0. */
    ECAP_reArm(myECAP1);
    /* Enables interrupt source for myECAP0. */
    ECAP_enableInterrupt(myECAP1, (ECAP_ECEINT_CEVT4_M));
}

/**
 * @brief   OUTPUTXBAR Configurations
 */
void OUTPUTXBAR_init(void)
{
    myOUTPUTXBAR7_init();
}

/**
 * @brief   OUTPUTXBAR7 Configurations
 */
void myOUTPUTXBAR7_init(void)
{
    XBAR_setInputPin(XBAR, myINPUTXBARINPUT7_INPUT, myINPUTXBARINPUT7_SOURCE);
}
