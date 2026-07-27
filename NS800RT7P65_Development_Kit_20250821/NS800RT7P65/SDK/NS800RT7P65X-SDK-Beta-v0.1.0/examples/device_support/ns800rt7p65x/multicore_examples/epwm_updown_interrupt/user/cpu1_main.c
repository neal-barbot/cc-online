/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/07/02
 * @brief      Example to demonstrate EPWM2 on CPU2 when EPWM1&3 on CPU1
 *
 *             This example demonstrates how to make use of the EPWM2 peripherals
 *             from CPU2.  Device clocking (PLL) and GPIO setup are done using CPU1,
 *             while all other configuration of the peripherals is done using CPU2.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/07/02|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#define DUAL_CORE_NUMBER    1
#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S            (1000UL)


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void epwm1_ISR(void);
void epwm3_ISR(void);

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
    /* Transfer ownership of Peripherals to CPU2 */
    Device_enablePeripheralsInDualCore();

    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /*
     * Board Initialization
     * Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    /* Disable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, false);
    SYSCON_LOCK;
    /* Peripheral Initialization */
    peripheral_init();
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt Settings for EPWM1_INT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM1_INT_IRQn, &epwm1_ISR);
    Interrupt_enable(EPWM1_INT_IRQn);
    /* Interrupt Settings for EPWM2_INT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM3_INT_IRQn, &epwm3_ISR);
    Interrupt_enable(EPWM3_INT_IRQn);
    /* Debug information printing */
    printf("EPWM Updown CPU1 Start!\n");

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

/**
 * @brief  epwm1 ISR
 */
void epwm1_ISR(void)
{
    /* APP */

    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM1_BASE);
    __DSB();
}

/**
 * @brief  epwm3 ISR
 */
void epwm3_ISR(void)
{
    /* APP */

    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM3_BASE);
    __DSB();
}
