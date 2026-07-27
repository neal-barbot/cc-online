/**
 * @file       main.c
 * @author     yangjun
 * @version    v1.0.0
 * @date       2025/05/09
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2025/05/09|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "cmpss_config.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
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

    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    /* example pin configuration */
    CMPSS_initPin();

    /* xbaroutput configuration */
    OUTPUTXBAR_init();

    /* cmpss1 Initialization */
    CMPSS_init();

    /* Debug information printing */
    printf("cmpss ex2 \n");

    /* Loop indefinitely */
    while(1)
    {
        /* Delay some times */
        Delay_us(50000);
    }

}
