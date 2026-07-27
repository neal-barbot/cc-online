/**
  * @file       main.c
  * @author     Favian
  * @version    v1.0.0
  * @date       2025/05/21
  * @brief      This example uses the counter, FSM, and HLC sub-modules of the CLB to implement
  *             an event timing feature which detects whether an interrupt service routine
  *             takes too long to respond to an interrupt. The example configures four PWM
  *             modules to operate in up-count mode and generate a low-to-high edge on a timer
  *             zero match event. The zero match event also triggers a PWM ISR which, for the
  *             purposes of this example, contains a dummy payload of variable length. At the
  *             end of the ISR, a write operation takes place to a CLB GP register to indicate
  *             the ISR has ended.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther |Date     |Describe
  * -------|-------|---------|-----------------
  * v1.0.0 |Favian |2025/5/21|create this file.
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
#define GPIO_PIN_EPWM1_A            0
#define myEPWM1_EPWMA_GPIO          GPIO_0
#define myEPWM1_EPWMA_PIN_CONFIG    GPIO_0_EPWM1_A
/* EPWM1_B - GPIO Settings */
#define GPIO_PIN_EPWM1_B            1
#define myEPWM1_EPWMB_GPIO          GPIO_1
#define myEPWM1_EPWMB_PIN_CONFIG    GPIO_1_EPWM1_B

/* EPWM2 -> myEPWM2 Pinmux */
/* EPWM2_A - GPIO Settings */
#define GPIO_PIN_EPWM2_A            2
#define myEPWM2_EPWMA_GPIO          GPIO_2
#define myEPWM2_EPWMA_PIN_CONFIG    GPIO_2_EPWM2_A
/* EPWM2_B - GPIO Settings */
#define GPIO_PIN_EPWM2_B            3
#define myEPWM2_EPWMB_GPIO          GPIO_3
#define myEPWM2_EPWMB_PIN_CONFIG    GPIO_3_EPWM2_B

/* EPWM3 -> myEPWM3 Pinmux */
/* EPWM3_A - GPIO Settings */
#define GPIO_PIN_EPWM3_A            4
#define myEPWM3_EPWMA_GPIO          GPIO_4
#define myEPWM3_EPWMA_PIN_CONFIG    GPIO_4_EPWM3_A
/* EPWM3_B - GPIO Settings */
#define GPIO_PIN_EPWM3_B            5
#define myEPWM3_EPWMB_GPIO          GPIO_5
#define myEPWM3_EPWMB_PIN_CONFIG    GPIO_5_EPWM3_B

/* EPWM4 -> myEPWM4 Pinmux */
/* EPWM4_A - GPIO Settings */
#define GPIO_PIN_EPWM4_A            6
#define myEPWM4_EPWMA_GPIO          GPIO_6
#define myEPWM4_EPWMA_PIN_CONFIG    GPIO_6_EPWM4_A
/* EPWM4_B - GPIO Settings */
#define GPIO_PIN_EPWM4_B            7
#define myEPWM4_EPWMB_GPIO          GPIO_7
#define myEPWM4_EPWMB_PIN_CONFIG    GPIO_7_EPWM4_B

/**************************** CLB Configurations *****************************/
#define myTILE1    CLB1
#define myTILE2    CLB2
#define myTILE3    CLB3
#define myTILE4    CLB4

/*************************** EPWM Configurations *****************************/
/* EPWM1 Configurations */
#define myEPWM1                     EPWM1
#define myEPWM1_TBPRD               20000U
#define myEPWM1_COUNTER_MODE        EPWM_COUNTER_MODE_STOP_FREEZE
#define myEPWM1_TBPHS               0
#define myEPWM1_CMPA                1933U
#define myEPWM1_CMPB                1933U
#define myEPWM1_INTERRUPT_SOURCE    EPWM_INT_TBCTR_ZERO
/* EPWM2 Configurations */
#define myEPWM2                     EPWM2
#define myEPWM2_TBPRD               25000U
#define myEPWM2_COUNTER_MODE        EPWM_COUNTER_MODE_STOP_FREEZE
#define myEPWM2_TBPHS               0
#define myEPWM2_CMPA                1933U
#define myEPWM2_CMPB                1933U
#define myEPWM2_INTERRUPT_SOURCE    EPWM_INT_TBCTR_ZERO
/* EPWM3 Configurations */
#define myEPWM3                     EPWM3
#define myEPWM3_TBPRD               30000U
#define myEPWM3_COUNTER_MODE        EPWM_COUNTER_MODE_STOP_FREEZE
#define myEPWM3_TBPHS               0
#define myEPWM3_CMPA                1933U
#define myEPWM3_CMPB                1933U
#define myEPWM3_INTERRUPT_SOURCE    EPWM_INT_TBCTR_ZERO
/* EPWM4 Configurations */
#define myEPWM4                     EPWM4
#define myEPWM4_TBPRD               35000U
#define myEPWM4_COUNTER_MODE        EPWM_COUNTER_MODE_STOP_FREEZE
#define myEPWM4_TBPHS               0
#define myEPWM4_CMPA                1933U
#define myEPWM4_CMPB                1933U
#define myEPWM4_INTERRUPT_SOURCE    EPWM_INT_TBCTR_ZERO

