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
#include "eqep_ex3_calculation.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)

#define PWM_CLK            5000U
#define PRD_VAL            (EPWMClock / (PWM_CLK * 2))  // Calculate value period value
                                                              // for up-down count mode
/*
 * Note that DEV_SYSCLK_FREEQ = EPWMClock.
 * If you change the main frequency(SystemCoreClock),
 * DEV_SYSCLK_FREEQ must also be changed to the corresponding frequency.
 */
#define DEV_SYSCLK_FREQ    200000000U

#define BASE_FREQ          10000U  // Base/max frequency is 10 kHz

#define FREQ_SCALER_PR     (((DEV_SYSCLK_FREQ / 128) * 8) / (2 * BASE_FREQ))  // See Equation 5
                                                                               // in eqep_ex1_calculation.c

#define FREQ_SCALER_FR     ((BASE_FREQ * 2) / 100)  // See Equation 2 in eqep_ex1_calculation.c


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t count         = 0; // just to make sure measured frequency gets saturated
volatile uint32_t pass = 0;
volatile uint32_t fail = 0;

FreqCal_Object freq    = {
    FREQ_SCALER_PR, // freqScalerPR
    FREQ_SCALER_FR, // freqScalerFR
    BASE_FREQ,      // baseFreq
    0,              // Initialize outputs to zero
    0,              // Initialize outputs to zero
    0,              // Initialize outputs to zero
    0,              // Initialize outputs to zero
    0               // Initialize outputs to zero
};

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
    // GPIO_setPinConfig(GPIO_1_EPWM1_B);
    // GPIO_setAnalogMode(GPIO_1, GPIO_ANALOG_DISABLED);
    // GPIO_setPadConfig(GPIO_1, GPIO_PIN_TYPE_STD);
    // GPIO_setQualificationMode(GPIO_1, GPIO_QUAL_SYNC);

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
    // EPWM_setCounterCompareValue(EPWM1, EPWM_COUNTER_COMPARE_B, 0);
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
    // EPWM_setActionQualifierAction(EPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    // EPWM_setActionQualifierAction(EPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);

    /* Configure EPWM1B to be complementary to EPWM1A */
    EPWM_setDeadBandDelayPolarity(EPWM1, EPWM_DB_FED, EPWM_DB_POLARITY_ACTIVE_LOW);
    EPWM_setDeadBandDelayMode(EPWM1, EPWM_DB_FED, true);
    EPWM_setDeadBandDelayMode(EPWM1, EPWM_DB_RED, true);

    /* Enable interrupt when the counter is equal to 0 */
    EPWM_setInterruptSource(EPWM1, EPWM_INT_TBCTR_ZERO);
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
    /*
     * Configures ePWM1A output (GPIO0) as input to ePWM XBAR using ZInput XBAR
     * And then routs this signal to PWMXBAR.1
     */
    XBAR_enableEPWMMux(XBAR, XBAR_TRIPA1, XBAR_MUX01);
    XBAR_setInputPin(XBAR, XBAR_INPUT1, 0);
    XBAR_setEPWMMuxConfig(XBAR, XBAR_TRIPA1, XBAR_EPWM_MUX01_INPUTXBAR1_INPUT1);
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
    printf("Eqep example 3 epwm xbar start!\n");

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
    /* Checks for events and calculates frequency. */
    FreqCal_calculate(&freq, &count);
    /*
     * Comparing the eQEP measured frequency with the ePWM frequency
     * After count becomes 3 , eQEP measurement gets saturated and
     * classifying pass = 1 if measured frequency is 50 more or
     * less than input
     */
    if (count >= 3)
    {
        if (((freq.freqHzFR - (int32_t)PWM_CLK) < 50) && ((freq.freqHzFR - (int32_t)PWM_CLK) > -50))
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

    /* Clear interrupt flag and issue ACK */
    EPWM_clearEventTriggerInterruptFlag(EPWM1);
}
