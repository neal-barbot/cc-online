/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/02
 * @brief      The main configuration of this example is as follows:
 *              - ePWM1A is allocated all XCMP1-8 registers. ePWM1B has no output
 *                - New duty cycle = 50%, new frequency = 200 KHz
 *                - No Shadow registers used
 *              - ePWM2A is allocated XCMP1-4 and ePWM2B is allocated XCMP5-8 registers
 *                - A and B waveforms are complimentary
 *                - New duty cycle = 50%, new frequency = 100 KHz
 *                - No Shadow registers used
 *              - ePWM4 is configured same as ePWM2 with Minimum Deadband
 *                - Minimum Deadband of 200 SYSCLK cycles provided
 *                  (200 * (1/200 MHz) = 1 micro second)
 *                - This implies dead band of 1 us is visible on output of
 *                  ePWM4A and ePWM4B after their falling edge
 *                - New duty cycle = 40%, new frequency = 100 KHz
 *              - ePWM6A is allocated XCMP1-4 registers.
 *                - 3 Shadow register sets used with LOADMULTIPLE mode
 *                - Shadow set 2 repeated 2 times, Shadow set 3 repeated 4 times
 *                - ISR to update all Shadow registers with new values after they repeat
 *                - This means Shadow3 is active for 5 periods,
 *                  Shadow2 is active for 3 periods and Shadow1 is active for 1 period
 *                  before their new values are visible in output
 *              - ePWM8A is allocated XCMP1-4 registers.
 *                - 3 Shadow register sets used with LOADONCE mode
 *                - Only Shadow set 3 is loaded from every period
 *                - ISR updates Shadow 3 register with new values every 5 periods
 *              - Shadow register updations for ePWM6 and ePWM8:
 *                - Only XCMP1 and XCMP4 are updated
 *                - Update values are +/- 20 TBCTR steps depending on direction of updation
 *                - GPIO24 is toggled every 9 cycles for ePWM6 after cycling through all
 *                  Shadow buffers and loading new values
 *                  Similarly GPIO25 is toggled every 5 cycles for ePWM8
 *
 *               External        Connections
 *                - ePWM1A is on GPIO0
 *                - ePWM2A is on GPIO2 and ePWM2B is on GPIO3
 *                - ePWM4A is on GPIO6 and ePWM4B is on GPIO7
 *                - ePWM6A is on GPIO10
 *                - ePWM8A is on GPIO14
 *                - Monitor GPIO24 for ePWM6A new Shadow register value loading
 *                - Monitor GPIO25 for ePWM8A new Shadow register value loading
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/02|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define TImyEPWM6_BASE EPWM6_BASE
#define TImyEPWM8_BASE EPWM8_BASE

#define XTBPRD 1999U        //Period register common for all PWM's

#define EPWM_MIN_XCMP1 0U
#define EPWM_MAX_XCMP1 450U
#define EPWM_MIN_XCMP4 1500U
#define EPWM_MAX_XCMP4 1950U

#define EPWM_CMP_UP 1U
#define EPWM_CMP_DOWN 0U

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint16_t  perform_one_shot_load = 0;

//
// Globals
//
typedef struct {
    uint32_t epwmXCMP1Direction;
    uint32_t epwmXCMP4Direction;
    uint32_t epwmIntCount;
    uint32_t xcmp1Val;
    uint32_t xcmp4Val;
} epwmInfo;

epwmInfo epwm6_Info;
epwmInfo epwm8_Info;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void epwm1_ISR(void);
void epwm6_ISR(void);
void epwm8_ISR(void);
void epwm1_TZ_ISR(void);

void init_epwm6_Info(void);
void init_epwm8_Info(void);