#define ESTOP0                      __asm("BKPT #0")

/************************ default interrupt payloads *************************/
#define ISR1_PAYLOAD         60U
#define ISR2_PAYLOAD         60U
#define ISR3_PAYLOAD         60U
#define ISR4_PAYLOAD         60U


/*******************************************************************************
 * Variables
 ******************************************************************************/
/* GPREG settings:
   bit 2 = enable
   bit 1 = ISR end flag
   bit 0 not used */
uint32_t gpreg1 = 4;
uint32_t gpreg2 = 4;
uint32_t gpreg3 = 4;
uint32_t gpreg4 = 4;

uint32_t payload_1 = ISR1_PAYLOAD;
uint32_t payload_2 = ISR2_PAYLOAD;
uint32_t payload_3 = ISR3_PAYLOAD;
uint32_t payload_4 = ISR4_PAYLOAD;

volatile uint16_t i = 0;
bool first_trip_1 = false;
bool first_trip_2 = false;
bool first_trip_3 = false;
bool first_trip_4 = false;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void CLB_init(void);
static void EPWM_init(void);
static void GPIO_init(void);
static void epwm1ISR(void);
static void epwm2ISR(void);
static void epwm3ISR(void);
static void epwm4ISR(void);
static void clb1ISR(void);
static void clb2ISR(void);
static void clb3ISR(void);
static void clb4ISR(void);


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
    initTILE1(myTILE2);
    initTILE1(myTILE3);
    initTILE1(myTILE4);
    CLB_enableCLB(myTILE1);
    CLB_enableCLB(myTILE2);
    CLB_enableCLB(myTILE3);
    CLB_enableCLB(myTILE4);
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt Settings for EPWM1_INT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM1_INT_IRQn, &epwm1ISR);
    Interrupt_register(EPWM2_INT_IRQn, &epwm2ISR);
    Interrupt_register(EPWM3_INT_IRQn, &epwm3ISR);
    Interrupt_register(EPWM4_INT_IRQn, &epwm4ISR);
    Interrupt_register(CLB1_IRQn, &clb1ISR);
    Interrupt_register(CLB2_IRQn, &clb2ISR);
    Interrupt_register(CLB3_IRQn, &clb3ISR);
    Interrupt_register(CLB4_IRQn, &clb4ISR);
    /* enable interrupts */
    Interrupt_enable(EPWM1_INT_IRQn);
    Interrupt_enable(EPWM2_INT_IRQn);
    Interrupt_enable(EPWM3_INT_IRQn);
    Interrupt_enable(EPWM4_INT_IRQn);
    Interrupt_enable(CLB1_IRQn);
    Interrupt_enable(CLB2_IRQn);
    Interrupt_enable(CLB3_IRQn);
    Interrupt_enable(CLB4_IRQn);

    /* enable CLB counters */
    CLB_setGPREG(myTILE1, gpreg1 | 0x2U);
    CLB_setGPREG(myTILE2, gpreg2 | 0x2U);
    CLB_setGPREG(myTILE3, gpreg3 | 0x2U);
    CLB_setGPREG(myTILE4, gpreg4 | 0x2U);
    CLB_setGPREG(myTILE1, gpreg1);
    CLB_setGPREG(myTILE2, gpreg2);
    CLB_setGPREG(myTILE3, gpreg3);
    CLB_setGPREG(myTILE4, gpreg4);

    /* start PWMs */
    EPWM_setTimeBaseCounterMode(myEPWM1, EPWM_COUNTER_MODE_UP);
    EPWM_setTimeBaseCounterMode(myEPWM2, EPWM_COUNTER_MODE_UP);
    EPWM_setTimeBaseCounterMode(myEPWM3, EPWM_COUNTER_MODE_UP);
    EPWM_setTimeBaseCounterMode(myEPWM4, EPWM_COUNTER_MODE_UP);
    /* Enable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, true);
    SYSCON_LOCK;
    /* Loop indefinitely */
    while (1)
    {
        __NOP();
    }
}

