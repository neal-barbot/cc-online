/**
  * @file       main.c
  * @author     Favian
  * @version    v1.0.0
  * @date       2025/05/19
  * @brief      This example configures a CLB tile as an auxiliary PWM generator. The
  *             example uses combinatorial logic (LUTs), state machines (FSMs), counters,
  *             and the high level controller (HLC) to demonstrate the PWM output generation
  *             capabilities using CLB.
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
#define ENABLE_AUX_PWM     1

/**************************** GPIO Configurations *****************************/
/* GPIO0 - GPIO Settings */
#define myGPIO0                             GPIO_0
#define myGPIO0_GPIO_PIN_CONFIG             GPIO_0_GPIO0

/* OUTPUTXBAR1 -> myOUTPUTXBAR1 Pinmux */
/* OUTPUTXBAR1 - GPIO Settings */
#define GPIO_PIN_OUTPUTXBAR1                GPIO_2
#define myOUTPUTXBAR1_OUTPUTXBAR_GPIO       GPIO_2
#define myOUTPUTXBAR1_OUTPUTXBAR_PIN_CONFIG GPIO_2_OUTPUTXBAR1

/**************************** CLB Configurations *****************************/
#define myTILE1                             CLB1

/************************ OUTPUTXBOAR Configurations *************************/
#define myOUTPUTXBAR1                       XBAR_OUTPUT1
#define myOUTPUTXBAR1_MUXCONFIG             XBAR_OUT_MUX01_CLB1_OUT4
#define myOUTPUTXBAR1_ENABLED_MUXES         XBAR_MUX01


/*******************************************************************************
 * Variables
 ******************************************************************************/
volatile uint16_t dutyValue=150;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void OUTPUTXBAR_init(void);
static void CLB_init(void);
static void GPIO_init(void);
static void clb1ISR(void);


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
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();
    /* XBAR Initialization */
    /* CLB Initialization */
    CLB_init();
    /* Output XBAR Initialization */
    OUTPUTXBAR_init();
    /* GPIO Initialization */
    GPIO_init();

    initTILE1(myTILE1);
    CLB_enableCLB(myTILE1);
    /* Interrupt Settings for clb_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(CLB1_IRQn, &clb1ISR);
    Interrupt_enable(CLB1_IRQn);

    /* Clear CLB's Interrupt Tags */
    CLB_clearInterruptTag(myTILE1, CLB_INT_TAG_0);
    /* Enable AUX PWM */
    CLB_setGPREG(myTILE1, ENABLE_AUX_PWM);
    /* Loop indefinitely */
    while (1)
    {
        __NOP();
    }
}

/**
  * @brief  Handle CLB1 IRQ
  */
static void clb1ISR(void)
{
    /* Debug: Used to determine if interrupt is being set */
    GPIO_togglePin(myGPIO0);

    /* Change duty cycle of PWM signal at the end of a period */
    if (dutyValue == 150U)
    {
        dutyValue = 100U;
    }
    else
    {
        dutyValue = 150U;
    }

    /* Load new duty cycle value in HLC Registers */
    CLB_setHLCRegisters(myTILE1, dutyValue, 0, 0, 0);

    /* Clear Intrrupt Flags */
    CLB_clearInterruptTag(myTILE1, CLB_INT_TAG_0);
    __DSB();
}

/**
  * @brief  GPIO Configurations
  */
static void GPIO_init (void)
{
    /* PinMux for modules assigned to CPU1 */
    /* GPIO0 -> myGPIO0 Pinmux */
    GPIO_setAnalogMode(myGPIO0, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(GPIO_0_GPIO0);
    GPIO_setPadConfig(myGPIO0, GPIO_PIN_TYPE_STD);
    GPIO_setControllerCore(myGPIO0, GPIO_CORE_CPU1);
    GPIO_setDirectionMode(myGPIO0, GPIO_DIR_MODE_OUT);
    GPIO_setQualificationMode(myGPIO0, GPIO_QUAL_SYNC);

    /* OUTPUTXBAR1 -> myOUTPUTXBAR1 Pinmux */
    GPIO_setAnalogMode(myOUTPUTXBAR1_OUTPUTXBAR_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myOUTPUTXBAR1_OUTPUTXBAR_PIN_CONFIG);
}

/**
  * @brief  OUTPUTXBAR Configurations
  */
void OUTPUTXBAR_init()
{
    /* Output configuration */
    XBAR_setOutputLatchMode(XBAR, myOUTPUTXBAR1, false);
    XBAR_invertOutputSignal(XBAR, myOUTPUTXBAR1, false);

    /* Mux configuration */
    XBAR_setOutputMuxConfig(XBAR, myOUTPUTXBAR1, myOUTPUTXBAR1_MUXCONFIG);
    XBAR_enableOutputMux(XBAR, myOUTPUTXBAR1, myOUTPUTXBAR1_ENABLED_MUXES);
}

/**
  * @brief  CLB Configurations
  */
static void CLB_init (void)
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
    CLB_configGPInputMux(myTILE1, CLB_IN0, CLB_GP_IN_MUX_GP_REG);
    CLB_selectInputFilter(myTILE1, CLB_IN0, CLB_FILTER_NONE);
    CLB_disableInputPipelineMode(myTILE1, CLB_IN0);
    CLB_setGPREG(myTILE1,0);

    CLB_enableInterrupt(myTILE1, CLB_INT_FLAG0);
}

