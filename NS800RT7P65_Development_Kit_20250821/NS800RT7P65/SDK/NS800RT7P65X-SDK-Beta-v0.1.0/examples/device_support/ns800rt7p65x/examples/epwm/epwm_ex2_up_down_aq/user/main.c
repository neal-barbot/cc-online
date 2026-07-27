/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/05/28
 * @brief      This example configures ePWM1, ePWM2, ePWM3 to produce a waveform with
 *             independent modulation on ePWMxA and ePWMxB.
 *             The compare values CMPA and CMPB are modified within the ePWM's ISR.
 *             The TB counter is in up/down count mode for this example.
 *             View the ePWM1A/B(GPIO0 & GPIO1), ePWM2A/B(GPIO2 &GPIO3)
 *             and ePWM3A/B(GPIO4 & GPIO5) waveforms on oscilloscope.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/05/28|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
 #define EPWM1_TIMER_TBPRD  5200U
 #define EPWM1_MAX_CMPA     5100U
 #define EPWM1_MIN_CMPA     100U
 #define EPWM1_MAX_CMPB     5200U
 #define EPWM1_MIN_CMPB     100U

 #define EPWM2_TIMER_TBPRD  5200U
 #define EPWM2_MAX_CMPA     5100U
 #define EPWM2_MIN_CMPA     100U
 #define EPWM2_MAX_CMPB     5200U
 #define EPWM2_MIN_CMPB     100U

 #define EPWM3_TIMER_TBPRD  5200U
 #define EPWM3_MAX_CMPA     5100U
 #define EPWM3_MIN_CMPA     100U
 #define EPWM3_MAX_CMPB     5200U
 #define EPWM3_MIN_CMPB     100U

 #define EPWM_CMP_UP        1U
 #define EPWM_CMP_DOWN      0U

/*******************************************************************************
 * Variables
 ******************************************************************************/
typedef struct
{
    EPWM_TypeDef* epwmModule;
    uint16_t epwmCompADirection;
    uint16_t epwmCompBDirection;
    uint16_t epwmTimerIntCount;
    uint16_t epwmMaxCompA;
    uint16_t epwmMinCompA;
    uint16_t epwmMaxCompB;
    uint16_t epwmMinCompB;
}epwmInformation;
epwmInformation epwm1Info;
epwmInformation epwm2Info;
epwmInformation epwm3Info;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void epwm1_ISR(void);
void epwm2_ISR(void);
void epwm3_ISR(void);
void initEPWM1(void);
void initEPWM2(void);
void initEPWM3(void);
void updateCompare(epwmInformation *epwmInfo);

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
    initEPWM1();
    initEPWM2();
    initEPWM3();
    /* Enable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, true);
    SYSCON_LOCK;
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt Settings for EPWM1_INT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM1_INT_IRQn, &epwm1_ISR);
    Interrupt_enable(EPWM1_INT_IRQn);
    /* Interrupt Settings for EPWM2_INT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM2_INT_IRQn, &epwm2_ISR);
    Interrupt_enable(EPWM2_INT_IRQn);
    /* Interrupt Settings for EPWM1_INT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM3_INT_IRQn, &epwm3_ISR);
    Interrupt_enable(EPWM3_INT_IRQn);
    /* Loop indefinitely */
    while(1)
    {
    }
}

/**
 * @brief  epwm1 ISR
 */
void epwm1_ISR(void)
{
    /* Update the CMPA and CMPB values */
    updateCompare(&epwm1Info);
    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM1_BASE);
    __DSB();
}

/**
 * @brief  epwm2 ISR
 */
void epwm2_ISR(void)
{
    /* Update the CMPA and CMPB values */
    updateCompare(&epwm2Info);
    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM2_BASE);
    __DSB();
}

/**
 * @brief  epwm3 ISR
 */
void epwm3_ISR(void)
{
    /* Update the CMPA and CMPB values */
    updateCompare(&epwm3Info);
    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM3_BASE);
    __DSB();
}

/* initEPWM1 - Configure ePWM1 */
void initEPWM1(void)
{
    /* Information this example uses to keep track of the direction the
       CMPA/CMPB values are moving, the min and max allowed values and
       a pointer to the correct ePWM registers */
    epwm1Info.epwmCompADirection = EPWM_CMP_UP;
    epwm1Info.epwmCompBDirection = EPWM_CMP_DOWN;
    epwm1Info.epwmTimerIntCount = 0U;
    epwm1Info.epwmModule = myEPWM1_BASE;
    epwm1Info.epwmMaxCompA = EPWM1_MAX_CMPA;
    epwm1Info.epwmMinCompA = EPWM1_MIN_CMPA;
    epwm1Info.epwmMaxCompB = EPWM1_MAX_CMPB;
    epwm1Info.epwmMinCompB = EPWM1_MIN_CMPB;
}

