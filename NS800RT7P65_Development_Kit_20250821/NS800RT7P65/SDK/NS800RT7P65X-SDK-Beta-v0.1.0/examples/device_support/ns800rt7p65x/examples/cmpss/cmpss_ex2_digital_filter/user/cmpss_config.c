/**
 * @file       cmpss_config.c
 * @author     wangxin
 * @version    v1.0.0
 * @date       2025/03/21
 * @brief      Function file for NS800RTxxx LIN module configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|wangxin|2025/03/21|Modify this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#include "cmpss_config.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

void CMPSS_initPin (void)
{
    /* xbar pin configuration */
    GPIO_setAnalogMode(GPIOA, GPIO_PIN_6, GPIO_ANALOG_DISABLED);
    /* outxbar4 */
    GPIO_setPinConfig(GPIOA, GPIO_PIN_6, ALT2_FUNCTION);
}

/**
  * @brief   initEPWM - CMPIN1P is used to give positive input and internal DAC is configured
  *                     to provide the negative input. Internal DAC is configured to provide a
  *                     signal at VDD/2.
  *          When a low input(VSS) is provided to CMPIN1P,
  *           - GPIO6 output is low
  *          When a high input(higher than VDD/2) is provided to CMPIN1P,
  *           - GPIO6 output turns high
  */
void CMPSS_init(void)
{
    /* Select the value for CMP1HPMXSEL. */
    ANASS_selectCMPHPMux(ANASS_CMPHPMUX_SELECT_1, 0U);
    ANASS_selectCMPLPMux(ANASS_CMPLPMUX_SELECT_1, 0U);

    /* Sets the configuration for the high comparator. */
    CMPSS_configHighComparator(CMPSS1, 0U);

    /* Sets the configuration for the internal comparator DACs. */
    CMPSS_configHighDAC(CMPSS1, (CMPSS_DACVAL_SYSCLK | CMPSS_DACREF_VDDA | CMPSS_DACSRC_SHDW));

    /* Sets the value of the internal DAC of the high comparator. */
    CMPSS_setDACValueHigh(CMPSS1, 128U);

    /* Configures the digital filter of the high comparator. */
    CMPSS_configFilterHigh(CMPSS1, 0, 8U, 5U);

    /* Initializes the digital filter of the high comparator. */
    CMPSS_initFilterHigh(CMPSS1);
    CMPSS_initFilterLow(CMPSS1);

    /* Sets the output signal configuration for the high comparator. */
    CMPSS_configOutputsHigh(CMPSS1, (uint16_t)CMPSS_TRIPOUT_FILTER);

    /* Sets the comparator hysteresis settings. */
    CMPSS_setHysteresis(CMPSS1, CMPSS_COMPHYS_NONE);

    /* Configures the comparator subsystem's ramp generator. */
    CMPSS_configRampHigh(CMPSS1, CMPSS_RAMP_DIR_DOWN, 0U, 0U, 0U, CMPSS_EPWM2_SYNCPER, ENABLE);

    /* Disables reset of HIGH comparator digital filter output latch on PWMSYNC */
    CMPSS_disableLatchResetOnPWMSYNCHigh(CMPSS1);

    /* Configures whether or not the digital filter latches are reset by PWMSYNC */
    CMPSS_configLatchOnPWMSYNC(CMPSS1, DISABLE, DISABLE);

    /* Enables the CMPSS module. */
    CMPSS_enableHighModule(CMPSS1);
}

/**
  * @brief   OUTPUTXBAR Configurations
  *          HP+: (A2)  HP-: (VDD/2).
  *          The XBAR output is GPIO6.
  */
void OUTPUTXBAR_init(void)
{
    /* CMPSS Mux configuration */
    XBAR_setOutputMuxConfig(XBAR, XBAR_OUTPUT4, XBAR_OUT_MUX00_CMPSS1_CTRIPOUTH);
    XBAR_enableOutputMux(XBAR, XBAR_OUTPUT4, XBAR_MUX00);

    /* XBAR Output configuration */
    XBAR_invertOutputSignal(XBAR, XBAR_OUTPUT4, DISABLE);
    XBAR_setOutputLatchMode(XBAR, XBAR_OUTPUT4, DISABLE);
}
