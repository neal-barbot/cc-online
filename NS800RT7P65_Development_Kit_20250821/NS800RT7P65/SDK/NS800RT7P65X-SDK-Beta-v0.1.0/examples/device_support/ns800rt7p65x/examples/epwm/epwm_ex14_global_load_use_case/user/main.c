/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/16
 * @brief      The main configuration of this example is as follows:
 *              - Output frequency of 400 kHz for EPWM1/2/3
 *              - Phase shift of 120 degrees for EPWM2 with respect to EPWM1
 *              - Phase shift of 240 degrees for EPWM3 with respect to EPWM1
 *              - Duty cycle of 45% for EPWM1/2/3
 *              - Active high complementary signal pairs with 200 nsec of rising/falling edge delay for EPWM1/2/3
 *              - Cycle-by-Cycle trip zone protection through comparator signal on EPWM2
 *              - One-Shot trip protection through GPIO12 on EPWM3
 *              - Interrupt generation everytime the time base counter equals zero on EPWM1
 *              - Global loading to support asynchronous updates of action qualifier settings
 *              - Link CMPA/CMPB of EPWM1 to EPWM2 and EPWM3
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Pearce|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/16|create this file.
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
volatile uint16_t  perform_one_shot_load = 0;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void epwm1_ISR(void);
void epwm2_TZ_ISR(void);
void epwm3_TZ_ISR(void);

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
    /* Disable sync(Freeze clock to PWM as well) */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, false);
    SYSCON_LOCK;
    /* Board Initialization */
    Board_init();
    /* Peripheral Initialization */
    peripheral_init();
    /* Enable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, true);
    SYSCON_LOCK;
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt Settings for EPWM1_TZINT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM1_INT_IRQn, &epwm1_ISR);
    Interrupt_enable(EPWM1_INT_IRQn);
    /* Interrupt Settings for EPWM2_TZINT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM2_TZINT_IRQn, &epwm2_TZ_ISR);
    Interrupt_enable(EPWM2_TZINT_IRQn);
    /* Interrupt Settings for EPWM3_TZINT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM3_TZINT_IRQn, &epwm3_TZ_ISR);
    Interrupt_enable(EPWM3_TZINT_IRQn);
    /* Loop indefinitely */
    while(1)
    {
        if(perform_one_shot_load==1)
        {
            /* EPWM1, EPWM2, EPWM3 are linked so only EPWM1 needs to be updated */
            EPWM_setCounterCompareValue(myEPWM1_BASE, EPWM_COUNTER_COMPARE_A, 100);
            EPWM_setCounterCompareValue(myEPWM1_BASE, EPWM_COUNTER_COMPARE_B, 100);
            /* Change the Action Qualifier Settings for EPWM1, EPWM2, and EPWM3 */
            EPWM_setActionQualifierAction(myEPWM1_BASE,EPWM_AQ_OUTPUT_A,EPWM_AQ_OUTPUT_LOW,
                                          EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
            EPWM_setActionQualifierAction(myEPWM1_BASE,EPWM_AQ_OUTPUT_A,EPWM_AQ_OUTPUT_HIGH,
                                          EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
            EPWM_setActionQualifierAction(myEPWM2_BASE,EPWM_AQ_OUTPUT_A,EPWM_AQ_OUTPUT_LOW,
                                          EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
            EPWM_setActionQualifierAction(myEPWM2_BASE,EPWM_AQ_OUTPUT_A,EPWM_AQ_OUTPUT_HIGH,
                                                        EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
            EPWM_setActionQualifierAction(myEPWM3_BASE,EPWM_AQ_OUTPUT_A,EPWM_AQ_OUTPUT_LOW,
                                          EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
            EPWM_setActionQualifierAction(myEPWM3_BASE,EPWM_AQ_OUTPUT_A,EPWM_AQ_OUTPUT_HIGH,
                                          EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
            /* EPWM1, EPWM2, EPWM3 are linked */
            EPWM_setGlobalLoadOneShotLatch(myEPWM1_BASE);
            /* Clear the setting */
            perform_one_shot_load = 0;
        }
    }
}

/**
 * @brief  epwm1 ISR
 */
void epwm1_ISR(void)
{
    /* Clear INT flag for this EPWM */
    EPWM_clearEventTriggerInterruptFlag(myEPWM1_BASE);
    __DSB();
}

/**
 * @brief  epwm2 TZ event ISR
 */
void epwm2_TZ_ISR(void)
{
    /* Clear the flags - we will continue to take this interrupt until the TZ
       pin goes high. */
    EPWM_clearTripZoneFlag(myEPWM2_BASE, (EPWM_TZ_INTERRUPT | EPWM_TZ_FLAG_CBC));
    __DSB();
}

/**
 * @brief  epwm3 TZ event ISR
 */
void epwm3_TZ_ISR(void)
{
    /* Clear the flags - we will continue to take this interrupt until the TZ
       pin goes high. */
    EPWM_clearTripZoneFlag(myEPWM3_BASE, (EPWM_TZ_INTERRUPT | EPWM_TZ_FLAG_OST));
    __DSB();
}
