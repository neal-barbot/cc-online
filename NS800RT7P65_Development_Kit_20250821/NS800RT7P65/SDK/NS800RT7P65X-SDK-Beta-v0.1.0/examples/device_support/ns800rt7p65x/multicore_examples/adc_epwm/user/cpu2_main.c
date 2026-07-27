/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/07/02
 * @brief      Example to demonstrate ADCA and EPWM1 on CPU2
 *
 *             This example demonstrates how to make use of the ADC and EPWM peripherals
 *             from CPU2.  Device clocking (PLL) and GPIO setup are done using CPU1,
 *             while all other configuration of the peripherals is done using CPU2.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/07/02|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#define DUAL_CORE_NUMBER    2
#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)
#define RESULTS_BUFFER_SIZE     256      /* buffer for storing conversion results
                                            (size must be multiple of 16) */
#define EPWM1_TIMER_TBPRD       5200U    /* Period register */
#define EPWM1_MAX_CMPA          4050
#define EPWM1_MIN_CMPA          50
#define EPWM1_MAX_CMPB          4050
#define EPWM1_MIN_CMPB          50
#define EPWM_CMP_UP             1
#define EPWM_CMP_DOWN           0

/*******************************************************************************
 * Variables
 ******************************************************************************/
typedef struct
{
    EPWM_TypeDef* epwmModule;
    uint16_t epwmCompADirection;
    uint16_t epwmCompBDirection;
    uint16_t EPwmTimerIntCount;
    uint16_t EPwmMaxCMPA;
    uint16_t EPwmMinCMPA;
    uint16_t EPwmMaxCMPB;
    uint16_t EPwmMinCMPB;
}EPWM_INFO;

EPWM_INFO epwm1_info;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void epwm1_ISR(void);
void update_compare(EPWM_INFO*);
void initEPWM1(void);
void adcA_ISR(void);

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

    /* Disable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, false);
    SYSCON_LOCK;

    /* Peripheral Initialization */
    EPWM_init();
    initEPWM1();
    ADC1_init();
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

    /* Interrupt handler function registration. */
    Interrupt_register(ADCA_CONV_IRQn, &adcA_ISR);
    /* Enable the ADCA interrupt signals. Enable global interrupts.*/
    Interrupt_enable(ADCA_CONV_IRQn);

    /* Debug information printing */
    printf("ADC EPWM CPU2 Start!\n");

    /* Loop indefinitely */
    while (1)
    {
        printf("*** ADC EPWM CPU2 print 00 ***\n");
        Delay_ms(1000);
        printf("*** ADC EPWM CPU2 print 01 ***\n");
        Delay_ms(1000);
    }
}

/**
 * @brief  epwm1 ISR
 */
void epwm1_ISR(void)
{
    /* APP */

    /* Clear INT flag for this timer */
    EPWM_clearEventTriggerInterruptFlag(myEPWM1_BASE);
    __DSB();
}

/**
 * @brief   adcA ISR
 */
void adcA_ISR(void)
{
    /* Update the CMPA and CMPB values */
    update_compare(&epwm1_info);
    /* Clear the interrupt flag */
    ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    __DSB();
    /* Check if overflow has occurred */
    if(true == ADC_getInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1))
    {
        ADC_clearInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1);
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    }
    __DSB();
}

/**
 * @brief   update_compare - Update compare values
 */
void update_compare(EPWM_INFO *epwm_info)
{
    uint16_t compAValue;
    uint16_t compBValue;
    compAValue = EPWM_getCounterCompareValue(epwm_info->epwmModule,
                                             EPWM_COUNTER_COMPARE_A);
    compBValue = EPWM_getCounterCompareValue(epwm_info->epwmModule,
                                             EPWM_COUNTER_COMPARE_B);
   /* Every 10'th interrupt, change the CMPA/CMPB values */
   if(epwm_info->EPwmTimerIntCount == 10)
   {
       epwm_info->EPwmTimerIntCount = 0;

       /* If we were increasing CMPA, check to see if
          we reached the max value.  If not, increase CMPA
          else, change directions and decrease CMPA */
       if(epwm_info->epwmCompADirection == EPWM_CMP_UP)
       {
           if(compAValue < epwm_info->EPwmMaxCMPA)
           {
                EPWM_setCounterCompareValue(epwm_info->epwmModule,
                                            EPWM_COUNTER_COMPARE_A,
                                            ++compAValue);
           }
           else
           {
                epwm_info->epwmCompADirection = EPWM_CMP_DOWN;
                EPWM_setCounterCompareValue(epwm_info->epwmModule,
                                            EPWM_COUNTER_COMPARE_A,
                                            --compAValue);
           }
       }

       /* If we were decreasing CMPA, check to see if
          we reached the min value.  If not, decrease CMPA
          else, change directions and increase CMPA */
       else
       {
           if(compAValue == epwm_info->EPwmMinCMPA)
           {
                epwm_info->epwmCompADirection = EPWM_CMP_UP;
                EPWM_setCounterCompareValue(epwm_info->epwmModule,
                                            EPWM_COUNTER_COMPARE_A,
                                            ++compAValue);
           }
           else
           {
                EPWM_setCounterCompareValue(epwm_info->epwmModule,
                                            EPWM_COUNTER_COMPARE_A,
                                            --compAValue);
           }
       }

       /* If we were increasing CMPB, check to see if
          we reached the max value.  If not, increase CMPB
          else, change directions and decrease CMPB */
       if(epwm_info->epwmCompBDirection == EPWM_CMP_UP)
       {
           if(compBValue < epwm_info->EPwmMaxCMPB)
           {
                EPWM_setCounterCompareValue(epwm_info->epwmModule,
                                            EPWM_COUNTER_COMPARE_B,
                                            ++compBValue);
           }
           else
           {
                epwm_info->epwmCompBDirection = EPWM_CMP_DOWN;
                EPWM_setCounterCompareValue(epwm_info->epwmModule,
                                            EPWM_COUNTER_COMPARE_B,
                                            --compBValue);
           }
       }

       /* If we were decreasing CMPB, check to see if
          we reached the min value.  If not, decrease CMPB
          else, change directions and increase CMPB */
       else
       {
           if(compBValue == epwm_info->EPwmMinCMPB)
           {
                epwm_info->epwmCompBDirection = EPWM_CMP_UP;
                EPWM_setCounterCompareValue(epwm_info->epwmModule,
                                            EPWM_COUNTER_COMPARE_B,
                                            ++compBValue);
           }
           else
           {
                EPWM_setCounterCompareValue(epwm_info->epwmModule,
                                            EPWM_COUNTER_COMPARE_B,
                                            --compBValue);
           }
       }
   }
   else
   {
      epwm_info->EPwmTimerIntCount++;
   }

   return;
}

/**
 * @brief   initEPWM1 - Configure ePWM1
 */
void initEPWM1(void)
{
    /* Information this example uses to keep track of the direction the
       CMPA/CMPB values are moving, the min and max allowed values and
       a pointer to the correct ePWM registers */
    epwm1_info.epwmCompADirection = EPWM_CMP_UP;
    epwm1_info.epwmCompBDirection = EPWM_CMP_DOWN;
    epwm1_info.EPwmTimerIntCount = 0U;
    epwm1_info.epwmModule = myEPWM1_BASE;
    epwm1_info.EPwmMaxCMPA = EPWM1_MAX_CMPA;
    epwm1_info.EPwmMinCMPA = EPWM1_MIN_CMPA;
    epwm1_info.EPwmMaxCMPB = EPWM1_MAX_CMPB;
    epwm1_info.EPwmMinCMPB = EPWM1_MIN_CMPB;
}
