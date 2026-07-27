/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/03
 * @brief      The main configures ePWM1 and ePWM2 in identical fashion
 *             with XCMP1-8 allocated to channel A. No shadow registers are used.
 *              - XCMP1 = 250, XMP2 = 500, XCMP3 = 750 ..... XCMP 8 = 1750.
 *              - In ePWM1, XMIN = 300 and XMAX = 400.
 *                  - This window has no edge and generates a CAPEVT pulse every period.
 *              - In ePWM2, XMIN = 300 and XMAX = 600.
 *                  - This window has an edge and doesn't generate CAPEVT pulse signal.
 *
 *             External Connections
 *              - ePWM1A is on GPIO0
 *              - ePWM2A is on GPIO2
 *              - ePWM1 Tripout is on GPIO24
 *              - ePWM2 Tripout is on GPIO25
 *              - LED1 is on GPIO31    (For control card)
 *              - LED2 is on GPIO34    (For control card)
 *
 *             CAPIN and CAPGATE signals are both sourced as
 *             Trip4 for ePWM1 and Trip5 for ePWM2.
 *             Trip4 and Trip5 are routed from the INPUT X-BAR through EPWM-XBAR
 *             which feeds into the Digital Compare submodule.
 *             CAPEVT signal is used as Tripout and Trip-Zone interrupt source.
 *
 *             For ePWM1, Trip-Zone ISR configured to make LED1 blink 1 second on/off.
 *             For ePWM2, Trip-Zone ISR configured to make LED2 turn on
 *             if an interrupt ever occurs.
 *
 *                        _____________              ______________
 *                        |           |              |            |
 *             GPIO0 -----| I/P X-BAR |----INPUT1----| EPWM X-BAR |
 *                        |___________|              |____________|
 *                                                         |
 *                                                         |
 *                                                       TRIP4
 *                                                         |
 *                                                 ________|_________
 *                                                 |                |
 *                                                 | ePWM DC module |----ePWM1 Tripout
 *                                                 |________________|       (GPIO24)
 *
 *                        _____________              ______________
 *                        |           |              |            |
 *             GPIO1 -----| I/P X-BAR |----INPUT2----| EPWM X-BAR |
 *                        |___________|              |____________|
 *                                                         |
 *                                                         |
 *                                                       TRIP5
 *                                                         |
 *                                                 ________|_________
 *                                                 |                |
 *                                                 | ePWM DC module |----ePWM1 Tripout
 *                                                 |________________|       (GPIO25)
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/03|create this file.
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
uint32_t tz_Int_Count = 0U;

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
    tz_Int_Count++;
    if (tz_Int_Count == 5U)
    {
        /* Toggle LED */
        GPIO_togglePin(DEVICE_GPIO_PIN_LED1);
        tz_Int_Count = 0U;
    }

    /* Clear the flags */
    EPWM_disableDigitalCompareCounterCapture(myEPWM1_BASE);
    EPWM_clearTripZoneFlag(myEPWM1_BASE, (EPWM_TZ_INTERRUPT | EPWM_TZ_FLAG_CAPEVT));
    EPWM_enableDigitalCompareCounterCapture(myEPWM1_BASE);
    __DSB();
}

/**
 * @brief  epwm2 TZ event ISR
 */
void epwm2_TZ_ISR(void)
{
    /* Turn on LED */
    GPIO_writePin(DEVICE_GPIO_PIN_LED2, 0U);

    /* Clear the flags */
    EPWM_clearTripZoneFlag(myEPWM2_BASE, (EPWM_TZ_INTERRUPT | EPWM_TZ_FLAG_CAPEVT));
    __DSB();
}
