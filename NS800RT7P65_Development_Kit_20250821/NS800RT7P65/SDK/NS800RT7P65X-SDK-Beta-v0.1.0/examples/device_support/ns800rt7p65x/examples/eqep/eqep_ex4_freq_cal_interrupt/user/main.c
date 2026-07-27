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
 * v1.0.1|Alex-J|2025/05/27|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "eqep_config.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)

#define PWM_CLK            5000U
#define PRD_VAL            (EPWMClock / (PWM_CLK * 2))  // Calculate value period value
                                                              // for up-down count mode
#define UNIT_PERIOD        10000U    // Specify the unit timeout period in
                                     // microseconds


/*******************************************************************************
 * Variables
 ******************************************************************************/
volatile uint32_t oldcount = 0; // stores the previous position counter value
volatile int32_t freq      = 0; // measured frequency using eQEP
volatile uint32_t count    = 0; // just to make sure measured frequency gets saturated
volatile uint32_t pass_sta = 0; // test pass or fail indicator
volatile uint32_t fail_sta = 0;

volatile uint32_t pass     = 0;
volatile uint32_t fail     = 0;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void EQEP_handler (void);


/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief  Function to configure ePWM1 to generate a 5 kHz signal.
 */
void EPWM_init (void)
{
    /* EPWM1A  GPIO configuration */
    GPIO_setPinConfig(GPIO_0_EPWM1_A);
    GPIO_setAnalogMode(GPIO_0, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_0, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_0, GPIO_QUAL_SYNC);
    /* EPWM1B  GPIO configuration */
    GPIO_setPinConfig(GPIO_1_EPWM1_B);
    GPIO_setAnalogMode(GPIO_1, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_1, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_1, GPIO_QUAL_SYNC);

    SYSCON_UNLOCK;
    /* Disable sync(Freeze clock to PWM as well) */
    SYSCON_setTbClkSync(SYSCON, DISABLE);

    /* Set phase shift to 0 and clear the time base counter */
    EPWM_setPhaseShift(EPWM1, 0);
    EPWM_setTimeBaseCounter(EPWM1, 0);
    /* Disable the shadow load; the load will be immediate instead */
    EPWM_disableCounterCompareShadowLoadMode(EPWM1, EPWM_COUNTER_COMPARE_A);
    EPWM_disableCounterCompareShadowLoadMode(EPWM1, EPWM_COUNTER_COMPARE_B);
    /* Set the compare A value to half the period value, compare B to 0 */
    EPWM_setCounterCompareValue(EPWM1, EPWM_COUNTER_COMPARE_A, PRD_VAL/2);
    EPWM_setCounterCompareValue(EPWM1, EPWM_COUNTER_COMPARE_B, 0);
    /*
     * Set action qualifier behavior on compare A events
     * - EPWM1A --> 1 when CTR = CMPA and increasing
     * - EPWM1A --> 0 when CTR = CMPA and decreasing
     */
    EPWM_setActionQualifierAction(EPWM1, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(EPWM1, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    /*
     * Set action qualifier behavior on compare B events
     * - EPWM1A --> 1 when CTR = PRD and increasing
     * - EPWM1A --> 0 when CTR = 0 and decreasing
     */
    EPWM_setActionQualifierAction(EPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(EPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    /* Set the time base clock prescaler to /1 */
    EPWM_setClockPrescaler(EPWM1, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_1);
    /* Set the period value; don't shadow the register */
    EPWM_setPeriodLoadMode(EPWM1, EPWM_PERIOD_DIRECT_LOAD);
    EPWM_setTimeBasePeriod(EPWM1, PRD_VAL);
    /* Put the time base counter into up-down count mode */
    EPWM_setTimeBaseCounterMode(EPWM1, EPWM_COUNTER_MODE_UP_DOWN);
    /* Enable sync and clock to PWM */
    SYSCON_setTbClkSync(SYSCON, ENABLE);
    SYSCON_LOCK;
}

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
       - Setup LED pins, Key pins and Serial Communication Interface pins
       - Initialize GPIOs for EQEP
       - Setup eQEP1, configuring the unit timer and quadrature capture units
     */
    Board_init();
    /* Setup ePWM1 to generate a 5 kHz signal to be an input to the eQEP */
    EPWM_init();
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(myEQEP_IRQn, &EQEP_handler);
    /* Enable the EQEP1 interrupt signals. Enable global interrupts.*/
    Interrupt_enable(myEQEP_IRQn);
    /* EQEP1 Initialization */
    EQEP_init();

    /* Debug information printing */
    printf("Eqep example 4 frequency calculation interrupt start!\n");

    /* Loop indefinitely */
    while(1)
    {
        Delay_ms(1000);
        {
            printf("p %u, f %u\n", pass, fail);
        }
    }

}

//__attribute__ ((section (".dtcm") )) void EQEP_handler (void)
void EQEP_handler (void)
{
    uint32_t temp = 0, newcount = 0;
    /* increment count value so to wait for frequency saturation */
    count++;
    /* new position counter value */
    newcount = EQEP_getPositionLatch(myEQEP);
    temp     = newcount;


    /*  Calculates the number of position counts in unit time */
    if (newcount >= oldcount)
        newcount = newcount - oldcount;
    else
        newcount = (0xFFFFFFFF - oldcount) + newcount;

    /* Stores the current position count value to oldcount variable */
    oldcount = temp;

    /* Frequency calculation equation i.e
       freq = ((position counts) * 1000000 )/ (2 * Unit_time (in microseconds))
     */
    freq     = (newcount * (uint32_t)1000000) / (2 * (uint32_t)UNIT_PERIOD);


    /* Compares the measured frequency with input frequency */
    if (count >= 3)
    {
        if (((freq - (int32_t)PWM_CLK) < 55) && ((freq - (int32_t)PWM_CLK) > -55))
        {
            pass_sta = 1;fail_sta = 0;
            pass = count;
            GPIO_setPin(BOARD_LED1_PIN);
        }
        else
        {
            fail_sta = 1;pass_sta = 0;
            fail = count;
            GPIO_setPin(BOARD_LED2_PIN);
        }
    }

    /* Clears the interrupt flag */
    EQEP_clearInterruptStatus(myEQEP, (EQEP_INT_UNIT_TIME_OUT << 1));
    __DSB();
}

//void EQEP1_IRQHandler(void)
//{
//    uint32_t temp = 0, newcount = 0;
//    /* increment count value so to wait for frequency saturation */
//    count++;
//    /* new position counter value */
//    newcount = EQEP_getPositionLatch(EQEP1);
//    temp     = newcount;


//    /*  Calculates the number of position counts in unit time */
//    if (newcount >= oldcount)
//        newcount = newcount - oldcount;
//    else
//        newcount = (0xFFFFFFFF - oldcount) + newcount;

//    /* Stores the current position count value to oldcount variable */
//    oldcount = temp;

//    /* Frequency calculation equation i.e
//       freq = ((position counts) * 1000000 )/ (2 * Unit_time (in microseconds))
//     */
//    freq     = (newcount * (uint32_t)1000000) / (2 * (uint32_t)UNIT_PERIOD);


//    /* Compares the measured frequency with input frequency */
//    if (count >= 2)
//    {
//        if (((freq - (int32_t)PWM_CLK) < 55) && ((freq - (int32_t)PWM_CLK) > -55))
//        {
//            pass_sta = 1;fail_sta = 0;
//            pass = count;
//            GPIO_togglePin(BOARD_LED5_PIN);
//        }
//        else
//        {
//            fail_sta = 1;pass_sta = 0;
//            fail = count;
//            GPIO_togglePin(BOARD_LED4_PIN);
//        }
//    }

//    /* Clears the interrupt flag */
//    EQEP_clearInterruptStatus(EQEP1, (EQEP_INT_UNIT_TIME_OUT << 1));
//    __DSB();
//}

