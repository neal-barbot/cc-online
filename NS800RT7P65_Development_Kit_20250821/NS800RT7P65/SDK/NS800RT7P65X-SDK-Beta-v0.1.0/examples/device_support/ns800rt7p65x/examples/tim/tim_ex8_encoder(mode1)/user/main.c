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
    Interrupt_register(TIM1_IRQn, &TIM_handler);
    /* Enable the TIM interrupt signals. Enable global interrupts.*/
    Interrupt_enable(TIM1_IRQn);

    /* Debug information printing */
    printf("TIM ex8 encoder mode1!\n");
    printf("Based on the level of TI1PF1, the counter counts at the edge of TI2FP2.\n");

    /* Enable timer */
    TIM_enableCounter(htim);

    /* Please connect GPIO45 to TIM1_CH1_GPIO74(PC10),
       Please connect GPIO44 to TIM1_CH2_GPIO76(PC12),
       */

    /* Loop indefinitely */
    while (1)
    {
        printf("Counter Up\r\n");
        for (__IO uint8_t i = 0; i < 4; i++)    /* up count 8 times */
        {
            GPIO_setPin(GPIO_45);
            Delay_ms(100);
            printf("CH1 Input 1, Cnt = %d\r\n", htim->CNT.WORDVAL);
            GPIO_setPin(GPIO_44);
            Delay_ms(100);
            printf("CH2 Input 1, Cnt = %d\r\n", htim->CNT.WORDVAL);

            GPIO_clearPin(GPIO_45);
            Delay_ms(100);
            printf("CH1 Input 0, Cnt = %d\r\n", htim->CNT.WORDVAL);
            GPIO_clearPin(GPIO_44);
            Delay_ms(100);
            printf("CH2 Input 0, Cnt = %d\r\n", htim->CNT.WORDVAL);
        }
        Delay_ms(100);
        __NOP();

        printf("Counter Down\r\n");
        for (__IO uint8_t i = 0; i < 4; i++)    /* down count 8 times */
        {
            GPIO_setPin(GPIO_44);
            Delay_ms(100);
            printf("CH2 Input 1, Cnt = %d\r\n", htim->CNT.WORDVAL);
            GPIO_setPin(GPIO_45);
            Delay_ms(100);
            printf("CH1 Input 1, Cnt = %d\r\n", htim->CNT.WORDVAL);

            GPIO_clearPin(GPIO_44);
            Delay_ms(100);
            printf("CH2 Input 0, Cnt = %d\r\n", htim->CNT.WORDVAL);
            GPIO_clearPin(GPIO_45);
            Delay_ms(100);
            printf("CH1 Input 0, Cnt = %d\r\n", htim->CNT.WORDVAL);
        }
        Delay_ms(100);
        __NOP();
    }

}

/**
  * @brief   Initialize GPIO function
  */
static void GPIO_init(void)
{
    /* Set output pin (GPIO45/44) */
    GPIO_setPinConfig(GPIO_45_GPIO45);
    GPIO_clearPortPins(GPIO_45);
    GPIO_setDirectionMode(GPIO_45, GPIO_DIR_MODE_OUT);
    GPIO_setAnalogMode(GPIO_45, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_44_GPIO44);
    GPIO_clearPortPins(GPIO_44);
    GPIO_setDirectionMode(GPIO_44, GPIO_DIR_MODE_OUT);
    GPIO_setAnalogMode(GPIO_44, GPIO_ANALOG_DISABLED);
}

/**
  * @brief   Initialize TIM function
  */
static void TIM_init (TIM_TypeDef *tim)
{
    __IO uint32_t tmpConfig;

    /* Set TIM IC PINMUX */
    GPIO_setPinConfig(GPIO_74_TIM1_CH1);
    GPIO_setAnalogMode(GPIO_74, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_76_TIM1_CH2);
    GPIO_setAnalogMode(GPIO_76, GPIO_ANALOG_DISABLED);

    /* Config timer base uint */
    tmpConfig = TIM_COUNTERMODE_UP;    /* config counter direction is up */

    TIM_configTimeBase(tim,
                       1 - 1,          /* psc */
                       0xFFFF,         /* arr = 0xFFFF */
                       tmpConfig);     /* configurable combination */

    /* config input channel 1/2/3/4 */
    tmpConfig = (uint32_t)TIM_IC_ACTIVE_DIRECTTI  |    /* config ICx active source is TI1 */
                (uint32_t)TIM_IC_POLARITY_RISING  |    /* config polarity is rise edge */
                (uint32_t)TIM_IC_FILTER_FDIV32_N8 |    /* config ICx filter source is fDTS/32，N=8 */
                (uint32_t)TIM_IC_PSC_DIV1;             /* config ICx prescaler is DIV1 */

    TIM_configEncoder(tim, TIM_ENCODERMODE_X2_TI1, tmpConfig, tmpConfig);

    /* enable TIM CC1/CC2 Interrupt */
    TIM_clearFlags(tim, TIM_FLAG_CC1 | TIM_FLAG_CC2);
    TIM_enableInterruptSource(tim, TIM_IT_CC1 | TIM_IT_CC2);
}

/**
  * @brief   TIM interrupt service function
  */
static void TIM_handler (void)
{
    __IO uint32_t itSource = TIM_getInterruptSource(htim, TIM_IT_CC1 | TIM_IT_CC2);
    __IO uint32_t itFlags  = TIM_getFlags(htim, TIM_FLAG_CC1 | TIM_FLAG_CC2 | TIM_FLAG_CC1OF | TIM_FLAG_CC2OF);

    if (itSource & TIM_IT_CC1)
    {
        if (itFlags & TIM_FLAG_CC1)
        {
            TIM_clearFlags(htim, TIM_FLAG_CC1);
            GPIO_togglePin(BOARD_LED1_PIN);
        }
        if (itFlags & TIM_FLAG_CC1OF)
        {
            TIM_clearFlags(htim, TIM_FLAG_CC1OF);
        }
    }
    if (itSource & TIM_IT_CC2)
    {
        if (itFlags & TIM_FLAG_CC2)
        {
            TIM_clearFlags(htim, TIM_FLAG_CC2);
            GPIO_togglePin(BOARD_LED2_PIN);
        }
        if (itFlags & TIM_FLAG_CC2OF)
        {
            TIM_clearFlags(htim, TIM_FLAG_CC2OF);
        }
    }

    __DSB();
}
