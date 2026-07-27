/**
 * @file       main.c
 * @author     Alex-J
 * @version    v1.0.1
 * @date       2025/05/28
 * @brief      This example configures ePWM1A for:
 *              - Up count mode
 *              - Period starts at 500 and goes up to 8000
 *              - Toggle output on PRD
 *
 *             eCAP1, eCAP2 and eCAP3 are configured to capture the time between rising
 *             and falling edge of the ePWM3A output.
 *
 *             External  Connections
 *             eCAP1, eCAP2, eCAP3 are on GPIO16
 *             ePWM1A is on GPIO0
 *             Connect GPIO0 to GPIO16.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|shizequn|2025/03/19|create this file.
 * v1.0.1|Alex-J|2025/05/28|modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define ESTOP0             __asm("BKPT #0")

/* EPWM Configurations */
#define PWM1_TIMER_MIN                      500U
#define PWM1_TIMER_MAX                      8000U
#define EPWM_TIMER_UP                       1U
#define EPWM_TIMER_DOWN                     0U


/*******************************************************************************
 * Variables
 ******************************************************************************/
bool firstInterrupt;
uint32_t ecap3IntCount;
uint32_t ecapPassCount;
uint32_t epwmTimerDirection;
volatile uint16_t epwmPeriodCount;
volatile uint16_t ecap1Cap1Count;
volatile uint16_t ecap1Cap2Count;
volatile uint16_t ecap1Cap3Count;
volatile uint16_t ecap1Cap4Count;
volatile uint16_t ecap2Cap1Count;
volatile uint16_t ecap2Cap2Count;
volatile uint16_t ecap2Cap3Count;
volatile uint16_t ecap2Cap4Count;
volatile uint16_t ecap3Cap1Count;
volatile uint16_t ecap3Cap2Count;
volatile uint16_t ecap3Cap3Count;
volatile uint16_t ecap3Cap4Count;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void EPWM_init (void);
void ECAP3_handler (void);
void error (void);


/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief   Main function
 * @return  int  Force return 0
 */
