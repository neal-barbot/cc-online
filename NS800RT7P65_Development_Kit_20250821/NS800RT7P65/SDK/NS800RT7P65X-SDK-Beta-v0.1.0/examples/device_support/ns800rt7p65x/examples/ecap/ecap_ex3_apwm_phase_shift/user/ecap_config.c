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
    myECAP0_init();
    myECAP1_init();
    myECAP_GPIO_init();
    OUTPUTXBAR_init();
}

/**
* @brief   ECAP APWM mode GPIO Configurations
*/
void myECAP_GPIO_init(void)
{
    /* OUTPUTXBAR3 -> myOUTPUTXBAR0 Pinmux */
    GPIO_setPinConfig(myOUTPUTXBAR0_OUTPUTXBAR_PIN_CONFIG);
    GPIO_setAnalogMode(ECAP0_APWM_GPIO5, GPIO_ANALOG_DISABLED);
    GPIO_setDirectionMode(ECAP0_APWM_GPIO5, GPIO_DIR_MODE_OUT);
    /* OUTPUTXBAR4 -> myOUTPUTXBAR1 Pinmux */
    GPIO_setPinConfig(myOUTPUTXBAR1_OUTPUTXBAR_PIN_CONFIG);
    GPIO_setAnalogMode(ECAP1_APWM_GPIO6, GPIO_ANALOG_DISABLED);
    GPIO_setDirectionMode(ECAP1_APWM_GPIO6, GPIO_DIR_MODE_OUT);
}

/**
* @brief   ECAP0 Configurations
*/
void myECAP0_init(void)
{
    /* Stops Time stamp counter. */
    ECAP_stopCounter(myECAP0);
    /* Sets eCAP in APWM mode. */
    ECAP_enableAPWMMode(myECAP0);
    /* Set eCAP APWM period. */
    ECAP_setAPWMPeriod(myECAP0, PWM_PRD_VAL);
    /* Set eCAP APWM on or off time count. */
    ECAP_setAPWMCompare(myECAP0, PWM_CMP_VAL);
    /* Set eCAP APWM polarity. */
    ECAP_setAPWMPolarity(myECAP0, ECAP_APWM_ACTIVE_LOW);
    /* Sets a phase shift value count. */
    ECAP_setPhaseShiftCount(myECAP0, 0);
    /* Disable counter loading with phase shift value. */
    ECAP_disableLoadCounter(myECAP0);
    /* Configures Sync out signal mode. */
    ECAP_setSyncOutMode(myECAP0, ECAP_SYNC_OUT_COUNTER_PRD);
    /* Configures emulation mode. */
    ECAP_setEmulationMode(myECAP0, ECAP_EMULATION_STOP);
    /* Set up the source for sync-in pulse. */
    ECAP_setSyncInPulseSource(myECAP0, ECAP_SYNC_IN_PULSE_SRC_DISABLE);
    /* Starts Time stamp counter for myECAP0. */
    ECAP_startCounter(myECAP0);
}

/**
* @brief   ECAP1 Configurations
*/
void myECAP1_init()
{
    /* Stops Time stamp counter. */
    ECAP_stopCounter(myECAP1);
    /* Sets eCAP in APWM mode. */
    ECAP_enableAPWMMode(myECAP1);
    /* Set eCAP APWM period. */
    ECAP_setAPWMPeriod(myECAP1, PWM_PRD_VAL);
    /* Set eCAP APWM on or off time count. */
    ECAP_setAPWMCompare(myECAP1, PWM_CMP_VAL);
    /* Set eCAP APWM polarity. */
    ECAP_setAPWMPolarity(myECAP1, ECAP_APWM_ACTIVE_LOW);
    /* Sets a phase shift value count. */
    ECAP_setPhaseShiftCount(myECAP1, PWM_PHASE_VAL);
    /* Enable counter loading with phase shift value. */
    ECAP_enableLoadCounter(myECAP1);
    /* Configures Sync out signal mode. */
    ECAP_setSyncOutMode(myECAP1, ECAP_SYNC_OUT_SYNCI);
    /* Configures emulation mode. */
    ECAP_setEmulationMode(myECAP1, ECAP_EMULATION_STOP);
    /* Set up the source for sync-in pulse. */
    ECAP_setSyncInPulseSource(myECAP1, ECAP_SYNC_IN_PULSE_SRC_SYNCOUT_ECAP1);
    /* Starts Time stamp counter for myECAP1. */
    ECAP_startCounter(myECAP1);
}

/**
 * @brief   OUTPUTXBAR Configurations
 */
void OUTPUTXBAR_init(void)
{
    myOUTPUTXBAR0_init();
    myOUTPUTXBAR1_init();
}

/**
 * @brief   OUTPUTXBAR0 Configurations
 */
void myOUTPUTXBAR0_init(void)
{
    XBAR_setOutputLatchMode(XBAR, myOUTPUTXBAR0, false);
    XBAR_invertOutputSignal(XBAR, myOUTPUTXBAR0, false);
    /* Mux configuration */
    XBAR_setOutputMuxConfig(XBAR, myOUTPUTXBAR0, XBAR_OUT_MUX00_ECAP1_OUT);
    XBAR_enableOutputMux(XBAR, myOUTPUTXBAR0, XBAR_MUX00);
}

/**
 * @brief   OUTPUTXBAR1 Configurations
 */
void myOUTPUTXBAR1_init(void)
{
    XBAR_setOutputLatchMode(XBAR, myOUTPUTXBAR1, false);
    XBAR_invertOutputSignal(XBAR, myOUTPUTXBAR1, false);
    /* Mux configuration */
    XBAR_setOutputMuxConfig(XBAR, myOUTPUTXBAR1, XBAR_OUT_MUX02_ECAP2_OUT);
    XBAR_enableOutputMux(XBAR, myOUTPUTXBAR1, XBAR_MUX02);
}
