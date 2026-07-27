/**
 * @file       main.c
 * @author     yangjun, Alex-J
 * @version    v1.0.1
 * @date       2025/05/27
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2024/09/29|create this file.
 * v1.0.0|Alex-J|2025/05/27|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "ecap_config.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define PWM1_TIMER_MIN     500U
#define PWM1_TIMER_MAX     8000U
#define EPWM_TIMER_UP      1U
#define EPWM_TIMER_DOWN    0U


/*******************************************************************************
 * Variables
 ******************************************************************************/
bool firstInterrupt = true;
uint32_t ecap1IntCount;
uint32_t ecap1PassCount;
uint32_t epwm1TimerDirection;
volatile uint32_t cap2Count;
volatile uint32_t cap3Count;
volatile uint32_t cap4Count;
volatile uint16_t epwm1PeriodCount;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void EPWM_init (void);
void ECAP1_handler (void);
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
    /* Initialize device clock and peripherals */
    Device_init();
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /*
     * Board Initialization
     * Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();
    /* Configure GPIO0/1 as ePWM1A/1B */
    GPIO_setAnalogMode(GPIO_0, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_0, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(GPIO_0_EPWM1_A);
    GPIO_setAnalogMode(GPIO_1, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_1, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(GPIO_1_EPWM1_B);

    /* eCAP Initialization */
    ECAP_init();
    /* ePWM Initialization */
    EPWM_init();
    /* Initialize counters: */
    cap2Count = 0U;
    cap3Count = 0U;
    cap4Count = 0U;
    ecap1IntCount = 0U;
    ecap1PassCount = 0U;
    epwm1PeriodCount = 0U;

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(ECAP1_IRQn, &ECAP1_handler);
    /* Enable the s2 interrupt signals. Enable global interrupts.*/
    Interrupt_enable(ECAP1_IRQn);

    /* Debug information printing */
    printf("eCAP example 2 capture pwm start!\n");

    /* Loop indefinitely */
    while(1)
    {
        Delay_ms(1000);
    }
}

/**
 * @brief  EPWM Initialization
 * @note   Configure ePWM
 */
void EPWM_init (void)
{
    SYSCON_UNLOCK;
    /* Disable sync(Freeze clock to PWM as well) */
    SYSCON_setTbClkSync(SYSCON, DISABLE);
    /*
     * Configure ePWM
     *       Counter runs in up-count mode.
     *       Action qualifier will toggle output on period match
     */
    EPWM_setTimeBaseCounterMode(EPWM1, EPWM_COUNTER_MODE_UP);
    EPWM_setTimeBasePeriod(EPWM1, PWM1_TIMER_MIN);
    EPWM_setPhaseShift(EPWM1, 0U);
    EPWM_setActionQualifierAction(EPWM1,
                                  EPWM_AQ_OUTPUT_A,
                                  EPWM_AQ_OUTPUT_TOGGLE,
                                  EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    /*
     * Note: Please select a reasonable frequency division
     *       configuration according to the RCC_CFG2.EPWMCLKDIV
     *       configuration!
     */
    EPWM_setClockPrescaler(EPWM1,
                           EPWM_CLOCK_DIVIDER_1,
                           EPWM_HSCLOCK_DIVIDER_4);

    epwm1TimerDirection = EPWM_TIMER_UP;

    /* Enable sync and clock to PWM */
    SYSCON_setTbClkSync(SYSCON, ENABLE);;
    SYSCON_LOCK;
}

void ECAP1_handler (void)
{
    /*
     * Get the capture counts. Each capture should be 4x the ePWM count
     * because of the ePWM clock divider.
     */
    cap2Count = ECAP_getEventTimeStamp(myECAP1, ECAP_EVENT_2);
    cap3Count = ECAP_getEventTimeStamp(myECAP1, ECAP_EVENT_3);
    cap4Count = ECAP_getEventTimeStamp(myECAP1, ECAP_EVENT_4);
    /* Compare the period value with the captured count */
    epwm1PeriodCount = EPWM_getTimeBasePeriod(EPWM1);

    if (firstInterrupt == true)
    {
        firstInterrupt = false;
    }
    else
    {
        if(cap2Count > ((epwm1PeriodCount *4) + 4) ||
        cap2Count < ((epwm1PeriodCount *4) - 4))
        {
            error();
        }

        if(cap3Count > ((epwm1PeriodCount *4) + 4) ||
        cap3Count < ((epwm1PeriodCount *4) - 4))
        {
            error();
        }

        if(cap4Count > ((epwm1PeriodCount *4) + 4) ||
        cap4Count < ((epwm1PeriodCount *4) - 4))
        {
            error();
        }
    }

    ecap1IntCount++;
    /*
     * Keep track of the ePWM direction and adjust period accordingly to
     * generate a variable frequency PWM.
     */
    if(epwm1TimerDirection == EPWM_TIMER_UP)
    {
        if(epwm1PeriodCount < PWM1_TIMER_MAX)
        {
            EPWM_setTimeBasePeriod(EPWM1, ++epwm1PeriodCount);
        }
        else
        {
            epwm1TimerDirection = EPWM_TIMER_DOWN;
            EPWM_setTimeBasePeriod(EPWM1, ++epwm1PeriodCount);
        }
    }
    else
    {
        if(epwm1PeriodCount > PWM1_TIMER_MIN)
        {
            EPWM_setTimeBasePeriod(EPWM1, --epwm1PeriodCount);
        }
        else
        {
            epwm1TimerDirection = EPWM_TIMER_UP;
            EPWM_setTimeBasePeriod(EPWM1, ++epwm1PeriodCount);
        }
    }
    /* Count correct captures */
    ecap1PassCount++;
    /* Clear interrupt flags for more interrupts. */
    ECAP_clearInterrupt(myECAP1, ECAP_ECCLR_CEVT4_M);
    ECAP_clearGlobalInterrupt(myECAP1);
    __DSB();
    /* Start eCAP */
    ECAP_reArm(myECAP1);
}

/**
 * @brief  error
 * @note   Error function
 */
void error (void)
{
    __asm("BKPT #0");
}
