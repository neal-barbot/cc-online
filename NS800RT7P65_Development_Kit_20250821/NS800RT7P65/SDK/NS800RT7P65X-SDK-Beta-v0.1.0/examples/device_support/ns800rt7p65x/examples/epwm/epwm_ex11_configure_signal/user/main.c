/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/05/29
 * @brief      This example configures ePWM1, ePWM2, ePWM3 to produce signal of desired
 *             frequency and duty. It also configures phase between the configured
 *             modules.
 *
 *             Signal of 10kHz with duty of 0.5 is configured on ePWMxA & ePWMxB
 *             with ePWMxB inverted. Also, phase of 120 degree is configured between
 *             ePWM1 to ePWM3 signals.
 *
 *             During the test, monitor ePWM1, ePWM2, and/or ePWM3 outputs
 *             on an oscilloscope.
 *
 *             ePWM1A is on GPIO0
 *             ePWM1B is on GPIO1
 *             ePWM2A is on GPIO2
 *             ePWM2B is on GPIO3
 *             ePWM3A is on GPIO4
 *             ePWM3B is on GPIO5
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/05/29|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DEVICE_SYSCLK_FREQ          200000000

/*******************************************************************************
 * Variables
 ******************************************************************************/
EPWM_SignalParams pwmSignal =
            {10000, 0.5f, 0.5f, true, DEVICE_SYSCLK_FREQ,
            EPWM_COUNTER_MODE_UP, EPWM_CLOCK_DIVIDER_2,
            EPWM_HSCLOCK_DIVIDER_1};

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void configurePhase(EPWM_TypeDef* base, EPWM_TypeDef* masterBase, uint16_t phaseVal);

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
    /* Configuring ePWM module for desired frequency and duty */
    EPWM_configureSignal(myEPWM1_BASE, &pwmSignal);
    EPWM_configureSignal(myEPWM2_BASE, &pwmSignal);
    EPWM_configureSignal(myEPWM3_BASE, &pwmSignal);
    /* Configure phase between PWM1, PWM2 & PWM3.
       PWM1 is configured as master and ePWM2 & 3
       are configured as slaves. */
    EPWM_disablePhaseShiftLoad(myEPWM1_BASE);
    EPWM_setPhaseShift(myEPWM1_BASE, 0U);
    /* Configure phase shift for EPWM2 & 3 */
    configurePhase(myEPWM2_BASE, myEPWM1_BASE, 120);
    configurePhase(myEPWM3_BASE, myEPWM1_BASE, 120);
    EPWM_enablePhaseShiftLoad(myEPWM2_BASE);
    EPWM_enablePhaseShiftLoad(myEPWM3_BASE);
    /* Enable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, true);
    SYSCON_LOCK;
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Loop indefinitely */
    while(1)
    {
    }
}

/**
 * @brief  Configure ePWMx Phase
 */
void configurePhase(EPWM_TypeDef* base, EPWM_TypeDef* masterBase, uint16_t phaseVal)
{
    uint32_t readPrdVal = 0, phaseRegVal = 0;
    /* Read Period value to calculate value for Phase Register */
    readPrdVal = EPWM_getTimeBasePeriod(masterBase);
    /* Caluclate phase register values based on Time Base counter mode */
    if(base->TBCTL.BIT.CTRMODE == EPWM_COUNTER_MODE_UP_DOWN)
    {
        phaseRegVal = (2U * readPrdVal * phaseVal) / 360U;
    }
    else if(base->TBCTL.BIT.CTRMODE < EPWM_COUNTER_MODE_UP_DOWN)
    {
        phaseRegVal = (readPrdVal * phaseVal) / 360U;
    }
    EPWM_selectPeriodLoadEvent(base, EPWM_SHADOW_LOAD_MODE_SYNC);
    EPWM_setPhaseShift(base, phaseRegVal);
    EPWM_setTimeBaseCounter(base, phaseRegVal);
}
