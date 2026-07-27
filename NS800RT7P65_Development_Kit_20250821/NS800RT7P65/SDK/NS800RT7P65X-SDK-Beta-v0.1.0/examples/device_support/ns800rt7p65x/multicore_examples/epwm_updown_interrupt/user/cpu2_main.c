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
#define DUAL_CORE_NUMBER    2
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
void epwm2_ISR(void);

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

    /* Disable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, false);
    SYSCON_LOCK;

    /* Peripheral Initialization */
    peripheral_init();
    /* Enable sync and clock to PWM123 */
    SYSCON_UNLOCK;
    SYSCON->TBCLKSYNCCR.WORDVAL = 0x5A690003;
    SYSCON_LOCK;
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    Interrupt_register(EPWM2_INT_IRQn, &epwm2_ISR);
    Interrupt_enable(EPWM2_INT_IRQn);
    /* Interrupt Settings for EPWM1_INT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    /* Debug information printing */
    printf("EPWM Updown CPU2 Start!\n");

    /* Loop indefinitely */
    while (1)
    {
        printf("*** EPWM Updown CPU2 print 00 ***\n");
        Delay_ms(1000);
        printf("*** EPWM Updown CPU2 print 01 ***\n");
        Delay_ms(1000);
    }
}

/**
 * @brief  epwm2 ISR
 */
void epwm2_ISR(void)
{
    /* APP */

    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM2_BASE);
    __DSB();
}