void updateShadow1_forEpwm6(void);
void updateShadow2_forEpwm6(void);
void updateShadow3_forEpwm6(void);
void updateShadow3_forEpwm8(void);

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

    init_epwm6_Info();
    init_epwm8_Info();

    /* Enable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, true);
    SYSCON_LOCK;

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt Settings for EPWM6_INT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM6_INT_IRQn, &epwm6_ISR);
    Interrupt_enable(EPWM6_INT_IRQn);

    /* Interrupt Settings for EPWM8_INT_IRQn */
    /* ISR need to be defined for the registered interrupts */
    Interrupt_register(EPWM8_INT_IRQn, &epwm8_ISR);
    Interrupt_enable(EPWM8_INT_IRQn);
    /* Initial Shadow to Active load strobe */
    EPWM_enableXLoad(myEPWM6_BASE);
    EPWM_enableXLoad(myEPWM8_BASE);

    /* Loop indefinitely */
    while(1)
    {
    }
}


/**
 * @brief  epwm6 ISR
 */
void epwm6_ISR(void)
{
    epwm6_Info.epwmIntCount++;

    if(epwm6_Info.epwmIntCount == 4U)
    {
        updateShadow3_forEpwm6();
    }

    else if(epwm6_Info.epwmIntCount == 6U)
    {
        updateShadow2_forEpwm6();
    }

    else if(epwm6_Info.epwmIntCount == 8U)
    {
        updateShadow1_forEpwm6();

    }
    if(epwm6_Info.epwmIntCount == 9U)
    {
        epwm6_Info.epwmIntCount = 0U;

        /* Toggling GPIO to indicate new shadow to active loading */
        GPIO_togglePin(GPIO_24);

        /* Next load initiation, done after every 9 cycles */
        EPWM_enableXLoad(myEPWM6_BASE);
    }

    /* Clear INT flag for this EPWM */
    EPWM_clearEventTriggerInterruptFlag(myEPWM6_BASE);
    __DSB();
}

/**
 * @brief  epwm8 ISR
 */
void epwm8_ISR(void)
{
    epwm8_Info.epwmIntCount++;

    if(epwm8_Info.epwmIntCount == 5U)
    {
        epwm8_Info.epwmIntCount = 0U;
        updateShadow3_forEpwm8();

        /* Toggling GPIO to indicate new shadow to active loading */
        GPIO_togglePin(GPIO_25);

        /* Next load initiation, done after every 5 cycles */
        EPWM_enableXLoad(myEPWM8_BASE);
    }

    /* Clear INT flag for this EPWM */
    EPWM_clearEventTriggerInterruptFlag(myEPWM8_BASE);
    __DSB();
}


void init_epwm6_Info(void)
{
    epwm6_Info.epwmXCMP1Direction = EPWM_CMP_UP;
    epwm6_Info.epwmXCMP4Direction = EPWM_CMP_DOWN;
    epwm6_Info.epwmIntCount = 0U;
    epwm6_Info.xcmp1Val = 0U;
    epwm6_Info.xcmp4Val = 1500U;
}

void init_epwm8_Info(void)
{
    epwm8_Info.epwmXCMP1Direction = EPWM_CMP_UP;
    epwm8_Info.epwmXCMP4Direction = EPWM_CMP_DOWN;
    epwm8_Info.epwmIntCount  =  0U;
    epwm8_Info.xcmp1Val = 0U;
    epwm8_Info.xcmp4Val = 1500U;
}

/**
 * @brief  Function to update XCMP1,4,5,8 based on their directions.
 */
void updateShadow3_forEpwm6(void)
{
    if(epwm6_Info.epwmXCMP1Direction == EPWM_CMP_UP)
    {
        if(epwm6_Info.xcmp1Val < EPWM_MAX_XCMP1)
        {
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP1_SHADOW3,
                                 epwm6_Info.xcmp1Val + 20U);
        }
        else
        {
            epwm6_Info.epwmXCMP1Direction = EPWM_CMP_DOWN;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP1_SHADOW3,
                                 epwm6_Info.xcmp1Val - 20U);
        }
    }
    else
    {
        if(epwm6_Info.xcmp1Val > EPWM_MIN_XCMP1)
        {
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP1_SHADOW3,
                                 epwm6_Info.xcmp1Val - 20U);
        }
        else
        {
            epwm6_Info.epwmXCMP1Direction = EPWM_CMP_UP;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP1_SHADOW3,
                                 epwm6_Info.xcmp1Val + 20U);
        }
    }
    if(epwm6_Info.epwmXCMP4Direction == EPWM_CMP_UP)
    {
        if(epwm6_Info.xcmp4Val < EPWM_MAX_XCMP4)
        {
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP4_SHADOW3,
                                 epwm6_Info.xcmp4Val + 20U);
        }
        else
        {
            epwm6_Info.epwmXCMP4Direction = EPWM_CMP_DOWN;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP4_SHADOW3,
                                 epwm6_Info.xcmp4Val - 20U);
        }
    }
    else
    {
        if(epwm6_Info.xcmp4Val > EPWM_MIN_XCMP4)
        {
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP4_SHADOW3,
                                 epwm6_Info.xcmp4Val - 20U);
        }
        else
        {
            epwm6_Info.epwmXCMP4Direction = EPWM_CMP_UP;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP4_SHADOW3,
                                 epwm6_Info.xcmp4Val + 20U);
        }
    }
}

