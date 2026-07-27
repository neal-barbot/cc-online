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
#define LPTIM_COMPARE_VAL    (1000UL - 1UL)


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
    printf("\r\nLPTIM example 8 pcnt mode, wakeup stop!\r\n");

    Delay_ms(1000);

    /* Enable LPTIM */
    LPTIM_enableCounter(LPTIM);

    /* Config PWR */
    PWR_enableSystemLowPower(PWR);

    /* Config CORE SCB */
    SCB->SCR = SCB_SCR_SLEEPDEEP_Msk;

    /* Please Use NSSinePad - - Dallas_EVAL_V1.0 Board.
       Please Input 1KHz to GPIO_33(LPTIM_IN), wake up every 1 second. */

    /* Turn off LED4 before entering stop mode,
       Light up LED4 when waking up and entering the interrupt */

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

        printf("Wakeup stop mode by LPTIM!\r\n");

        /* Flashing LED2 */
        for (__IO uint32_t i = 0; i < 6U; i++)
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
    /* LPTIM_ALT(GPIO_33) */
    GPIO_setPinConfig(GPIO_33_LPTIM_IN);
    GPIO_setAnalogMode(GPIO_33, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_33, GPIO_PIN_TYPE_STD);
    GPIO_setDriveLevel(GPIO_33, GPIO_DRV_LOW);
    GPIO_setQualificationMode(GPIO_33, GPIO_QUAL_ASYNC);
    GPIO_setPin(GPIO_33);
    GPIO_setDirectionMode(GPIO_33, GPIO_DIR_MODE_IN);

    /* Enable LIRC */
    while (RCC_enableLircOscillator() == 1U);

    /* Config LPTIM(pcnt mode): pcnt source = GPIO, pcnt pol = high, counter mode = cmp reset */
    LPTIM_configPcntBase(LPTIM, LPTIM_PULSESOURCE_GPIOALT, LPTIM_PULSEPOLARITY_HIGH, LPTIM_COUNTERMODE_CMPRESET);

    /* Config LPTIM(pcnt mode) Filter: filter source = lirc, filter status = 2clk = 2/128K = 15.6uS */
    LPTIM_configPcntFilter(LPTIM, LPTIM_CLOCKSOURCE_LIRC, LPTIM_PCNTFILTER_CLK2);

    /* Config compare value */
    LPTIM_setCompareValue(LPTIM, LPTIM_COMPARE_VAL);

    /* Enable LPTIM interrupt */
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
