/**
 * @file       cmpss_config.c
 * @author     wangxin
 * @version    v1.0.0
 * @date       2025/05/29
 * @brief      Function file for NS800RTxxx LIN module configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|wangxin|2025/05/29|Modify this file.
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

    /* EPWM7B:pa13 */
    GPIO_setAnalogMode(GPIOA, GPIO_PIN_13, GPIO_ANALOG_DISABLED);
    /* GPIO_13_EPWM7_B */
    GPIO_setPinConfig(GPIOA, GPIO_PIN_13, ALT1_FUNCTION);
}

/**
  * @brief   initEPWM - Function to configure ePWM7 and the ePWM X-BAR to take CTRIPH as
  *                     the DC trip input
  *                     HP+: (A2/B6/C9/PGA1_OF)  HP-: (VDD/2).
  */
void CMPSS_init(void)
{
    /* Select the value for CMP1HPMXSEL. */
//    ANASS_selectCMPHPMux(ANASS_CMPHPMUX_SELECT_2, 0U);
//    ANASS_selectCMPLPMux(ANASS_CMPLPMUX_SELECT_2, 0U);
    ANASS_selectCMPHPMux(ANASS_CMPHPMUX_SELECT_1, 0U);
    ANASS_selectCMPLPMux(ANASS_CMPLPMUX_SELECT_1, 0U);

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
    XBAR_invertOutputSignal(XBAR, XBAR_OUTPUT4, false);
    XBAR_setOutputLatchMode(XBAR, XBAR_OUTPUT4, false);
}

/**
  * @brief   initEPWM - Function to configure ePWM7 and the ePWM X-BAR to take CTRIPH as
  *                     the DC trip input
  *          When a low input(VSS) is provided to CMPIN1P,
  *           - Trip signal(GPIO6) output is low
  *           - PWM8B(GPIO13) gives a PWM signal
  *
  *          When a high input(higher than VDD/2) is provided to CMPIN1P,
  *           - Trip signal(GPIO6) output turns high
  *           - PWM8B(GPIO13) gets tripped and outputs as high
  */
void initEPWM(void)
{
    SYSCON_UNLOCK;

    /* Disable the ePWM time base clock before configuring the module */
    SYSCON_setTbClkSync(SYSCON, 0);

    /* Set the time base clock prescalers to /1 */
    EPWM_setClockPrescaler(EPWM7, EPWM_CLOCK_DIVIDER_1,
                           EPWM_HSCLOCK_DIVIDER_1);

    /* Initializing dummy values for ePWM counter and period */
    EPWM_setTimeBaseCounter(EPWM7, 0);
    EPWM_setTimeBasePeriod(EPWM7, 0xFFFF);

    /* Set-up compare */
    EPWM_setCounterCompareValue(EPWM7, EPWM_COUNTER_COMPARE_B, 0x8000);

    /* Set actions */
    EPWM_setActionQualifierAction(EPWM7,
                                  EPWM_AQ_OUTPUT_B,
                                  EPWM_AQ_OUTPUT_HIGH,
                                  EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);

    EPWM_setActionQualifierAction(EPWM7,
                                  EPWM_AQ_OUTPUT_B,
                                  EPWM_AQ_OUTPUT_LOW,
                                  EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);

    /* Configure ePWM7B to output high on TZB TRIP */
    EPWM_setTripZoneAction(EPWM7, EPWM_TZ_ACTION_EVENT_TZB,
                           EPWM_TZ_ACTION_HIGH);

    /* Trigger event when DCBH is high */
    EPWM_setTripZoneDigitalCompareEventCondition(EPWM7,
                                                 EPWM_TZ_DC_OUTPUT_B1,
                                                 EPWM_TZ_EVENT_DCXH_HIGH);

    /* Configure DCBH to use TRIP4 as an input */
    EPWM_enableDigitalCompareTripCombinationInput(EPWM7,
                                                  EPWM_DC_COMBINATIONAL_TRIPIN4,
                                                  EPWM_DC_TYPE_DCBH);

    /* Enable DCB as OST */
    EPWM_enableTripZoneSignals(EPWM7, EPWM_TZ_SIGNAL_DCBEVT1);

    /* Configure the DCB path to be unfiltered and asynchronous */
    EPWM_setDigitalCompareEventSource(EPWM7,
                                      EPWM_DC_MODULE_B,
                                      EPWM_DC_EVENT_1,
                                      EPWM_DC_EVENT_SOURCE_ORIG_SIGNAL);

    /* Sync the ePWM time base clock */
    SYSCON_setTbClkSync(SYSCON, 1);

    SYSCON_LOCK;

    /* Configure TRIP4 to be CTRIP1H using the ePWM X-BAR */
    XBAR_setEPWMMuxConfig(XBAR, XBAR_TRIPA4, XBAR_EPWM_MUX00_CMPSS1_CTRIPH);
    XBAR_enableEPWMMux(XBAR, XBAR_TRIPA4, XBAR_MUX00);

    /* Clear trip flags */
    EPWM_clearTripZoneFlag(EPWM7, EPWM_TZ_FLAG_OST);

    /* Put the time base counter into up-count mode */
    EPWM_setTimeBaseCounterMode(EPWM7, EPWM_COUNTER_MODE_UP);
}
