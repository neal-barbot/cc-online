/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/05/28
 * @brief      This example configures ePWM1, ePWM2, ePWM3 and ePWM4 as follows:
 *              - ePWM1 without phase shift as sync source
 *              - ePWM2 with phase shift of 6500  TBCLKs
 *              - ePWM3 with phase shift of 13000 TBCLKs
 *              - ePWM4 with phase shift of 19500 TBCLKs
 *
 *             External     Connections
 *             GPIO0        EPWM1A
 *             GPIO1        EPWM1B
 *             GPIO2        EPWM2A
 *             GPIO3        EPWM2B
 *             GPIO4        EPWM3A
 *             GPIO5        EPWM3B
 *             GPIO6        EPWM4A
 *             GPIO7        EPWM4B
 *
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/05/28|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void epwm1_ISR(void);
void epwm2_ISR(void);
void epwm3_ISR(void);
void epwm4_ISR(void);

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
    /* Disable sync(Freeze clock to PWM as well) */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, false);
    SYSCON_LOCK;
    /* Board Initialization */
    Board_init();
    /* Peripheral Initialization */
    peripheral_init();
    /* Enable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, true);
    SYSCON_LOCK;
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
    Interrupt_register(EPWM2_INT_IRQn, &epwm2_ISR);
    Interrupt_enable(EPWM2_INT_IRQn);
    /* Interrupt Settings for EPWM3_INT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM3_INT_IRQn, &epwm3_ISR);
    Interrupt_enable(EPWM3_INT_IRQn);
    /* Interrupt Settings for EPWM4_INT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM4_INT_IRQn, &epwm4_ISR);
    Interrupt_enable(EPWM4_INT_IRQn);
    /* Loop indefinitely */
    while(1)
    {
                /* Delay some times */
        Delay_us(50000);
        GPIO_togglePin(BOARD_LED1_PIN);
    }
}

/**
 * @brief  epwm1 ISR
 */
void epwm1_ISR(void)
{
    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM1_BASE);
    __DSB();
}

/**
 * @brief  epwm2 ISR
 */
void epwm2_ISR(void)
{
    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM2_BASE);
    __DSB();
}

/**
 * @brief  epwm3 ISR
 */
void epwm3_ISR(void)
{
    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM3_BASE);
    __DSB();
}

/**
 * @brief  epwm4 ISR
 */
void epwm4_ISR(void)
{
    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM4_BASE);
    __DSB();
}
