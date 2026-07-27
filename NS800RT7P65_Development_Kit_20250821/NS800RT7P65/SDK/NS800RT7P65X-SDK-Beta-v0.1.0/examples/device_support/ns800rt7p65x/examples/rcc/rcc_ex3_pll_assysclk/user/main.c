/**
 * @file       main.c
 * @author     bilang.xiong
 * @version    v1.0
 * @date       2025/05/20
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0|bilang.xiong|2025/05/20|create this file.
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
    RCC_configHxtl(HXTL_CONFIG, RCC_HXTL_NORMAL, RCC_FUN_ON);
    RCC_configPll(PLL_CONFIG, PLL_EXT_CONFIG, RCC_FUN_ON);
    RCC_setClock(RCC_SYSCLKSOURCE_PLL);
    RCC_configClockDiv(SYSCLOCK_CFGR_DIV_CONFIG,SYSCLOCK_CFGR2_DIV_CONFIG);
    /* update the system core clock value */
    SystemCoreClockUpdate();
    /* initialize systick(base time) */
    SysTick_Config(SystemCoreClock / SYSTICK_TIME_UNIT);
    /* systick interrupt control */
    Systick_setInterrupt(DISABLE);
#if (DUAL_CORE_ENABLE == 0)
    Device_enableAllPeripheralsInCpu1();
#endif
    Device_enableAllPeripherals();

    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    /* Debug information printing */
    printf("rcc_ex3_pll_assysclk!\r\n");

    CLEAR_BIT(GPIOC->AMSEL.WORDVAL, (0x1 << 9));

    MODIFY_REG(GPIOC->GMUX1.WORDVAL, (0x3 << 18), (0x0) << 18);
    SET_BIT(GPIOC->MUX1.WORDVAL, (0x3) << 18);

    CLEAR_BIT(GPIOC->PE.WORDVAL, 0x1<<9);
    CLEAR_BIT(GPIOC->INV.WORDVAL, 0x1<<9);
    CLEAR_BIT(GPIOC->ODR.WORDVAL, 0x1<<9);

    SET_BIT(GPIOC->DIR.WORDVAL, 0x1<<9);

    RCC_configMco(RCC_MCO1, RCC_MCO_SEL_SYSCLK, RCC_MCO_DIV_200, RCC_FUN_ON);  //Observe GPIO73 as the clock of PLL.
    /* Loop indefinitely */
    while (1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(1000);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(1000);
    }
}
