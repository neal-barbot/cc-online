/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/17
 * @brief      The main configures ePWM1, ePWM2 and ePWM4 as follows:
 *              - All ePWM's are 50 KHz, 50% duty cycle Type 4 generated signals
 *
 *             Buffered DAC1 configuration used as positive input to CMPSS1 High and Low:
 *              - Reference voltage source = internal ADC VREFHI = 2.5V
 *              - Gain = 1
 *
 *             CMPSS1 configuration for TRIPH/TRIPL signal inputs to enter DE mode:
 *              - Positive input = DACA_OUT (from DAC1) for both CMPSS1 High, Low
 *              - Negative input = 825 mV from internal DAC for CMPSS1 High
 *                                 3.3V from internal DAC for CMPSS1 Low
 *              - This means only CMPSSTRIPH1 is triggered when DACA_OUT > 825 mV
 *                CMPSSTRIPL1 is always low
 *
 *             Diode Emulation configuration:
 *              - For all ePWM's, TripH = CMPSSTRIPH1 and TRIPL = CMPSSTRIPL1
 *                Since a TRIPH_OR_TRIPL triggers DE entry, only TripH is used for demo
 *              - ePWM1A is set to active high and 1B set to low during DE
 *              - ePWM2 is configured same as ePWM1 with a re-entry delay
 *                  - Re-entry delay = 250 EPWMSYNCPER cycles = 5 ms
 *              - ePWM4 is configured same as ePWM1 with DE monitor
 *                 - Increment/ Decrement on EPWMSYNCPER = +1 when TRIPH_OR_TRIPL high
 *                                                         -1 when TRIPH_OR_TRIPL low
 *                 - Threshold value = 250
 *                   In this case, 5 ms after entering DE, DEMONTRIP is generated
 *
 *             External        Connections
 *              - ePWM1A is on GPIO0 and ePWM1B is on GPIO1
 *              - ePWM2A is on GPIO2 and ePWM2B is on GPIO3
 *              - ePWM4A is on GPIO6 and ePWM4B is on GPIO7
 *              - CMPSS1_TRIPH is on GPIO25 and CMPSS1_TRIPL is on GPIO26
 *              - ePWM1_DEACTIVE is on GPIO24
 *              - ePWM4_DEMONTRIP is on GPIO15
 *              - DAC1 output can be seen on P1 (ADC-A0) pin
 *
 *             For DAC1, DACVALS -> DACVALA shadow to active load happening
 *             on SYSCLK and a 2 us delay is provided after loading.
 *             Shadow to active load can be configured to load on EPWMSYNCPER
 *             for better control.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/17|create this file.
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
uint32_t dacVal = 0U;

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
        /* Varying analog voltage value from 0V to 2.5V */
        if(dacVal >= 4096U)
        {
            dacVal = 0U;
        }
        DAC_setShadowValue(myDAC1_BASE, dacVal++);
        Delay_us(2U);
    }
}
