/**
 * @file       main.c
 * @author     Haven-X
 * @version    v1.0.0
 * @date       2025/05/26
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Haven-X|2025/05/26|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)


/*******************************************************************************
 * Variables
 ******************************************************************************/
TIM_TypeDef *hTim = TIM1;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void TIM_init (TIM_TypeDef *tim);
static void TIM_IRQHandler (void);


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
    /* Initialize TIM */
    TIM_init(hTim);

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(TIM1_IRQn, &TIM_IRQHandler);
    /* Enable the TIM interrupt signals. Enable global interrupts.*/
    Interrupt_enable(TIM1_IRQn);

    /* Debug information printing */
    printf("TIM ex1 base timer mode!\n");

    /* Enable timer */
    TIM_enableCounter(hTim);

    /* Loop indefinitely */
    while (1)
    {
        ;
    }

}

/**
  * @brief   Initialize TIM function
  */
static void TIM_init (TIM_TypeDef *tim)
{
    __IO uint32_t tmpConfig;

    /* Config timer base uint */
    tmpConfig = (uint32_t)TIM_PWMMODE_ONEPOINT |            /* PWM Mode Select 1-Point */
                (uint32_t)TIM_CLOCKDIVISION_DIV1 |          /* tDTS=tCK_INT */
                (uint32_t)TIM_AUTORELOADPRELOAD_ENABLE |    /* Auto-reload preload enable */
                (uint32_t)TIM_COUNTERMODE_UP |              /* Counter used as upcounter */
                (uint32_t)TIM_ONEPULSEMODE_REPETITIVE;      /* Counter stops counting at the next update event */

    TIM_configTimeBase (tim,
                        20000 - 1,     /* psc = 20000, CK_CLK = 200000000Hz / 20000 = 10000Hz */
                        10000 - 1,     /* arr = 10000, Period = 10000 / 10000 = 1Hz */
                        tmpConfig);    /* configurable combination */

    /* Enable TIM Update Interrupt */
    TIM_clearFlags(tim, TIM_FLAG_UPDATE);
    TIM_enableInterruptSource(tim, TIM_IT_UPDATE);
}

/**
  * @brief   TIM interrupt service function
  */
static void TIM_IRQHandler (void)
{
    if (TIM_getInterruptSource(hTim, TIM_IT_UPDATE) & TIM_getFlags(hTim, TIM_FLAG_UPDATE))
    {
        TIM_clearFlags(hTim, TIM_FLAG_UPDATE);
        GPIO_togglePin(BOARD_LED1_PIN);
        GPIO_togglePin(BOARD_LED2_PIN);
    }

    __DSB();
}
