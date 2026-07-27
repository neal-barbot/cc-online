/**
 * @file       main.c
 * @author     yangjun
 * @version    v1.0.0
 * @date       2025/06/03
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2025/06/03|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/
static void FMU_handler (void);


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
    printf("FMU example 1 show normal mode!\n");

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(FMU_EVT_IRQn, &FMU_handler);
    /* Enable the FMU interrupt signals. Enable global interrupts.*/
    Interrupt_enable(FMU_EVT_IRQn);

    /* Enable FMU */
    FMU_unlockFmuRegister (FMU);
    FMU_setMod(FMU, FMU_NORMAL);
    FMU_setControllerCore(FMU, FMU_IRQ_CPU1_IWDG1, FMU_CORE_CPU1);
    FMU_enableEventInt(FMU, FMU_IRQ_CPU1_IWDG1);

    /* Enable IWDG1 */
    IWDG1_configModule (IWDG1, IRQ_EN, LPRUN,IWDG1_PRESCALE_DIV8, HEAD_PERCENT100,\
                                END_PERCENT0, IWDG1_TIMEOUT_1024);
    IWDG1_enableModule (IWDG1);

    /* Loop indefinitely */
    while (1)
    {
        ;
    }
}

/**
  * @brief   FMU interrupt service function
  */
static void FMU_handler (void)
{
    FMU_clrEventStatus(FMU, FMU_IRQ_CPU1_IWDG1);
    FMU_clrIntStatus(FMU, FMU_IRQ_CPU1_IWDG1);
    FMU_disableEventInt(FMU, FMU_IRQ_CPU1_IWDG1);
    GPIO_togglePin(BOARD_LED1_PIN);
    printf("FMU IRQ!\n");
}
