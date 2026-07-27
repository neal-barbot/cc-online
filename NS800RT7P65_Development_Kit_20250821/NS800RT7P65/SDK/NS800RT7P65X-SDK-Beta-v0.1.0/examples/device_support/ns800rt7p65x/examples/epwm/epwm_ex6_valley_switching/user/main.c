/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/04
 * @brief
 *             This example configures ePWM1 as follows
 *              - ePWM1 with DCAEVT1 forcing the ePWM output LOW
 *              - ePWM1 with DCBEVT1 forcing the ePWM output LOW
 *              - GPIO12 is used as the input to the INPUT XBAR INPUT1
 *              - GPIO12 is set to output and toggled in the main loop to trip the PWM
 *              - INPUT1 (from INPUT XBAR) is used as the source for DCAEVT1 and DCBEVT1
 *              - DCBEVT1 uses the filtered version of DCBEVT1
 *              - The DCFILT signal uses the valley switching module to delay the
 *              - DCFILT signal by a software defined DELAY value.
 *
 *             External     Connections
 *             GPIO0        EPWM1A
 *             GPIO1        EPWM1B
 *             GPIO12       TRIPIN1 (Output Pin, toggled through software)
 *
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
uint32_t epwm1TZIntCount = 0;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void epwm1_ISR(void);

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
    /* Loop indefinitely */
    while(1)
    {
        /* PULL Trip GPIO LOW from CTR=4000 to 11000
           PULL Trip GPIO HIGH at CTR=11000 */
        while(EPWM1->TBCTR.BIT.TBCTR < 4000);
        GPIO_writePin(myGPIO12, 0);
        while(EPWM1->TBCTR.BIT.TBCTR < 11000);
        GPIO_writePin(myGPIO12, 1);
        while(EPWM1->TBCTR.BIT.TBCTR > 3000);
        GPIO_writePin(myGPIO12, 1);
    }
}

/**
 * @brief  epwm1 ISR
 */
void epwm1_ISR(void)
{
    EPWM_clearTripZoneFlag(myEPWM1_BASE, EPWM_TZ_FLAG_OST | EPWM_TZ_FLAG_DCAEVT1 | EPWM_TZ_FLAG_DCBEVT1 | EPWM_TZ_INTERRUPT);
    EPWM_clearOneShotTripZoneFlag(myEPWM1_BASE, EPWM_TZ_OST_FLAG_DCBEVT1);
    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM1_BASE);
    __DSB();
}
