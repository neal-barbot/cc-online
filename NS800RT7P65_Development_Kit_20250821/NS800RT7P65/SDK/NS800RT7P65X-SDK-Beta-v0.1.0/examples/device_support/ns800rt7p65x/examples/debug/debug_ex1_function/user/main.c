/**
 * @file       main.c
 * @author     bilang.xiong
 * @version    v1.0
 * @date       2025/05/20
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0|bilang.xiong|2025/05/20|create this file.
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
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    /* Debug information printing */
    printf("DEBUG example 1 to show how to use functions in debug.c and debug.h!\n");

    printf("Stop specific module in debug mode!\n");

    DEBUG_core1SetApbStop(DBG,DEBUG_CORE1_STIM1);

    DEBUG_core1SetApbStop(DBG,DEBUG_CORE1_BGCRC1);

    DEBUG_core1SetApbStop(DBG,DEBUG_CORE1_EPWM7);

    DEBUG_core1SetApbStop(DBG,DEBUG_CORE1_EQEP1);

    printf("Enable specific module to run in debug mode!\n");

    DEBUG_core1SetApbRun(DBG,DEBUG_CORE1_STIM1);

    DEBUG_core1SetApbRun(DBG,DEBUG_CORE1_BGCRC1);

    DEBUG_core1SetApbRun(DBG,DEBUG_CORE1_EPWM7);

    DEBUG_core1SetApbRun(DBG,DEBUG_CORE1_EQEP1);
    /* Loop indefinitely */
    while (1)
    {
        ;
    }

}
