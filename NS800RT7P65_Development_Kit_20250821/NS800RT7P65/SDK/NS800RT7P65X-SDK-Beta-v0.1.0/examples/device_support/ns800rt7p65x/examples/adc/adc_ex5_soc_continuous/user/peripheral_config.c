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
void myADC0_init(void){

    /* ADC Initialization: Write ADC configurations and power up the ADC.
       Set the analog voltage reference selection and ADC module's offset trims.
       This function sets the analog voltage reference to internal
       (with the reference voltage of 1.65V or 2.5V) or external for ADC. */
    ADC_setVREF(myADC0_BASE, ADC_REFERENCE_INTERNAL, ADC_REFERENCE_3_3V);
    /* Configures the analog-to-digital converter module prescaler. */
    ADC_setPrescaler(myADC0_BASE, ADC_CLK_DIV_12);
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
       SOC number        : 0
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT2 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER0, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER0, ADC_INT_SOC_TRIGGER_ADCINT2);
    /* Start of Conversion 1 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 1
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT2 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER1, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER1, ADC_INT_SOC_TRIGGER_ADCINT2);
    /* Start of Conversion 2 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 2
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT2 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER2, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER2, ADC_INT_SOC_TRIGGER_ADCINT2);
    /* Start of Conversion 3 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 3
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT2 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER3, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER3, ADC_INT_SOC_TRIGGER_ADCINT2);
    /* Start of Conversion 4 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 4
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT2 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER4, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER4, ADC_INT_SOC_TRIGGER_ADCINT2);
    /* Start of Conversion 5 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 5
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT2 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER5, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER5, ADC_INT_SOC_TRIGGER_ADCINT2);
    /* Start of Conversion 6 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 6
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT2 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER6, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER6, ADC_INT_SOC_TRIGGER_ADCINT2);
    /* Start of Conversion 7 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 7
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT2 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER7, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER7, ADC_INT_SOC_TRIGGER_ADCINT2);
    /* Start of Conversion 8 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 8
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER8, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER8, ADC_INT_SOC_TRIGGER_ADCINT1);
    /* Start of Conversion 9 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 9
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER9, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER9, ADC_INT_SOC_TRIGGER_ADCINT1);
    /* Start of Conversion 10 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 10
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER10, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER10, ADC_INT_SOC_TRIGGER_ADCINT1);
    /* Start of Conversion 11 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 11
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER11, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER11, ADC_INT_SOC_TRIGGER_ADCINT1);
    /* Start of Conversion 12 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 12
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER12, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER12, ADC_INT_SOC_TRIGGER_ADCINT1);
    /* Start of Conversion 13 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 13
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER13, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER13, ADC_INT_SOC_TRIGGER_ADCINT1);
    /* Start of Conversion 14 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 14
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER14, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER14, ADC_INT_SOC_TRIGGER_ADCINT1);
    /* Start of Conversion 15 Configuration */
    /* Configures a start-of-conversion (SOC) in the ADC and its interrupt SOC trigger.
       SOC number        : 15
       Trigger           : ADC_TRIGGER_SW_ONLY
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_ADCINT1 */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER15, ADC_TRIGGER_SW_ONLY, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER15, ADC_INT_SOC_TRIGGER_ADCINT1);
    /* ADC Interrupt 1 Configuration
       Source           : ADC_SOC_NUMBER6
       Interrupt Source : enabled
       Continuous Mode  : disabled  */
    ADC_setInterruptSource(myADC0_BASE, ADC_INT_NUMBER1, ADC_SOC_NUMBER6);
    ADC_enableContinuousMode(myADC0_BASE, ADC_INT_NUMBER1);
    ADC_disableInterrupt(myADC0_BASE, ADC_INT_NUMBER1);
    /* ADC Interrupt 2 Configuration
       Source           : ADC_SOC_NUMBER14
       Interrupt Source : enabled
       Continuous Mode  : disabled  */
    ADC_setInterruptSource(myADC0_BASE, ADC_INT_NUMBER2, ADC_SOC_NUMBER14);
    ADC_enableContinuousMode(myADC0_BASE, ADC_INT_NUMBER2);
    ADC_disableInterrupt(myADC0_BASE, ADC_INT_NUMBER2);
    /* ADC Interrupt 3 Configuration
       Source           : ADC_SOC_NUMBER7
       Interrupt Source : enabled
       Continuous Mode  : disabled  */
    ADC_setInterruptSource(myADC0_BASE, ADC_INT_NUMBER3, ADC_SOC_NUMBER7);
    ADC_enableContinuousMode(myADC0_BASE, ADC_INT_NUMBER3);
    ADC_disableInterrupt(myADC0_BASE, ADC_INT_NUMBER3);
    /* ADC Interrupt 4 Configuration
       Source           : ADC_SOC_NUMBER15
       Interrupt Source : enabled
       Continuous Mode  : disabled  */
    ADC_setInterruptSource(myADC0_BASE, ADC_INT_NUMBER4, ADC_SOC_NUMBER15);
    ADC_enableContinuousMode(myADC0_BASE, ADC_INT_NUMBER4);
    ADC_disableInterrupt(myADC0_BASE, ADC_INT_NUMBER4);
}
