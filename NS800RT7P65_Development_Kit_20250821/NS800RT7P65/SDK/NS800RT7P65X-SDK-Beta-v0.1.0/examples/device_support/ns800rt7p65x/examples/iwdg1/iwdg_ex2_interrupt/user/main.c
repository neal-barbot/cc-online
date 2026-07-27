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
    printf("\r\nIWDG1 Ex2 Timeout for Interrupt!\r\n");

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
    /* IWDG1 Init Config */
    IWDG1_initConfig();

    printf("\r\n----------------------------------------------\r\n");
    printf("\r\nWait for IWDG1 Timeout Interrupt\r\n");
    printf("\r\n----------------------------------------------\r\n");

    /* Loop indefinitely */
    while (1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(1000);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(1000);
    }

}

/**
 * @brief   Initialize IWDG1 function
 */
static void IWDG1_initConfig(void)
{
    IWDG1_configModule(IWDG1, IRQ_EN, LPSTOP, IWDG1_PRESCALE_DIV4096, HEAD_PERCENT25, END_PERCENT75,\
                       IWDG1_TIMEOUT_4096);
    IWDG1_enableModule(IWDG1);
}

/* IWDG1 Interrupt Handler
   NOTE: Due the IWDG1 operates in a low-speed clock domain and the operation
         to clear the flag requires a certain number of clock cycles, so wait
         for the flag status update to complete before exiting!
 */
void IWDG1_Handler(void)
{
    printf("\r\nEnter iwdg1 IRQ!\r\n");

    IWDG1_clearErrorStatus(IWDG1);
    IWDG1_clearIntStatus(IWDG1);
    while(IWDG1_getIntStatus(IWDG1) == 1)
    {
        ;
    }

    IWDG1_enableModule(IWDG1);
}

