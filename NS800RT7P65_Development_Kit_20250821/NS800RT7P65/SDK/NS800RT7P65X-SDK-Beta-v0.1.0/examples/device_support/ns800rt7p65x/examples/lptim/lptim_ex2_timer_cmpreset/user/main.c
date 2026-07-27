/**
 * @file       main.c
 * @author     Haven-X
 * @version    v1.0.0
 * @date       2025/05/24
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Haven-X|2025/05/24|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S             (1000UL)
#define LPTIM_COMPARE_VAL    (31250UL - 1UL)

/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void LPTIM_init (void);
static void LPTIM_handler (void);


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
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();
    /* Initialize LPTIM */
    LPTIM_init();

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(LPTIM_IRQn, &LPTIM_handler);
    /* Enable the LPTIM interrupt signals. Enable global interrupts.*/
    Interrupt_enable(LPTIM_IRQn);

    /* Debug information printing */
    printf("\r\nLPTIM example 2 timer mode, Reset LPTIM CNT when comparing matches!\r\n");

    /* Enable LPTIM */
    LPTIM_enableCounter(LPTIM);

    /* Loop indefinitely */
    while (1)
    {
        ;
    }

}

/**
  * @brief   Initialize LPTIM function
  */
static void LPTIM_init (void)
{
    /* Config LPTIM: clock source = pclk, perscaler = div32, counter mode = cmpreset */
    /* Freq = 50000000(pclk5) / 32 / 31250, Period = 20ms */
    LPTIM_configTimeBase(LPTIM, LPTIM_CLOCKSOURCE_PCLK, LPTIM_PRESCALER_DIV32, LPTIM_COUNTERMODE_CMPRESET);

    /* Config compare value */
    LPTIM_setCompareValue(LPTIM, LPTIM_COMPARE_VAL);

    /* Enable LPTIM interrupt */
    LPTIM_clearFlag(LPTIM);
    LPTIM_enableInterrupt(LPTIM);
}

/**
  * @brief   LPTIM interrupt service function
  */
static void LPTIM_handler (void)
{
    LPTIM_clearFlag(LPTIM);
    GPIO_togglePin(BOARD_LED1_PIN);
    GPIO_togglePin(BOARD_LED2_PIN);

    __DSB();
}
