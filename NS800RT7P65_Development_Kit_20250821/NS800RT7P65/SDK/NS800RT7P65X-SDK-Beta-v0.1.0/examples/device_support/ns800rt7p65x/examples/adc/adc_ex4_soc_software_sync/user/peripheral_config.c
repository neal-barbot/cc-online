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
    GPIO_init();
    INPUTXBAR_init();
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
       (with the reference voltage of 1.65V or 2.5V) or external for ADC. */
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
       SOC number        : 0
       Trigger           : ADC_TRIGGER_INPUT_XBAR5
       Channel           : ADC_CH_ADCIN0
       Sample Window     : 8 SYSCLK cycles
       Interrupt Trigger : ADC_INT_SOC_TRIGGER_NONE */
    ADC_setupSOC(myADC0_BASE, ADC_SOC_NUMBER0, ADC_TRIGGER_INPUT_XBAR5, ADC_CH_ADCIN0, myADC_SAMPLE_WINDOW);
    ADC_setInterruptSOCTrigger(myADC0_BASE, ADC_SOC_NUMBER0, ADC_INT_SOC_TRIGGER_NONE);
    /* ADC Interrupt 1 Configuration
       Source           : ADC_SOC_NUMBER1
       Interrupt Source : enabled
       Continuous Mode  : disabled  */
    ADC_setInterruptSource(myADC0_BASE, ADC_INT_NUMBER1, ADC_SOC_NUMBER0);
    ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    ADC_disableContinuousMode(myADC0_BASE, ADC_INT_NUMBER1);
    ADC_enableInterrupt(myADC0_BASE, ADC_INT_NUMBER1);
}

/**
 * @brief  GPIO Configurations
 */
void GPIO_init(void)
{
    myGPIO0_init();
}

/**
 * @brief  GPIO0 Configurations
 */
void myGPIO0_init(void)
{
    GPIO_setPinConfig(GPIO_0_GPIO0);
    GPIO_enableDigtalModePortPins(GPIOA, 1);
    GPIO_setPadConfig(GPIOA, myGPIO0, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIOA, myGPIO0, GPIO_QUAL_SYNC);
    GPIO_setDirectionMode(GPIOA, myGPIO0, GPIO_DIR_MODE_OUT);
    GPIO_writePin(GPIOA, myGPIO0, 0);
}

/**
 * @brief  INPUTXBAR Configurations
 */
void INPUTXBAR_init(void)
{
    myINPUTXBARINPUT0_init();
}

/**
 * @brief  INPUTXBAR INPUT5 Configurations
 */
void myINPUTXBARINPUT0_init(void)
{
      XBAR->INPUTXSEL[4].BIT.SELECT = 0U;
}
