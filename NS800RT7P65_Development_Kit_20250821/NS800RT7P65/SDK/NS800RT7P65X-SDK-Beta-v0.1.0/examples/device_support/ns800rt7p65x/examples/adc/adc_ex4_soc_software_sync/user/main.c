/**
 * @file       main.c
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      This example converts some voltages on ADCA and ADCC using input 5 of the
 *             input X-BAR as a software force. Input 5 is triggered by toggling GPIO0,
 *             but any spare GPIO could be used. This method will ensure that both ADCs
 *             start converting at exactly the same time.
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
uint16_t myADC0Result;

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

        /* Toggle GPIO0 in software.  This will cause a trigger to
           both ADCs via input XBAR, line 5. */
        GPIO_writePin(GPIOA, myGPIO0, 1);

              Delay_us(1);

              GPIO_writePin(GPIOA, myGPIO0, 0);
        /* Wait for ADCA to complete, then acknowledge the flag.
           Since both ADCs are running synchronously, it isn't necessary
           to wait for completion notification from both ADCs */
        while(ADC_getInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1) == 0U);
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
        /* Store results */
        myADC0Result = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER0);
        /* At this point, conversion results are stored in myADC0Result0 */

        /* Software breakpoint, hit run again to get updated conversions */
        ESTOP0;
    }
}
