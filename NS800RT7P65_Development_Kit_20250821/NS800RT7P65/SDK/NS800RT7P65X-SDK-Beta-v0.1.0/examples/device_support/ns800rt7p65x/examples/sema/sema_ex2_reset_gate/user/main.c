/**
 * @file       main.c
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/06/03
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/06/03|create this file.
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
    printf("SEMA example 2 reset gate!\n");

    printf("\nSEMA Gate Lock Start: \n");
    SEMA_lockGate(SEMA, SEMA_GATE_0);
    printf("SEMA Gate 0 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_0));
    SEMA_lockGate(SEMA, SEMA_GATE_1);
    printf("SEMA Gate 1 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_1));
    SEMA_lockGate(SEMA, SEMA_GATE_2);
    printf("SEMA Gate 2 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_2));
    SEMA_lockGate(SEMA, SEMA_GATE_3);
    printf("SEMA Gate 3 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_3));
    SEMA_lockGate(SEMA, SEMA_GATE_4);
    printf("SEMA Gate 4 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_4));
    SEMA_lockGate(SEMA, SEMA_GATE_5);
    printf("SEMA Gate 5 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_5));
    SEMA_lockGate(SEMA, SEMA_GATE_6);
    printf("SEMA Gate 6 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_6));
    SEMA_lockGate(SEMA, SEMA_GATE_7);
    printf("SEMA Gate 7 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_7));
    SEMA_lockGate(SEMA, SEMA_GATE_8);
    printf("SEMA Gate 8 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_8));
    SEMA_lockGate(SEMA, SEMA_GATE_9);
    printf("SEMA Gate 9 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_9));
    SEMA_lockGate(SEMA, SEMA_GATE_10);
    printf("SEMA Gate 10 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_10));
    SEMA_lockGate(SEMA, SEMA_GATE_11);
    printf("SEMA Gate 11 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_11));
    SEMA_lockGate(SEMA, SEMA_GATE_12);
    printf("SEMA Gate 12 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_12));
    SEMA_lockGate(SEMA, SEMA_GATE_13);
    printf("SEMA Gate 13 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_13));
    SEMA_lockGate(SEMA, SEMA_GATE_14);
    printf("SEMA Gate 14 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_14));
    SEMA_lockGate(SEMA, SEMA_GATE_15);
    printf("SEMA Gate 15 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_15));

    printf("\nSEMA Reset Gate Start: \n");
    /* SEMA reset gate 0 */
    SEMA_setResetGateWrite(SEMA, (uint8_t)0x0);
    printf("SEMA Gate 0 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_0));
    /* SEMA reset gate 12 */
    SEMA_setResetGateWrite(SEMA, (uint8_t)0xC);
    printf("SEMA Gate 12 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_12));
    /* SEMA reset all gate. Value = 0x41 is not absolute, any value greater than 64 is acceptable. */
    SEMA_setResetGateWrite(SEMA, (uint8_t)0x41);
    printf("\nSEMA Gate 1 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_1));
    printf("SEMA Gate 2 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_2));
    printf("SEMA Gate 3 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_3));
    printf("SEMA Gate 4 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_4));
    printf("SEMA Gate 5 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_5));
    printf("SEMA Gate 6 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_6));
    printf("SEMA Gate 7 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_7));
    printf("SEMA Gate 8 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_8));
    printf("SEMA Gate 9 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_9));
    printf("SEMA Gate 10 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_10));
    printf("SEMA Gate 11 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_11));
    printf("SEMA Gate 13 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_13));
    printf("SEMA Gate 14 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_14));
    printf("SEMA Gate 15 State: %02x\n", SEMA_getGateState(SEMA, SEMA_GATE_15));

    /* Loop indefinitely */
    while (1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(1000);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(1000);
    }
}
