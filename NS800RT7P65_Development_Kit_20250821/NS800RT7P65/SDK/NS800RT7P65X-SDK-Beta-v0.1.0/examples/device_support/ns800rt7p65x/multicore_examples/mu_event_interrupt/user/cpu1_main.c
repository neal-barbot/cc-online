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
void MU_init (void);
void MU_Handler (void);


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

    /* CPU1 release the CPU2 reset, CPU2 is running. */
    CPU1_releaseCpu2Proc();

    /* MU Initialization */
    MU_init();
    /* Shared UART Mutex Protection Start */
    CRITICAL_SECTION_START(SEMA_GATE_6);
    /* Debug information printing */
    printf("MU CPU1 event interrupt start!\n");
    /* Shared UART Mutex Protection End */
    CRITICAL_SECTION_END(SEMA_GATE_6);

    /* Waiting for CPU2 Mail Unit initialization to complete. */
    while (MU_getCpuFlag(MU) != 0x02);

    /* Loop indefinitely */
    while (1)
    {

        GPIO_clearPin(BOARD_LED1_PIN);
        MU_setControlRegister(MU, MU_CR_GIR1_M);
        MU_setTransmitRegister3(MU, 0x11UL);
        Delay_ms(1000);
        GPIO_setPin(BOARD_LED1_PIN);
        MU_setControlRegister(MU, MU_CR_GIR1_M);
        MU_setTransmitRegister3(MU, 0xeeUL);
        Delay_ms(1000);
    }
}

/**
 * @brief   Messaging Unit Initialization.
 */
void MU_init (void)
{
    MU_setControlRegister(MU, MU_CR_MUR_M);
    MU_setControlRegister(MU, MU_CR_RIE3_M);
}