/**
 * @brief  Function to update XCMP1,4,5,8 based on their directions.
 */
void updateShadow2_forEpwm6()
{
    if(epwm6_Info.epwmXCMP1Direction == EPWM_CMP_UP)
    {
        if(epwm6_Info.xcmp1Val < EPWM_MAX_XCMP1)
        {
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP1_SHADOW2,
                                 epwm6_Info.xcmp1Val + 20U);
        }
        else
        {
            epwm6_Info.epwmXCMP1Direction = EPWM_CMP_DOWN;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP1_SHADOW2,
                                 epwm6_Info.xcmp1Val - 20U);
        }
    }
    else
    {
        if(epwm6_Info.xcmp1Val > EPWM_MIN_XCMP1)
        {
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP1_SHADOW2,
                                 epwm6_Info.xcmp1Val - 20U);
        }
        else
        {
            epwm6_Info.epwmXCMP1Direction = EPWM_CMP_UP;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP1_SHADOW2,
                                 epwm6_Info.xcmp1Val + 20U);
        }
    }
    if(epwm6_Info.epwmXCMP4Direction == EPWM_CMP_UP)
    {
        if(epwm6_Info.xcmp4Val < EPWM_MAX_XCMP4)
        {
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP4_SHADOW2,
                                 epwm6_Info.xcmp4Val + 20U);
        }
        else
        {
            epwm6_Info.epwmXCMP4Direction = EPWM_CMP_DOWN;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP4_SHADOW2,
                                 epwm6_Info.xcmp4Val - 20U);
        }
    }
    else
    {
        if(epwm6_Info.xcmp4Val > EPWM_MIN_XCMP4)
        {
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP4_SHADOW2,
                                 epwm6_Info.xcmp4Val - 20U);
        }
        else
        {
            epwm6_Info.epwmXCMP4Direction = EPWM_CMP_UP;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP4_SHADOW2,
                                 epwm6_Info.xcmp4Val + 20U);
        }
    }
}

/**
 * @brief  Function to update XCMP1,4,5,8 based on their directions.
 */
void updateShadow1_forEpwm6()
{

    if(epwm6_Info.epwmXCMP1Direction == EPWM_CMP_UP)
    {
        if(epwm6_Info.xcmp1Val < EPWM_MAX_XCMP1)
        {
            epwm6_Info.xcmp1Val += 20U;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP1_SHADOW1,
                                 epwm6_Info.xcmp1Val);
        }
        else
        {
            epwm6_Info.epwmXCMP1Direction = EPWM_CMP_DOWN;
            epwm6_Info.xcmp1Val -= 20U;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP1_SHADOW1,
                                 epwm6_Info.xcmp1Val);
        }
    }
    else
    {
        if(epwm6_Info.xcmp1Val > EPWM_MIN_XCMP1)
        {
            epwm6_Info.xcmp1Val -= 20U;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP1_SHADOW1,
                                 epwm6_Info.xcmp1Val);
        }
        else
        {
            epwm6_Info.epwmXCMP1Direction = EPWM_CMP_UP;
            epwm6_Info.xcmp1Val += 20U;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP1_SHADOW1,
                                 epwm6_Info.xcmp1Val);
        }
    }
    if(epwm6_Info.epwmXCMP4Direction == EPWM_CMP_UP)
    {
        if(epwm6_Info.xcmp4Val < EPWM_MAX_XCMP4)
        {
            epwm6_Info.xcmp4Val += 20U;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP4_SHADOW1,
                                 epwm6_Info.xcmp4Val);
        }
        else
        {
            epwm6_Info.epwmXCMP4Direction = EPWM_CMP_DOWN;
            epwm6_Info.xcmp4Val -= 20U;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP4_SHADOW1,
                                 epwm6_Info.xcmp4Val);
        }
    }
    else
    {
        if(epwm6_Info.xcmp4Val > EPWM_MIN_XCMP4)
        {
            epwm6_Info.xcmp4Val -= 20U;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP4_SHADOW1,
                                 epwm6_Info.xcmp4Val);
        }
        else
        {
            epwm6_Info.epwmXCMP4Direction = EPWM_CMP_UP;
            epwm6_Info.xcmp4Val += 20U;
            EPWM_setXCMPRegValue(myEPWM6_BASE, EPWM_XCMP4_SHADOW1,
                                 epwm6_Info.xcmp4Val);
        }
    }
}

