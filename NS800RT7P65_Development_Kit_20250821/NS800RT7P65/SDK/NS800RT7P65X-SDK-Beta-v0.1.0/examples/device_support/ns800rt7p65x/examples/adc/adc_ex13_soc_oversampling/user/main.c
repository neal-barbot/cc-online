/**
 * @file       main.c
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      This example sets up ePWM1 to periodically trigger a set of conversions on
 *             ADCA including multiple SOCs that all convert A2 to achieve oversampling on
 *             A2.
 *
 *             ADCA Interrupt ISRs are used to read results of ADCA.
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
uint16_t adcAResult0;
uint16_t adcAResult1;
uint16_t adcAResult2;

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
    }
}
/**
 * @brief   adcA ISR
 */
void adcA_ISR(void)
{
    /* Store results for A0 and A1 */
    adcAResult0 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER0);
    adcAResult1 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER1);
    /* Average the 4 oversampled A2 results together */
    adcAResult2 = (ADC_readResult(ADCARESULT, ADC_SOC_NUMBER2)
                +  ADC_readResult(ADCARESULT, ADC_SOC_NUMBER3)
                +  ADC_readResult(ADCARESULT, ADC_SOC_NUMBER4)
                +  ADC_readResult(ADCARESULT, ADC_SOC_NUMBER5)) >> 2;
    /* Clear the interrupt flag */
    ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    /* Check if overflow has occurred */
    if(true == ADC_getInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1))
    {
        ADC_clearInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1);
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    }
}
