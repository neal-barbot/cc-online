/**
  * @file       system_NS800RT7xxx.c
  * @author   	yangjun
  * @version    v1.0.0
  * @date       2025/05/08
  * @brief      System Init and Core Clock Frequency.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|yangjun|2024/09/29|create this file.
  * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#include "system_NS800RT7xxx.h"
#include "device.h"

/*----------------------------------------------------------------------------
  Define clocks
 *----------------------------------------------------------------------------*/
#define  SYSTEM_CLOCK    HXTL_FREQ_VALUE

/*----------------------------------------------------------------------------
  Define Vector 
 *----------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------
  Vector Table space in DTCM 
 *----------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------
  System Core Clock Variable
 *----------------------------------------------------------------------------*/
/* System Core Clock ---div--> Advanced High-performance Bus Clock
                     ---div--> Advanced High-performance Bus X Clock
                             & Advanced Peripheral Bus X Clock
                             & Module Clock */
volatile uint32_t SystemCoreClock  = SYSTEM_CLOCK;         /* System Core Clock Frequency */
volatile uint32_t HclkSourceClock  = SYSTEM_CLOCK >> 1;    /* Advanced Hclk Source Clock Frequency */
volatile uint32_t HCLKClock        = SYSTEM_CLOCK >> 0;    /* Advanced High-performance Bus Clock Frequency */
volatile uint32_t APB1Clock        = SYSTEM_CLOCK >> 0;    /* Advanced Peripheral Bus 1 Clock Frequency */
volatile uint32_t APB24Clock       = SYSTEM_CLOCK >> 0;    /* Advanced Peripheral Bus 2,4 Clock Frequency */
volatile uint32_t APB5Clock        = SYSTEM_CLOCK >> 0;    /* Advanced Peripheral Bus 5 Clock Frequency */
volatile uint32_t TraceClock       = SYSTEM_CLOCK >> 0;    /* Trace Clock Frequency */
volatile uint32_t FlashClock       = SYSTEM_CLOCK >> 0;    /* Flash Clock Frequency */
volatile uint32_t EPWMClock        = SYSTEM_CLOCK;         /* EPWM Clock Frequency */

/*----------------------------------------------------------------------------
  Clock Functions
 *----------------------------------------------------------------------------*/
/**
 * @brief   Setup the microcontroller system
 */
void SystemInit (void) {
    /************************************** SCB register start **************************************/
    SCB_EnableICache();
    SCB_EnableDCache();
    SCB->CACR |= SCB_CACR_FORCEWT_Msk;
    /* Enable CP10/CP11 Full Access */
    SCB->CPACR |= ((3U << 10U*2U) | (3U << 11U*2U));
    
    /* Determine whether the program is currently running on CPU1 or CPU2. */
    if((MCM->CPUID.WORDVAL & 0x01) == 0x01)
    {
        /* Set the base address of interrupt vector table */
        SCB->VTOR = 0x08000000;
    /*************************************** SCB register end ***************************************/

    /************************************** system clock start **************************************/
        RCC->UNLOCK.WORDVAL = 0x55AA6699;
        /* Enable MIRC2 & Check MIRC2 is ready */
        RCC->CR.BIT.MIRC2EN = 1;
        while (!RCC->CR.BIT.MIRC2RDY) {;}
        /* Set MIRC2 as system clock */
        RCC->CFGR.BIT.SWSEL = 0;
        /* Lock rcc register */
        RCC->UNLOCK.WORDVAL = 0x55AA6698;
    /*************************************** system clock end ***************************************/
    }
    else
    {
        /* Set the base address of interrupt vector table */
        SCB->VTOR = 0x08080000;
    }
}

/**
 * @brief   Update SystemCoreClock variable
 */
void SystemCoreClockUpdate (void)
{
    SystemCoreClock = RCC_getSysClockFrequency();
    HclkSourceClock = RCC_getHclkSourceFrequency();
    HCLKClock       = RCC_getHclkFrequency();
    APB1Clock       = RCC_getPclk1Frequency();
    APB24Clock      = RCC_getPclk2_4Frequency();
    APB5Clock       = RCC_getPclk5Frequency();
    TraceClock      = RCC_getTraceClockFrequency();
    FlashClock      = RCC_getFlashClockFrequency();
    EPWMClock       = RCC_getEpwmFrequency();
}

/**
 * @brief  Delay function constructed using systick
 * @param  us  the us time value you want to delay
 */
static inline uint32_t Cal_loadSystickValue (uint32_t us)
{
    return (SystemCoreClock / SYSTICK_TIME_UNIT) * us;
}

/**
 * @brief  Delay us function constructed using systick
 * @param  us  the us time value you want to delay
 */
__attribute__ ((section (".itcm") )) void Delay_us(uint32_t us)
{
    uint32_t ticks;
    uint32_t told, tnow, tcnt = 0;
    uint32_t reload;
    reload = SysTick->LOAD; 
    ticks = Cal_loadSystickValue(us); 
    told = SysTick->VAL; 

    while(1)
    {
        tnow = SysTick->VAL;

        if (tnow != told)
        {
            if (tnow < told)
            {
                tcnt += told - tnow;    /*  */
            }
            else
            {
                tcnt += reload - tnow + told;
            }

            told = tnow;

            if (tcnt >= ticks) break;   /*  */
        }
    }
}

/**
 * @brief  Delay ms function constructed using systick
 * @param  ms  the ms time value you want to delay
 */
__attribute__ ((section (".itcm") )) void Delay_ms(uint32_t ms)
{
    if (ms == 0)
    {
        return;
    }

    while(ms--)
    {
        Delay_us(1000);
    }
}
