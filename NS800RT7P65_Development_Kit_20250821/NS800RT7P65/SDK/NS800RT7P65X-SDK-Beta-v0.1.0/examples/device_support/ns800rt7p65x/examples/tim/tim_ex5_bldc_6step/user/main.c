/**
 * @file       main.c
 * @author     Haven-X
 * @version    v1.0.0
 * @date       2025/05/26
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Haven-X|2025/05/26|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)


/*******************************************************************************
 * Variables
 ******************************************************************************/
TIM_TypeDef *htim = TIM1;
static volatile uint32_t Step = 1;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void TIM_pinmuxInit(void);
static void TIM_init (TIM_TypeDef *tim);
static void TIM_handler (void);
static void BLDC_6StepProcess(void);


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
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();
    /* Initialize TIM */
    TIM_pinmuxInit();
    TIM_init(htim);

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(TIM1_IRQn, &TIM_handler);
    /* Enable the TIM interrupt signals. Enable global interrupts.*/
    Interrupt_enable(TIM1_IRQn);

    /* Debug information printing */
    printf("TIM ex5 bldc 6-step!\n");

    /* Enable timer */
    TIM_enableCounter(htim);
    /* Enable main output */
    TIM_enableMainOutput(htim);

    /* Please Use NSSinePad - DALLAS_EVAL_V1.0 Board. */
    /* Output 6-step commutation PWM, GPIO_81 as the brake input signal(low = active, high = break) */

    /* Loop indefinitely */
    while (1)
    {
        BLDC_6StepProcess();
        TIM_generateEvent(htim, TIM_EVENTSOURCE_COM);
        Delay_ms(100);
    }

}

/**
  * @brief   Initialize TIM pinmux function
  */
static void TIM_pinmuxInit(void)
{
    /* set tim oc pinmux */
    GPIO_setPinConfig(GPIO_74_TIM1_CH1);
    GPIO_setAnalogMode(GPIO_74, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_75_TIM1_CH1N);
    GPIO_setAnalogMode(GPIO_75, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_76_TIM1_CH2);
    GPIO_setAnalogMode(GPIO_76, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_77_TIM1_CH2N);
    GPIO_setAnalogMode(GPIO_77, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_78_TIM1_CH3);
    GPIO_setAnalogMode(GPIO_78, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_79_TIM1_CH3N);
    GPIO_setAnalogMode(GPIO_79, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_80_TIM1_CH4);
    GPIO_setAnalogMode(GPIO_80, GPIO_ANALOG_DISABLED);

    /* break pin */
    GPIO_setPinConfig(GPIO_81_TIM1_BKIN);
    GPIO_setDirectionMode(GPIO_81, GPIO_DIR_MODE_IN);
    GPIO_setAnalogMode(GPIO_81, GPIO_ANALOG_DISABLED);
}

/**
  * @brief   Initialize TIM function
  */
