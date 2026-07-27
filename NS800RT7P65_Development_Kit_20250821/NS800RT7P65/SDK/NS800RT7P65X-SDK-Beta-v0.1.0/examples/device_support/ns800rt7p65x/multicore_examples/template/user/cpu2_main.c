/**
 * @file       main.c
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/06/04
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/06/04|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)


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
 * @brief   Main function
 * @return  int  Force return 0
 */
int main(void)
{
    /* Initialize device clock and peripherals */
    Device_init();

    /*--------------------------------------------------------------------------------*/
    /* Disable peripheral register locks */
    // Device_unlockPeriphReg();
    /*
     * Board Initialization
     * Setup LED pins, Key pins and Serial Communication Interface pins
     */
    // Board_init();
    /*--------------------------------------------------------------------------------*/
    /* If the above configuration exists in CPU1, turn it off. Otherwise, turn it on. */
    /*--------------------------------------------------------------------------------*/

    /* Debug information printing */
    printf("Template CPU2 Start!\n");

    /* Loop indefinitely */
    while (1)
    {
        printf("*** Template CPU2 print 00 ***\n");
        Delay_ms(1000);
        printf("*** Template CPU2 print 01 ***\n");
        Delay_ms(1000);
    }
}
