/**
 * @file       peripheral_config.c
 * @author     shizqun
 * @version    v1.0.0
 * @date       2025/03/18
 * @brief      Funtion file for NS800RT7xx adc example peripheral configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|wangyi|2025/03/18|create this file.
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
 * @brief   peripheral Configurations
 */
void peripheral_init(void)
{
    ADC_init();
    EPWM_init();
}

/**
 * @brief  ADC Configurations
 */
void ADC_init(void)
{
    myADC0_init();
    myADC1_init();
}

/**
 * @brief  ADCA Configurations
 */
void myADC0_init(void)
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
    /* Delay for 1ms to allow ADC time to power up */
    Delay_us(1000);
    /* SOC Configuration: Setup ADC EPWM channel and trigger settings */
    /* Disables SOC burst mode. */
    ADC_disableBurstMode(myADC0_BASE);
    /* Sets the priority mode of the SOCs. */
    ADC_setSOCPriority(myADC0_BASE, ADC_PRI_ALL_ROUND_ROBIN);
    /* Start of Conversion 0 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number         : 0
       Trigger            : ADC_TRIGGER_EPWM1_SOCA
       Channel            : ADC_CH_ADCIN0
       Sample Window      : 8 SYSCLK cycles
       Interrupt Trigger  : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER0, ADC_TRIGGER_EPWM1_SOCA, ADC_CH_ADCIN0, 8U);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER0, ADC_INT_SOC_TRIGGER_NONE);
    /* ADC Interrupt 1 Configuration
       Source           : ADC_SOC_NUMBER0
       Interrupt Source : enabled
       Continuous Mode  : disabled */
    ADC_setInterruptSource(myADC0_BASE, ADC_INT_NUMBER1, ADC_SOC_NUMBER0);
    ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    ADC_disableContinuousMode(myADC0_BASE, ADC_INT_NUMBER1);
    ADC_enableInterrupt(myADC0_BASE, ADC_INT_NUMBER1);
    /* ADC Interrupt 2 Configuration
       Source           : ADC_SOC_NUMBER1
       Interrupt Source : enabled
       Continuous Mode  : disabled */
    ADC_setInterruptSource(myADC0_BASE, ADC_INT_NUMBER2, ADC_SOC_NUMBER1);
    ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER2);
    ADC_disableContinuousMode(myADC0_BASE, ADC_INT_NUMBER2);
    ADC_enableInterrupt(myADC0_BASE, ADC_INT_NUMBER2);
    /* PPB Configuration: Configure high and low limits detection for ADCPPB */
    /* Post Processing Block 1 Configuration
       Configures a post-processing block (PPB) in the ADC.
       PPB Number              : 1
       SOC/EOC number          : 0
       Calibration Offset      : 0
       Reference Offset        : 0
       Two's Complement        : Disabled
       Trip High Limit         : 3000
       Trip Low Limit          : 1000
       Clear PPB Event Flags   : Disabled */
    ADC_setupPPB(myADC0_BASE, ADC_PPB_NUMBER1, ADC_SOC_NUMBER0);
    ADC_disablePPBEvent(myADC0_BASE, ADC_PPB_NUMBER1, (ADC_EVT_TRIPHI | ADC_EVT_TRIPLO | ADC_EVT_ZERO));
    ADC_disablePPBEventInterrupt(myADC0_BASE, ADC_PPB_NUMBER1, (ADC_EVT_TRIPHI | ADC_EVT_TRIPLO | ADC_EVT_ZERO));
    ADC_setPPBCalibrationOffset(myADC0_BASE, ADC_PPB_NUMBER1, 0);
    ADC_setPPBReferenceOffset(myADC0_BASE, ADC_PPB_NUMBER1, 0);
    ADC_disablePPBTwosComplement(myADC0_BASE, ADC_PPB_NUMBER1);
    ADC_setPPBTripLimits(myADC0_BASE, ADC_PPB_NUMBER1, ADC_PPB_PosSyb, 0, 0);
    ADC_disablePPBEventCBCClear(myADC0_BASE, ADC_PPB_NUMBER1);
}