static void TIM_init (TIM_TypeDef *tim)
{
    __IO uint32_t tmpConfig;

    /* Config timer base uint */
    tmpConfig = (uint32_t)TIM_PWMMODE_ONEPOINT |              /* PWM Mode Select 1-Point */
                (uint32_t)TIM_CLOCKDIVISION_DIV1 |            /* tDTS=tCK_INT */
                (uint32_t)TIM_AUTORELOADPRELOAD_ENABLE |      /* Auto-reload preload enable */
                (uint32_t)TIM_COUNTERMODE_UP |                /* Counter used as upcounter */
                (uint32_t)TIM_ONEPULSEMODE_REPETITIVE;        /* Counter stops counting at the next update event */

    TIM_configTimeBase(tim,
                       200 - 1,       /* psc = 200-1, CK_CLK = 200000000 / 200 = 1MHz */
                       4096 - 1,      /* arr = 4096-1, Period = 1000000 / 4096 */
                       tmpConfig);    /* configurable combination */

    /* Config output channel 1/2/3 */
    tmpConfig = (uint32_t)TIM_OCMODE_FROZEN |                     /*< The compare value has no effect on the output channel */
                (uint32_t)TIM_OC_POLARITY_CHP_HIGH_CHN_HIGH |     /*< config CHxP polarity as high,  CHxN Idle state as high */
                (uint32_t)TIM_OC_IDLESTATE_CHP_LOW_CHN_LOW |      /*< config CHxP Idle state as low, CHxN Idle state as Low */
                (uint32_t)TIM_OC_ACTIVE_CHP_ENABLE_CHN_ENABLE;    /*< config CHxP output as enable,  CHxN output as enable */

    TIM_configOutputChannel(tim,
                            TIM_CHANNEL_CH1,             /* config output channel 1 */
                            (0 << 16UL) | 2048,          /* compareA = 2048, compareB = 0 (1-point mode does not affect) */
                            tmpConfig);                  /* configurable combination */
    TIM_configOutputChannel(tim,
                            TIM_CHANNEL_CH2,             /* config output channel 2 */
                            (0 << 16UL) | 1024,          /* compareA = 1024, compareB = 0 (1-point mode does not affect) */
                            tmpConfig);                  /* configurable combination */
    TIM_configOutputChannel(tim,
                            TIM_CHANNEL_CH3,             /* config output channel 3 */
                            (0 << 16UL) | 512,           /* compareA = 512, compareB = 0 (1-point mode does not affect) */
                            tmpConfig);                  /* configurable combination */

    /* Config output channel 1/2/3 fast enable */
    TIM_enableOcFastMode(tim, TIM_CHANNEL_CH1);
    TIM_enableOcFastMode(tim, TIM_CHANNEL_CH2);
    TIM_enableOcFastMode(tim, TIM_CHANNEL_CH3);

    /* Config output channel 1/2/3 preload enable */
    TIM_enableOcPreload(tim, TIM_CHANNEL_CH1);
    TIM_enableOcPreload(tim, TIM_CHANNEL_CH2);
    TIM_enableOcPreload(tim, TIM_CHANNEL_CH3);

    /* Config dead time and break */
    tmpConfig = (uint32_t)TIM_OSSR_ENABLE |                    /* When inactive, OC/OCN outputs are enabled with their inactive level as soon as CCxE=1 or CCxNE=1 */
                (uint32_t)TIM_OSSI_ENABLE |                    /* When inactive, OxC/OCxN outputs are first forced with their inactive level then forced to their idle level after the deadtime */
                (uint32_t)TIM_LOCKLEVEL_OFF |                  /* LOCK OFF - No bit is write protected */
                (uint32_t)TIM_BREAK_POLARITY_HIGH |            /* Break input BRK is active high */
                (uint32_t)TIM_BREAK_ENABLE |                   /* Break function enabled */
                (uint32_t)TIM_AUTOMATICOUTPUT_ENABLE;          /* MOE can be set by software or automatically at the next update event */
    TIM_configBreakDeadTime(tim, 12, tmpConfig);               /* dead time = 12clk */

    /* Enable TIM COMG Interrupt */
    TIM_clearFlags(tim, TIM_FLAG_COM);
    TIM_enableInterruptSource(tim, TIM_IT_COM);
}

/**
  * @brief   TIM interrupt service function
  */
static void TIM_handler (void)
{
    if (TIM_getInterruptSource(htim, TIM_IT_COM) & TIM_getFlags(htim, TIM_FLAG_COM))
    {
        TIM_clearFlags(htim, TIM_FLAG_COM);
        GPIO_togglePin(BOARD_LED1_PIN);
    }
    __DSB();
}

/*----------------------------------------------------------------------------
  The following Table  describes the TIM1 Channels states:
             | Step1 | Step2 | Step3 | Step4 | Step5 | Step6 |
   ----------------------------------------------------------
  |Channel1  |  PWM  |   0   |   0   |   0   |   0   |  PWM  |
  |Channel1N |   0   |   0   |   1   |   1   |   0   |   0   |
  |Channel2  |   0   |   0   |   0   |  PWM  |  PWM  |   0   |
  |Channel2N |   1   |   1   |   0   |   0   |   0   |   0   |
  |Channel3  |   0   |  PWM  |  PWM  |   0   |   0   |   0   |
  |Channel3N |   0   |   0   |   0   |   0   |   1   |   1   |
   ----------------------------------------------------------
----------------------------------------------------------------------------*/

/*******************************************************************************
  * @brief  TIM 6-step process
  * @param  None
  * @retval None
  *
  */
