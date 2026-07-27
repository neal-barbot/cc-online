/**
 * @file       main.c
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/05/28
 * @brief      This example configures ePWM1A for:
 *               - Up-down count mode
 *               - Period value : 4000 (16000 sysclk)
 *               - CMPA value : 2000 (8000 sysclk)
 *               - The low-pulse width will be ~16000 sysclk
 *
 *               eCAP1 configuration:
 *               - Absolute mode
 *               - Continous mode (one-shot mode can be used but limited duration)
 *               - 2 captures are enabled
 *               - Low Pulse width monitoring  : Rising to falling edge
 *
 *               This example generates an error event ERROR_EVT1 as the actual low-pulse
 *               width does not occur during the expected window and trip the PWM signal.
 *               The monitor window can be changed by changing the monitor min and max value.
 *
 *               Note: When ecapMonitorMin < 16000 and ecapMonitorMax > 16000, this example
 *               will not generate Error_Evt
 *               When ecapMonitorMin, ecapMonitorMax > 16000 , Error_Evt1 will be generated
 *               When ecapMonitorMin, ecapMonitorMax < 16000 , Error_Evt2 will be generated
 *
 *               \b External \b Connections \n
 *               - eCAP1 is on GPIO16
 *               - ePWM1A is on GPIO0
 *               - Connect GPIO0 to GPIO16.
 *
 *               \b Watch \b Variables \n
 *               - \b ecapMonitorMin - Min value for the signal monitoring window
 *               (ecapMonitorMin < 16000 sysclk)
 *               - \b ecapMonitorMax - Max value for the signal monitoring window
 *               (ecapMonitorMax > 16000 sysclk)
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/05/28|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define ESTOP0             __asm("BKPT #0")


/*******************************************************************************
 * Variables
 ******************************************************************************/
volatile uint32_t cap1Count;
volatile uint32_t cap2Count;
volatile uint32_t cap3Count;
volatile uint32_t cap4Count;
volatile uint32_t ecapMonitorMin;
volatile uint32_t ecapMonitorMax;
volatile uint32_t isr_cnt = 0;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void ECAP_Handler(void);
void error(void);


/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief   Main function
 * @return  int  Force return 0
 */
int main(void)
{
    /* Initialize device clock and peripherals. */
    Device_init();
    /* Disable peripheral register locks. */
    Device_unlockPeriphReg();
    /* Board Initialization. */
    Board_init();

    ecapMonitorMin = 3000;
    ecapMonitorMax = 6000;
    /* Configure the signal monitoring min and max value. */
    ECAP_configureMinValue(myECAP, ECAP_MONITORING_UNIT_1, ecapMonitorMin);
    ECAP_configureMaxValue(myECAP, ECAP_MONITORING_UNIT_1, ecapMonitorMax);
    /* Peripheral Initialization. */
    Peripheral_init();
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(ECAP1_IRQn, &ECAP_Handler);
    /* Enable the ECAP1 interrupt signals. Enable global interrupts.*/
    Interrupt_enable(ECAP1_IRQn);

    /* Initialize counters: */
    cap1Count = 0U;
    cap2Count = 0U;
    cap3Count = 0U;
    cap4Count = 0U;

    /* Loop indefinitely. */
    while(1)
    {
        __NOP();
    }
}

/**
 * @brief   ECAP Handler
 */
void ECAP_Handler(void)
{
    isr_cnt++;

    if ((ECAP_getInterruptSource(myECAP) & ECAP_ECFLAG_CEVT4_M) == ECAP_ECFLAG_CEVT4_M)
    {
        cap1Count = ECAP_getEventTimeStamp(myECAP, ECAP_EVENT_1);
        cap2Count = ECAP_getEventTimeStamp(myECAP, ECAP_EVENT_2);
        cap3Count = ECAP_getEventTimeStamp(myECAP, ECAP_EVENT_3);
        cap4Count = ECAP_getEventTimeStamp(myECAP, ECAP_EVENT_4);

        ECAP_clearInterrupt(myECAP, ECAP_ECCLR_CEVT4_M);
        __DSB();
    }

    if ((ECAP_getInterruptSource(myECAP) & ECAP_ECFLAG_MUNIT1ERROREVT1_M) == ECAP_ECFLAG_MUNIT1ERROREVT1_M)
    {
        error();
    }
}

/**
 * @brief   Error function
 */
void error(void)
{
    ESTOP0;
}