/**
 * @brief  ADCB Configurations
 */
void myADC1_init(void)
{
    /* ADC Initialization: Write ADC configurations and power up the ADC.
       Set the analog voltage reference selection and ADC module's offset trims.
       This function sets the analog voltage reference to internal
       (with the reference voltage of 1.65V or 2.5V) or external for ADC */
    ADC_setVREF(myADC1_BASE, ADC_REFERENCE_INTERNAL, ADC_REFERENCE_3_3V);
    /* Configures the analog-to-digital converter module prescaler. */
    ADC_setPrescaler(myADC1_BASE, ADC_CLK_DIV_4);
    /* Sets the timing of the end-of-conversion pulse */
    ADC_setInterruptPulsePosMode(myADC1_BASE, ADC_PULSE_END_OF_CONV);
    /* Powers up the analog-to-digital converter core. */
    ADC_enableConverter(myADC1_BASE);
    /* Delay for 1ms to allow ADC time to power up */
    Delay_us(1000);
    /* SOC Configuration: Setup ADC EPWM channel and trigger settings */
    /* Disables SOC burst mode. */
    ADC_disableBurstMode(myADC1_BASE);
    /* Sets the priority mode of the SOCs. */
    ADC_setSOCPriority(myADC1_BASE, ADC_PRI_ALL_ROUND_ROBIN);
    /* Start of Conversion 1 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number         : 1
       Trigger            : ADC_TRIGGER_EPWM1_SOCA
       Channel            : ADC_CH_ADCIN2
       Sample Window      : 8 SYSCLK cycles
       Interrupt Trigger  : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC1_BASE, ADC_SOC_NUMBER1, ADC_TRIGGER_EPWM2_SOCA, ADC_CH_ADCIN2, 8U);
    ADC_setInterruptSOCTrigger(myADC1_BASE, ADC_SOC_NUMBER1, ADC_INT_SOC_TRIGGER_NONE);
    /* ADC Interrupt 1 Configuration
       Source           : ADC_SOC_NUMBER0
       Interrupt Source : enabled
       Continuous Mode  : disabled */
    ADC_setInterruptSource(myADC1_BASE, ADC_INT_NUMBER1, ADC_SOC_NUMBER0);
    ADC_clearInterruptStatus(myADC1_BASE, ADC_INT_NUMBER1);
    ADC_disableContinuousMode(myADC1_BASE, ADC_INT_NUMBER1);
    ADC_enableInterrupt(myADC1_BASE, ADC_INT_NUMBER1);
    /* ADC Interrupt 2 Configuration
       Source           : ADC_SOC_NUMBER1
       Interrupt Source : enabled
       Continuous Mode  : disabled */
    ADC_setInterruptSource(myADC1_BASE, ADC_INT_NUMBER2, ADC_SOC_NUMBER1);
    ADC_clearInterruptStatus(myADC1_BASE, ADC_INT_NUMBER2);
    ADC_disableContinuousMode(myADC1_BASE, ADC_INT_NUMBER2);
    ADC_enableInterrupt(myADC1_BASE, ADC_INT_NUMBER2);
    /* PPB Configuration: Configure high and low limits detection for ADCPPB */
    /* Post Processing Block 1 Configuration
       Configures a post-processing block (PPB) in the ADC.
       PPB Number              : 1
       SOC/EOC number          : 0
       Calibration Offset      : 0
       Reference Offset        : 0
       Two's Complement        : Disabled
       Trip High Limit         : 3000
       Trip Low Limit          : 1000
       Clear PPB Event Flags   : Disabled */
    ADC_setupPPB(myADC1_BASE, ADC_PPB_NUMBER1, ADC_SOC_NUMBER0);
    ADC_disablePPBEvent(myADC1_BASE, ADC_PPB_NUMBER1, (ADC_EVT_TRIPHI | ADC_EVT_TRIPLO | ADC_EVT_ZERO));
    ADC_disablePPBEventInterrupt(myADC1_BASE, ADC_PPB_NUMBER1, (ADC_EVT_TRIPHI | ADC_EVT_TRIPLO | ADC_EVT_ZERO));
    ADC_setPPBCalibrationOffset(myADC1_BASE, ADC_PPB_NUMBER1, 0);
    ADC_setPPBReferenceOffset(myADC1_BASE, ADC_PPB_NUMBER1, 0);
    ADC_disablePPBTwosComplement(myADC1_BASE, ADC_PPB_NUMBER1);
    ADC_setPPBTripLimits(myADC1_BASE, ADC_PPB_NUMBER1, ADC_PPB_PosSyb, 0, 0);
    ADC_disablePPBEventCBCClear(myADC1_BASE, ADC_PPB_NUMBER1);
}