static void BLDC_6StepProcess(void)
{
     if (Step == 1)
     {
         /* Next step: Step 2 Configuration ---------------------------- */
         /*  Channel3 configuration */
         TIM_disableChannel(htim, TIM_CHANNEL_CH3);
         TIM_disableChannelN(htim, TIM_CHANNEL_CH3);

         /*  Channel1 configuration */
         TIM_setOcMode(htim, TIM_CHANNEL_CH1, TIM_OCMODE_PWM1);
         TIM_enableChannel(htim, TIM_CHANNEL_CH1);
         TIM_disableChannelN(htim, TIM_CHANNEL_CH1);

         /*  Channel2 configuration */
         TIM_setOcMode(htim, TIM_CHANNEL_CH2, TIM_OCMODE_FORCED_ACTIVE);
         TIM_disableChannel(htim, TIM_CHANNEL_CH2);
         TIM_enableChannelN(htim, TIM_CHANNEL_CH2);

         Step++;
     }
     else if (Step == 2)
     {
         /* Next step: Step 3 Configuration ---------------------------- */
         /*  Channel1 configuration */
         TIM_disableChannel(htim, TIM_CHANNEL_CH1);
         TIM_disableChannelN(htim, TIM_CHANNEL_CH1);

         /*  Channel3 configuration */
         TIM_setOcMode(htim, TIM_CHANNEL_CH3, TIM_OCMODE_PWM1);
         TIM_enableChannel(htim, TIM_CHANNEL_CH3);
         TIM_disableChannelN(htim, TIM_CHANNEL_CH3);

         /*  Channel2 configuration */
         TIM_setOcMode(htim, TIM_CHANNEL_CH2, TIM_OCMODE_FORCED_ACTIVE);
         TIM_disableChannel(htim, TIM_CHANNEL_CH2);
         TIM_enableChannelN(htim, TIM_CHANNEL_CH2);

         Step++;
     }
     else if (Step == 3)
     {
         /* Next step: Step 4 Configuration ---------------------------- */
         /*  Channel2 configuration */
         TIM_disableChannel(htim, TIM_CHANNEL_CH2);
         TIM_disableChannelN(htim, TIM_CHANNEL_CH2);

         /*  Channel3 configuration */
         TIM_setOcMode(htim, TIM_CHANNEL_CH3, TIM_OCMODE_PWM1);
         TIM_enableChannel(htim, TIM_CHANNEL_CH3);
         TIM_disableChannelN(htim, TIM_CHANNEL_CH3);

         /*  Channel1 configuration */
         TIM_setOcMode(htim, TIM_CHANNEL_CH1, TIM_OCMODE_FORCED_ACTIVE);
         TIM_disableChannel(htim, TIM_CHANNEL_CH1);
         TIM_enableChannelN(htim, TIM_CHANNEL_CH1);

         Step++;
     }
     else if (Step == 4)
     {
         /* Next step: Step 5 Configuration ---------------------------- */
         /*  Channel3 configuration */
         TIM_disableChannel(htim, TIM_CHANNEL_CH3);
         TIM_disableChannelN(htim, TIM_CHANNEL_CH3);

         /*  Channel2 configuration */
         TIM_setOcMode(htim, TIM_CHANNEL_CH2, TIM_OCMODE_PWM1);
         TIM_enableChannel(htim, TIM_CHANNEL_CH2);
         TIM_disableChannelN(htim, TIM_CHANNEL_CH2);

         /*  Channel1 configuration */
         TIM_setOcMode(htim, TIM_CHANNEL_CH1, TIM_OCMODE_FORCED_ACTIVE);
         TIM_disableChannel(htim, TIM_CHANNEL_CH1);
         TIM_enableChannelN(htim, TIM_CHANNEL_CH1);

         Step++;
     }
     else if (Step == 5)
     {
         /* Next step: Step 6 Configuration ---------------------------- */
         /*  Channel1 configuration */
         TIM_disableChannel(htim, TIM_CHANNEL_CH1);
         TIM_disableChannelN(htim, TIM_CHANNEL_CH1);

         /*  Channel2 configuration */
         TIM_setOcMode(htim, TIM_CHANNEL_CH2, TIM_OCMODE_PWM1);
         TIM_enableChannel(htim, TIM_CHANNEL_CH2);
         TIM_disableChannelN(htim, TIM_CHANNEL_CH2);

         /*  Channel3 configuration */
         TIM_setOcMode(htim, TIM_CHANNEL_CH3, TIM_OCMODE_FORCED_ACTIVE);
         TIM_disableChannel(htim, TIM_CHANNEL_CH3);
         TIM_enableChannelN(htim, TIM_CHANNEL_CH3);

         Step++;
     }
     else if (Step == 6)
     {
         /* Next step: Step 1 Configuration ---------------------------- */
         /*  Channel2 configuration */
         TIM_disableChannel(htim, TIM_CHANNEL_CH2);
         TIM_disableChannelN(htim, TIM_CHANNEL_CH2);

         /*  Channel1 configuration */
         TIM_setOcMode(htim, TIM_CHANNEL_CH1, TIM_OCMODE_PWM1);
         TIM_enableChannel(htim, TIM_CHANNEL_CH1);
         TIM_disableChannelN(htim, TIM_CHANNEL_CH1);

         /*  Channel3 configuration */
         TIM_setOcMode(htim, TIM_CHANNEL_CH3, TIM_OCMODE_FORCED_ACTIVE);
         TIM_disableChannel(htim, TIM_CHANNEL_CH3);
         TIM_enableChannelN(htim, TIM_CHANNEL_CH3);

         Step = 1;
     }
}
