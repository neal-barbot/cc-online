/**
 * @file       main.c
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      This example is an ADC oversampling example implemented with software. The
 *             ADC SOCs are configured in burst mode, triggered by the ePWM SOC A event
 *             trigger.
 *
 *             Digital values measured on pin A2 (oversampling is configured by Oversampling_Amount)
 *             are saved in lv_results.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|wangyi|2025/05/15|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define ESTOP0                  __asm("BKPT #0")
#define RESULTS_BUFFER_SIZE     256

/*******************************************************************************
 * Variables
 ******************************************************************************/
typedef enum
{
    Baseline = 0,
    X2_Oversampling = 1,
    X4_Oversampling = 2,
    X8_Oversampling = 3,
    X16_Oversampling = 4,
} Oversampling_Amount;
Oversampling_Amount ovrsmplAmt = Baseline;
volatile uint16_t nloops = 0;
volatile uint16_t lv_results[RESULTS_BUFFER_SIZE];


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void adcA_ISR(void);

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
    /* Board Initialization */
    Board_init();
    /* Peripheral Initialization */
    peripheral_init();
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(ADCA_CONV_IRQn, &adcA_ISR);
    /* Enable the ADCA interrupt signals. Enable global interrupts. */
    Interrupt_enable(ADCA_CONV_IRQn);
    while(1)
    {
    }
}

/**
 * @brief   adcA ISR
 */
void adcA_ISR(void)
{
    /* Clear the interrupt flag */
    ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    /* Accumulate SOC results (store only 1 value per burst) */
    if(ovrsmplAmt == Baseline)
    {
        /* 1X Oversampling */
        lv_results[nloops++] = ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER0);
    }
    else if(ovrsmplAmt == X2_Oversampling)
    {
        /* 2X Oversampling */
        lv_results[nloops++] = (ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER0)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER1));
    }
    else if(ovrsmplAmt == X4_Oversampling)
    {
        /* 4X Oversampling */
        lv_results[nloops++] = (ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER0)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER1)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER2)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER3));
    }
    else if(ovrsmplAmt == X8_Oversampling)
    {
        /* 8X Oversampling */
        lv_results[nloops++] = (ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER0)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER1)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER2)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER3)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER4)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER5)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER6)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER7));
    }
    else if(ovrsmplAmt == X16_Oversampling)
    {
        /* 16X Oversampling */
        lv_results[nloops++] = (ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER0) + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER1)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER2) + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER3)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER4) + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER5)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER6) + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER7)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER8) + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER9)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER10) + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER11)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER12) + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER13)
                             + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER14) + ADC_readResult(myADC0_RESULT_BASE, ADC_SOC_NUMBER15));
    }
    /* Check if overflow has occurred */
    if(true == ADC_getInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1))
    {
        ADC_clearInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1);
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    }
    /* Check if all results are stored */
    if(nloops >= RESULTS_BUFFER_SIZE)
    {
        /* Disable ADC interrupt */
        ADC_disableInterrupt(myADC0_BASE, ADC_INT_NUMBER1);
        ESTOP0;
    }
}
