/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/05/28
 * @brief      This example configures ePWM1 and ePWM2 as follows
 *              - ePWM1 has TZ1 as one shot trip source
 *              - ePWM2 has TZ1 as cycle by cycle trip source
 *
 *             Initially tie TZ1 high. During the test, monitor ePWM1 or ePWM2
 *             outputs on a scope. Pull TZ1 low to see the effect.
 *
 *             External    Connections
 *             GPIO0       ePWM1A
 *             GPIO2       ePWM2A
 *             GPIO12      TZ1
 *
 *             This example also makes use of the Input X-BAR. GPIO12 (the external
 *             trigger) is routed to the input X-BAR, from which it is routed to TZ1.
 *
 *             The TZ-Event is defined such that ePWM1A will undergo a One-Shot Trip
 *             and ePWM2A will undergo a Cycle-By-Cycle Trip.
 *
 *                         _____________             __________________
 *                         |           |             |                |
 *             GPIO12 -----| I/P X-BAR |-----TZ1-----| ePWM TZ Module |-----TZ-Event
 *                         |___________|             |________________|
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
void epwm1_TZ_ISR(void);
void epwm2_TZ_ISR(void);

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
    /* Disable sync and clock to PWM */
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
    /* Interrupt Settings for EPWM1_TZINT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM1_TZINT_IRQn, &epwm1_TZ_ISR);
    Interrupt_enable(EPWM1_TZINT_IRQn);
    /* Interrupt Settings for EPWM2_TZINT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM2_TZINT_IRQn, &epwm2_TZ_ISR);
    Interrupt_enable(EPWM2_TZINT_IRQn);
    /* Loop indefinitely */
    while(1)
    {
    }
}

/**
 * @brief  epwm1 TZ event ISR
 */
void epwm1_TZ_ISR(void)
{
    /* Clear the flags - we will continue to take this interrupt until the TZ
       pin goes high. */
    EPWM_clearTripZoneFlag(myEPWM1_BASE,(EPWM_TZ_INTERRUPT | EPWM_TZ_FLAG_OST));
    __DSB();
}

/**
 * @brief  epwm2 TZ event ISR
 */
void epwm2_TZ_ISR(void)
{
    /* Clear the flags - we will continue to take this interrupt until the TZ
       pin goes high. */
    EPWM_clearTripZoneFlag(myEPWM2_BASE, (EPWM_TZ_INTERRUPT | EPWM_TZ_FLAG_CBC));
    __DSB();
}
