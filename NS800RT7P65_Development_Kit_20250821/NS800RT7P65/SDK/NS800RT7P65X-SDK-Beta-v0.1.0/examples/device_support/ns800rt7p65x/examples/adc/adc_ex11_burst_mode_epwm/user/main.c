/**
 * @file       main.c
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      This example sets up ePWM1 to periodically trigger ADCA using burst mode.
 *             This allows for different channels to be sampled with each burst.
 *
 *             Each burst triggers 3 conversions. A0 and A1 are part of every burst while
 *             the third conversion rotates between A2, A3, and A4.  This allows high
 *             importance signals to be sampled at high speed while lower priority signals
 *             can be sampled at a lower rate.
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

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint16_t adcAResult0;
uint16_t adcAResult1;
uint16_t adcAResult2;
uint16_t adcAResult3;
uint16_t adcAResult4;
volatile uint32_t rrPointer;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void adcA1_ISR(void);
void adcABurstISR(void);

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
    Interrupt_register(ADCA_CONV_IRQn, &adcA1_ISR);
    /* Enable the ADCA interrupt signals. Enable global interrupts.*/
    Interrupt_enable(ADCA_CONV_IRQn);
   SYSCON_UNLOCK;
   /* Enable sync and clock to PWM */
   SYSCON_setTbClkSync(SYSCON, true);
   SYSCON_LOCK;
   /* Enable EPWM1SOCA */
   EPWM_enableADCTrigger(EPWM1, EPWM_SOC_A);
   /* Configure ePWM Counter runs in up-count mode. */
   EPWM_setTimeBaseCounterMode(EPWM1, EPWM_COUNTER_MODE_UP_DOWN);
    /* Loop indefinitely */
    while(1)
    {
    }
}

/**
 * @brief   adcA1 ISR
 */
void adcA1_ISR(void)
{
    adcABurstISR();
}


/**
 * @brief   Read ADC burst sample results
 */
void adcABurstISR(void)
{
    ADC_IntNumber burstIntSource;
    /* Read the round-robin pointer to determine which burst just completed */
    rrPointer = ADCA->SOCPRICTL.BIT.RRPOINTER;
    switch(rrPointer)
    {
        /* Burst 1 */
        case 9:
            adcAResult0 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER7);
            adcAResult1 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER8);
            adcAResult2 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER9);
            burstIntSource = ADC_INT_NUMBER1;
        break;
        /* Burst 2 */
        case 12:
            adcAResult0 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER10);
            adcAResult1 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER11);
            adcAResult3 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER12);
            burstIntSource = ADC_INT_NUMBER2;
        break;
        /* Burst 3 */
        case 15:
            adcAResult0 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER13);
            adcAResult1 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER14);
            adcAResult4 = ADC_readResult(ADCARESULT, ADC_SOC_NUMBER15);
            burstIntSource = ADC_INT_NUMBER3;
        break;
        default:
            burstIntSource = ADC_INT_NUMBER1;
            /* handle error for unexpected RR pointer value */
            ESTOP0;
    }
    /* Clear the interrupt flag */
    ADC_clearInterruptStatus(myADC0_BASE, burstIntSource);
    /* Check if overflow has occurred */
    if(true == ADC_getInterruptOverflowStatus(myADC0_BASE, burstIntSource))
    {
        ADC_clearInterruptOverflowStatus(myADC0_BASE, burstIntSource);
        ADC_clearInterruptStatus(myADC0_BASE, burstIntSource);
    }
}
