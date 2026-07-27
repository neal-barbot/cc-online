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
#define LPTIM_COMPARE_VAL    (763UL - 1UL)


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
    printf("\r\nLPTIM example 3 timer mode, wakeup sleep!\r\n");

    /* Enable LPTIM */
    LPTIM_enableCounter(LPTIM);

    /* Config CORE SCB */
    SCB->SCR = 0U;

    /* Loop indefinitely */
    while (1)
    {
        printf("Into sleep mode!\r\n");
        board_wait_putchar_done();

        /* Disable systick, Otherwise, it will wakeup the MCU. */
        CLEAR_BIT(SysTick->CTRL, SysTick_CTRL_ENABLE_Msk);

        /* Turn off LED1 */
        GPIO_clearPin(BOARD_LED1_PIN);

        /* Enter sleep mode by executing __WFI() instruction. */
        __WFI();

        printf("Wakeup sleep mode by LPTIM!\r\n");

        /* Restore the systick. and flashing LED2 */
        SET_BIT(SysTick->CTRL, SysTick_CTRL_ENABLE_Msk);
        for (__IO uint32_t i = 0; i < 10U; i++)
        {
            GPIO_togglePin(BOARD_LED2_PIN);
            Delay_ms(100);
        }
    }

}

/**
  * @brief   Initialize LPTIM function
  */
static void LPTIM_init (void)
{
    /* Config LPTIM: clock source = pclk, perscaler = div65536, counter mode = cmpreset */
    /* Freq = 50000000Hz / 65536 / 763 ≈ 1Hz , Period ≈ 1s */
    LPTIM_configTimeBase(LPTIM, LPTIM_CLOCKSOURCE_PCLK, LPTIM_PRESCALER_DIV65536, LPTIM_COUNTERMODE_CMPRESET);

    /* Config compare value */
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
    LPTIM_clearFlag(LPTIM);

    /* Light up LED1 */
    GPIO_setPin(BOARD_LED1_PIN);

    __DSB();
}
