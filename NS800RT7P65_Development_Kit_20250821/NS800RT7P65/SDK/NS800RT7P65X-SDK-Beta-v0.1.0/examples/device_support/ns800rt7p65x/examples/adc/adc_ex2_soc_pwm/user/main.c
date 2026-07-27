/**
 * @file       main.c
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      This example sets up ePWM1 to periodically trigger a conversion on ADCA.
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
#define RESULTS_BUFFER_SIZE     10

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint16_t myADC0Results[RESULTS_BUFFER_SIZE];   // Buffer for results
uint16_t index;                                // Index into result buffer
volatile uint16_t bufferFull;                  // Flag to indicate buffer is full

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
    /* Enable the ADCA interrupt signals. Enable global interrupts.*/
    Interrupt_enable(ADCA_CONV_IRQn);
    /* Loop indefinitely */
    while(1)
    {
        /* Wait while ePWM1 causes ADC conversions which then cause interrupts.
           When the results buffer is filled, the bufferFull flag will be set. */
        while(bufferFull == 0)
        {
        }
        /* Clear the buffer full flag */
        bufferFull = 0;
        /* disable EPWM1SOCA */
//        EPWM_disableADCTrigger(EPWM1, EPWM_SOC_A);
        ESTOP0;
    }
}

/**
 * @brief   adcA ISR
 */
void adcA_ISR(void)
{
    /* Add the latest result to the buffer */
    myADC0Results[index++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER0);
    /* Set the bufferFull flag if the buffer is full */
    if(RESULTS_BUFFER_SIZE <= index)
    {
        index = 0;
        bufferFull = 1;
    }
    /* Clear the interrupt flag */
    ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    /* Check if overflow has occurred */
    if(true == ADC_getInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1))
    {
        ADC_clearInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1);
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    }
}