int main(void)
{
    /* Initialize device clock and peripherals. */
    Device_init();
    /* Disable peripheral register locks. */
    Device_unlockPeriphReg();
    /* Board Initialization. */
    Board_init();

    /* Configure GPIO0/1 as ePWM1A/1B */
    GPIO_setAnalogMode(GPIO_0, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_0, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(GPIO_0_EPWM1_A);

    GPIO_setAnalogMode(GPIO_1, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_1, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(GPIO_1_EPWM1_B);

    /* Peripheral Initialization. */
    ECAP_init();
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(ECAP3_IRQn, &ECAP3_handler);
    /* Enable the ECAP1 interrupt signals. Enable global interrupts.*/
    Interrupt_enable(ECAP3_IRQn);

    EPWM_init();

    /* Initialize counters: and values */
    firstInterrupt = true;
    ecap3IntCount = 0U;
    ecapPassCount = 0U;
    epwmPeriodCount = 0U;
    ecap1Cap1Count = 0U;
    ecap1Cap2Count = 0U;
    ecap1Cap3Count = 0U;
    ecap1Cap4Count = 0U;
    ecap2Cap1Count = 0U;
    ecap2Cap2Count = 0U;
    ecap2Cap3Count = 0U;
    ecap2Cap4Count = 0U;
    ecap3Cap1Count = 0U;
    ecap3Cap2Count = 0U;
    ecap3Cap3Count = 0U;
    ecap3Cap4Count = 0U;

    /* Loop indefinitely. */
    while(1)
    {
    }
}

/**
 * @brief   EPWM Configurations
 */
void EPWM_init(void)
{
    SYSCON_UNLOCK;
    /* Disable sync(Freeze clock to PWM as well) */
    SYSCON_setTbClkSync(SYSCON, DISABLE);

    /* Set time base counter mode to up mode. */
    EPWM_setTimeBaseCounterMode(EPWM1, EPWM_COUNTER_MODE_UP);
    /* Set EPWM3 TBPRD to PWM3_TIMER_MIN. */
    EPWM_setTimeBasePeriod(EPWM1, PWM1_TIMER_MIN);
    /* Set EPWM3 TBPHS to 0U. */
    EPWM_setPhaseShift(EPWM1, 0U);
    /* Toggle EPWMA when TBCTR = PRD. */
    EPWM_setActionQualifierAction(EPWM1,
                                  EPWM_AQ_OUTPUT_A,
                                  EPWM_AQ_OUTPUT_TOGGLE,
                                  EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    /* Set the local ePWM module clock divider to /1. */
    EPWM_setClockPrescaler(EPWM1,
                           EPWM_CLOCK_DIVIDER_1,
                           EPWM_HSCLOCK_DIVIDER_4);

    epwmTimerDirection = EPWM_TIMER_UP;

    /* Enable sync and clock to PWM */
    SYSCON_setTbClkSync(SYSCON, ENABLE);
    SYSCON_LOCK;
}

/**
 * @brief   ECAP3 Handler
 */
void ECAP3_handler(void)
{
    /* Get the capture counts. Each capture should match for all the eCAPs. */
    ecap1Cap1Count = ECAP_getEventTimeStamp(myECAP1, ECAP_EVENT_1);
    ecap1Cap2Count = ECAP_getEventTimeStamp(myECAP1, ECAP_EVENT_2);
    ecap1Cap3Count = ECAP_getEventTimeStamp(myECAP1, ECAP_EVENT_3);
    ecap1Cap4Count = ECAP_getEventTimeStamp(myECAP1, ECAP_EVENT_4);
    ecap2Cap1Count = ECAP_getEventTimeStamp(myECAP2, ECAP_EVENT_1);
    ecap2Cap2Count = ECAP_getEventTimeStamp(myECAP2, ECAP_EVENT_2);
    ecap2Cap3Count = ECAP_getEventTimeStamp(myECAP2, ECAP_EVENT_3);
    ecap2Cap4Count = ECAP_getEventTimeStamp(myECAP2, ECAP_EVENT_4);
    ecap3Cap1Count = ECAP_getEventTimeStamp(myECAP3, ECAP_EVENT_1);
    ecap3Cap2Count = ECAP_getEventTimeStamp(myECAP3, ECAP_EVENT_2);
    ecap3Cap3Count = ECAP_getEventTimeStamp(myECAP3, ECAP_EVENT_3);
    ecap3Cap4Count = ECAP_getEventTimeStamp(myECAP3, ECAP_EVENT_4);
    /* Compare the period value with the captured count. */
    epwmPeriodCount = EPWM1->TBPRD.BIT.TBPRD;

    if(firstInterrupt)
    {
        firstInterrupt = false;
    }
    else
    {
        if((ecap1Cap1Count < ecap2Cap1Count-2) || (ecap1Cap1Count > ecap2Cap1Count+2)
         ||(ecap2Cap1Count < ecap3Cap1Count-2) || (ecap2Cap1Count > ecap3Cap1Count+2))
        {
            error();
        }
    }
    if((ecap1Cap2Count < ecap2Cap2Count-2) || (ecap1Cap2Count > ecap2Cap2Count+2)
     ||(ecap2Cap2Count < ecap3Cap2Count-2) || (ecap2Cap2Count > ecap3Cap2Count+2))
    {
        error();
    }
    if((ecap1Cap3Count < ecap2Cap3Count-2) || (ecap1Cap3Count > ecap2Cap3Count+2)
     ||(ecap2Cap3Count < ecap3Cap3Count-2) || (ecap2Cap3Count > ecap3Cap3Count+2))
    {
        error();
    }
    if((ecap1Cap4Count < ecap2Cap4Count-2) || (ecap1Cap4Count > ecap2Cap4Count+2)
     ||(ecap2Cap4Count < ecap3Cap4Count-2) || (ecap2Cap4Count > ecap3Cap4Count+2))
    {
        error();
    }

    ecap3IntCount++;

    /* Keep track of the ePWM direction and adjust period accordingly to
        generate a variable frequency PWM. */
    if(epwmTimerDirection == EPWM_TIMER_UP)
    {
        if(epwmPeriodCount < PWM1_TIMER_MAX)
        {
            EPWM1->TBPRD.BIT.TBPRD = ++epwmPeriodCount;
        }
        else
        {
            epwmTimerDirection = EPWM_TIMER_DOWN;
            EPWM1->TBPRD.BIT.TBPRD = --epwmPeriodCount;
        }
    }
    else
    {
        if(epwmPeriodCount > PWM1_TIMER_MIN)
        {
            EPWM1->TBPRD.BIT.TBPRD = --epwmPeriodCount;
        }
        else
        {
            epwmTimerDirection = EPWM_TIMER_UP;
            EPWM1->TBPRD.BIT.TBPRD = ++epwmPeriodCount;
        }
    }
    /* Count correct captures. */
    ecapPassCount++;
    /* Clear interrupt flags for more interrupts. */
    ECAP_clearInterrupt(myECAP3, ECAP_ECCLR_CEVT4_M);
    ECAP_clearGlobalInterrupt(myECAP3);
    __DSB();
    /* Start eCAP. */
    ECAP_reArm(myECAP1);
    ECAP_reArm(myECAP2);
    ECAP_reArm(myECAP3);
}

/**
 * @brief   Error function
 */
void error(void)
{
    ESTOP0;
}