/* initEPWM2 - Configure ePWM2 */
void initEPWM2(void)
{
    /* Information this example uses to keep track of the direction the
       CMPA/CMPB values are moving, the min and max allowed values and
       a pointer to the correct ePWM registers */
    epwm2Info.epwmCompADirection = EPWM_CMP_UP;
    epwm2Info.epwmCompBDirection = EPWM_CMP_UP;
    epwm2Info.epwmTimerIntCount = 0U;
    epwm2Info.epwmModule = myEPWM2_BASE;
    epwm2Info.epwmMaxCompA = EPWM2_MAX_CMPA;
    epwm2Info.epwmMinCompA = EPWM2_MIN_CMPA;
    epwm2Info.epwmMaxCompB = EPWM2_MAX_CMPB;
    epwm2Info.epwmMinCompB = EPWM2_MIN_CMPB;
}

/* initEPWM3 - Configure ePWM3 */
void initEPWM3(void)
{
    /* Information this example uses to keep track of the direction the
       CMPA/CMPB values are moving, the min and max allowed values and
       a pointer to the correct ePWM registers */
    epwm3Info.epwmCompADirection = EPWM_CMP_UP;
    epwm3Info.epwmCompBDirection = EPWM_CMP_DOWN;
    epwm3Info.epwmTimerIntCount = 0U;
    epwm3Info.epwmModule = myEPWM3_BASE;
    epwm3Info.epwmMaxCompA = EPWM3_MAX_CMPA;
    epwm3Info.epwmMinCompA = EPWM3_MIN_CMPA;
    epwm3Info.epwmMaxCompB = EPWM3_MAX_CMPB;
    epwm3Info.epwmMinCompB = EPWM3_MIN_CMPB;
}

/* updateCompare - Function to update the frequency */
void updateCompare(epwmInformation *epwmInfo)
{
    uint16_t compAValue;
    uint16_t compBValue;
    compAValue = EPWM_getCounterCompareValue(epwmInfo->epwmModule,
                                             EPWM_COUNTER_COMPARE_A);
    compBValue = EPWM_getCounterCompareValue(epwmInfo->epwmModule,
                                             EPWM_COUNTER_COMPARE_B);
    /* Change the CMPA/CMPB values every 10th interrupt. */
    if(epwmInfo->epwmTimerIntCount == 10U)
    {
        epwmInfo->epwmTimerIntCount = 0U;
        /* If we were increasing CMPA, check to see if we reached the max
           value. If not, increase CMPA else, change directions and decrease
           CMPA */
        if(epwmInfo->epwmCompADirection == EPWM_CMP_UP)
        {
            if(compAValue < (epwmInfo->epwmMaxCompA))
            {
                EPWM_setCounterCompareValue(epwmInfo->epwmModule,
                                            EPWM_COUNTER_COMPARE_A,
                                            ++compAValue);
            }
            else
            {
                epwmInfo->epwmCompADirection = EPWM_CMP_DOWN;
                EPWM_setCounterCompareValue(epwmInfo->epwmModule,
                                            EPWM_COUNTER_COMPARE_A,
                                            --compAValue);
            }
        }
        /* If we were decreasing CMPA, check to see if we reached the min
           value. If not, decrease CMPA else, change directions and increase
           CMPA */
        else
        {
            if( compAValue == (epwmInfo->epwmMinCompA))
            {
                epwmInfo->epwmCompADirection = EPWM_CMP_UP;
                EPWM_setCounterCompareValue(epwmInfo->epwmModule,
                                            EPWM_COUNTER_COMPARE_A,
                                            ++compAValue);
            }
            else
            {
                EPWM_setCounterCompareValue(epwmInfo->epwmModule,
                                            EPWM_COUNTER_COMPARE_A,
                                            --compAValue);
            }
        }
        /* If we were increasing CMPB, check to see if we reached the max
           value. If not, increase CMPB else, change directions and decrease
           CMPB */
        if(epwmInfo->epwmCompBDirection == EPWM_CMP_UP)
        {
            if(compBValue < (epwmInfo->epwmMaxCompB))
            {
                EPWM_setCounterCompareValue(epwmInfo->epwmModule,
                                            EPWM_COUNTER_COMPARE_B,
                                            ++compBValue);
            }
            else
            {
                epwmInfo->epwmCompBDirection = EPWM_CMP_DOWN;
                EPWM_setCounterCompareValue(epwmInfo->epwmModule,
                                            EPWM_COUNTER_COMPARE_B,
                                            --compBValue);
            }
        }
        /* If we were decreasing CMPB, check to see if we reached the min
           value. If not, decrease CMPB else, change directions and increase
           CMPB */
        else
        {
            if(compBValue == (epwmInfo->epwmMinCompB))
            {
                epwmInfo->epwmCompBDirection = EPWM_CMP_UP;
                EPWM_setCounterCompareValue(epwmInfo->epwmModule,
                                            EPWM_COUNTER_COMPARE_B,
                                            ++compBValue);
            }
            else
            {
                EPWM_setCounterCompareValue(epwmInfo->epwmModule,
                                            EPWM_COUNTER_COMPARE_B,
                                            --compBValue);
            }
        }
    }
    else
    {
        epwmInfo->epwmTimerIntCount++;
    }
}
