/**
 * @file       main.c
 * @author     yangjun
 * @version    v1.0.1
 * @date       2025/05/16
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2025/05/16|create this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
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
STIM_TypeDef *hstim = STIM3;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void STIM_init (STIM_TypeDef *stim);
static void STIM_handler (void);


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
    /* Initialize STIM */
    STIM_init(hstim);

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    IRQn_Type stimIrq = (hstim == STIM1) ? STIM1_IRQn : ((hstim == STIM2) ? STIM2_IRQn : STIM3_IRQn);
    Interrupt_register(stimIrq, &STIM_handler);
    /* Enable the BTIM interrupt signals. Enable global interrupts.*/
    Interrupt_enable(stimIrq);
    /* Debug information printing */

    /* Debug information printing */
    printf("STIM example 2 Cascade Run Mode!\n");

    /* STOP STIM in DEBUG MODE */
    DEBUG_Core1_ApbFz stimDbg = (hstim == STIM1) ? DEBUG_CORE1_STIM1 : ((hstim == STIM2) ? DEBUG_CORE1_STIM2 : DEBUG_CORE1_STIM3);
    STIM_disableRunInDebug (hstim);
    DEBUG_core1SetApbStop(DBG, stimDbg);

    /* Enable STIM */
    STIM_enableModule(hstim);
    STIM_enableChannel(hstim, STIM_CHN1);
    STIM_enableChannel(hstim, STIM_CHN2);

    /* Loop indefinitely */
    while (1)
    {
        ;
    }

}

/**
  * @brief   Initialize STIM function
  */
static void STIM_init (STIM_TypeDef *stim)
{
    /* Config STIM: cascade run counter mode, repetitive counter */
    /* in cascade mode, Channel2 counts when Channel1 overflows */
    /* CHN1 Freq = 200000000Hz / (7FFFFFF+1), Period = 0.671s */
    /* CHN1 Freq = (CHN1 Freq) / (F+1), Period = 10.737s */
    STIM_configModule(stim, STIM_CASCADE, 0x7FFFFFF, 0xF);

    /* enable stim interrupt */
    STIM_clearFlag(stim, STIM_CHN1);
    STIM_clearFlag(stim, STIM_CHN2);
    STIM_enableInterrupt(stim, STIM_CHN1);
    STIM_enableInterrupt(stim, STIM_CHN2);
}

/**
  * @brief   BTIM interrupt service function
  */
static void STIM_handler (void)
{
    if(STIM_getFlag(hstim, STIM_CHN1))
    {
        STIM_clearFlag(hstim, STIM_CHN1);
        GPIO_togglePin(BOARD_LED1_PIN);
        printf("STIM CHN1!\n");
    }
    if(STIM_getFlag(hstim, STIM_CHN2))
    {
        STIM_clearFlag(hstim, STIM_CHN2);
        GPIO_togglePin(BOARD_LED1_PIN);
        printf("STIM CHN2!\n");
    }
}
