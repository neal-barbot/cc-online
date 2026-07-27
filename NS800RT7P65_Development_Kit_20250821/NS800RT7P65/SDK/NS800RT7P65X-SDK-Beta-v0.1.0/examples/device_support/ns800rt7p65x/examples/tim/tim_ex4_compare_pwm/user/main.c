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
static void TIM_handler (void);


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
    Interrupt_register(TIM1_IRQn, &TIM_handler);
    /* Enable the TIM interrupt signals. Enable global interrupts.*/
    Interrupt_enable(TIM1_IRQn);

    /* Debug information printing */
    printf("TIM ex4 compare out 7ch pwm!\n");

    /* Enable timer */
    TIM_enableCounter(hTim);
    /* Enable main output */
    TIM_enableMainOutput(hTim);

    /* Please Use NSSinePad - DALLAS_EVAL_V1.0 Board. */
    /* Output 3 pairs of complementary PWM + 1 independent PWM */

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

    /* TIM_CHx PinMux Init */
    GPIO_setPinConfig(GPIO_74_TIM1_CH1);
    GPIO_setAnalogMode(GPIO_74, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_75_TIM1_CH1N);
    GPIO_setAnalogMode(GPIO_75, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_76_TIM1_CH2);
    GPIO_setAnalogMode(GPIO_76, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_77_TIM1_CH2N);
    GPIO_setAnalogMode(GPIO_77, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_78_TIM1_CH3);
    GPIO_setAnalogMode(GPIO_78, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_79_TIM1_CH3N);
    GPIO_setAnalogMode(GPIO_79, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_80_TIM1_CH4);
    GPIO_setAnalogMode(GPIO_80, GPIO_ANALOG_DISABLED);

    /* Config timer base uint */
    tmpConfig = (uint32_t)TIM_PWMMODE_ONEPOINT |              /* PWM Mode Select 1-Point */
                (uint32_t)TIM_CLOCKDIVISION_DIV1 |            /* tDTS=tCK_INT */
                (uint32_t)TIM_AUTORELOADPRELOAD_ENABLE |      /* Auto-reload preload enable */
                (uint32_t)TIM_COUNTERMODE_CENTER_UP_DOWN |    /* The counter counts up and down alternatively */
                (uint32_t)TIM_ONEPULSEMODE_REPETITIVE;        /* Counter stops counting at the next update event */

    TIM_configTimeBase (tim,
                        20 - 1,        /* psc = 20, CK_CLK = 200000000Hz / 20 = 10MHz */
                        10000 - 1,     /* arr = 10000, Period = 10MHz / 10000 = 1KHz */
                        tmpConfig);    /* configurable combination */

    /* config output channel 1/2/3/4 */
    tmpConfig = (uint32_t)TIM_OCMODE_PWM2 |                       /* config CHx as pwm2 mode */
                (uint32_t)TIM_OC_IDLESTATE_CHP_LOW_CHN_LOW |      /* config CHxP Idle state as low, CHxN Idle state as Low */
                (uint32_t)TIM_OC_POLARITY_CHP_HIGH_CHN_HIGH |     /* config CHxP polarity as high,  CHxN Idle state as high */
                (uint32_t)TIM_OC_ACTIVE_CHP_ENABLE_CHN_ENABLE;    /* config CHxP output as enable,  CHxN output as enable */

    TIM_configOutputChannel (tim,
                             TIM_CHANNEL_CH1,             /* config output channel 1 */
                             (0 << 16UL) | 1000UL,        /* compareA = 1000, compareB = 0 (1-point mode does not affect) */
                             tmpConfig);                  /* configurable combination */
    TIM_configOutputChannel (tim,
                             TIM_CHANNEL_CH2,             /* config output channel 2 */
                             (0 << 16UL) | 2000UL,        /* compareA = 2000, compareB = 0 (1-point mode does not affect) */
                             tmpConfig);                  /* configurable combination */
    TIM_configOutputChannel (tim,
                             TIM_CHANNEL_CH3,             /* config output channel 3 */
                             (0 << 16UL) | 3000UL,        /* compareA = 3000, compareB = 0 (1-point mode does not affect) */
                             tmpConfig);                  /* configurable combination */
    TIM_configOutputChannel (tim,
                             TIM_CHANNEL_CH4,             /* config output channel 4 */
                             (0 << 16UL) | 4000UL,        /* compareA = 4000, compareB = 0 (1-point mode does not affect) */
                             tmpConfig);                  /* configurable combination */

    /* Enable TIM CC1/2/3/4 Interrupt */
    TIM_clearFlags(tim, TIM_FLAG_CC1 | TIM_FLAG_CC2 | TIM_FLAG_CC3 | TIM_FLAG_CC4);
    TIM_enableInterruptSource(tim, TIM_IT_CC1 | TIM_IT_CC2 | TIM_IT_CC3 | TIM_IT_CC4);
}

static void TIM_handler (void)
{
    __IO uint32_t itSource = TIM_getInterruptSource(hTim, TIM_IT_CC1 | TIM_IT_CC2 | TIM_IT_CC3 | TIM_IT_CC4);
    __IO uint32_t itFlags  = TIM_getFlags(hTim, TIM_FLAG_CC1   | TIM_FLAG_CC2   | TIM_FLAG_CC3   | TIM_FLAG_CC4
                                              | TIM_FLAG_CC1OF | TIM_FLAG_CC2OF | TIM_FLAG_CC3OF | TIM_FLAG_CC4OF);

    if (itSource & TIM_IT_CC1)
    {
        if (itFlags & TIM_FLAG_CC1)
        {
            TIM_clearFlags(hTim, TIM_FLAG_CC1);
            GPIO_togglePin(BOARD_LED1_PIN);
        }
        if (itFlags & TIM_FLAG_CC1OF)
        {
            TIM_clearFlags(hTim, TIM_FLAG_CC1OF);
        }
    }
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
    if (itSource & TIM_IT_CC3)
    {
        if (itFlags & TIM_FLAG_CC3)
        {
            TIM_clearFlags(hTim, TIM_FLAG_CC3);
            GPIO_togglePin(BOARD_LED1_PIN);
        }
        if (itFlags & TIM_FLAG_CC3OF)
        {
            TIM_clearFlags(hTim, TIM_FLAG_CC3OF);
        }
    }
    if (itSource & TIM_IT_CC4)
    {
        if (itFlags & TIM_FLAG_CC4)
        {
            TIM_clearFlags(hTim, TIM_FLAG_CC4);
            GPIO_togglePin(BOARD_LED1_PIN);
        }
        if (itFlags & TIM_FLAG_CC4OF)
        {
            TIM_clearFlags(hTim, TIM_FLAG_CC4OF);
        }
    }

    __DSB();
}
