/**
 * @file       peripheral_config.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/07/02
 * @brief      Funtion file for NS800RTxxx epwm example peripheral configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/07/02|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "cpu2_peripheral_config.h"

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
 * @brief  EPWM Configurations
 */
void EPWM_init(void)
{
    /* Enable EPWM1SOCA */
    EPWM_enableADCTrigger(myEPWM1_BASE, EPWM_SOC_A);
    /* Enable TBCTR=CMPA event to genarate SOCA */
    EPWM_setADCTriggerSource(myEPWM1_BASE, EPWM_SOC_A, EPWM_SOC_TBCTR_U_CMPA);
    /* Configure the SOC to occur on the first up-count event */
    EPWM_setADCTriggerEventPrescale(myEPWM1_BASE, EPWM_SOC_A, 1);

    EPWM_setClockPrescaler(myEPWM1_BASE, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_1);
    EPWM_setTimeBasePeriod(myEPWM1_BASE, myEPWM1_TBPRD);
    EPWM_setTimeBaseCounter(myEPWM1_BASE, 0);
    EPWM_setTimeBaseCounterMode(myEPWM1_BASE, EPWM_COUNTER_MODE_UP_DOWN);
    EPWM_disablePhaseShiftLoad(myEPWM1_BASE);
    EPWM_setPhaseShift(myEPWM1_BASE, 0);
    EPWM_setCounterCompareValue(myEPWM1_BASE, EPWM_COUNTER_COMPARE_A, myEPWM1_CMPA);
    EPWM_setCounterCompareShadowLoadMode(myEPWM1_BASE, EPWM_COUNTER_COMPARE_A, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM1_BASE, EPWM_COUNTER_COMPARE_B, myEPWM1_CMPB);
    EPWM_setCounterCompareShadowLoadMode(myEPWM1_BASE, EPWM_COUNTER_COMPARE_B, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM1_BASE, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM1_BASE, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM1_BASE);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM1_BASE, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM1_BASE);
    EPWM_enableInterrupt(myEPWM1_BASE);
    EPWM_setInterruptSource(myEPWM1_BASE, EPWM_INT_TBCTR_ZERO);
    EPWM_setInterruptEventCount(myEPWM1_BASE, 3);
}

/**
 * @brief  ADCA Configurations
 */
void ADC1_init(void)
{
    /* ADC Initialization: Write ADC configurations and power up the ADC.
    Set the analog voltage reference selection and ADC module's offset trims.
    This function sets the analog voltage reference to internal
    (with the reference voltage of 1.65V or 2.5V) or external for ADC */
    ADC_setVREF(myADC0_BASE, ADC_REFERENCE_INTERNAL, ADC_REFERENCE_3_3V);
    /* Configures the analog-to-digital converter module prescaler. */
    ADC_setPrescaler(myADC0_BASE, ADC_CLK_DIV_4);
    /* Sets the timing of the end-of-conversion pulse */
    ADC_setInterruptPulsePosMode(myADC0_BASE, ADC_PULSE_END_OF_CONV);
    /* Powers up the analog-to-digital converter core. */
    ADC_enableConverter(myADC0_BASE);
    /* Delay for 500us to allow ADC time to power up */
    //Delay_us(500);
    /* SOC Configuration: Setup ADC EPWM channel and trigger settings */
    /* Disables SOC burst mode. */
    ADC_disableBurstMode(myADC0_BASE);
    /* Sets the priority mode of the SOCs. */
    ADC_setSOCPriority(myADC0_BASE, ADC_PRI_ALL_ROUND_ROBIN);
    /* Start of Conversion 0 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
    SOC number        : 0
    Trigger           : ADC_TRIGGER_EPWM1_SOCA
    Channel           : ADC_CH_ADCIN0
    Sample Window     : 8 SYSCLK cycles
    Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER0, ADC_TRIGGER_EPWM1_SOCA, ADC_CH_ADCIN0, 8U);
    //ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER0, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 1 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
    SOC number        : 0
    Trigger           : ADC_TRIGGER_EPWM1_SOCA
    Channel           : ADC_CH_ADCIN1
    Sample Window     : 8 SYSCLK cycles
    Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER1, ADC_TRIGGER_EPWM1_SOCA, ADC_CH_ADCIN1, 8U);
    //ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER1, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 1 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
    SOC number        : 0
    Trigger           : ADC_TRIGGER_EPWM1_SOCA
    Channel           : ADC_CH_ADCIN1
    Sample Window     : 8 SYSCLK cycles
    Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER2, ADC_TRIGGER_EPWM1_SOCA, ADC_CH_ADCIN2, 8U);
    //ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER2, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 1 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
    SOC number        : 0
    Trigger           : ADC_TRIGGER_EPWM1_SOCA
    Channel           : ADC_CH_ADCIN1
    Sample Window     : 8 SYSCLK cycles
    Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER3, ADC_TRIGGER_EPWM1_SOCA, ADC_CH_ADCIN3, 8U);
    //ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER3, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 1 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
    SOC number        : 0
    Trigger           : ADC_TRIGGER_EPWM1_SOCA
    Channel           : ADC_CH_ADCIN1
    Sample Window     : 8 SYSCLK cycles
    Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER4, ADC_TRIGGER_EPWM1_SOCA, ADC_CH_ADCIN4, 8U);
    //ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER4, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 1 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
    SOC number        : 0
    Trigger           : ADC_TRIGGER_EPWM1_SOCA
    Channel           : ADC_CH_ADCIN1
    Sample Window     : 8 SYSCLK cycles
    Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER5, ADC_TRIGGER_EPWM1_SOCA, ADC_CH_ADCIN5, 8U);
    //ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER5, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 1 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
    SOC number        : 0
    Trigger           : ADC_TRIGGER_EPWM1_SOCA
    Channel           : ADC_CH_ADCIN1
    Sample Window     : 8 SYSCLK cycles
    Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER6, ADC_TRIGGER_EPWM1_SOCA, ADC_CH_ADCIN0, 8U);
    //ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER6, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 1 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
    SOC number        : 0
    Trigger           : ADC_TRIGGER_EPWM1_SOCA
    Channel           : ADC_CH_ADCIN1
    Sample Window     : 8 SYSCLK cycles
    Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER7, ADC_TRIGGER_EPWM1_SOCA, ADC_CH_ADCIN1, 8U);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER7, ADC_INT_SOC_TRIGGER_NONE);

    /* ADC Interrupt 1 Configuration
    Source          : ADC_SOC_NUMBER0
    Interrupt Source: enableds
    Continuous Mode : enabled */
    ADC_setInterruptSource(myADC0_BASE, ADC_INT_NUMBER1, ADC_SOC_NUMBER7);
    ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    ADC_enableContinuousMode(myADC0_BASE, ADC_INT_NUMBER1);
    ADC_enableInterrupt(myADC0_BASE, ADC_INT_NUMBER1);

}

