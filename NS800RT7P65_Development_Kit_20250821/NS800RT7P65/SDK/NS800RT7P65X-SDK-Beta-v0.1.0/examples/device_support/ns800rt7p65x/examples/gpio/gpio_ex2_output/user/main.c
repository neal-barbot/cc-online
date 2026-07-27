/**
 * @file       main.c
 * @author     yangjun
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2025/05/15|create this file.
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
    printf("Gpio example 2 output start!\n");

    /* Loop indefinitely */
    while(1)
    {
        /* LED off */
        GPIO_clearPin(BOARD_LED1_PIN);
        /* Delay 1s */
        Delay_ms(DELAY_1S);
        /* LED on */
        GPIO_setPin(BOARD_LED1_PIN);
        /* Delay 1s */
        Delay_ms(DELAY_1S);
    }
}
