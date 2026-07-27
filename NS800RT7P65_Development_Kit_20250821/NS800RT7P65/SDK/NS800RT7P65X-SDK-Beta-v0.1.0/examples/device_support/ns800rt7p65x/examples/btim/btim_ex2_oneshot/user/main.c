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
#define BTIM_RUN_TIMES     (10UL)


/*******************************************************************************
 * Variables
 ******************************************************************************/
BTIM_TypeDef *hbtim = BTIM2;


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
    printf("BTIM example 2 One Shot Mode!\n");

    /* Enable BTIM */
    BTIM_enableCounter(hbtim);
    printf("\r\nOneShot Start 1 times\r\n");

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
    /* Config BTIM: size = 32bit, periodic counter mode, one-shot counter */
    /* Freq = 200000000Hz / 1 / 40000000, Period = 200ms */
    BTIM_configTimeBase(btim, BTIM_PRESCALER_DIV1, 40000000 - 1, (uint32_t)BTIM_COUNTERMODE_PERIODIC |
                                                                 (uint32_t)BTIM_BITWIDTH_32BIT |
                                                                 (uint32_t)BTIM_ONESHOTMODE_SINGLE);
    /* enable btim interrupt */
    BTIM_clearFlag(btim);
    BTIM_enableInterrupt(btim);
}

/**
  * @brief   BTIM interrupt service function
  */
static void BTIM_handler (void)
{
    static uint32_t times = 0;

    BTIM_clearFlag(hbtim);
    GPIO_togglePin(BOARD_LED1_PIN);
    printf("OneShot End %d times\r\n\r\n", times + 1);

    /* BTIM run n times */
    if (++times < BTIM_RUN_TIMES)
    {
        /* Method 1 of restarting OneShot mode */
        //BTIM_oneShotRestart(hbtim, BTIM_getAutoReload(hbtim));

        /* Method 2 of restarting OneShot mode */
        BTIM_enableCounter(hbtim);

        printf("OneShot Start %d times\r\n", times + 1);
    }



    __DSB();
}

