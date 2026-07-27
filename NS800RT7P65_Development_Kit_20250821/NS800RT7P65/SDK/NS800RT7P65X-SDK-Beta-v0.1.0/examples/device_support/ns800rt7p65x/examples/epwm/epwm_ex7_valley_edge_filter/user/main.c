/**
 * @file       main.c
 * @author     shizequn
 * @version    v1.0.0
 * @date       2025/03/28
 * @brief
 *             This example configures ePWM1 as follows:
 *              - ePWM1 with DCBEVT2 forcing the ePWM output LOW as a CBC sourceS
 *              - GPIO12 is used as the input to the INPUT XBAR INPUT1
 *              - INPUT1 (from INPUT XBAR) is used as the source for DCBEVT2
 *              - GPIO12 is set to output and toggled in the main loop to trip the PWM
 *              - The DCBEVT2 is the source for DCFILT
 *              - The DCFILT will count edges of the DCBEVT2 and generate a signal to
 *                to trip the ePWM on the 4th edge of DCBEVT2
 *
 *             External    Connections
 *             GPIO0       EPWM1A
 *             GPIO1       EPWM1B
 *             GPIO12      TRIPIN1 (Output Pin, toggled through software)
 *
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|shizequn|2025/03/28|create this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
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
    /* Delay to let ePWM do complete uninterrupted cycles
       This allows the user to see the PWM waveform uninterrupted
       on the scope. */
    Delay_ms(5000);
    /* Loop indefinitely */
    while(1)
    {
        /* Toggle the GPIO multiple times, the trip occurs
           on the 4th edge */
        while(EPWM1->TBCTR.BIT.TBCTR < 4000);
        GPIO_writePin(myGPIO12, 0);
        while(EPWM1->TBCTR.BIT.TBCTR < 5000);
        GPIO_writePin(myGPIO12, 1);
        while(EPWM1->TBCTR.BIT.TBCTR < 6000);
        GPIO_writePin(myGPIO12, 0);
        while(EPWM1->TBCTR.BIT.TBCTR < 7000);
        GPIO_writePin(myGPIO12, 1);
        while(EPWM1->TBCTR.BIT.TBCTR < 8000);
        GPIO_writePin(myGPIO12, 0);
        while(EPWM1->TBCTR.BIT.TBCTR < 9000);
        GPIO_writePin(myGPIO12, 1);
        while(EPWM1->TBCTR.BIT.TBCTR < 10000);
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
    EPWM_clearTripZoneFlag(myEPWM1_BASE, EPWM_TZ_FLAG_CBC | EPWM_TZ_FLAG_DCBEVT2 | EPWM_TZ_INTERRUPT);
    EPWM_clearCycleByCycleTripZoneFlag(myEPWM1_BASE, EPWM_TZ_CBC_FLAG_DCBEVT2);
    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM1_BASE);
    __DSB();
}
