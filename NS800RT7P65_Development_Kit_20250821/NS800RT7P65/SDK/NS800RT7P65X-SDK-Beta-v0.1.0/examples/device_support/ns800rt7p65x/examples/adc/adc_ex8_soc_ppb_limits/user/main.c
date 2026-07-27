/**
 * @file       main.c
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      This example sets up the ePWM to periodically trigger the ADC. If the
 *             results are outside of the defined range, the post-processing block
 *             will generate an interrupt.
 *
 *             The default limits are 1000LSBs and 3000LSBs.  With VREFHI set to 3.3V, the
 *             PPB will generate an interrupt if the input voltage goes above about
 *             2.4V or below about 0.8V.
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
#define RESULTS_BUFFER_SIZE     10

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint16_t myADC0Results[RESULTS_BUFFER_SIZE];
uint16_t AdcResultIndex;
uint32_t intStatus;
bool firstInterrupt;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void adcA_ISR(void);
void adcA_PPB_EVENT_ISR(void);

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
    firstInterrupt = true;
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(ADCA_CONV_IRQn, &adcA_ISR);
    Interrupt_register(ADCA_EVENT_IRQn, &adcA_PPB_EVENT_ISR);
    /* Enable the ADCA interrupt signals. Enable global interrupts.*/
    Interrupt_enable(ADCA_CONV_IRQn);
    /* Loop indefinitely */
    while(1)
    {
    }
}

/**
 * @brief   adcA ISR
 */
void adcA_ISR(void)
{
    /* Add the latest result to the buffer */
    myADC0Results[AdcResultIndex++] = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER0);
    /* Set the bufferFull flag if the buffer is full */
    if(RESULTS_BUFFER_SIZE <= AdcResultIndex)
    {
        AdcResultIndex = 0;
        ESTOP0;
    }
    /* Enable the ADCAEVT interrupt after obtaining the first sampling result. */
    if(firstInterrupt == true)
    {
        ADCA->EVTCLR.WORDVAL = 0xffffU;
//        Interrupt_enable(ADCA_EVENT_IRQn);
        firstInterrupt = false;
    }
    /* Clear the interrupt flag */
    ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    /* Check if overflow has occurred */
    if(true == ADC_getInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1))
    {
        ADC_clearInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1);
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    }
}

/**
 * @brief   adcA PPB EVENT ISR
 */
void adcA_PPB_EVENT_ISR(void)
{
    /* Warning, you are outside of PPB limits */
    intStatus = ADC_getPPBEventStatus(myADC0_BASE, ADC_PPB_NUMBER1);
    if((intStatus & ADC_EVT_TRIPHI) != 0U)
    {
        /* Voltage exceeded high limit */
        ESTOP0;
        /* Clear the trip flag and continue */
        ADC_clearPPBEventStatus(myADC0_BASE, ADC_PPB_NUMBER1, ADC_EVT_TRIPHI);
    }
    if((intStatus & ADC_EVT_TRIPLO) != 0U)
    {
        /* Voltage exceeded low limit */
        ESTOP0;
        /* Clear the trip flag and continue */
        ADC_clearPPBEventStatus(myADC0_BASE, ADC_PPB_NUMBER1, ADC_EVT_TRIPLO);
    }
}