/**
  * @brief  Handle EPWM1 IRQ
  */
static void epwm1ISR(void)
{
    EPWM_clearEventTriggerInterruptFlag(myEPWM1);

   /* ISR payload */
    for (i=0; i<payload_1; i++)
    {
        ESTOP0;
    }

    /* pulse GPREG bit 2 to indicate ISR finished */
    CLB_setGPREG(myTILE1, gpreg1 | 0x00000002);
    __DSB();
    CLB_setGPREG(myTILE1, gpreg1);
}

/**
  * @brief  Handle EPWM2 IRQ
  */
static void epwm2ISR(void)
{
    EPWM_clearEventTriggerInterruptFlag(myEPWM2);

    /* ISR payload */
    for (i=0; i<payload_2; i++)
    {
        __asm(" NOP");
    }

    /* pulse GPREG bit 2 to indicate ISR finished */
    CLB_setGPREG(myTILE2, gpreg2 | 0x00000002);
    __DSB();
    CLB_setGPREG(myTILE2, gpreg2);
}

/**
  * @brief  Handle EPWM3 IRQ
  */
static void epwm3ISR(void)
{
    EPWM_clearEventTriggerInterruptFlag(myEPWM3);

    /* ISR payload */
    for (i=0; i<payload_3; i++)
    {
        __asm(" NOP");
    }

    /* pulse GPREG bit 2 to indicate ISR finished */
    CLB_setGPREG(myTILE3, gpreg3 | 0x00000002);
    __DSB();
    CLB_setGPREG(myTILE3, gpreg3);
}

/**
  * @brief  Handle EPWM4 IRQ
  */
static void epwm4ISR(void)
{
    EPWM_clearEventTriggerInterruptFlag(myEPWM4);

    /* ISR payload */
    for (i=0; i<payload_4; i++)
    {
        __asm(" NOP");
    }

    /* pulse GPREG bit 2 to indicate ISR finished */
    CLB_setGPREG(myTILE4, gpreg4 | 0x00000002);
    __DSB();
    CLB_setGPREG(myTILE4, gpreg4);
}

/**
  * @brief  Handle CLB1 IRQ
  */
static void clb1ISR(void)
{
    if (!first_trip_1)
    {
        first_trip_1 = true;
    }
    else
    {
        ESTOP0;
    }
    CLB_clearInterruptTag(myTILE1, CLB_INT_TAG_0);
    __DSB();
}

/**
  * @brief  Handle CLB2 IRQ
  */
static void clb2ISR(void)
{
    if (!first_trip_2)
    {
        first_trip_2 = true;
    }
    else
    {
        ESTOP0;
    }
    CLB_clearInterruptTag(myTILE2, CLB_INT_TAG_0);
    __DSB();
}

/**
  * @brief  Handle CLB3 IRQ
  */
static void clb3ISR(void)
{
    if (!first_trip_3)
    {
        first_trip_3 = true;
    }
    else
    {
        ESTOP0;
    }
    CLB_clearInterruptTag(myTILE3, CLB_INT_TAG_0);
    __DSB();
}

/**
  * @brief  Handle CLB4 IRQ
  */
