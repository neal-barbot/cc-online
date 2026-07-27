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
TIM_TypeDef *htim = TIM1;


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
    TIM_init(htim);

    /* Debug information printing */
    printf("TIM ex6 etr pin counter(mode1)!\n");

    /* Enable timer */
    TIM_enableCounter(htim);
    /* Enable main output */
    TIM_enableMainOutput(htim);

    /* Please Inputting the clock to TIM1_ETR (GPIO82) pin will output PWM at TIM1_CH2 (GPIO76) pin.
       The Freq(PWM) = Freq(ETR Input) / 10. */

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

    /* Set TIM1_ETR(GPIO82) input pinmux */
    GPIO_setPinConfig(GPIO_82_TIM1_ETR);
    GPIO_setDirectionMode(GPIO_82, GPIO_DIR_MODE_IN);
    GPIO_setAnalogMode(GPIO_82, GPIO_ANALOG_DISABLED);

    /* Set TIM_CH2(GPIO76) output pinmux */
    GPIO_setPinConfig(GPIO_76_TIM1_CH2);
    GPIO_setAnalogMode(GPIO_76, GPIO_ANALOG_DISABLED);

    /* Config timer base uint */
    tmpConfig = (uint32_t)TIM_COUNTERMODE_UP |
                (uint32_t)TIM_CLOCKDIVISION_DIV1 |
                (uint32_t)TIM_AUTORELOADPRELOAD_DISABLE;
    TIM_configTimeBase(tim,
                       1 - 1,         /* psc = 1 */
                       10 - 1,        /* arr = 10 */
                       tmpConfig);    /* configurable combination */

    /* Config ETR channel */
    TIM_configEtr(tim,
                  TIM_ETR_POLARITY_NONINVERTED,
                  TIM_ETR_PRESCALER_DIV1,
                  TIM_ETR_FILTER_FDIV1_N8);

    /* Config trigger source = external Trigger (ETRF) */
    TIM_setTriggerInput(tim, TIM_TS_ETRF);

    /* Config slave mode = External Clock Mode 1 */
    TIM_setSlaveMode(tim, TIM_SLAVEMODE_EXTCLKMODE1);

    /* Config output channel 2 */
    tmpConfig = (uint32_t)TIM_OCMODE_PWM2 |                       /* config CHx as pwm2 mode */
                (uint32_t)TIM_OC_IDLESTATE_CHP_LOW_CHN_LOW |      /* config CHxP Idle state as low, CHxN Idle state as Low */
                (uint32_t)TIM_OC_POLARITY_CHP_HIGH_CHN_HIGH |     /* config CHxP polarity as high,  CHxN Idle state as high */
                (uint32_t)TIM_OC_ACTIVE_CHP_ENABLE_CHN_ENABLE;    /* config CHxP output as enable,  CHxN output as enable */
    TIM_configOutputChannel(tim,
                            TIM_CHANNEL_CH2,            /* config output channel 2 */
                            (0 << 16UL) | 3,            /* compareA = 3, compareB = 0 (1-point mode does not affect) */
                            tmpConfig);                 /* configurable combination */

}
