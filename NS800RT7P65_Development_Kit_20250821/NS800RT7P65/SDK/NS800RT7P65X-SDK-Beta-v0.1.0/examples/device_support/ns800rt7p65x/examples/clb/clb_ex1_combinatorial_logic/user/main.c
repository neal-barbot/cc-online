/**
  * @file       main.c
  * @author     Favian
  * @version    v1.0.0
  * @date       2025/05/15
  * @brief      The objective of this example is to prevent simultaneous high
  *             or low outputs on a PWM pair. PWM modules 1 and 2 are
  *             configured to generate identical waveforms based on a fixed
  *             frequency up-count mode.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther |Date     |Describe
  * -------|-------|---------|-----------------
  * v1.0.0 |Favian |2025/5/15|create this file.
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
/* EPWM1_A - GPIO Settings */
#define GPIO_PIN_EPWM1_A                    0
#define myEPWM1_EPWMA_GPIO                  GPIO_0
#define myEPWM1_EPWMA_PIN_CONFIG            GPIO_0_EPWM1_A
/* EPWM1_B - GPIO Settings */
#define GPIO_PIN_EPWM1_B                    1
#define myEPWM1_EPWMB_GPIO                  GPIO_1
#define myEPWM1_EPWMB_PIN_CONFIG            GPIO_1_EPWM1_B

/* EPWM2_A - GPIO Settings */
#define GPIO_PIN_EPWM2_A                    2
#define myEPWM2_EPWMA_GPIO                  GPIO_2
#define myEPWM2_EPWMA_PIN_CONFIG            GPIO_2_EPWM2_A
/* EPWM2_B - GPIO Settings */
#define GPIO_PIN_EPWM2_B                    3
#define myEPWM2_EPWMB_GPIO                  GPIO_3
#define myEPWM2_EPWMB_PIN_CONFIG            GPIO_3_EPWM2_B

/**************************** CLB Configurations *****************************/
#define myTILE1                             CLB1

/**************************** EPWM Configurations *****************************/
/* EPWM1 Configurations */
#define myEPWM1                             EPWM1
#define myEPWM1_TBPRD                       2000
#define myEPWM1_COUNTER_MODE                EPWM_COUNTER_MODE_UP
#define myEPWM1_TBPHS                       0
#define myEPWM1_CMPA                        1333
#define myEPWM1_CMPB                        667
#define myEPWM1_INTERRUPT_SOURCE            EPWM_INT_TBCTR_ZERO
/* EPWM2 Configurations */
#define myEPWM2                             EPWM2
#define myEPWM2_TBPRD                       2000
#define myEPWM2_COUNTER_MODE                EPWM_COUNTER_MODE_UP
#define myEPWM2_TBPHS                       0
#define myEPWM2_CMPA                        1333
#define myEPWM2_CMPB                        667
#define myEPWM2_INTERRUPT_SOURCE            EPWM_INT_TBCTR_DISABLED


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t mode = 2;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void CLB_init(void);
static void EPWM_init(void);
static void GPIO_init(void);
static void epwm1_INT_ISR(void);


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
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();
    /* CLB Initialization */
    CLB_init();
    /* EPWM Initialization */
    EPWM_init();
    /* GPIO Initialization */
    GPIO_init();

    initTILE1(myTILE1);
    CLB_enableCLB(myTILE1);
    CLB_setGPREG(myTILE1, mode);
    CLB_setOutputMask(myTILE1, 0x5, true);
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt Settings for EPWM1_INT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM1_INT_IRQn, &epwm1_INT_ISR);
    Interrupt_enable(EPWM1_INT_IRQn);
    /* Loop indefinitely */
    while (1)
    {
        __NOP();
    }
}

/**
  * @brief  Handle EPWM1 IRQ
  */
static void epwm1_INT_ISR (void)
{
    EPWM_clearEventTriggerInterruptFlag(myEPWM1);
    CLB_setGPREG(myTILE1, mode & 3UL);
    __DSB();
}

/**
  * @brief  GPIO Configurations
  */
