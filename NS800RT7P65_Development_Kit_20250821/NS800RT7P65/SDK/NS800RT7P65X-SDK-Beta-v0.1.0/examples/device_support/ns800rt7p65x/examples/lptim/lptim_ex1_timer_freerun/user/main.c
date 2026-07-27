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
#define LPTIM_COMPARE_VAL    (10000UL - 1UL)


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
    printf("\r\nLPTIM example 1 timer mode free run!\r\n");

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
    /* Config LPTIM: clock source = PCLK, perscaler = div512, counter mode = free */
    /* Freq = 50000000Hz / 512 / 65536, Period = 671.09ms */
    LPTIM_configTimeBase(LPTIM, LPTIM_CLOCKSOURCE_PCLK, LPTIM_PRESCALER_DIV512, LPTIM_COUNTERMODE_FREE);

    /* Config compare value, width = 671.09 * 10000 / 65536 = 102.4ms */
    LPTIM_setCompareValue(LPTIM, LPTIM_COMPARE_VAL);

    /* Enable lptim interrupt */
    LPTIM_clearFlag(LPTIM);
    LPTIM_enableInterrupt(LPTIM);
}

/**
  * @brief   LPTIM interrupt service function
  */
static void LPTIM_handler (void)
{
    /* Clear compare or overflow interrupt */
    LPTIM_clearFlag(LPTIM);

    if (LPTIM_getCounter(LPTIM) > LPTIM_COMPARE_VAL)
    {
        GPIO_setPin(BOARD_LED1_PIN);
        printf("Compare Interrupt\r\n");
    }
    else
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        printf("Overflow Interrupt\r\n");
    }
    __DSB();
}

