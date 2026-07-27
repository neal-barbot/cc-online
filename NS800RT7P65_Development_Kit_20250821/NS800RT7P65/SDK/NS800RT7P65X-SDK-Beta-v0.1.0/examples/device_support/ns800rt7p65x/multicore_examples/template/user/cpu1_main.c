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
 * @brief   CPU1 release the CPU2 Process Function
 */
void CPU1_releaseCpu2Proc (void)
{
    SYSCON_UNLOCK;
    SYSCON_releaseCore2(SYSCON);
    SYSCON_LOCK;
    /* Waiting for CPU2 to be released. */
    while ((SYSCON->RSTSTAT.WORDVAL & 0x01) == 0x00);
}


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
    /*
     * Board Initialization
     * Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    /* Debug information printing */
    printf("Template CPU1 Start!\n");

    CPU1_releaseCpu2Proc();

    /* Loop indefinitely */
    while (1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(1000);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(1000);
    }
}
