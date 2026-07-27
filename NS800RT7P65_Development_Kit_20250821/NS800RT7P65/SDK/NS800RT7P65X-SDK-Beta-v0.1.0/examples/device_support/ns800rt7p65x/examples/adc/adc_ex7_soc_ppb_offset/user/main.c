/**
 * @file       main.c
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      This example software triggers the ADC. Some SOCs have automatic offset
 *             adjustment applied by the post-processing block. After the program runs,
 *             the memory will contain ADC & post-processing block(PPB) results.
 *             A0, C0 pins should be connected to signals to convert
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
uint16_t myADC0Result;
int32_t myADC0PPBResult;
uint16_t myADC1Result;
int32_t myADC1PPBResult;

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
        /* Convert, wait for completion, and store results. */
        /* Start conversions immediately via software, ADCA */
        ADC_forceSOC(myADC0_BASE, ADC_SOC_NUMBER0);
        ADC_forceSOC(myADC0_BASE, ADC_SOC_NUMBER1);
        /* Wait for ADCA to complete, then acknowledge flag */
        while(ADC_getInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1) == false);
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
        /* Start conversions immediately via software, ADCC */
        ADC_forceSOC(myADC1_BASE, ADC_SOC_NUMBER0);
        ADC_forceSOC(myADC1_BASE, ADC_SOC_NUMBER1);
        /* Wait for ADCC to complete, then acknowledge flag */
        while(ADC_getInterruptStatus(myADC1_BASE, ADC_INT_NUMBER1) == false);
        ADC_clearInterruptStatus(myADC1_BASE, ADC_INT_NUMBER1);
        /* Store results */
        myADC0Result = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER0);
        myADC0PPBResult = ADC_readPPBResult(ADCARESULT, ADC_PPB_NUMBER1);
        myADC1Result = ADC_readResult(ADCCRESULT, ADC_SOC_NUMBER0);
        myADC1PPBResult = ADC_readPPBResult(ADCCRESULT, ADC_PPB_NUMBER1);
        /* Software breakpoint, hit run again to get updated conversions */
        ESTOP0;
    }
}
