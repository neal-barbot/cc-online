/**
  * @file       main.c
  * @author     Favian
  * @version    v1.0.0
  * @date       2025/05/19
  * @brief      This example demonstrates use of finite state machines (FSMs) and counters
  *             to implement a simple glitch filter which might, for example, be applied
  *             to an incoming GPIO signal to remove unwanted short duration pulses.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther |Date     |Describe
  * -------|-------|---------|-----------------
  * v1.0.0 |Favian |2025/5/19|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#include "main.h"
#include "clb_config.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)

/**************************** GPIO Configurations *****************************/
/* EPWM1 -> myEPWM1 Pinmux */
/* EPWM1_A - GPIO Settings */
#define GPIO_PIN_EPWM1_A                        0
#define myEPWM1_EPWMA_GPIO                      GPIO_0
#define myEPWM1_EPWMA_PIN_CONFIG                GPIO_0_EPWM1_A
/* EPWM1_B - GPIO Settings */
#define GPIO_PIN_EPWM1_B                        1
#define myEPWM1_EPWMB_GPIO                      GPIO_1
#define myEPWM1_EPWMB_PIN_CONFIG                GPIO_1_EPWM1_B

/**************************** CLB Configurations *****************************/
#define myTILE1                             CLB1

/**************************** EPWM Configurations *****************************/
#define myEPWM1                                 EPWM1
#define myEPWM1_TBPRD                           0xFFFF
#define myEPWM1_COUNTER_MODE                    EPWM_COUNTER_MODE_STOP_FREEZE
#define myEPWM1_TBPHS                           0
#define myEPWM1_CMPA                            0xFFF
#define myEPWM1_CMPB                            0xFFF
#define myEPWM1_TZA_ACTION                      EPWM_TZ_ACTION_HIGH_Z
#define myEPWM1_TZB_ACTION                      EPWM_TZ_ACTION_HIGH_Z
#define myEPWM1_INTERRUPT_SOURCE                EPWM_INT_TBCTR_DISABLED

#define MODE_CHG_COUNT                          5U


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t ccount = 0UL;
uint16_t cglitch = 6U;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void CLB_init(void);
static void EPWM_init(void);
static void GPIO_init(void);


/*******************************************************************************
 * Functions
 ******************************************************************************/
/**
  * @brief  Main function
  * @return int  Force return 0
  */
int main(void)
{
    /* Initialize device clock and peripherals */
    Device_init();
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Disable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, false);
    SYSCON_LOCK;
    /* Enable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, true);
    SYSCON_LOCK;
    /* CLB Initialization */
    CLB_init();
    /* EPWM Initialization */
    EPWM_init();
    /* GPIO Initialization */
    GPIO_init();

    initTILE1(myTILE1);
    CLB_enableCLB(myTILE1);
    CLB_setOutputMask(myTILE1, 0x1, true);

    EPWM_setTimeBaseCounterMode(myEPWM1, EPWM_COUNTER_MODE_UP);

    /* Loop indefinitely */
    while (1)
    {
        if (ccount++ > MODE_CHG_COUNT)
        {
            EPWM_setCounterCompareValue(myEPWM1, EPWM_COUNTER_COMPARE_A, cglitch);
            EPWM_setCounterCompareValue(myEPWM1, EPWM_COUNTER_COMPARE_B, cglitch);
            ccount = 0;
        }
        Delay_ms(100);
    }
}

/**
  * @brief  GPIO Configurations
  */
static void GPIO_init (void)
{
    /* PinMux for modules assigned to CPU1 */

    /* EPWM1 -> myEPWM1 Pinmux */
    GPIO_setAnalogMode(myEPWM1_EPWMA_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM1_EPWMA_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM1_EPWMA_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM1_EPWMA_GPIO, GPIO_QUAL_SYNC);

    GPIO_setAnalogMode(myEPWM1_EPWMB_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM1_EPWMB_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM1_EPWMB_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM1_EPWMB_GPIO, GPIO_QUAL_SYNC);
}

/**
  * @brief  EPWM Configurations
  */
static void EPWM_init (void)
{
    /* EPWM1 configurations */
    EPWM_setClockPrescaler(myEPWM1, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_1);
    EPWM_setTimeBasePeriod(myEPWM1, myEPWM1_TBPRD);
    EPWM_setTimeBaseCounter(myEPWM1, 0);
    EPWM_setTimeBaseCounterMode(myEPWM1, myEPWM1_COUNTER_MODE);
    EPWM_disablePhaseShiftLoad(myEPWM1);
    EPWM_setPhaseShift(myEPWM1, 0);
    EPWM_setCounterCompareValue(myEPWM1, EPWM_COUNTER_COMPARE_A, myEPWM1_CMPA);
    EPWM_setCounterCompareShadowLoadMode(myEPWM1, EPWM_COUNTER_COMPARE_A, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM1, EPWM_COUNTER_COMPARE_B, myEPWM1_CMPB);
    EPWM_setCounterCompareShadowLoadMode(myEPWM1, EPWM_COUNTER_COMPARE_B, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH,      EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW,       EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH,      EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_LOW,       EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM1, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM1);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM1, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM1);
}

/**
  * @brief  CLB Configurations
  */
static void CLB_init(void)
{
    CLB_setOutputMask(myTILE1, (0UL << 0UL), true);
    CLB_enableOutputMaskUpdates(myTILE1);
    /* myTILE1 SPI Buffer Configuration */
    CLB_disableSPIBufferAccess(myTILE1);
    CLB_configSPIBufferLoadSignal(myTILE1, 0);
    CLB_configSPIBufferShift(myTILE1, 0);
    /* myTILE1 CLB_IN0 initialization */
    /* The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE1, CLB_IN0, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE1, CLB_IN0, CLB_GLOBAL_IN_MUX_EPWM1A);
    CLB_configGPInputMux(myTILE1, CLB_IN0, CLB_GP_IN_MUX_EXTERNAL);
    CLB_enableSynchronization(myTILE1, CLB_IN0);
    CLB_selectInputFilter(myTILE1, CLB_IN0, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE1, CLB_IN0);
    CLB_setGPREG(myTILE1,0);
}
