/**
 * @file       main.c
 * @author     Alex-J
 * @version    v1.0.1
 * @date       2025/06/05
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/06/03|create this file.
 * v1.0.1|Alex-J|2025/06/05|modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)

/* Macro definitions about the crtical sector. */
#define CRITICAL_SECTION_START(GATE_NUM)  \
do { \
    while(SEMA_getGateState(SEMA, GATE_NUM) != 0x00); \
    SEMA_lockGate(SEMA, GATE_NUM);
#define CRITICAL_SECTION_END(GATE_NUM)   \
    SEMA_unlockGate(SEMA, GATE_NUM);     \
} while(0)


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

    /* Shared UART Mutex Protection Start */
    CRITICAL_SECTION_START(SEMA_GATE_6);
    /* Debug information printing */
    printf("SEMA CPU2 shared peripheral!\n");
    /* Shared UART Mutex Protection End */
    CRITICAL_SECTION_END(SEMA_GATE_6);

    /* Loop indefinitely */
    while (1)
    {
        CRITICAL_SECTION_START(SEMA_GATE_6);
        printf("------ CPU2 Evnet 1 ------\n");
        CRITICAL_SECTION_END(SEMA_GATE_6);
        Delay_ms(100);
        CRITICAL_SECTION_START(SEMA_GATE_6);
        printf("------ CPU2 Evnet 2 ------\n");
        CRITICAL_SECTION_END(SEMA_GATE_6);
        Delay_ms(100);
        CRITICAL_SECTION_START(SEMA_GATE_6);
        printf("------ CPU2 Evnet 3 ------\n");
        CRITICAL_SECTION_END(SEMA_GATE_6);
        Delay_ms(100);

        // GPIO_clearPin(BOARD_LED1_PIN);
        // Delay_ms(1000);
        // GPIO_setPin(BOARD_LED1_PIN);
        // Delay_ms(1000);
    }
}