static void clb4ISR(void)
{
    if (!first_trip_4)
    {
        first_trip_4 = true;
    }
    else
    {
        ESTOP0;
    }
    CLB_clearInterruptTag(myTILE4, CLB_INT_TAG_0);
    __DSB();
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

    /* EPWM2 -> myEPWM1 Pinmux */
    GPIO_setAnalogMode(myEPWM2_EPWMA_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM2_EPWMA_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM2_EPWMA_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM2_EPWMA_GPIO, GPIO_QUAL_SYNC);

    GPIO_setAnalogMode(myEPWM2_EPWMB_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM2_EPWMB_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM2_EPWMB_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM2_EPWMB_GPIO, GPIO_QUAL_SYNC);

    /* EPWM3 -> myEPWM1 Pinmux */
    GPIO_setAnalogMode(myEPWM3_EPWMA_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM3_EPWMA_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM3_EPWMA_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM3_EPWMA_GPIO, GPIO_QUAL_SYNC);

    GPIO_setAnalogMode(myEPWM3_EPWMB_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM3_EPWMB_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM3_EPWMB_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM3_EPWMB_GPIO, GPIO_QUAL_SYNC);

    /* EPWM4 -> myEPWM1 Pinmux */
    GPIO_setAnalogMode(myEPWM4_EPWMA_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM4_EPWMA_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM4_EPWMA_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM4_EPWMA_GPIO, GPIO_QUAL_SYNC);

    GPIO_setAnalogMode(myEPWM4_EPWMB_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM4_EPWMB_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM4_EPWMB_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM4_EPWMB_GPIO, GPIO_QUAL_SYNC);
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
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_LOW,       EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH,      EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM1, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM1, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM1);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM1, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM1);
    EPWM_setInterruptSource(myEPWM1, myEPWM1_INTERRUPT_SOURCE);
    EPWM_enableInterrupt(myEPWM1);
    EPWM_setInterruptEventCount(myEPWM1, 1U);

    /* EPWM2 configurations */
    EPWM_setClockPrescaler(myEPWM2, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_1);
    EPWM_setTimeBasePeriod(myEPWM2, myEPWM2_TBPRD);
    EPWM_setTimeBaseCounter(myEPWM2, 0);
    EPWM_setTimeBaseCounterMode(myEPWM2, myEPWM2_COUNTER_MODE);
    EPWM_disablePhaseShiftLoad(myEPWM2);
    EPWM_setPhaseShift(myEPWM2, myEPWM2_TBPHS);
    EPWM_setCounterCompareValue(myEPWM2, EPWM_COUNTER_COMPARE_A, myEPWM2_CMPA);
    EPWM_setCounterCompareShadowLoadMode(myEPWM2, EPWM_COUNTER_COMPARE_A, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM2, EPWM_COUNTER_COMPARE_B, myEPWM2_CMPA);
    EPWM_setCounterCompareShadowLoadMode(myEPWM2, EPWM_COUNTER_COMPARE_B, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH,      EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW,       EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_LOW,       EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH,      EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM2, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM2, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM2);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM2, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM2);
    EPWM_setInterruptSource(myEPWM2, myEPWM2_INTERRUPT_SOURCE);
    EPWM_enableInterrupt(myEPWM2);
    EPWM_setInterruptEventCount(myEPWM2, 1U);

    /* EPWM3 configurations */
    EPWM_setClockPrescaler(myEPWM3, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_1);
    EPWM_setTimeBasePeriod(myEPWM3, myEPWM3_TBPRD);
    EPWM_setTimeBaseCounter(myEPWM3, 0);
    EPWM_setTimeBaseCounterMode(myEPWM3, myEPWM3_COUNTER_MODE);
    EPWM_disablePhaseShiftLoad(myEPWM3);
    EPWM_setPhaseShift(myEPWM3, myEPWM3_TBPHS);
    EPWM_setCounterCompareValue(myEPWM3, EPWM_COUNTER_COMPARE_A, myEPWM3_CMPA);
    EPWM_setCounterCompareShadowLoadMode(myEPWM3, EPWM_COUNTER_COMPARE_A, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM3, EPWM_COUNTER_COMPARE_B, myEPWM3_CMPA);
    EPWM_setCounterCompareShadowLoadMode(myEPWM3, EPWM_COUNTER_COMPARE_B, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setActionQualifierAction(myEPWM3, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH,      EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM3, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM3, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW,       EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM3, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM3, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM3, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setActionQualifierAction(myEPWM3, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_LOW,       EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM3, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM3, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM3, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM3, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH,      EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM3, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM3, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM3);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM3, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM3);
    EPWM_setInterruptSource(myEPWM3, myEPWM3_INTERRUPT_SOURCE);
    EPWM_enableInterrupt(myEPWM3);
    EPWM_setInterruptEventCount(myEPWM3, 1U);

    /* EPWM4 configurations */
    EPWM_setClockPrescaler(myEPWM4, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_1);
    EPWM_setTimeBasePeriod(myEPWM4, myEPWM4_TBPRD);
    EPWM_setTimeBaseCounter(myEPWM4, 0);
    EPWM_setTimeBaseCounterMode(myEPWM4, myEPWM4_COUNTER_MODE);
    EPWM_disablePhaseShiftLoad(myEPWM4);
    EPWM_setPhaseShift(myEPWM4, myEPWM4_TBPHS);
    EPWM_setCounterCompareValue(myEPWM4, EPWM_COUNTER_COMPARE_A, myEPWM4_CMPA);
    EPWM_setCounterCompareShadowLoadMode(myEPWM4, EPWM_COUNTER_COMPARE_A, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setCounterCompareValue(myEPWM4, EPWM_COUNTER_COMPARE_B, myEPWM4_CMPA);
    EPWM_setCounterCompareShadowLoadMode(myEPWM4, EPWM_COUNTER_COMPARE_B, EPWM_COMP_LOAD_ON_CNTR_ZERO);
    EPWM_setActionQualifierAction(myEPWM4, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_HIGH,      EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM4, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM4, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_LOW,       EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM4, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM4, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM4, EPWM_AQ_OUTPUT_A, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setActionQualifierAction(myEPWM4, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_LOW,       EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(myEPWM4, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_PERIOD);
    EPWM_setActionQualifierAction(myEPWM4, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(myEPWM4, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(myEPWM4, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_HIGH,      EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPB);
    EPWM_setActionQualifierAction(myEPWM4, EPWM_AQ_OUTPUT_B, EPWM_AQ_OUTPUT_NO_CHANGE, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPB);
    EPWM_setRisingEdgeDelayCountShadowLoadMode(myEPWM4, EPWM_RED_LOAD_ON_CNTR_ZERO);
    EPWM_disableRisingEdgeDelayCountShadowLoadMode(myEPWM4);
    EPWM_setFallingEdgeDelayCountShadowLoadMode(myEPWM4, EPWM_FED_LOAD_ON_CNTR_ZERO);
    EPWM_disableFallingEdgeDelayCountShadowLoadMode(myEPWM4);
    EPWM_setInterruptSource(myEPWM4, myEPWM4_INTERRUPT_SOURCE);
    EPWM_enableInterrupt(myEPWM4);
    EPWM_setInterruptEventCount(myEPWM4, 1U);
}

/**
  * @brief  CLB Configurations
  */
static void CLB_init (void)
{
    /* CLB1 Configurations */
    CLB_setOutputMask(myTILE1, (0UL << 0UL), true);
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
    CLB_configGPInputMux(myTILE1, CLB_IN0, CLB_GP_IN_MUX_EXTERNAL);
    CLB_enableSynchronization(myTILE1, CLB_IN0);
    CLB_selectInputFilter(myTILE1, CLB_IN0, CLB_FILTER_RISING_EDGE);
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
    /* myTILE1 CLB_IN2 initialization */
    /* The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE1, CLB_IN2, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE1, CLB_IN2, CLB_GLOBAL_IN_MUX_EPWM1A);
    CLB_configGPInputMux(myTILE1, CLB_IN2, CLB_GP_IN_MUX_GP_REG);
    CLB_selectInputFilter(myTILE1, CLB_IN2, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE1, CLB_IN2);
    CLB_setGPREG(myTILE1,0);
    CLB_enableInterrupt(myTILE1, CLB_INT_FLAG0);

    /* CLB2 Configurations */
    CLB_setOutputMask(myTILE2, 0UL << 0UL, true);
    CLB_enableOutputMaskUpdates(myTILE2);
    /* myTILE2 SPI Buffer Configuration */
    CLB_disableSPIBufferAccess(myTILE2);
    CLB_configSPIBufferLoadSignal(myTILE2, 0);
    CLB_configSPIBufferShift(myTILE2, 0);
    /* myTILE2 CLB_IN0 initialization */
    /* The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE2, CLB_IN0, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE2, CLB_IN0, CLB_GLOBAL_IN_MUX_EPWM2A);
    CLB_configGPInputMux(myTILE2, CLB_IN0, CLB_GP_IN_MUX_EXTERNAL);
    CLB_enableSynchronization(myTILE2, CLB_IN0);
    CLB_selectInputFilter(myTILE2, CLB_IN0, CLB_FILTER_RISING_EDGE);
    CLB_disableInputPipelineMode(myTILE2, CLB_IN0);
    /* myTILE2 CLB_IN1 initialization */
    /* The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE2, CLB_IN1, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE2, CLB_IN1, CLB_GLOBAL_IN_MUX_EPWM1A);
    CLB_configGPInputMux(myTILE2, CLB_IN1, CLB_GP_IN_MUX_GP_REG);
    CLB_selectInputFilter(myTILE2, CLB_IN1, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE2, CLB_IN1);
    /* myTILE2 CLB_IN2 initialization */
    /* The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE2, CLB_IN2, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE2, CLB_IN2, CLB_GLOBAL_IN_MUX_EPWM1A);
    CLB_configGPInputMux(myTILE2, CLB_IN2, CLB_GP_IN_MUX_GP_REG);
    CLB_selectInputFilter(myTILE2, CLB_IN2, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE2, CLB_IN2);
    CLB_setGPREG(myTILE2,0);
    CLB_enableInterrupt(myTILE2, CLB_INT_FLAG0);

    /* CLB3 Configurations */
    CLB_setOutputMask(myTILE3, (0UL << 0UL), true);
    CLB_enableOutputMaskUpdates(myTILE3);
    /* myTILE3 SPI Buffer Configuration */
    CLB_disableSPIBufferAccess(myTILE3);
    CLB_configSPIBufferLoadSignal(myTILE3, 0);
    CLB_configSPIBufferShift(myTILE3, 0);
    /* myTILE3 CLB_IN0 initialization */
    /* The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE3, CLB_IN0, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE3, CLB_IN0, CLB_GLOBAL_IN_MUX_EPWM3A);
    CLB_configGPInputMux(myTILE3, CLB_IN0, CLB_GP_IN_MUX_EXTERNAL);
    CLB_enableSynchronization(myTILE3, CLB_IN0);
    CLB_selectInputFilter(myTILE3, CLB_IN0, CLB_FILTER_RISING_EDGE);
    CLB_disableInputPipelineMode(myTILE3, CLB_IN0);
    /* myTILE3 CLB_IN1 initialization */
    /* The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE3, CLB_IN1, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE3, CLB_IN1, CLB_GLOBAL_IN_MUX_EPWM1A);
    CLB_configGPInputMux(myTILE3, CLB_IN1, CLB_GP_IN_MUX_GP_REG);
    CLB_selectInputFilter(myTILE3, CLB_IN1, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE3, CLB_IN1);
    /* myTILE3 CLB_IN2 initialization */
    /* The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE3, CLB_IN2, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE3, CLB_IN2, CLB_GLOBAL_IN_MUX_EPWM1A);
    CLB_configGPInputMux(myTILE3, CLB_IN2, CLB_GP_IN_MUX_GP_REG);
    CLB_selectInputFilter(myTILE3, CLB_IN2, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE3, CLB_IN2);
    CLB_setGPREG(myTILE3,0);
    CLB_enableInterrupt(myTILE3, CLB_INT_FLAG0);

    /* CLB4 Configurations */
    CLB_setOutputMask(myTILE4, 0UL << 0UL, true);
    CLB_enableOutputMaskUpdates(myTILE4);
    /* myTILE4 SPI Buffer Configuration */
    CLB_disableSPIBufferAccess(myTILE4);
    CLB_configSPIBufferLoadSignal(myTILE4, 0);
    CLB_configSPIBufferShift(myTILE4, 0);
    /* myTILE4 CLB_IN0 initialization */
    /* The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE4, CLB_IN0, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE4, CLB_IN0, CLB_GLOBAL_IN_MUX_EPWM4A);
    CLB_configGPInputMux(myTILE4, CLB_IN0, CLB_GP_IN_MUX_EXTERNAL);
    CLB_enableSynchronization(myTILE4, CLB_IN0);
    CLB_selectInputFilter(myTILE4, CLB_IN0, CLB_FILTER_RISING_EDGE);
    CLB_disableInputPipelineMode(myTILE4, CLB_IN0);
    /* myTILE4 CLB_IN1 initialization */
    /* The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE4, CLB_IN1, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE4, CLB_IN1, CLB_GLOBAL_IN_MUX_EPWM1A);
    CLB_configGPInputMux(myTILE4, CLB_IN1, CLB_GP_IN_MUX_GP_REG);
    CLB_selectInputFilter(myTILE4, CLB_IN1, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE4, CLB_IN1);
    /* myTILE4 CLB_IN2 initialization */
    /* The following functions configure the CLB input mux and whether the inputs
    have synchronization or pipeline enabled; check the device manual for more
    information on when a signal needs to be synchronized or go through a
    pipeline filter */
    CLB_configLocalInputMux(myTILE4, CLB_IN2, CLB_LOCAL_IN_MUX_GLOBAL_IN);
    CLB_configGlobalInputMux(myTILE4, CLB_IN2, CLB_GLOBAL_IN_MUX_EPWM1A);
    CLB_configGPInputMux(myTILE4, CLB_IN2, CLB_GP_IN_MUX_GP_REG);
    CLB_selectInputFilter(myTILE4, CLB_IN2, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE4, CLB_IN2);
    CLB_setGPREG(myTILE4,0);
    CLB_enableInterrupt(myTILE4, CLB_INT_FLAG0);
}
