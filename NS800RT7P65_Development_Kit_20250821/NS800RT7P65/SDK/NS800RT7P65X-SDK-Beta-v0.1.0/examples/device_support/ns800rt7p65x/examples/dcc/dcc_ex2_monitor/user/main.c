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
 * v1.0.0|bilang.xiong|2025/05/20|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S               (1000UL)
#define START_DATA_CNT         (0x50000UL)
#define CLK_HT_CNT             (0x60000UL)
#define CLK_LT_CNT             (0x30000UL)

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t Fcal = 0UL;
uint32_t Fref = 0UL;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void DCC_init (void);
static void DCC_handler (void);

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

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(DCC1_IRQn, &DCC_handler);
    /* Enable the DCC interrupt signals. Enable global interrupts.*/
    Interrupt_enable(DCC1_IRQn);

    /* Debug information printing */
    printf("dcc monitor example 2 setup start!\n");
    /* Initialize DCC */
    DCC_init();
    /* Loop indefinitely */
    while (1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(500);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(500);
    }

}

/**
  * @brief   DCC config function
  */
static void DCC_init (void)
{
    if(DCC_setClockMonitor(DCC1, DCC_CLK_CPU1_SYSCLK, DCC_CLK_ADC_CLK, DCC_INTERRTUP_MODE, START_DATA_CNT, CLK_HT_CNT, CLK_LT_CNT) == 0x66UL)
    {
        printf("DCC START COUNTING \n");
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(500);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(500);
    }
}

/**
  * @brief   DCC interrupt service function
  */
static void DCC_handler (void)
{

    DCC_clearStatusFlags(DCC1, DCC_ALL_FAULT_STATE);
    printf("DCC INT \n");
    if(DCC1->IFR.BIT.STOP)
    {
        Fcal = DCC_getCalCntValue(DCC1);
        Fref = DCC_getRefCntValue(DCC1);
        printf("DCC is stop: /n");
        printf("Fcal = 0x%x, Fref = 0x%x /n",Fcal,Fref);
        DCC_stopCounting (DCC1);
    }

    if(DCC1->IFR.BIT.CALCNTOVF)
    {
        printf("DCC is calcnt over! /n");
        DCC_startCounting (DCC1);
    }
    printf("IFR = 0x%x ",DCC1->IFR.WORDVAL);
    __DSB();
}
