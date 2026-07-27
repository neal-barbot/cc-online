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

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(MU_IRQn, MU_Handler);
    /* Enable the interrupt signals. Enable global interrupts. */
    Interrupt_enable(MU_IRQn);

    /* MU Initialization */
    MU_init();
    /* Shared UART Mutex Protection Start */
    CRITICAL_SECTION_START(SEMA_GATE_6);
    /* Debug information printing */
    printf("MU CPU1 message transmission start!\n");
    /* Shared UART Mutex Protection End */
    CRITICAL_SECTION_END(SEMA_GATE_6);

    /* Waiting for CPU2 Mail Unit initialization to complete. */
    while (MU_getCpuFlag(MU) != 0x02);

    MU_setTransmitRegister3(MU, 0x04050607);

    /* Loop indefinitely */
    while (1)
    {

        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(1000);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(1000);
    }
}

/**
 * @brief   Messaging Unit Initialization.
 */
void MU_init (void)
{
    MU_setControlRegister(MU, MU_CR_MUR_M);
    MU_setControlRegister(MU, MU_CR_RIE0_M);
}

void MU_Handler (void)
{
    if ((MU_getStatusRegister(MU) & MU_SR_RF0_M) == MU_SR_RF0_M)
    {
        printf("CPU1 RR0: 0x%08x\n", MU_getReceiveRegister0(MU));
        MU_setControlRegister(MU, MU_CR_RIE1_M);
        MU_setTransmitRegister2(MU, 0x03040506);
        MU_clearStatusRegister(MU, MU_SR_RF0_M);
    }
    if ((MU_getStatusRegister(MU) & MU_SR_RF1_M) == MU_SR_RF1_M)
    {
        printf("CPU1 RR1: 0x%08x\n", MU_getReceiveRegister1(MU));
        MU_setControlRegister(MU, MU_CR_RIE2_M);
        MU_setTransmitRegister1(MU, 0x02030405);
        MU_clearStatusRegister(MU, MU_SR_RF1_M);
    }
    if ((MU_getStatusRegister(MU) & MU_SR_RF2_M) == MU_SR_RF2_M)
    {
        printf("CPU1 RR2: 0x%08x\n", MU_getReceiveRegister2(MU));
        MU_setControlRegister(MU, MU_CR_RIE3_M);
        MU_setTransmitRegister0(MU, 0x01020304);
        MU_clearStatusRegister(MU, MU_SR_RF2_M);
    }
    if ((MU_getStatusRegister(MU) & MU_SR_RF3_M) == MU_SR_RF3_M)
    {
        printf("CPU1 RR3: 0x%08x\n", MU_getReceiveRegister3(MU));
        MU_clearStatusRegister(MU, MU_SR_RF3_M);
    }
    __DSB();
}
