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
    printf("TIM ex2 capture mode!\n");

    /* Enable timer */
    TIM_enableCounter(hTim);

    /* Please connect LED5(GPIO22) to TIM_CH2_GPIO76(PC12) ,
       The rising edge of LED5 will trigger TIM_CH2_GPIO76 to generate an input capture.
       You will observe that LED4/LED3 (toggled within the input capture interrupt) and the
       external trigger signal LED5 toggle synchronously.
       */

    /* Loop indefinitely */
    while (1)
    {
        GPIO_setPin(BOARD_LED2_PIN);
        Delay_ms(100);
        __NOP();

        GPIO_clearPin(BOARD_LED2_PIN);
        Delay_ms(100);
        __NOP();
    }

}

/**
  * @brief   Initialize TIM function
  */
static void TIM_init (TIM_TypeDef *tim)
{
    __IO uint32_t tmpConfig;

    /* TIM_CH2 PinMux Init */
    GPIO_setPinConfig(GPIO_76_TIM1_CH2);
    GPIO_setAnalogMode(GPIO_76, GPIO_ANALOG_DISABLED);

    /* Config timer base uint */
    tmpConfig = TIM_COUNTERMODE_UP;    /* config counter direction is up */

    TIM_configTimeBase(tim,
                       20000 - 1,     /* psc = 20000, CK_CLK = 200000000Hz / 20000 = 10000Hz */
                       10000 - 1,     /* arr = 10000, Period = 10000 / 10000 = 1Hz */
                       tmpConfig);    /* configurable combination */

    /* Config input channel 2 */
    tmpConfig = (uint32_t)TIM_IC_ACTIVE_DIRECTTI  |    /* config ICx active source is TI1 */
                (uint32_t)TIM_IC_POLARITY_RISING  |    /* config polarity is rise edge */
                (uint32_t)TIM_IC_FILTER_FDIV32_N8 |    /* config ICx filter source is fDTS/32, N=8 */
                (uint32_t)TIM_IC_PSC_DIV1;             /* config ICx prescaler is DIV1 */

    TIM_configInputChannel(tim,
                           TIM_CHANNEL_CH2,    /* config input channel 2 */
                           tmpConfig);         /* configurable combination */

    /* Enable TIM CC2 Interrupt */
    TIM_clearFlags(tim, TIM_FLAG_CC2);
    TIM_enableInterruptSource(tim, TIM_IT_CC2);

}

/**
  * @brief   TIM interrupt service function
  */
static void TIM_IRQHandler (void)
{
    __IO uint32_t itSource = TIM_getInterruptSource(hTim, TIM_IT_CC2);
    __IO uint32_t itFlags  = TIM_getFlags(hTim, TIM_FLAG_CC2 | TIM_FLAG_CC2OF);

    if (itSource & TIM_IT_CC2)
    {
        if (itFlags & TIM_FLAG_CC2)
        {
            TIM_clearFlags(hTim, TIM_FLAG_CC2);
            GPIO_togglePin(BOARD_LED1_PIN);
        }
        if (itFlags & TIM_FLAG_CC2OF)
        {
            TIM_clearFlags(hTim, TIM_FLAG_CC2OF);
        }
    }

    __DSB();
}
