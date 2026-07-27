/**
 * @file       main.c
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      This example sets up the ePWM to periodically trigger the ADC. The
 *             ADC converts the internal connection to the temperature sensor,
 *             which is then interpreted as a temperature by calling the
 *             ADC_getTemperatureC() function.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|wangyi|2025/05/15|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define ESTOP0                  __asm("BKPT #0")

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint16_t sensorSample;
int16_t  sensorTemp;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void adcA_ISR(void);

/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief   Main function
 * @return  int  Force return 0
 */
int main(void)
{
    /* Initialize device clock and peripherals */
    Device_init();
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Board Initialization */
    Board_init();
    /* Peripheral Initialization */
    peripheral_init();
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(ADCA_CONV_IRQn, &adcA_ISR);
    /* Enable the ADCC interrupt signals. Enable global interrupts.*/
    Interrupt_enable(ADCA_CONV_IRQn);
    /* Loop indefinitely */
    while(1)
    {
    }
}

/**
 * @brief   adcC ISR
 */
void adcA_ISR(void)
{
    /* Read the raw result */
    sensorSample = ADC_readResult(ADCCRESULT, ADC_SOC_NUMBER0);
    /* Convert the result to a temperature in degrees C */
    sensorTemp = ADC_getTemperatureC(sensorSample);
    /* Clear the interrupt flag */
    ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    /* Check if overflow has occurred */
    if(true == ADC_getInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1))
    {
        ADC_clearInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1);
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    }
}
