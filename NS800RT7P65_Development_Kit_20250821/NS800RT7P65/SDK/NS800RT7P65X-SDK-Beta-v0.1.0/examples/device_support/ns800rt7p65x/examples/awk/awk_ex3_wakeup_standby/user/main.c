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
#define DELAY_1S                 (1000UL)
#define AWK_WKUP_STANDBY_MASK    (PWR_SR1_SDBYF_M | PWR_SR1_AWKWKF_M)


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void AWK_init (void);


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

    /* Debug information printing */
    printf("\r\nAWK example 3 Wakeup Standby Mode!\r\n");

    /* Check whether the standby mode is awakened by AWK */
    if ((PWR_getStatusReg1(PWR) & AWK_WKUP_STANDBY_MASK) == AWK_WKUP_STANDBY_MASK)
    {
        /* Clear awk flag */
        PWR_setStatusClr(PWR, PWR_SCR_CSDYF_M | PWR_SCR_CAWKWKF_M);
        printf ("The standby wakeup by AWK!\r\n");

        /* Toggle LED1 Fast */
        for (__IO uint32_t i = 0; i < 10UL; i++)
        {
            GPIO_clearPin(BOARD_LED1_PIN);
            Delay_ms(20);
            GPIO_setPin(BOARD_LED1_PIN);
            Delay_ms(20);
        }
    }

    /* Initialize AWK */
    AWK_init();

    /* Config PWR */
    PWR_enableSystemLowPower(PWR);                                     /* enable system lpmode mode */
    PWR_setCPU1DeepSleepMode(PWR, PWR_CPUn_DSLP_INTO_STANDBY_MODE);    /* lpmode select source = cpu1 into standby */
    PWR_setCtrlReg3(PWR, PWR_CR3_AWKWKE_M);                            /* lpmode wakeup source = awk */

    /* Config CORE SCB */
    SCB->SCR = SCB_SCR_SLEEPDEEP_Msk;

    /* Loop indefinitely */
    while (1)
    {
        /* Toggle led */
        for (__IO uint32_t i = 0; i < 3UL; i++)
        {
            GPIO_setPin(BOARD_LED2_PIN);
            Delay_ms(500);
            GPIO_clearPin(BOARD_LED2_PIN);
            Delay_ms(500);
        }

        printf("Into standby mode!\r\n");
        board_wait_putchar_done();

        /* Enter standby mode by executing __WFI() instruction. */
        __WFI();

        /* Will not proceed to this point */
        printf("The program will not proceed to this point.!\r\n");
    }

}

/**
  * @brief   Initialize AWK function
  */
static void AWK_init (void)
{
    /* Enable LIRC */
    while (RCC_enableLircOscillator() == 1U);

    /* Config AWK: clock source = LIRC, prescaler = 1024, arr = 250 - 1,
       Wakeup period = 128KHz / 1024 / 250 = 0.5Hz = 2s */
    AWK_configModule(AWK, AWK_CLOCKSOURCE_LIRC, AWK_PRESCALER_DIV1024, 250 - 1);

    /* Set Awk starts counting when CPU1 enters low power mode. */
    AWK_setLowPowerCounter(AWK, AWK_LPCNTSEL_CPU1_ONLY);
}
