/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/05/28
 * @brief      This example configures ePWM1 through ePWM6 as follows
 *              - ePWM1 with Deadband disabled (Reference)
 *              - ePWM2 with Deadband Active High
 *              - ePWM3 with Deadband Active Low
 *              - ePWM4 with Deadband Active High Complimentary
 *              - ePWM5 with Deadband Active Low Complimentary
 *              - ePWM6 with Deadband Output Swap (switch A and B outputs)
 *
 *             External    Connections
 *             GPIO0       EPWM1A
 *             GPIO1       EPWM1B
 *             GPIO2       EPWM2A
 *             GPIO3       EPWM2B
 *             GPIO4       EPWM3A
 *             GPIO5       EPWM3B
 *             GPIO6       EPWM4A
 *             GPIO7       EPWM4B
 *             GPIO8       EPWM5A
 *             GPIO9       EPWM5B
 *             GPIO10      EPWM6A
 *             GPIO11      EPWM6B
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
