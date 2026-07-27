/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/04
 * @brief
 *             This example configures ePWM1 as follows:
 *              - ePWM1 with DCAEVT1 forcing the ePWM output LOW
 *              - GPIO12 is used as the input to the INPUT XBAR INPUT1
 *              - INPUT1 (from INPUT XBAR) is used as the source for DCAEVT1
 *              - GPIO12's PULL-UP resistor is enabled, in order to test the trip, PULL
 *                this pin to GND
 *
 *             External     Connections
 *             GPIO0        EPWM1A
 *             GPIO1        EPWM1B
 *             GPIO12       TZ1, pull this pin low to trip the ePWM
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/04|create this file.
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
    /* Interrupt Settings for INT_myEPWM1_TZ */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM1_TZINT_IRQn, &epwm1_TZ_ISR);
    Interrupt_enable(EPWM1_TZINT_IRQn);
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
    EPWM_clearTripZoneFlag(myEPWM1_BASE, EPWM_TZ_INTERRUPT | EPWM_TZ_FLAG_DCAEVT1);
    __DSB();
}