/**
 * @brief  Function to update XCMP1,4,5,8 based on their directions.
 */
void updateShadow3_forEpwm8()
{
    if(epwm8_Info.epwmXCMP1Direction == EPWM_CMP_UP)
    {
        if(epwm8_Info.xcmp1Val < EPWM_MAX_XCMP1)
        {
            epwm8_Info.xcmp1Val += 20U;
            EPWM_setXCMPRegValue(myEPWM8_BASE, EPWM_XCMP1_SHADOW3,
                                 epwm8_Info.xcmp1Val);
        }
        else
        {
            epwm8_Info.epwmXCMP1Direction = EPWM_CMP_DOWN;
            epwm8_Info.xcmp1Val -= 20U;
            EPWM_setXCMPRegValue(myEPWM8_BASE, EPWM_XCMP1_SHADOW3,
                                 epwm8_Info.xcmp1Val);
        }
    }
    else
    {
        if(epwm8_Info.xcmp1Val > EPWM_MIN_XCMP1)
        {
            epwm8_Info.xcmp1Val -= 20U;
            EPWM_setXCMPRegValue(myEPWM8_BASE, EPWM_XCMP1_SHADOW3,
                                 epwm8_Info.xcmp1Val);
        }
        else
        {
            epwm8_Info.epwmXCMP1Direction = EPWM_CMP_UP;
            epwm8_Info.xcmp1Val += 20U;
            EPWM_setXCMPRegValue(myEPWM8_BASE, EPWM_XCMP1_SHADOW3,
                                 epwm8_Info.xcmp1Val);
        }
    }
    if(epwm8_Info.epwmXCMP4Direction == EPWM_CMP_UP)
    {
        if(epwm8_Info.xcmp4Val < EPWM_MAX_XCMP4)
        {
            epwm8_Info.xcmp4Val += 20U;
            EPWM_setXCMPRegValue(myEPWM8_BASE, EPWM_XCMP4_SHADOW3,
                                    epwm8_Info.xcmp4Val);
        }
        else
        {
            epwm8_Info.epwmXCMP4Direction = EPWM_CMP_DOWN;
            epwm8_Info.xcmp4Val -= 20U;
            EPWM_setXCMPRegValue(myEPWM8_BASE, EPWM_XCMP4_SHADOW3,
                                 epwm8_Info.xcmp4Val);
        }
    }
    else
    {
        if(epwm8_Info.xcmp4Val > EPWM_MIN_XCMP4)
        {
            epwm8_Info.xcmp4Val -= 20U;
            EPWM_setXCMPRegValue(myEPWM8_BASE, EPWM_XCMP4_SHADOW3,
                                 epwm8_Info.xcmp4Val);
        }
        else
        {
            epwm8_Info.epwmXCMP4Direction = EPWM_CMP_UP;
            epwm8_Info.xcmp4Val += 20U;
            EPWM_setXCMPRegValue(myEPWM8_BASE, EPWM_XCMP4_SHADOW3,
                                 epwm8_Info.xcmp4Val);
        }
    }
}

