/**
 * @file       main.c
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      This example converts some voltages on ADCA and ADCC based on a software trigger.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|wangyi|2025/05/15|create this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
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
uint16_t myADC0Result0;
uint16_t myADC0Result1;
uint16_t myADC1Result0;
uint16_t myADC1Result1;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/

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
    /* Loop indefinitely */
    while(1)
    {
        /* Convert, wait for completion, and store results */
        ADC_forceMultipleSOC(myADC0_BASE, (ADC_FORCE_SOC0 | ADC_FORCE_SOC1));
        /* Wait for ADCA to complete, then acknowledge flag */
        while(ADC_getInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1) == false)
        {
        }
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
        ADC_forceMultipleSOC(myADC1_BASE, (ADC_FORCE_SOC0 | ADC_FORCE_SOC1));
        /* Wait for ADCC to complete, then acknowledge flag */
        while(ADC_getInterruptStatus(myADC1_BASE, ADC_INT_NUMBER1) == false)
        {
        }
        ADC_clearInterruptStatus(myADC1_BASE, ADC_INT_NUMBER1);
        /* Store results */
        myADC0Result0 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER0);
        myADC0Result1 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER1);
        myADC1Result0 = ADC_readResult(ADCCRESULT, ADC_SOC_NUMBER0);
        myADC1Result1 = ADC_readResult(ADCCRESULT, ADC_SOC_NUMBER1);
        /* At this point, conversion results are stored in
           myADC0Result0, myADC0Result1, myADC1Result0, and myADC1Result1 */
        /* Software breakpoint, hit run again to get updated conversions */
        ESTOP0;
    }
}
