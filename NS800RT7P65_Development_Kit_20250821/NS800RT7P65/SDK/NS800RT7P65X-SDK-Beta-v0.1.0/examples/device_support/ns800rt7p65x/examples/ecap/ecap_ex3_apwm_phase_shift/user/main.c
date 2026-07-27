/**
 * @file       main.c
 * @author     Alex-J
 * @version    v1.0.1
 * @date       2025/05/19
 * @brief      This program sets up the eCAP1 and eCAP2 modules in APWM mode to generate
 *             the two phase-shifted PWM outputs of same duty and frequency value
 *             The frequency, duty and phase values can be programmed of choice by updating
 *             the defined macros. By default 10 Khz frequency, 50% duty and 30% phase
 *             shift values are used. eCAP2 output leads the eCAP1 output by 30%
 *             GPIO5 and GPIO6 are used as eCAP1/2 outputs and can be probed using
 *             analyzer/CRO to observe the waveforms.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|shizequn|2025/03/19|create this file.
 * v1.0.1|Alex-J|2025/05/19|modify this file.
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
    /* Board Initialization */
    Board_init();
    /*
     * Board initialization
     * Select eCAP1OUT on MUX 0. Make GPIO5 as eCAP1OUT for PWM output
     * Select eCAP2OUT on MUX 2. Make GPIO6 as eCAP2OUT for PWM output
     * Configure eCAP1 in APWM mode with defined period and duty values
     * Polarity as low and configure SYNCOUT at CTR=PRD
     */
    ECAP_init();
    /* Loop indefinitely */
    while(1)
    {
    }
}
