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
    printf("FMU example 2 show force error mode!\n");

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
    FMU_setMod(FMU, FMU_ERROR_FORCE);
    FMU_setControllerCore(FMU, FMU_IRQ_LVD, FMU_CORE_CPU1);
    FMU_enableEventInt(FMU, FMU_IRQ_LVD);
    FMU_generateEvent(FMU, FMU_IRQ_LVD);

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
    FMU_clrEventStatus(FMU, FMU_IRQ_LVD);
    FMU_clrIntStatus(FMU, FMU_IRQ_LVD);
    FMU_disableEventInt(FMU, FMU_IRQ_LVD);
    GPIO_togglePin(BOARD_LED1_PIN);
    printf("FMU IRQ!\n");
}
