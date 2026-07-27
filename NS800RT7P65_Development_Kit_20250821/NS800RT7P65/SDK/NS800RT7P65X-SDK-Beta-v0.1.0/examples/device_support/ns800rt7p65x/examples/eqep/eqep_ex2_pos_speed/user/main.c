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
#include "eqep_ex2_calculation.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)

#define TB_CLK             EPWMClock
#define PWM_CLK            5000U
#define PRD_VAL            (TB_CLK / (PWM_CLK * 2))  // Calculate value period value
                                                     // for up-down count mode
/*
 * Note that DEV_SYSCLK_FREEQ = EPWMClock.
 * If you change the main frequency(SystemCoreClock),
 * DEV_SYSCLK_FREEQ must also be changed to the corresponding frequency.
 */
#define DEV_SYSCLK_FREQ   200000000U
// 1 / 4000
#define MECH_SCALER     (4000U)
// 2 pole pairs in this example
#define POLE_PAIRS      2
// Angular offset between encoder and Phase A
#define CAL_ANGLE       0
// See Equation 5 in eqep_ex2_calculation.c
#define SPEED_SCALER    ((((uint64_t)32 * DEV_SYSCLK_FREQ / 64) * 60) / MECH_SCALER)


/*******************************************************************************
 * Variables
 ******************************************************************************/
PosSpeed_Object posSpeed =
{
    0, 0, 0, 0,     // Initialize outputs to zero
    MECH_SCALER,    // mechScaler
    POLE_PAIRS,     // polePairs
    CAL_ANGLE,      // calAngle
    SPEED_SCALER,   // speedScaler
    0, 0, 0, 0      // Initialize outputs to zero
};

volatile uint16_t interruptCount = 0;
uint32_t count =0;  // counter to check measurement gets saturated
volatile uint32_t pass=0, fail =0; // Pass or fail indicator

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void EPWM1_handler (void);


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
    /* Enable interrupt when the counter is equal to 0 */
    EPWM_setInterruptSource(EPWM1, EPWM_INT_TBCTR_PERIOD);
    EPWM_enableInterrupt(EPWM1);
    /* Interrupt on first event */
    EPWM_setInterruptEventCount(EPWM1, 1);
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
     * - Setup LED pins, Key pins and Serial Communication Interface pins
     * - Initialize GPIOs for EQEP
     * - Setup eQEP1, configuring the unit timer and quadrature capture units
     */
    Board_init();

    GPIO_setPinConfig(GPIO_4_GPIO4);
    GPIO_setAnalogMode(GPIO_4, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_4, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_4, GPIO_QUAL_SYNC);
    GPIO_setDriveLevel(GPIO_4, GPIO_DRV_MAX);
    GPIO_clearPin(GPIO_4);
    GPIO_setDirectionMode(GPIO_4, GPIO_DIR_MODE_OUT);

    /* EQEP Initialization */
    EQEP_init();
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(EPWM1_INT_IRQn, &EPWM1_handler);
    /* Setup ePWM1 to generate a 5 kHz signal to be an input to the eQEP */
    EPWM_init();
    /* Enable the interrupt signals. Enable global interrupts.*/
    Interrupt_enable(EPWM1_INT_IRQn);

    /* Debug information printing */
    printf("Eqep example 2 pos speed start!\n");

    /* Loop indefinitely */
    while(1)
    {
        Delay_ms(1000);
        {
            printf("p %u, f %u\n", pass, fail);
        }
    }

}

void EPWM1_handler (void)
{
    uint16_t i;

    /* Position speed and measurement */
    PosSpeed_calculate(&posSpeed, &count);

    /*
     * Comparing the eQEP measured frequency with the ePWM frequency
     * After count becomes 3 , eQEP measurement gets saturated and if
     * measure speed is 5 more or less than input speed then pass = 1
     */
    if (count >= 2)
    {
        if (((posSpeed.speedRPMFR - 300) < 5) && ((posSpeed.speedRPMFR - 300) > -5))
        {
            pass = 1;
            fail = 0;
        }
        else
        {
            fail = 1;
            pass = 0;
        }
    }

    /* Control loop for position control and speed control */
    interruptCount++;
    if (interruptCount == 1000)
    {
        /* Pulse index signal (1 pulse/rev) */
        GPIO_setPin(GPIO_4);
        for (i = 0; i < 700; i++)
        {
            ;
        }
        GPIO_clearPin(GPIO_4);
    }

    /* Clear interrupt flag and issue ACK */
    EPWM_clearEventTriggerInterruptFlag(EPWM1);
}
