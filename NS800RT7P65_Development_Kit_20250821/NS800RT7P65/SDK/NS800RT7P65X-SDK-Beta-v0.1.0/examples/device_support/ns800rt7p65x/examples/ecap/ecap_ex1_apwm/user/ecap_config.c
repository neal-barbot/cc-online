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
    myECAP0_init();
    OUTPUTXBAR_init();
}

/**
 * @brief   GPIO Configurations
 */
void GPIO_init(void)
{
    /* OUTPUTXBAR3 -> myOUTPUTXBAR0 Pinmux */
    GPIO_setAnalogMode(ECAP_APWM_GPIO5, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(ECAP_APWM_GPIO5, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(myOUTPUTXBAR0_OUTPUTXBAR_PIN_CONFIG);
    GPIO_setDirectionMode(ECAP_APWM_GPIO5, GPIO_DIR_MODE_OUT);
}

/**
 * @brief   ECAP1 Configurations
 */
void myECAP0_init(void)
{
    /* Stops Time stamp counter. */
    ECAP_stopCounter(myECAP0);
    /* Sets eCAP in APWM mode. */
    ECAP_enableAPWMMode(myECAP0);
    /* Set eCAP APWM period. */
    ECAP_setAPWMPeriod(myECAP0, HCLKClock/10);
    /* Set eCAP APWM on or off time count. */
    ECAP_setAPWMCompare(myECAP0, HCLKClock/20);
    /* Set eCAP APWM polarity. */
    ECAP_setAPWMPolarity(myECAP0, ECAP_APWM_ACTIVE_HIGH);
    /* Sets a phase shift value count. */
    ECAP_setPhaseShiftCount(myECAP0, 0U);
    /* Disable counter loading with phase shift value. */
    ECAP_disableLoadCounter(myECAP0);
    /* Configures Sync out signal mode. */
    ECAP_setSyncOutMode(myECAP0, ECAP_SYNC_OUT_SYNCI);
    /* Configures emulation mode. */
    ECAP_setEmulationMode(myECAP0, ECAP_EMULATION_STOP);
    /* Set up the source for sync-in pulse.. */
    ECAP_setSyncInPulseSource(myECAP0, ECAP_SYNC_IN_PULSE_SRC_DISABLE);
    /* Starts Time stamp counter for myECAP0. */
    ECAP_startCounter(myECAP0);
}

/**
 * @brief   OUTPUTXBAR Configurations
 */
void OUTPUTXBAR_init(void)
{
    myOUTPUTXBAR0_init();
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