/**
 * @brief  EPWM Configurations
 */
void EPWM_init(void)
{
    myEPWM0_init();
    myEPWM1_init();
}

/**
 * @brief  EPWM1 Configurations
 */
void myEPWM0_init(void)
{
    /* Enable EPWM1SOCA */
    EPWM_disableADCTrigger(EPWM1, EPWM_SOC_A);
    /* Enable TBCTR=CMPA event to genarate SOCA */
    EPWM_setADCTriggerSource(EPWM1, EPWM_SOC_A, EPWM_SOC_TBCTR_U_CMPA);
    /* Configure the SOC to occur on the first up-count event */
    EPWM_setADCTriggerEventPrescale(EPWM1, EPWM_SOC_A, 1);
    /* Set EPWM1 PRD = 2599U */
    EPWM_setTimeBasePeriod(EPWM1, 3000);
    /* Set EPWM1 CMPA = 1300U */
    EPWM_setCounterCompareValue(EPWM1, EPWM_COUNTER_COMPARE_A, 1500);
    /* Set the local ePWM module clock divider to /2 */
    EPWM_setClockPrescaler(EPWM1, EPWM_CLOCK_DIVIDER_2, EPWM_HSCLOCK_DIVIDER_1);
    /* Freeze ePWM Counter */
    EPWM_setTimeBaseCounterMode(EPWM1, EPWM_COUNTER_MODE_STOP_FREEZE);
    /* SYSCON configurations */
    SYSCON_UNLOCK;
    /* Enable SYSCON EPWM1SOCAEN */
    SYSCON_setEpwmSocAEn(SYSCON, SYSCON_EPWM1SOCAEN, true);
    SYSCON_LOCK;
}

/**
 * @brief  EPWM2 Configurations
 */
void myEPWM1_init(void)
{
    /* Enable EPWM1SOCA */
    EPWM_disableADCTrigger(EPWM2, EPWM_SOC_A);
    /* Enable TBCTR=CMPA event to genarate SOCA */
    EPWM_setADCTriggerSource(EPWM2, EPWM_SOC_A, EPWM_SOC_TBCTR_U_CMPA);
    /* Configure the SOC to occur on the first up-count event */
    EPWM_setADCTriggerEventPrescale(EPWM2, EPWM_SOC_A, 1);
    /* Set EPWM1 PRD = 2599U */
    EPWM_setTimeBasePeriod(EPWM2, 20000);
    /* Set EPWM1 CMPA = 1300U */
    EPWM_setCounterCompareValue(EPWM2, EPWM_COUNTER_COMPARE_A, 10000);
    /* Set the local ePWM module clock divider to /2 */
    EPWM_setClockPrescaler(EPWM2, EPWM_CLOCK_DIVIDER_2, EPWM_HSCLOCK_DIVIDER_1);
    /* Freeze ePWM Counter */
    EPWM_setTimeBaseCounterMode(EPWM2, EPWM_COUNTER_MODE_STOP_FREEZE);
    /* SYSCON configurations */
    SYSCON_UNLOCK;
    /* Enable SYSCON EPWM1SOCAEN */
    SYSCON_setEpwmSocAEn(SYSCON, SYSCON_EPWM2SOCAEN, true);
    SYSCON_LOCK;
}
