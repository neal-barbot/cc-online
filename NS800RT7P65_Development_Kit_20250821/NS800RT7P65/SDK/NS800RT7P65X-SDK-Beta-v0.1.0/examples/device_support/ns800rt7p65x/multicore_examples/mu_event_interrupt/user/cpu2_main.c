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
volatile uint32_t state = 0;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void MU_init (void);
void MU_Handler (void);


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

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration.  */
    Interrupt_register(MU_IRQn, MU_Handler);
    /* Enable the interrupt signals. Enable global interrupts.*/
    Interrupt_enable(MU_IRQn);

    CRITICAL_SECTION_START(SEMA_GATE_6);
    /* Debug information printing */
    printf("MU CPU2 event interrupt start!\n");

    CRITICAL_SECTION_END(SEMA_GATE_6);

    /* MU Initialization */
    MU_init();

    /* Loop indefinitely */
    while (1)
    {
        // GPIO_clearPin(BOARD_LED1_PIN);
        // Delay_ms(1000);
        // GPIO_setPin(BOARD_LED1_PIN);
        // Delay_ms(1000);
    }
}

/**
 * @brief   Messaging Unit Initialization.
 */
void MU_init (void)
{
    MU_setControlRegister(MU, MU_CR_MUR_M);
    MU_setControlRegister(MU, (MU_CR_RIE3_M | MU_CR_GIE1_M));
    /* Set CPU flag to notify CPU1.*/
    MU_setCpuFlag(MU, 0x02);
}

void MU_Handler (void)
{
    if ((MU_getStatusRegister(MU) & MU_SR_GIP1_M) == MU_SR_GIP1_M)
    {
        printf("CPU2 Intr Trigger by CPU1 Event.\n");

        MU_clearStatusRegister(MU, MU_SR_GIP1_M);
    }

    if ((MU_getStatusRegister(MU) & MU_SR_RF3_M) == MU_SR_RF3_M)
    {
        if(MU_getReceiveRegister3(MU) == 0x11)
        {
            printf("LED3 off\n");
        }

        if(MU_getReceiveRegister3(MU) == 0xee)
        {
            printf("LED3 on\n");
        }

        MU_clearStatusRegister(MU, MU_SR_RF3_M);
    }
    __DSB();
}