static void GPIO_init (void)
{
    /* EPWM1 -> myEPWM1 Pinmux */
    GPIO_setAnalogMode(myEPWM1_EPWMA_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM1_EPWMA_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM1_EPWMA_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM1_EPWMA_GPIO, GPIO_QUAL_SYNC);

    GPIO_setAnalogMode(myEPWM1_EPWMB_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM1_EPWMB_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM1_EPWMB_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM1_EPWMB_GPIO, GPIO_QUAL_SYNC);

    /* EPWM2 -> myEPWM2 Pinmux */
    GPIO_setAnalogMode(myEPWM2_EPWMA_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM2_EPWMA_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM2_EPWMA_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM2_EPWMA_GPIO, GPIO_QUAL_SYNC);

    GPIO_setAnalogMode(myEPWM2_EPWMB_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM2_EPWMB_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM2_EPWMB_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM2_EPWMB_GPIO, GPIO_QUAL_SYNC);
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
    EPWM_setPhaseShift(myEPWM1, myEPWM1_TBPHS);
    EPWM_enableSyncOutPulseSource(myEPWM1, EPWM_SYNC_OUT_PULSE_ON_CNTR_ZERO);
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
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_TOGGLE,    EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM1, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM1);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM1, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM1);
    EPWM_enableInterrupt(myEPWM1);
    EPWM_setInterruptSource(myEPWM1, myEPWM1_INTERRUPT_SOURCE);
    EPWM_setInterruptEventCount(myEPWM1, 3);

    /* EPWM2 configurations */
    EPWM_setClockPrescaler(myEPWM2, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_1);
    EPWM_setTimeBasePeriod(myEPWM2, myEPWM2_TBPRD);
    EPWM_setTimeBaseCounter(myEPWM2, 0);
    EPWM_setTimeBaseCounterMode(myEPWM2, myEPWM2_COUNTER_MODE);
    EPWM_enablePhaseShiftLoad(myEPWM2);
    EPWM_setPhaseShift(myEPWM2, myEPWM2_TBPHS);
    EPWM_setCounterCompareValue(myEPWM2, EPWM_COUNTER_COMPARE_A, myEPWM2_CMPA);
    EPWM_setCounterCompareShadowLoadMode(myEPWM2, EPWM_COUNTER_COMPARE_A, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM2, EPWM_COUNTER_COMPARE_B, myEPWM2_CMPB);
    EPWM_setCounterCompareShadowLoadMode(myEPWM2, EPWM_COUNTER_COMPARE_B, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH,      EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW,       EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_TOGGLE,    EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM2, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM2);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM2, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM2);
}

/**
  * @brief  CLB Configurations
  */
static void CLB_init (void)
{
    CLB_setOutputMask(myTILE1, 0UL << 0UL, true);
    CLB_enableOutputMaskUpdates(myTILE1);
    /* myTILE1 Data Buffer Configuration */
    CLB_disableSPIBufferAccess(myTILE1);
    CLB_configSPIBufferLoadSignal(myTILE1, 0);
    CLB_configSPIBufferShift(myTILE1, 0);

    /* myTILE1 CLB_IN0 initialization
    The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE1, CLB_IN0, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE1, CLB_IN0, CLB_GLOBAL_IN_MUX_EPWM1A);
    CLB_configGPInputMux(myTILE1, CLB_IN0, CLB_GP_IN_MUX_GP_REG);
    CLB_selectInputFilter(myTILE1, CLB_IN0, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE1, CLB_IN0);
    /* myTILE1 CLB_IN1 initialization
    The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE1, CLB_IN1, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE1, CLB_IN1, CLB_GLOBAL_IN_MUX_EPWM1A);
    CLB_configGPInputMux(myTILE1, CLB_IN1, CLB_GP_IN_MUX_GP_REG);
    CLB_selectInputFilter(myTILE1, CLB_IN1, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE1, CLB_IN1);
    /* myTILE1 CLB_IN2 initialization
    The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE1, CLB_IN2, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE1, CLB_IN2, CLB_GLOBAL_IN_MUX_EPWM1A);
    CLB_configGPInputMux(myTILE1, CLB_IN2, CLB_GP_IN_MUX_EXTERNAL);
    CLB_enableSynchronization(myTILE1, CLB_IN2);
    CLB_selectInputFilter(myTILE1, CLB_IN2, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE1, CLB_IN2);
    /* myTILE1 CLB_IN3 initialization
    The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE1, CLB_IN3, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE1, CLB_IN3, CLB_GLOBAL_IN_MUX_EPWM1B);
    CLB_configGPInputMux(myTILE1, CLB_IN3, CLB_GP_IN_MUX_EXTERNAL);
    CLB_enableSynchronization(myTILE1, CLB_IN3);
    CLB_selectInputFilter(myTILE1, CLB_IN3, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE1, CLB_IN3);
    CLB_setGPREG(myTILE1,0);
}

