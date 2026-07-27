/**
 * @file       main.c
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      This example demonstrates delay capture using the post-processing block.
 *
 *             Two asynchronous ADC triggers are setup:
 *              - ePWM1, with period 3000,  triggering SOC0 to convert on pin A0
 *              - ePWM2, with period 20000, triggering SOC1 to convert on pin A2
 *
 *             Each conversion generates an ISR at the end of the conversion.  In the
 *             ISR for SOC0, a conversion counter is incremented and the PPB is checked
 *             to determine if the sample was delayed.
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
#define DELAY_BUFFER_SIZE       30

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t conversion_count = 0;
uint32_t conversion[DELAY_BUFFER_SIZE];
uint16_t delay[DELAY_BUFFER_SIZE];
volatile uint16_t delay_index = 0;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void adcA_INT1_ISR(void);
void adcB_INT1_ISR(void);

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
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(ADCA_CONV_IRQn, &adcA_INT1_ISR);
    Interrupt_register(ADCB_CONV_IRQn, &adcB_INT1_ISR);
    /* Enable the ADCA interrupt signals. Enable global interrupts.*/
    Interrupt_enable(ADCA_CONV_IRQn);
    Interrupt_enable(ADCB_CONV_IRQn);
    /* initialize program variables */
    for(delay_index = 0; delay_index < DELAY_BUFFER_SIZE; delay_index++)
    {
        delay[delay_index] = 0;
        conversion[delay_index] = 0;
    }
    SYSCON_UNLOCK;
    /* Disable sync(Freeze clock to PWM as well) */
    SYSCON_setTbClkSync(SYSCON, false);
    SYSCON_LOCK;
    /* Peripheral Initialization */
    peripheral_init();
    SYSCON_UNLOCK;
    /* Enable sync and clock to PWM */
    SYSCON_setTbClkSync(SYSCON, true);
    SYSCON_LOCK;
    do
    {
        delay_index = 0;
       /* Enable SOCA triggers */
       EPWM_enableADCTrigger(EPWM1, EPWM_SOC_A);
       EPWM_enableADCTrigger(EPWM2, EPWM_SOC_A);
       /* Unfreeze epwm counters to count-up */
       EPWM_setTimeBaseCounterMode(EPWM1, EPWM_COUNTER_MODE_UP);
       EPWM_setTimeBaseCounterMode(EPWM2, EPWM_COUNTER_MODE_UP);
       /* wait for list of delayed conversions to fill via interrupts */
       while(DELAY_BUFFER_SIZE > delay_index){}
       /* Stop ePWMs, disabling SOCAs and freezing the counters */
       EPWM_disableADCTrigger(EPWM1, EPWM_SOC_A);
       EPWM_disableADCTrigger(EPWM2, EPWM_SOC_A);
       EPWM_setTimeBaseCounterMode(EPWM1, EPWM_COUNTER_MODE_STOP_FREEZE);
       EPWM_setTimeBaseCounterMode(EPWM2, EPWM_COUNTER_MODE_STOP_FREEZE);
       /* software breakpoint */
       ESTOP0;
        /* conversion[] will show which conversions were delayed
           delay[] will show how long each conversion was delayed
           conversion_count will show total number of conversions
           conversion_count - DELAY_BUFFER_SIZE is the number of
           samples that started immediately without any delay */
    }
    while(1);
}

/**
 * @brief   adcA INT1 ISR
 */
void adcA_INT1_ISR(void)
{
    /* DLYSTAMP will read 3 if the sample was not delayed */
    if(3 < ADC_getPPBDelayTimeStamp(myADC0_BASE, ADC_PPB_NUMBER1))
    {
        /* if DLYSTAMP > 3, then the sample was delayed by (DLYSTAMP - 3) cycles (ADCCLK) */
        conversion[delay_index] = conversion_count;
        delay[delay_index] = ADC_getPPBDelayTimeStamp(myADC0_BASE, ADC_PPB_NUMBER1) - 3;
        delay_index++;
        /* corrective action(s) for delayed sample can occur here */
    }
    /* read ADC sample here */
    conversion_count++;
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
 * @brief   adcB INT1 ISR
 */
void adcB_INT1_ISR(void)
{
    /* Clear the interrupt flag */
    ADC_clearInterruptStatus(myADC1_BASE, ADC_INT_NUMBER1);
    /* Check if overflow has occurred */
    if(true == ADC_getInterruptOverflowStatus(myADC1_BASE, ADC_INT_NUMBER1))
    {
        ADC_clearInterruptOverflowStatus(myADC1_BASE, ADC_INT_NUMBER1);
        ADC_clearInterruptStatus(myADC1_BASE, ADC_INT_NUMBER1);
    }
}

