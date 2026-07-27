/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/05/29
 * @brief      This example showcases how to generate monoshot PWM output based on external
 *             trigger i.e. generating just a single pulse output on receipt of an external
 *             trigger. And the next pulse will be generated only when the next trigger
 *             comes. The example utilizes external synchronization and T1 action qualifier
 *             event features to achieve the desired output.
 *
 *             ePWM1 is used to generate the monoshot output and ePWM2 is used an external
 *             trigger for that. No external connections are required as ePWM2A is fed
 *             as the trigger using Input X-BAR automatically.
 *
 *             ePWM1 is configured to generated a single pulse of 0.5us when received
 *             an external trigger. This is achieved by enabling the phase synchronization
 *             feature and configuring EPWMxSYNCI as EXTSYNCIN1. And this EPWMxSYNCI
 *             is also configured as T1 event of action qualifier to set output HIGH while
 *             "CTR = PRD" action is used to set output LOW.
 *
 *             ePWM2 is configured to generate a 10 KHz signal with a duty of 1% (to
 *             simulate a rising edge trigger) which is routed to EXTSYNCIN1 using Input XBAR.
 *
 *             Observe GPIO0 (EPWM1A : Monoshot Output) and GPIO2(EPWM2 : External Trigger)
 *             on oscilloscope.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/05/29|create this file.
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
    /* Loop indefinitely */
    while(1)
    {
    }
}
