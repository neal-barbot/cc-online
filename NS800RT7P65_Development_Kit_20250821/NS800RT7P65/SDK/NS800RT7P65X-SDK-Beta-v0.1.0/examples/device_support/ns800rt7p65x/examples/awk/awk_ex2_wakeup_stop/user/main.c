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
    printf("\r\nAWK example 2 Wakeup Stop Mode!\r\n");

    Delay_ms(1000);

    /* Config PWR */
    PWR_enableSystemLowPower(PWR);

    /* Config CORE SCB */
    SCB->SCR = SCB_SCR_SLEEPDEEP_Msk;

    /* Turn off LED1 before entering sleep mode,
       Light up LED1 when waking up and entering the interrupt */

    /* Loop indefinitely */
    while (1)
    {
        printf("Into stop mode!\r\n");
        board_wait_putchar_done();

        /* Turn off LED1 */
        GPIO_clearPin(BOARD_LED1_PIN);

        /* Enter stop mode by executing __WFI() instruction. */
        __WFI();

        /* Resume clock */
        RCC_unlockRccRegister();
        RCC_enableHxtl();
        while (RCC_readHxtlRdyFlag() == 0UL);
        RCC_enablePll();
        while (RCC_readPllLkdtFlag() == 0UL);
        RCC_selectSoftwareClock(RCC_SYSCLKSOURCE_PLL);
        RCC_lockRccRegister();

        printf("Wakeup stop mode by AWK!\r\n");

        /* Flashing LED2 */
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
    /* Enable LIRC */
    while (RCC_enableLircOscillator() == 1U);

    /* Config AWK: clock source = LIRC, prescaler = 256, arr = 250 - 1,
       Wakeup period = 128KHz / 256 / 250 = 2Hz = 500ms */
    AWK_configModule(AWK, AWK_CLOCKSOURCE_LIRC, AWK_PRESCALER_DIV256, 250 - 1);

    /* Set Awk starts counting when CPU1 enters low power mode. */
    AWK_setLowPowerCounter(AWK, AWK_LPCNTSEL_CPU1_ONLY);
}

/**
  * @brief   AWK interrupt service function
  */
static void AWK_handler (void)
{
    AWK_clearFlag(AWK);

    /* Light up LED4 */
    GPIO_setPin(BOARD_LED1_PIN);

    __DSB();
}
