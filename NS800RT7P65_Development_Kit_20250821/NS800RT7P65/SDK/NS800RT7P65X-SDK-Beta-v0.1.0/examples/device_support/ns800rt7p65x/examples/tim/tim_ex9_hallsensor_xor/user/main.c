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
TIM_TypeDef *htim = TIM2;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void GPIO_init(void);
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
    /* Initialize GPIO */
    GPIO_init();
    /* Initialize TIM */
    TIM_init(htim);

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(TIM2_IRQn, &TIM_handler);
    /* Enable the TIM interrupt signals. Enable global interrupts.*/
    Interrupt_enable(TIM2_IRQn);

    /* Debug information printing */
    printf("TIM ex9 hallsensor xor input!\n");

    /* Enable timer */
    TIM_enableCounter(htim);
    /* Main out enable */
    TIM_enableMainOutput(htim);

    /* Please connect GPIO45 to TIM2_CH1_GPIO50,
       Please connect GPIO44 to TIM2_CH2_GPIO52,
       Please connect GPIO43 to TIM2_CH3_GPIO56,
       Please use an oscilloscope or a logic analyzer to observe the waveforms at the input
       terminals of the Hall sensor interfaces (TIM2_CH1_GPIO50/TIM2_CH2_GPIO52/TIM2_CH3_GPIO56),
       and please check the Commutation signal output by TIM2_CH4_GPIO54.
    */

    /* Loop indefinitely */
    while (1)
    {
        GPIO_setPin(GPIO_45);
        Delay_ms(100);
        __NOP();
        GPIO_setPin(GPIO_44);
        Delay_ms(100);
        __NOP();
        GPIO_setPin(GPIO_43);
        Delay_ms(100);
        __NOP();

        GPIO_clearPin(GPIO_45);
        Delay_ms(100);
        __NOP();
        GPIO_clearPin(GPIO_44);
        Delay_ms(100);
        __NOP();
        GPIO_clearPin(GPIO_43);
        Delay_ms(100);
        __NOP();
    }

}

/**
  * @brief   Initialize GPIO function
  */
static void GPIO_init(void)
{
    /* Set output pin (GPIO45/44/43) */
    GPIO_setPinConfig(GPIO_45_GPIO45);
    GPIO_clearPortPins(GPIO_45);
    GPIO_setDirectionMode(GPIO_45, GPIO_DIR_MODE_OUT);
    GPIO_setAnalogMode(GPIO_45, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_44_GPIO44);
    GPIO_clearPortPins(GPIO_44);
    GPIO_setDirectionMode(GPIO_44, GPIO_DIR_MODE_OUT);
    GPIO_setAnalogMode(GPIO_44, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_43_GPIO43);
    GPIO_clearPortPins(GPIO_43);
    GPIO_setDirectionMode(GPIO_43, GPIO_DIR_MODE_OUT);
    GPIO_setAnalogMode(GPIO_43, GPIO_ANALOG_DISABLED);
}

/**
  * @brief   Initialize TIM function
  */
static void TIM_init (TIM_TypeDef *tim)
{
    __IO uint32_t tmpConfig = 0;

    /* Set TIM XOR INPUT PINMUX */
    GPIO_setPinConfig(GPIO_50_TIM2_CH1);
    GPIO_setAnalogMode(GPIO_50, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_52_TIM2_CH2);
    GPIO_setAnalogMode(GPIO_52, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_56_TIM2_CH3);
    GPIO_setAnalogMode(GPIO_56, GPIO_ANALOG_DISABLED);

    /* Set TIM XOR OUTPUT PINMUX */
    GPIO_setPinConfig(GPIO_54_TIM2_CH4);
    GPIO_clearPortPins(GPIO_54);
    GPIO_setDirectionMode(GPIO_54, GPIO_DIR_MODE_OUT);
    GPIO_setAnalogMode(GPIO_54, GPIO_ANALOG_DISABLED);

    TIM_configTimeBase(tim,
                       20000 - 1,      /* psc = 20000, T = 1/f = 100us */
                       0xFFFF,         /* arr = 0xFFFF */
                       tmpConfig);     /* configurable combination */

    /* Config HallSensor Interface */
    TIM_configHallSensor(tim,
                         TIM_IC_PSC_DIV1,        /* config ICx prescaler is DIV1 */
                         TIM_IC_FILTER_FDIV1,    /* config ICx filter source is fDTS/1 */
                         100);                   /* ch4 commutation delay = 100us * 10 = 10ms */

    /* Enable TIM CC1 Interrupt */
    TIM_clearFlags(tim, TIM_IT_CC1);
    TIM_enableInterruptSource(tim, TIM_IT_CC1);
}

/**
  * @brief   TIM interrupt service function
  */
static void TIM_handler (void)
{
    __IO uint32_t itSource = TIM_getInterruptSource(htim, TIM_IT_CC1);
    __IO uint32_t itFlags  = TIM_getFlags(htim, TIM_FLAG_CC1 | TIM_FLAG_CC1OF);
    if (itSource == TIM_IT_CC1)
    {
        if (itFlags == TIM_FLAG_CC1)
        {
            TIM_clearFlags(htim, TIM_FLAG_CC1);
            GPIO_togglePin(BOARD_LED1_PIN);
        }
        if (itFlags == TIM_FLAG_CC1OF)
        {
            TIM_clearFlags(htim, TIM_FLAG_CC1OF);
        }
    }
    __DSB();
}
