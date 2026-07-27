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
    ADC_enableBurstMode(myADC0_BASE);
    /* Set SOC burst mode. */
    ADC_setBurstModeConfig(myADC0_BASE, ADC_BURSTTRIG5_EPWM1_SOCA, 1);
    /* Sets the priority mode of the SOCs. */
    ADC_setSOCPriority(myADC0_BASE, ADC_PRI_ALL_ROUND_ROBIN);
    /* Start of Conversion 0 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 0
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER0, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER0, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 1 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 1
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER1, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER1, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 2 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 2
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER2, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER2, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 3 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 3
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER3, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER3, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 4 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 4
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER4, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER4, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 5 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 5
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER5, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER5, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 6 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 6
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER6, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER6, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 7 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 7
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER7, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER7, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 8 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 8
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER8, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER8, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 9 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 9
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER9, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER9, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 10 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 10
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER10, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER10, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 11 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 11
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER11, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER11, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 12 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 12
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER12, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER12, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 13 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 13
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER13, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER13, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 14 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 14
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER14, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER14, ADC_INT_SOC_TRIGGER_NONE);
    /* Start of Conversion 15 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 15
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN2
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER15, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN2, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER15, ADC_INT_SOC_TRIGGER_NONE);
    /* ADC Interrupt 1 Configuration
       Source           : ADC_SOC_NUMBER15
       Interrupt Source : enabled
       Continuous Mode  : disabled  */
    ADC_setInterruptSource(myADC0_BASE, ADC_INT_NUMBER1, ADC_SOC_NUMBER15);
    ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    ADC_disableContinuousMode(myADC0_BASE, ADC_INT_NUMBER1);
    ADC_enableInterrupt(myADC0_BASE, ADC_INT_NUMBER1);
}

/**
 * @brief  EPWM1 Configurations
 */
void EPWM_init(void)
{
   SYSCON_UNLOCK;
   /* Disable sync(Freeze clock to PWM as well) */
   SYSCON_setTbClkSync(SYSCON, false);
   SYSCON_LOCK;
   /* Enable EPWM1SOCA */
   EPWM_enableADCTrigger(EPWM1, EPWM_SOC_A);
   /* Enable TBCTR=CMPA event to genarate SOCA */
   EPWM_setADCTriggerSource(EPWM1, EPWM_SOC_A, EPWM_SOC_TBCTR_U_CMPA);
   /* Configure the SOC to occur on the first up-count event */
   EPWM_setADCTriggerEventPrescale(EPWM1, EPWM_SOC_A, 1);
   /* Set EPWM1 PRD = 2599U */
   EPWM_setTimeBasePeriod(EPWM1, 2599);
   /* Set EPWM1 CMPA = 1300U */
   EPWM_setCounterCompareValue(EPWM1, EPWM_COUNTER_COMPARE_A, 1300);
   /* Set the local ePWM module clock divider to /2 */
   EPWM_setClockPrescaler(EPWM1, EPWM_CLOCK_DIVIDER_2, EPWM_HSCLOCK_DIVIDER_1);
   /* Configure ePWM Counter runs in up-count mode. */
   EPWM_setTimeBaseCounterMode(EPWM1, EPWM_COUNTER_MODE_UP_DOWN);
   /* SYSCON configurations */
   SYSCON_UNLOCK;
   /* Enable SYSCON EPWM1SOCAEN */
   SYSCON_setEpwmSocAEn(SYSCON, SYSCON_EPWM1SOCAEN, true);
   /* Enable sync and clock to PWM */
   SYSCON_setTbClkSync(SYSCON, true);
   SYSCON_LOCK;
}


