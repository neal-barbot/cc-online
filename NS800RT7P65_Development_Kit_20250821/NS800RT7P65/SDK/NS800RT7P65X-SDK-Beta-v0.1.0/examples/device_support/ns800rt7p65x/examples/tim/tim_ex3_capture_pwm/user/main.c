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
static volatile double freq = 0.0;
static volatile double duty = 0.0;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void TIM_init (TIM_TypeDef *tim);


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

    /* Debug information printing */
    printf("TIM ex3 capture pwm!\n");

    /* Enable timer */
    TIM_enableCounter(hTim);

    /* Please input a PWM signal with a frequency of 1~100KHz into GPIO_76_TIM1_CH2(GPIO76). */

    /* Loop indefinitely */
    while (1)
    {
        Delay_ms(100);
        __IO uint32_t ccr1 = TIM_getInputCaptureCh1(hTim) + 1;
        __IO uint32_t ccr2 = TIM_getInputCaptureCh2(hTim) + 1;
        freq = 1.0f * 10000000 / ccr2;
        duty = 100.0f * ccr1 / ccr2;
        printf("The Input PWM Freq = %.1lfHz, Duty = %2.1f%%\r\n", freq, duty);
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
                       20 - 1,        /* psc = 20 - 1, CK_CLK = 200000000 / 20 = 10MHz */
                       0xFFFF,        /* arr = 0xFFFF */
                       tmpConfig);    /* configurable combination */

    /* Config input channel 1 */
    tmpConfig = (uint32_t)TIM_IC_ACTIVE_INDIRECTTI |    /* config ICx active source is TI2 */
                (uint32_t)TIM_IC_POLARITY_FALLING |     /* config polarity is falling edge */
                (uint32_t)TIM_IC_FILTER_FDIV1_N8 |      /* config ICx filter source is fDTS/1，N=8 */
                (uint32_t)TIM_IC_PSC_DIV1;              /* config ICx prescaler is DIV1 */
    TIM_configInputChannel(tim,
                           TIM_CHANNEL_CH1,    /* config input channel 1 */
                           tmpConfig);         /* configurable combination */

    /* config input channel 2 */
    tmpConfig = (uint32_t)TIM_IC_ACTIVE_DIRECTTI |     /* config ICx active source is TI2 */
                (uint32_t)TIM_IC_POLARITY_RISING |     /* config polarity is rise edge */
                (uint32_t)TIM_IC_FILTER_FDIV1_N8 |     /* config ICx filter source is fDTS/1，N=8 */
                (uint32_t)TIM_IC_PSC_DIV1;             /* config ICx prescaler is DIV1 */
    TIM_configInputChannel(tim,
                           TIM_CHANNEL_CH2,    /* config input channel 2 */
                           tmpConfig);         /* configurable combination */

    /* Filtered Timer Input 2 (TI2FP2) is used as trigger input */
    TIM_setTriggerInput(tim, TIM_TS_TI2FP2);

    /* Rising edge of the selected trigger input (TRGI) reinitializes the counter */
    TIM_setSlaveMode(tim, TIM_SLAVEMODE_RESET);
}
