/**
 * @file       main.c
 * @author     Haven-X
 * @version    v1.0.0
 * @date       2025/05/23
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Haven-X|2025/05/23|create this file.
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


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void AWK_init (void);
static void AWK_handler (void);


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
    /* Initialize AWK */
    AWK_init();

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(AWK_IRQn, &AWK_handler);
    /* Enable the AWK interrupt signals. Enable global interrupts.*/
    Interrupt_enable(AWK_IRQn);

    /* Debug information printing */
    printf("\r\nAWK example 1 Wakeup Sleep Mode!\r\n");

    Delay_ms(1000);

    /* Config CORE SCB */
    SCB->SCR = 0U;

    /* Turn off LED1 before entering sleep mode,
       Light up LED1 when waking up and entering the interrupt */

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

        printf("Wakeup sleep mode by AWK!\r\n");

        /* Restore the systick. and flashing LED2 */
        SET_BIT(SysTick->CTRL, SysTick_CTRL_ENABLE_Msk);
        for (__IO uint32_t i = 0; i < 10; i++)
        {
            GPIO_togglePin(BOARD_LED2_PIN);
            Delay_ms(100);
        }
    }

}

/**
  * @brief   Initialize AWK function
  */
static void AWK_init (void)
{
    /* Enable MIRC */
    RCC_enableMirc1Oscillator();

    /* Config AWK: clock source = MIRC1, prescaler = 32768, arr = 153 - 1,
       Wakeup period = 10MHz / 32768 / 153 = 1.99Hz ≈ 0.5S*/
    AWK_configModule(AWK, AWK_CLOCKSOURCE_MIRC1, AWK_PRESCALER_DIV32768, 153 - 1);

    /* Set Awk starts counting when CPU1 enters low power mode. */
    AWK_setLowPowerCounter(AWK, AWK_LPCNTSEL_CPU1_ONLY);
}

/**
  * @brief   AWK interrupt service function
  */
static void AWK_handler (void)
{
    AWK_clearFlag(AWK);

    /* Light up LED1 */
    GPIO_setPin(BOARD_LED1_PIN);

    __DSB();
}

