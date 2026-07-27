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
BTIM_TypeDef *hbtim = BTIM1;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void BTIM_init (BTIM_TypeDef *btim);
static void BTIM_handler (void);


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
    /* Initialize BTIM */
    BTIM_init(hbtim);

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    IRQn_Type btimIrq = (hbtim == BTIM1) ? BTIM1_IRQn : BTIM2_IRQn;
    Interrupt_register(btimIrq, &BTIM_handler);
    /* Enable the BTIM interrupt signals. Enable global interrupts.*/
    Interrupt_enable(btimIrq);

    /* Debug information printing */
    printf("BTIM example 1 Free Run Mode!\n");

    /* Enable BTIM */
    BTIM_enableCounter(hbtim);

    /* Loop indefinitely */
    while (1)
    {
        ;
    }

}

/**
  * @brief   Initialize BTIM function
  */
static void BTIM_init (BTIM_TypeDef *btim)
{
    /* Config BTIM: size = 16bit, free run counter mode, repetitive counter */
    /* in free-run mode, don't care about the parameters of the ARR value */
    /* Freq = 200000000Hz / 1024 / 0xFFFF, Period = 336.5ms */
    BTIM_configTimeBase(btim, BTIM_PRESCALER_DIV1024, 0U, (uint32_t)BTIM_COUNTERMODE_FREE |
                                                          (uint32_t)BTIM_BITWIDTH_16BIT |
                                                          (uint32_t)BTIM_ONESHOTMODE_REPETITIVE);
    /* enable btim interrupt */
    BTIM_clearFlag(btim);
    BTIM_enableInterrupt(btim);
}

/**
  * @brief   BTIM interrupt service function
  */
static void BTIM_handler (void)
{
    BTIM_clearFlag(hbtim);
    GPIO_togglePin(BOARD_LED1_PIN);
    printf("Hello\r\n");

    __DSB();
}

