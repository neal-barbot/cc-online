/**
 * @file       main.c
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      This example sets up the ADC to convert continuously, achieving maximum sampling rate.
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
#define RESULTS_BUFFER_SIZE     256

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint16_t adcAResults[RESULTS_BUFFER_SIZE];
uint16_t resultsIndex;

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
    /* Initialize results buffer */
    for(resultsIndex = 0; resultsIndex < RESULTS_BUFFER_SIZE; resultsIndex++)
    {
        adcAResults[resultsIndex] = 0;
    }
    resultsIndex = 0;
    /* Loop indefinitely */
    while(1)
    {
        /* Enable ADC interrupts */
        ADC_enableInterrupt(myADC0_BASE, ADC_INT_NUMBER1);
        ADC_enableInterrupt(myADC0_BASE, ADC_INT_NUMBER2);
        ADC_enableInterrupt(myADC0_BASE, ADC_INT_NUMBER3);
        ADC_enableInterrupt(myADC0_BASE, ADC_INT_NUMBER4);
        /* Clear all interrupts flags(INT1-4) */
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER2);
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER3);
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER4);
        /* Initialize results index */
        resultsIndex = 0;
        /* Software force start SOC0 to SOC7 */
        ADC_forceMultipleSOC(myADC0_BASE, 0x00ff);
        /* Keep taking samples until the results buffer is full */
        while(resultsIndex < RESULTS_BUFFER_SIZE)
        {
            /* Wait for first set of 8 conversions to complete */
            while(false == ADC_getInterruptStatus(myADC0_BASE, ADC_INT_NUMBER3));
            /* Clear the interrupt flag */
            ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER3);
            /* Save results for first 8 conversions
               Note that during this time, the second 8 conversions have
               already been triggered by EOC6->ADCIN1 and will be actively
               converting while first 8 results are being saved */
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER0);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER1);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER2);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER3);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER4);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER5);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER6);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER7);
            /* Wait for the second set of 8 conversions to complete */
            while(false == ADC_getInterruptStatus(myADC0_BASE, ADC_INT_NUMBER4));
            /* Clear the interrupt flag */
            ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER4);
            /* Save results for second 8 conversions
               Note that during this time, the first 8 conversions have
               already been triggered by EOC14->ADCIN2 and will be actively
               converting while second 8 results are being saved */
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER8);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER9);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER10);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER11);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER12);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER13);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER14);
            adcAResults[resultsIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER15);
        }
        /* Disable all ADCINT flags to stop sampling */
        ADC_disableInterrupt(myADC0_BASE, ADC_INT_NUMBER1);
        ADC_disableInterrupt(myADC0_BASE, ADC_INT_NUMBER2);
        ADC_disableInterrupt(myADC0_BASE, ADC_INT_NUMBER3);
        ADC_disableInterrupt(myADC0_BASE, ADC_INT_NUMBER4);
        /* At this point, adcAResults[] contains a sequence of conversions
           from the selected channel */
        /* Software breakpoint, hit run again to get updated conversions */
        ESTOP0;
    }
}
