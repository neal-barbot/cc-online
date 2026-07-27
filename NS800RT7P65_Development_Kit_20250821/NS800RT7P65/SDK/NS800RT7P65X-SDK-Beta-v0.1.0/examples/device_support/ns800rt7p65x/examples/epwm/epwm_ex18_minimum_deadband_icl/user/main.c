/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/02
 * @brief      This example configures ePWM2, ePWM3, ePWM4 and ePWM5 as follows:
 *             (Note: ePWM2 and ePWM3 are configured for demonstration purpose -
 *              i.e they are original ePWM4 and ePWM5 signals respectively)
 *
 *             Minimum Deadband:
 *              - ePWM2 is 50 KHz signal Type-4 signal with 55% duty cycle. TBPRD = 2000
 *                  - There is an overlap of active high states in A and B between
 *                    TBCNT = 900 and 1100
 *              - ePWM4 applies a minimum deadband with 200 SYSCLK cycles delay (1 us).
 *                  - The new duty cycle changes to 40%.
 *
 *             Illegal Combo Logic:
 *              - ePWM3 is 100 KHz signal Type-4 signal with 50% duty cycle. TBPRD = 1000.
 *              - ePWM5 applies ICL look up table (LUT) logic to perform AND operation
 *                between 5A & 4A and 5B & 4B.
 *
 *              External Connections
 *              - ePWM2A is on GPIO2 and ePWM2B is on GPIO3
 *              - ePWM3A is on GPIO4 and ePWM3B is on GPIO5
 *              - ePWM4A is on GPIO6 and ePWM4B is on GPIO7
 *              - ePWM5A is on GPIO8 and ePWM5B is on GPIO9
 *
 *             For LUT1, ePWM4A is input from ICL X-BAR
 *             For LUT2, ePWM4B is input from ICL X-BAR
 *             ICL LUT and associated decision qualifiers
 *             can be visualized in the following truth table:
 *
 *             LUT1:
 *                 _____________________________________
 *                 | ePWM4A | ePWM5A | ePWM5B | ePWM5A | <-- 5A output
 *                 |--------|--------|--------|--------|
 *                 |    0   |    0   |    X   |    0   |
 *                 |    0   |    1   |    X   |    0   |
 *                 |    1   |    0   |    X   |    0   |
 *                 |    1   |    1   |    X   |    1   |
 *                 |________|________|________|________|
 *
 *
 *             LUT2:
 *                 _____________________________________
 *                 | ePWM4B | ePWM5B | ePWM5A | ePWM5B | <-- 5B output
 *                 |--------|--------|--------|--------|
 *                 |    0   |    0   |    X   |    0   |
 *                 |    0   |    1   |    X   |    0   |
 *                 |    1   |    0   |    X   |    0   |
 *                 |    1   |    1   |    X   |    1   |
 *                 |________|________|________|________|
 *
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/02|create this file.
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
uint16_t  perform_one_shot_load = 0;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/

/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief  Main function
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
