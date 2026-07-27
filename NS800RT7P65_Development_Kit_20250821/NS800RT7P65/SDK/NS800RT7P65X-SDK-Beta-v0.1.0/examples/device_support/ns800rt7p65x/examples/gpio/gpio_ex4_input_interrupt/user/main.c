/**
 * @file       main.c
 * @author     yangjun
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2025/05/15|create this file.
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
 * Functions
 ******************************************************************************/
void KEY_XIN2_1_handler (void);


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
    /* XINT configuration associated with GPIO */
    GPIO_setInterruptType(GPIO_INT_XINT1, GPIO_INT_TYPE_RISING_EDGE);
    GPIO_setInterruptPin(BOARD_KEY_PIN, GPIO_INT_XINT1);
    GPIO_enableInterrupt(GPIO_INT_XINT1);
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(EXTI_XINT2_1_IRQn, &KEY_XIN2_1_handler);
    /* Enable the XIN2_1 interrupt signals. Enable global interrupts.*/
    Interrupt_enable(EXTI_XINT2_1_IRQn);

    /* Debug information printing */
    printf("Gpio example 4 input interrupt start!\n");

    /* Loop indefinitely */
    while(1)
    {
        Delay_ms(DELAY_1S);
    }
}

/**
 * @brief   XIN2/1 handler(only for vector table)
 */
void KEY_XIN2_1_handler (void)
{
    volatile uint16_t cnt1 = GPIO_getInterruptCounter(GPIO_INT_XINT1);

    if(cnt1 < 32)
    {
        GPIO_togglePin(BOARD_LED1_PIN);
    }
    GPIO_clearInterruptFlag(GPIO_INT_XINT1);
    printf("%d-%s\n", cnt1, __func__);
    __DSB();
}

/**
 * @brief   XIN2/1 IRQhandler(only for default flash)
 */
void EXTI_XINT2_1_IRQHandler (void)
{
    uint16_t cnt = GPIO_getInterruptCounter(GPIO_INT_XINT1);
    GPIO_clearInterruptFlag(GPIO_INT_XINT1);
    printf("%d-%s\n", cnt, __func__);
    __DSB();
}
