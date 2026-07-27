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


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void IWDG1_initConfig(void);
void IWDG1_Handler(void);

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
    printf("----------------------------------------------\r\n");
    printf("\r\nIWDG1 Ex3 Refresh IWDG1 Count Value!\r\n");
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(IWDG1_IRQn, &IWDG1_Handler);
    /* Enable the IWDG1 interrupt signals. Enable global interrupts.*/
    Interrupt_enable(IWDG1_IRQn);

    printf("\r\n----------------------------------------------\r\n");
    printf("\r\nIWDG1 Init Config\r\n");
    printf("\r\n----------------------------------------------\r\n");
    /* IWDG1 Init Config */
    IWDG1_initConfig();

    /* Loop indefinitely */
    while (1)
    {
        printf("\r\nRefresh iwdg1\r\n");
        /* Refresh IWDG1 */
        IWDG1_refreshModule(IWDG1);

        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(500);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(500);
    }
}

/**
 * @brief   Initialize IWDG1 function
 */
static void IWDG1_initConfig(void)
{
    /* Initializes the IWDG1 peripheral. */
    IWDG1_configModule(IWDG1, IRQ_EN, LPSTOP, IWDG1_PRESCALE_DIV4096, HEAD_PERCENT100, END_PERCENT0,\
                       IWDG1_TIMEOUT_4096);
    /* Enable IWDG1 peripheral. */
    IWDG1_enableModule(IWDG1);
}

/* IWDG1 Interrupt Handler For User define
   NOTE: Due the IWDG1 operates in a low-speed clock domain and the operation
         to clear the flag requires a certain number of clock cycles, so wait
         for the flag status update to complete before exiting!
 */
void IWDG1_Handler(void)
{
    printf("\r\nIWDG1 IRQ TIMEOUT!!!\r\n");

    IWDG1_clearErrorStatus(IWDG1);
    IWDG1_clearIntStatus(IWDG1);
    while(IWDG1_getIntStatus(IWDG1) == 1)
    {
      ;
    }

    IWDG1_enableModule(IWDG1);
}

