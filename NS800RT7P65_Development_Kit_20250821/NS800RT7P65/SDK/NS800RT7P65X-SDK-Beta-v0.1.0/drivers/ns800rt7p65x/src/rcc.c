/**
  * @file       rcc.c
  * @author     bilang.xiong
  * @version    v1.0.0
  * @date       2025/5/20
  * @brief      Function file for NS800RT7xxx rcc module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0|bilang.xiong|2025/05/20|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#include "rcc.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/

/** @defgroup RCC_Private_Constants RCC Private Constants
  * @{
  * @brief  This macro defines the RCC wait timeout and the oscillator frequency.
  */

/** @defgroup RCC_Over_Time RCC Private Constants
  * @{
  * @brief  This macro defines the timeout value for operations, ensuring that the system does not wait indefinitely.
  *         The value can be adjusted based on specific requirements.
  */
#define MIRC1_READY_TIME    (500UL)        /*!< MIRC1 Ready Time */
#define MIRC2_READY_TIME    (500UL)        /*!< MIRC2 Ready Time */
#define LIRC_READY_TIME     (500000UL)     /*!< LIRC Ready Time */
#define HXTL_READY_TIME     (5000000UL)    /*!< HXTL Ready Time */
#define PLL_READY_TIME      (5000UL)       /*!< PLL Ready Time */
#define SYSCLK_SW_TIME      (5000UL)       /*!< System Clock Switch Time */

/**
  * @}
  */

/** @defgroup RCC_Frequencies RCC Private Frequency Constants
  * @{
  * @brief  This macro defines the value of the oscillator in Hz.
  */
#define HXTL_FREQ     HXTL_FREQ_VALUE     /*!< Frequency of HXTL in Hz */
#define MIRC1_FREQ    MIRC1_FREQ_VALUE    /*!< Frequency of MIRC1 in Hz */
#define MIRC2_FREQ    MIRC2_FREQ_VALUE    /*!< Frequency of MIRC2 in Hz */

/**
  * @}
  */

/**
  * @}
  */

/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief  Get the PLL Clock Frequency.
 * @note   This function determines the current PLL clock frequency based on the clock source
 *         and PLL configuration. It reads the software clock switch status and calculates the
 *         frequency accordingly.
 * @return Returns the pll clock frequency in Hz.
 *          - HXTL_FREQ: If the system clock source is HXTL.
 *          - MIRC1_FREQ: If the system clock source is MIRC1.
 *          - MIRC2_FREQ: If the system clock source is MIRC2.
 *          - Calculated frequency: If the system clock source is PLL, 
 *            based on PLLM, PLLN, PLLP, and PLL source.
 */
static uint32_t RCC_getPllFrequency (void)
{
    uint32_t pllFreq = 0;

    switch (RCC_readPllClockSource())
    {
        case 0:
            pllFreq = MIRC2_FREQ;
            break;
        case 1:
            pllFreq = HXTL_FREQ;
            break;
        default:
            pllFreq = MIRC1_FREQ;
            break;
    }
    pllFreq = pllFreq * (RCC_readPllmValue()) / (RCC_readPllnValue() + 1) / ((RCC_readPllpValue() + 1) << 1);

    return pllFreq;
}

/**
 * @brief  Get the System Clock Frequency.
 * @note   This function determines the current system clock frequency based on the clock source
 *         and PLL configuration. It reads the software clock switch status and calculates the
 *         frequency accordingly.
 * @return Returns the system clock frequency in Hz.
 *          - HXTL_FREQ: If the system clock source is HXTL.
 *          - MIRC1_FREQ: If the system clock source is MIRC1.
 *          - MIRC2_FREQ: If the system clock source is MIRC2.
 *          - Calculated frequency: If the system clock source is PLL, 
 *            based on PLLM, PLLN, PLLP, and PLL source.
 */
uint32_t RCC_getSysClockFrequency (void)
{
    uint32_t sysClockFreq = 0;

    switch (RCC_readSoftwareClockSwitchStatus())
    {
        case 0:
            sysClockFreq = MIRC2_FREQ;
            break;
        /* system clock source is HXTL */
        case 1:
            sysClockFreq = HXTL_FREQ;
            break;
        /* system clock source is PLL */
        case 2:
            sysClockFreq = RCC_getPllFrequency();
            break;
        /* system clock source is MIRC1 */
        case 3:
            sysClockFreq = MIRC1_FREQ;
            break;
        /* Register not supported, return max value is error */
        default:
            sysClockFreq = 0xFFFFFFFF;
            break;
    }

    return sysClockFreq;
}

/**
 * \brief  Get the HCLK Clock Source Frequency.
 * \note   This function determines the current HCLK clock Source frequency
 * \return Returns the HCLK Source clock frequency in Hz.
 */
uint32_t RCC_getHclkSourceFrequency (void)
{
    return (RCC_getSysClockFrequency() >> (uint16_t)RCC_getSysClkDiv());
}

/**
 * \brief  Get the HCLK (AHB) Clock Frequency.
 * \note   This function determines the current HCLK (AHB) clock frequency based on the system clock frequency
 *         and the AHB prescaler. It reads the system clock frequency and divides it by the AHB prescaler value.
 * \return Returns the HCLK (AHB) clock frequency in Hz.
 */
uint32_t RCC_getHclkFrequency (void)
{
    return (RCC_getHclkSourceFrequency() >> ((uint16_t)RCC_getHclkClkSelecton()));
}

/**
 * @brief  Get the PCLK1 (APB1) Clock Frequency.
 * @note   This function determines the current PCLK1 (APB1) clock frequency based on the HCLK (AHB) clock frequency
 *         and the APB1 prescaler. It reads the HCLK frequency and divides it by the APB1 prescaler value.
 * @return Returns the PCLK1 (APB1) clock frequency in Hz.
 */
uint32_t RCC_getPclk1Frequency (void)
{
    return (RCC_getHclkSourceFrequency() >> ((uint16_t)RCC_getApb1ClkDiv()) >> ((uint16_t)RCC_getHclkClkSelecton()));
}

/**
 * @brief  Get the PCLK2,4 (APB2,4) Clock Frequency.
 * @note   This function determines the current PCLK2,4 (APB2,4) clock frequency based on the HCLK (AHB) 
 *         clock frequency and the APB2,4 prescaler. It reads the HCLK frequency and divides it 
 *         by the APB2,4 prescaler value.
 * @return Returns the PCLK2,4 (APB2,4) clock frequency in Hz.
 */
uint32_t RCC_getPclk2_4Frequency (void)
{
    return (RCC_getHclkSourceFrequency() >> ((uint16_t)RCC_getApb2ClkDiv()) >> ((uint16_t)RCC_getHclkClkSelecton()));
}

/**
 * @brief  Get the PCLK5 (APB5) Clock Frequency.
 * @note   This function determines the current PCLK5 (APB5) clock frequency based on the HCLK (AHB) clock frequency
 *         and the APB5 prescaler. It reads the HCLK frequency and divides it by the APB5 prescaler value.
 * @return Returns the PCLK5 (APB5) clock frequency in Hz.
 */
uint32_t RCC_getPclk5Frequency (void)
{
    return (RCC_getHclkSourceFrequency() >> ((uint16_t)RCC_getApb5ClkDiv())>>((uint16_t)RCC_getHclkClkSelecton()));
}

/**
 * @brief  Get the EPWM Clock Frequency.
 * @note   This function determines the current EPWM clock frequency based on the HCLK Source clock frequency
 *         and the EPWMCLKDIV prescaler. It reads the HCLK Source frequency and divides it by the HCLK Source prescaler value.
 * @return Returns the EPWM clock frequency in Hz.
 */
uint32_t RCC_getEpwmFrequency (void)
{
    return (RCC_getHclkFrequency() >> (READ_BIT(RCC->CFGR2.WORDVAL, RCC_EPWMCLKDIV_M) >> 12));
}

/**
 * @brief  Get the Trace Clock Frequency.
 * @note   This function determines the current Trace clock frequency based on the HCLK (AHB) clock frequency
 *         and the Trace prescaler. It reads the HCLK frequency and divides it by the Trace prescaler value.
 * @return Returns the Trace clock frequency in Hz.
 */
uint32_t RCC_getTraceClockFrequency (void)
{
    return (RCC_getHclkSourceFrequency() >> ((uint16_t)RCC_getTraceClockDiv()) >> ((uint16_t)RCC_getHclkClkSelecton()));
}

/**
 * @brief  Get the Flash Clock Frequency.
 * @note   This function determines the current Flash clock frequency based on the HCLK (AHB) clock frequency
 *         and the Flash prescaler. It reads the HCLK frequency and divides it by the Flash prescaler value.
 * @return Returns the Flash clock frequency in Hz.
 */
uint32_t RCC_getFlashClockFrequency (void)
{
    return (RCC_getHclkSourceFrequency() >> ((uint16_t)RCC_getFlashClockDiv()) >> ((uint16_t)RCC_getHclkClkSelecton()));
}

/**
 * @brief  Sets the trace clock division.
 * @note   Before switching the clock, make sure the trace clock division is correct.
 * @param  freq  Specifies the system clock frequency.
 */
static void RCC_setTraceClockDiv (uint32_t freq)
{
    RCC_TraceClockDivSelection div = RCC_TRACE_DIV_1;

    while((freq > 100000000UL) && (++div <= RCC_TRACE_DIV_16))
    {
        freq = (freq >> div);
    }

    RCC_selectTraceClockDiv(div);
}

/**
 * @brief  Sets the flash clock division.
 * @note   Before switching the clock, make sure the flash clock division is correct.
 * @param  freq  Specifies the system clock frequency.
 */
static void RCC_setFlashClockDiv (uint32_t freq)
{
    uint32_t div=0,latency=0;

    if(freq <= 30000000)
    {
        latency = 0;
    }
    if((freq > 30000000) && (freq <= 60000000))
    {
        latency = 1;
    }
    else if((freq > 60000000) && (freq <= 90000000))
    {
        latency = 2;
    }
    else if((freq > 90000000) && (freq <= 120000000))
    {
        latency = 3;
    }
    else if((freq > 120000000) && (freq <= 150000000))
    {
        latency = 4;
    }
    else if((freq > 150000000) && (freq <= 180000000))
    {
        div = 1;
        latency = 2;
    }
    else if((freq > 180000000) && (freq <= 240000000))
    {
        div = 1;
        latency = 3;
    }
    else if((freq > 240000000) && (freq <= 300000000))
    {
        div = 1;
        latency = 4;
    }
    else if((freq > 300000000) && (freq <= 360000000))
    {
        div = 2;
        latency = 2;
    }
    else if((freq > 360000000) && (freq <= 480000000))
    {
        div = 2;
        latency = 3;
    }
    if(div != 0)
    {
        RCC->CFGR2.BIT.FLASHDIV = div;
    }
    FLASH->ACR.BIT.LATENCY = latency;
}


/**
 * @brief  Configures the system clock source and related clock dividers.
 * @note   Before switching the clock, ensure that the clock source is enabled and ready.
 * @param  sysClockConfig    Specifies the system clock source.
 *                            This parameter can be any value of @ref RCC_SYSCLKSRC
 * @return Returns 0 if the clock configuration is successful, otherwise returns 1.
 */
uint32_t RCC_setClock (RCC_SysclkSrc sysClockConfig)
{
    uint32_t wait_time = SYSCLK_SW_TIME;
    uint32_t status    = 1;
    uint32_t clockstatus;

    RCC_unlockRccRegister();

    clockstatus = RCC_readSoftwareClockSwitchStatus();

    switch (sysClockConfig)
    {
        case 1:
            if (RCC_readHxtlRdyFlag())
            {
                /* configure HXTL as the system clock source */
                RCC_selectSoftwareClock(RCC_SYSCLKSOURCE_HXTL);
                while ((RCC_readSoftwareClockSwitchStatus() != RCC_SYSCLKSTATUS_HXTL) && (--wait_time))
                    ;
                if (wait_time)
                {
                    /* configure trace clock div according to pll frequency */
                    RCC_setTraceClockDiv(HXTL_FREQ);
                    /* configure flash clock div according to pll frequency */
                    RCC_setFlashClockDiv(HXTL_FREQ);
                     
                    status = 0;
                }
                else
                {
                    RCC_selectSoftwareClock((RCC_SysclkSrc)(clockstatus));
                }
            }
            break;
        case RCC_SYSCLKSOURCE_PLL:
            if (RCC_readPllLkdtFlag())
            {
                SET_BIT(RCC->CFGR.WORDVAL,0x100);
                /* get the current pll frequency */
                uint32_t frequency = RCC_getPllFrequency();
                /* configure trace clock div according to pll frequency */
                RCC_setTraceClockDiv(frequency);
                /* configure flash clock div according to pll frequency */
                RCC_setFlashClockDiv(frequency);
                /* configure PLL as the system clock source */
                RCC_selectSoftwareClock(RCC_SYSCLKSOURCE_PLL);

                CLEAR_BIT(RCC->CFGR.WORDVAL,0x100);

                while ((RCC_readSoftwareClockSwitchStatus() != RCC_SYSCLKSTATUS_PLL) && (--wait_time))
                    ;
                if (wait_time)
                {
                    status = 0;
                }
                else
                {
                    RCC_selectSoftwareClock((RCC_SysclkSrc)(clockstatus));
                }
            }
            break;
        case RCC_SYSCLKSOURCE_MIRC1:
            if (RCC_readMirc1RdyFlag())
            {
                RCC_selectSoftwareClock(RCC_SYSCLKSOURCE_MIRC1);
                while ((RCC_readSoftwareClockSwitchStatus() != RCC_SYSCLKSTATUS_MIRC1) && (--wait_time))
                    ;
                if (wait_time)
                {
                    /* configure trace clock div according to pll frequency */
                    RCC_setTraceClockDiv(MIRC1_FREQ);
                    /* configure flash clock div according to pll frequency */
                    RCC_setFlashClockDiv(MIRC1_FREQ);


                    status = 0;
                }
                else
                {
                    RCC_selectSoftwareClock((RCC_SysclkSrc)(clockstatus));
                }
            }
            break;
        default:
            if (RCC_readMirc2RdyFlag())
            {
                RCC_selectSoftwareClock(RCC_SYSCLKSOURCE_MIRC2);
                while ((RCC_readSoftwareClockSwitchStatus() != RCC_SYSCLKSTATUS_MIRC2) && (--wait_time))
                    ;

                if (wait_time)
                {
                    /* configure trace clock div according to pll frequency */
                    RCC_setTraceClockDiv(MIRC2_FREQ);
                    /* configure flash clock div according to pll frequency */
                    RCC_setFlashClockDiv(MIRC2_FREQ);

                    status = 0;
                }
                else
                {
                    RCC_selectSoftwareClock((RCC_SysclkSrc)(clockstatus));
                }
            }
            break;
    }

    RCC_lockRccRegister();

    return status;
}

/**
 * @brief  Read the Software Clock Switch Status.
 * @note   This function reads the SWSTA bit in the RCC Configuration Register (RCC->CFGR)
 *         and returns its value after shifting it right by 4 bits.
 * @return Returns the software clock switch status.
 *          - 0: RCC_SYSCLKSTATUS_MIRC2
 *          - 1: RCC_SYSCLKSTATUS_HXTL
 *          - 2: RCC_SYSCLKSTATUS_PLL
 *          - 3: RCC_SYSCLKSTATUS_MIRC1
 */
RCC_SysclkStatus RCC_getClockSource (void)
{
    return (RCC_SysclkStatus)(READ_BIT(RCC->CFGR.WORDVAL, RCC_SWSTA_M) >> 4);
}

/**
 * @brief  Configures the clock division settings for the Microcontroller Clock Output (MCO).
 * @param  config    Configuration value for clock division settings.
 *                    This parameter can be value of @ref CLOCKDIVCONFIG
 */
void RCC_configClockDiv (uint32_t config , uint32_t config2)
{
    RCC_unlockRccRegister();
    MODIFY_REG(RCC->CFGR.WORDVAL, 0xFFFFFF00U, config);
    MODIFY_REG(RCC->CFGR2.WORDVAL, 0x1777U, config2);
    RCC_lockRccRegister();
}

/**
 * @brief  Configures the Microcontroller Clock Output (MCO) settings.
 * @param  mcoSelction    Specifies the MCO selection (MCO1 or MCO2).
 *                         This parameter can be any value of @ref RCC_MCOSEL
 * @param  mcoSource      Specifies the source for the MCO output.
 *                         This parameter can be any value of @ref RCC_MCOSOURCESEL
 * @param  mcoDiv         Specifies the divider for the MCO output.
 *                         This parameter can be any value of @ref RCC_MCODIVSEL
 * @param  mcoStatus      Specifies whether to enable or disable the MCO output.
 *                         This parameter can be any value of @ref RCC_FUNON
 */
void RCC_configMco (RCC_McoSel mcoSelction, RCC_McoSourceSel mcoSource, RCC_McoDivSel mcoDiv, RCC_FunOn mcoStatus)
{
    RCC_unlockRccRegister();

    if (mcoSelction == RCC_MCO1)
    {
        RCC_selectMco1OutputSource((RCC_McoSourceSel)(mcoSource));
        RCC_selectMco1OutputDiv((RCC_McoDivSel)(mcoDiv));
        if (mcoStatus == RCC_FUN_ON)
        {
            RCC_enableMco1();
        }
        else
        {
            RCC_disableMco1();
        }
    }
    else
    {
        RCC_selectMco2OutputSource((RCC_McoSourceSel)(mcoSource));
        RCC_selectMco2OutputDiv((RCC_McoDivSel)(mcoDiv));
        if (mcoStatus == RCC_FUN_ON)
        {
            RCC_enableMco2();
        }
        else
        {
            RCC_disableMco2();
        }
    }

    RCC_lockRccRegister();
}

/**
 * @brief  Configures the RCC interrupt settings.
 * @param  intSource    Specifies the interrupt source to configure.
 *                       This parameter can be any combination of values from @ref RCC_INTSOURCESELECTION
 * @param  intStatus    Specifies whether to enable or disable the specified interrupt.
 *                       This parameter can be any value of @ref RCC_FUNON
 */
void RCC_configInt (RCC_IntSourceSelection intSource, RCC_FunOn intStatus)
{
    RCC_unlockRccRegister();

    if (intStatus == RCC_FUN_ON)
    {
        SET_BIT(RCC->IER.WORDVAL, (RCC_IntSourceSelection)(intSource));
    }
    else
    {
        CLEAR_BIT(RCC->IER.WORDVAL, (RCC_IntSourceSelection)(intSource));
    }

    RCC_lockRccRegister();
}

/**
 * @brief  Clear the specified RCC interrupt flag.
 * @note   This function clears the specified interrupt flag based on the provided interrupt source.
 * @param  intSource    Specifies the interrupt source whose flag is to be cleared.
 *                       This parameter can be any combination of values from @ref RCC_INTSOURCESELECTION
 */
void RCC_clearIntFlag (RCC_IntSourceSelection intSource)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->CLR.WORDVAL, intSource);
    RCC_lockRccRegister();
}

/**
 * @brief  Enables the MIRC2 oscillator and waits for it to be ready.
 * @note   This function enables the MIRC2 oscillator and waits for it to become ready.
 * @return Returns 0 if the MIRC2 oscillator is successfully enabled and ready, otherwise returns 1.
 */
uint32_t RCC_enableMirc2Oscillator (void)
{
    uint32_t status;
    uint32_t wait_time;

    RCC_unlockRccRegister();
    status = 1;
    /* Enable MIRC2 */
    RCC_enableMirc2();
    wait_time = MIRC2_READY_TIME;
    while ((RCC_readMirc2RdyFlag() != 1) && (--wait_time));
    if (wait_time)
    {
        status = 0;
    }
    RCC_lockRccRegister();

    return status;
}

/**
 * @brief  Enables the MIRC1 oscillator and waits for it to be ready.
 * @note   This function enables the MIRC1 oscillator and waits for it to become ready.
 * @return Returns 0 if the MIRC1 oscillator is successfully enabled and ready, otherwise returns 1.
 */
uint32_t RCC_enableMirc1Oscillator (void)
{
    uint32_t status;
    uint32_t wait_time;

    RCC_unlockRccRegister();
    status = 1;
    /* Enable MIRC1 */
    RCC_enableMirc1();
    wait_time = MIRC1_READY_TIME;
    while ((RCC_readMirc1RdyFlag() != 1) && (--wait_time));
    if (wait_time)
    {
        status = 0;
    }
    RCC_lockRccRegister();

    return status;
}

/**
 * @brief  Enables the LIRC oscillator and waits for it to be ready.
 * @note   This function enables the LIRC oscillator and waits for it to become ready.
 * @return Returns 0 if the LIRC oscillator is successfully enabled and ready, otherwise returns 1.
 */
uint32_t RCC_enableLircOscillator (void)
{
    uint32_t status;
    uint32_t wait_time;

    RCC_unlockRccRegister();
    status = 1;
    /* Enable LIRC */
    RCC_enableLirc();
    wait_time = LIRC_READY_TIME;
    while ((RCC_readLircRdyFlag() != 1) && (--wait_time));
    if (wait_time)
    {
        status = 0;
    }
    RCC_lockRccRegister();

    return status;
}

/**
 * @brief  Disables the MIRC2 oscillator and waits for it to be disabled.
 * @note   This function disables the MIRC2 oscillator and waits until it is fully disabled.
 *         It returns a status indicating success or failure.
 * @return Returns 0 if the MIRC2 oscillator is successfully disabled, otherwise returns 1.
 */
uint32_t RCC_disableMirc2Oscillator (void)
{
    uint32_t status;
    uint32_t wait_time;

    RCC_unlockRccRegister();
    status = 1;
    /* Disable MIRC2 */
    RCC_disableMirc2();
    wait_time = MIRC2_READY_TIME;
    while ((RCC_readMirc2RdyFlag() != 0) && (--wait_time));
    if (wait_time)
    {
        status = 0;
    }
    RCC_lockRccRegister();

    return status;
}

/**
 * @brief  Disables the MIRC1 oscillator and waits for it to be disabled.
 * @note   This function disables the MIRC1 oscillator and waits until it is fully disabled.
 *         It returns a status indicating success or failure.
 * @return Returns 0 if the MIRC1 oscillator is successfully disabled, otherwise returns 1.
 */
uint32_t RCC_disableMirc1Oscillator (void)
{
    uint32_t status;
    uint32_t wait_time;

    RCC_unlockRccRegister();
    status = 1;
    /* Disable MIRC1 */
    RCC_disableMirc1();
    wait_time = MIRC1_READY_TIME;
    while ((RCC_readMirc1RdyFlag() != 0) && (--wait_time));
    if (wait_time)
    {
        status = 0;
    }
    RCC_lockRccRegister();

    return status;
}

/**
 * @brief  Disables the LIRC oscillator and waits for it to be disabled.
 * @note   This function disables the LIRC oscillator and waits until it is fully disabled.
 *         It returns a status indicating success or failure.
 * @return Returns 0 if the LIRC oscillator is successfully disabled, otherwise returns 1.
 */
uint32_t RCC_disableLircOscillator (void)
{
    uint32_t status;
    uint32_t wait_time;

    RCC_unlockRccRegister();
    status = 1;
    /* Disable LIRC */
    RCC_disableLirc();
    wait_time = LIRC_READY_TIME;
    while ((RCC_readLircRdyFlag() != 0) && (--wait_time));
    if (wait_time)
    {
        status = 0;
    }
    RCC_lockRccRegister();

    return status;
}

/**
 * @brief  Configure the PLL with the specified settings.
 * @note   This function configures the PLL based on the provided configuration parameters.
 * @param  pllConfig       Specifies the PLL configuration settings.
 *                          This parameter can include values from @ref PLLCONFIG
 * @param  pllExtConfig    Specifies the PLL configuration settings.
 *                          This parameter can include values from @ref PLLEXTCONFIG
 * @param  pllStatus       Specifies whether to enable or disable the PLL.
 *                          This parameter can be any value of @ref RCC_FUNON
 * @return Returns 0 if the pll configuration is successful, otherwise returns 1.
 */
uint32_t RCC_configPll (uint32_t pllConfig, uint32_t pllExtConfig, RCC_FunOn pllStatus)
{
    uint32_t pllm, plln, pllp, pllq, pllr, pllsource, pll_forcelk, pll_lkdt;
    uint32_t wait_time;
    uint32_t status;

    RCC_unlockRccRegister();

    status = 1;
    if (RCC_readSoftwareClockSwitchStatus() == RCC_SYSCLKSTATUS_PLL)
    {
        if ((RCC_enableMirc2Oscillator() == 0) && (RCC_setClock(RCC_SYSCLKSOURCE_MIRC2) == 0))
        {
            wait_time = PLL_READY_TIME;
            RCC_disablePll();
            while ((RCC_readPllLkdtFlag() != 0) && (--wait_time));
            if (wait_time)
            {
                status = 0;
            }
        }
    }
    else
    {
        wait_time = PLL_READY_TIME;
        RCC_disablePll();
        while ((RCC_readPllLkdtFlag() != 0) && (--wait_time));
        if (wait_time)
        {
            status = 0;
        }
    }

    if ((status == 0) && (pllStatus == RCC_FUN_ON))
    {
        pllm = (pllConfig >> 8) & 0xFFUL;
        plln = (pllConfig >> 4) & 0xFUL;
        pllp = (pllConfig >> 17) & 0x1FUL;
        pllsource = (pllConfig) & 0x3UL;

        /* Configure PLLM and PLLN */
        RCC_selectPllm((RCC_PllmSelection)(pllm));
        RCC_selectPlln((RCC_PllnSelection)(plln));

        /* Configure PLLP and enable its clock output */
        RCC_selectPllp((RCC_PllpSelection)(pllp));
        RCC_enablePllpClockOutput();

        /* Configure PLL source */
        RCC_selectPllClockSource((RCC_PllSrc)(pllsource));

        /* Extract PLLQ and PLLR values from pllExtConfig */
        pllq = (pllExtConfig >> 27) & 0x1FUL;
        pllr = (pllExtConfig >> 22) & 0x1FUL;

        /* Extract Force Lock Detection and Lock Deviation values from pllExtConfig */
        pll_forcelk = (pllExtConfig >> 18) & 0x1UL;
        pll_lkdt = (pllExtConfig >> 16) & 0x3UL;

        /* Configure PLLQ and enable its clock output */
        RCC_selectPllq((RCC_PllqSelection)(pllq));
        RCC_enablePllqClockOutput();

        /* Configure PLLR and enable its clock output */
        RCC_selectPllr((RCC_PllrSelection)(pllr));
        RCC_enablePllrClockOutput();

        /* configure PLL dbg cp filt and vcorng */
        WRITE_REG(RCC->PLLTCR.WORDVAL, ((pllExtConfig & 0xFFFFUL) | RCC_PLLCTRL_KEY));

        /* Configure Force Lock Detection */
        if (pll_forcelk == ENABLE)
        {
            RCC_enablePllForceLock();
        }
        else
        {
            RCC_disablePllForceLock();
        }

        /* Configure Lock Deviation */
        RCC_selectPllLdkt((RCC_PllLkdtSelection)(pll_lkdt));

        RCC_enablePll();
        wait_time = PLL_READY_TIME;
        while ((RCC_readPllLkdtFlag() != 1) && (--wait_time));
        if (wait_time == 0)
        {
            status = 1;
        }  
    }
    
    RCC_selectHclkClkSource (RCC_HCLKSOURCE_CPUCLK_2);

    RCC_lockRccRegister();

    return status;
}

/**
 * @brief  Reset the specified AHB1 peripheral(s).
 * @note   This function resets one or more AHB1 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific AHB1 peripheral reset request.
 * @param  peripheral    Specifies the AHB1 peripheral(s) to be reset.
 *                        This parameter is a combination of values from @ref RCC_AHBRST1MASKS
 */
void RCC_resetAhb1Peripheral (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->AHBRST1.WORDVAL, peripheral);
    CLEAR_BIT(RCC->AHBRST1.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Reset the specified AHB2 peripheral(s).
 * @note   This function resets one or more AHB2 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific AHB2 peripheral reset request.
 * @param  peripheral    Specifies the AHB2 peripheral(s) to be reset.
 *                        This parameter is a combination of values from @ref RCC_AHBRST2MASKS
 */
void RCC_resetAhb2Peripheral (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->AHBRST2.WORDVAL, peripheral);
    CLEAR_BIT(RCC->AHBRST2.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Reset the specified APB1 peripheral(s).
 * @note   This function resets one or more APB1 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB1 peripheral reset request.
 * @param  peripheral    Specifies the APB1 peripheral(s) to be reset.
 *                        This parameter is a combination of values from @ref RCC_APBRST1MASKS
 */
void RCC_resetApb1Peripheral (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->APBRST1.WORDVAL, peripheral);
    CLEAR_BIT(RCC->APBRST1.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Reset the specified APB2 peripheral(s).
 * @note   This function resets one or more APB2 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB2 peripheral reset request.
 * @param  peripheral    Specifies the APB2 peripheral(s) to be reset.
 *                        This parameter is a combination of values from @ref RCC_APBRST2MASKS
 */
void RCC_resetApb2Peripheral (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->APBRST2.WORDVAL, peripheral);
    CLEAR_BIT(RCC->APBRST2.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Reset the specified APB3 peripheral(s).
 * @note   This function resets one or more APB3 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB3 peripheral reset request.
 * @param  peripheral    Specifies the APB3 peripheral(s) to be reset.
 *                        This parameter is a combination of values from @ref RCC_APBRST3MASKS
 */
void RCC_resetApb3Peripheral (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->APBRST3.WORDVAL, peripheral);
    CLEAR_BIT(RCC->APBRST3.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Reset the specified APB5 peripheral(s).
 * @note   This function resets one or more APB5 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB5 peripheral reset request.
 * @param  peripheral    Specifies the APB5 peripheral(s) to be reset.
 *                        This parameter is a combination of values from @ref RCC_APBRST5MASKS
 */
void RCC_resetApb5Peripheral (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->APBRST5.WORDVAL, peripheral);
    CLEAR_BIT(RCC->APBRST5.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Reset the specified APB6 peripheral(s).
 * @note   This function resets one or more APB6 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB5 peripheral reset request.
 * @param  peripheral    Specifies the APB6 peripheral(s) to be reset.
 *                        This parameter is a combination of values from @ref RCC_APBRST6MASKS
 */
void RCC_resetApb6Peripheral (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->APBRST6.WORDVAL, peripheral);
    CLEAR_BIT(RCC->APBRST6.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Reset the specified APB8 peripheral(s).
 * @note   This function resets one or more APB5 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB5 peripheral reset request.
 * @param  peripheral    Specifies the APB8 peripheral(s) to be reset.
 *                        This parameter is a combination of values from @ref RCC_APBRST8MASKS
 */
void RCC_resetApb8Peripheral (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->APBRST8.WORDVAL, peripheral);
    CLEAR_BIT(RCC->APBRST8.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified AHB1 peripheral(s) clock.
 * @note   This function enables the clock for one or more AHB1 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific AHB1 peripheral clock enable request.
 * @param  peripheral    Specifies the AHB1 peripheral(s) clock to be enabled.
 *                        This parameter is a combination of values from @ref RCC_HCLKEN1MASKS
 */
void RCC_enableAhb1PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->HCLKEN1.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified AHB2 peripheral(s) clock.
 * @note   This function enables the clock for one or more AHB2 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific AHB2 peripheral clock enable request.
 * @param  peripheral    Specifies the AHB2 peripheral(s) clock to be enabled.
 *                        This parameter is a combination of values from @ref RCC_HCLKEN2MASKS
 */
void RCC_enableAhb2PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->HCLKEN2.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified APB1 peripheral(s) clock.
 * @note   This function enables the clock for one or more APB1 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB1 peripheral clock enable request.
 * @param  peripheral    Specifies the APB1 peripheral(s) clock to be enabled.
 *                        This parameter is a combination of values from @ref RCC_PCLKEN1MASKS
 */
void RCC_enableApb1PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->PCLKEN1.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified APB2 peripheral(s) clock.
 * @note   This function enables the clock for one or more APB2 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB2 peripheral clock enable request.
 * @param  peripheral    Specifies the APB2 peripheral(s) clock to be enabled.
 *                        This parameter is a combination of values from @ref RCC_PCLKEN2MASKS
 */
void RCC_enableApb2PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->PCLKEN2.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified APB3 peripheral(s) clock.
 * @note   This function enables the clock for one or more APB3 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB3 peripheral clock enable request.
 * @param  peripheral    Specifies the APB3 peripheral(s) clock to be enabled.
 *                        This parameter is a combination of values from @ref RCC_PCLKEN3MASKS
 */
void RCC_enableApb3PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->PCLKEN3.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified APB5 peripheral(s) clock.
 * @note   This function enables the clock for one or more APB5 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB5 peripheral clock enable request.
 * @param  peripheral    Specifies the APB5 peripheral(s) clock to be enabled.
 *                        This parameter is a combination of values from @ref RCC_PCLKEN5MASKS
 */
void RCC_enableApb5PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->PCLKEN5.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified APB6 peripheral(s) clock.
 * @note   This function enables the clock for one or more APB6 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB6 peripheral clock enable request.
 * @param  peripheral    Specifies the APB6 peripheral(s) clock to be enabled.
 *                        This parameter is a combination of values from @ref RCC_PCLKEN6MASKS
 */
void RCC_enableApb6PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->PCLKEN6.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified APB8 peripheral(s) clock.
 * @note   This function enables the clock for one or more APB8 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB8 peripheral clock enable request.
 * @param  peripheral    Specifies the APB8 peripheral(s) clock to be enabled.
 *                        This parameter is a combination of values from @ref RCC_PCLKEN8MASKS
 */
void RCC_enableApb8PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->PCLKEN8.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified AHB1 peripheral(s) clock.
 * @note   This function disables the clock for one or more AHB1 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific AHB1 peripheral clock disable request.
 * @param  peripheral    Specifies the AHB1 peripheral(s) clock to be disabled.
 *                        This parameter is a combination of values from @ref RCC_HCLKEN1MASKS
 */
void RCC_disableAhb1PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->HCLKEN1.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified AHB2 peripheral(s) clock.
 * @note   This function disables the clock for one or more AHB2 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific AHB2 peripheral clock disable request.
 * @param  peripheral    Specifies the AHB2 peripheral(s) clock to be disabled.
 *                        This parameter is a combination of values from @ref RCC_HCLKEN2MASKS
 */
void RCC_disableAhb2PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->HCLKEN2.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified APB1 peripheral(s) clock.
 * @note   This function disables the clock for one or more APB1 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB1 peripheral clock disable request.
 * @param  peripheral    Specifies the APB1 peripheral(s) clock to be disabled.
 *                        This parameter is a combination of values from @ref RCC_PCLKEN1MASKS
 */
void RCC_disableApb1PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->PCLKEN1.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified APB2 peripheral(s) clock.
 * @note   This function disables the clock for one or more APB2 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB2 peripheral clock disable request.
 * @param  peripheral    Specifies the APB2 peripheral(s) clock to be disabled.
 *                        This parameter is a combination of values from @ref RCC_PCLKEN2MASKS
 */
void RCC_disableApb2PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->PCLKEN2.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified APB3 peripheral(s) clock.
 * @note   This function disables the clock for one or more APB3 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB3 peripheral clock disable request.
 * @param  peripheral    Specifies the APB3 peripheral(s) clock to be disabled.
 *                        This parameter is a combination of values from @ref RCC_PCLKEN3MASKS
 */
void RCC_disableApb3PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->PCLKEN3.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified APB5 peripheral(s) clock.
 * @note   This function disables the clock for one or more APB5 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB5 peripheral clock disable request.
 * @param  peripheral    Specifies the APB5 peripheral(s) clock to be disabled.
 *                        This parameter is a combination of values from @ref RCC_PCLKEN5MASKS
 */
void RCC_disableApb5PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->PCLKEN5.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified APB6 peripheral(s) clock.
 * @note   This function disables the clock for one or more APB6 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB6 peripheral clock disable request.
 * @param  peripheral    Specifies the APB6 peripheral(s) clock to be disabled.
 *                        This parameter is a combination of values from @ref RCC_PCLKEN6MASKS
 */
void RCC_disableApb6PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->PCLKEN6.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified APB8 peripheral(s) clock.
 * @note   This function disables the clock for one or more APB8 peripherals based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB8 peripheral clock disable request.
 * @param  peripheral    Specifies the APB8 peripheral(s) clock to be disabled.
 *                        This parameter is a combination of values from @ref RCC_PCLKEN8MASKS
 */
void RCC_disableApb8PeripheralClock (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->PCLKEN8.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified AHB1 peripheral(s) clock in sleep mode.
 * @note   This function enables the clock for one or more AHB1 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific AHB1 peripheral clock enable request in sleep mode.
 * @param  peripheral    Specifies the AHB1 peripheral(s) clock to be enabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_HCLKLPEN1MASKS
 */
void RCC_enableAhb1PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->HCLKLPEN1.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified AHB2 peripheral(s) clock in sleep mode.
 * @note   This function enables the clock for one or more AHB2 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific AHB2 peripheral clock enable request in sleep mode.
 * @param  peripheral    Specifies the AHB2 peripheral(s) clock to be enabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_HCLKLPEN2MASKS
 */
void RCC_enableAhb2PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->HCLKLPEN2.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified APB1 peripheral(s) clock in sleep mode.
 * @note   This function enables the clock for one or more APB1 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB1 peripheral clock enable request in sleep mode.
 * @param  peripheral    Specifies the APB1 peripheral(s) clock to be enabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_PCLKLPEN1MASKS
 */
void RCC_enableApb1PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->PCLKLPEN1.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified APB2 peripheral(s) clock in sleep mode.
 * @note   This function enables the clock for one or more APB2 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB2 peripheral clock enable request in sleep mode.
 * @param  peripheral    Specifies the APB2 peripheral(s) clock to be enabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_PCLKLPEN2MASKS
 */
void RCC_enableApb2PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->PCLKLPEN2.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified APB3 peripheral(s) clock in sleep mode.
 * @note   This function enables the clock for one or more APB3 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB3 peripheral clock enable request in sleep mode.
 * @param  peripheral    Specifies the APB3 peripheral(s) clock to be enabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_PCLKLPEN3MASKS
 */
void RCC_enableApb3PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->PCLKLPEN3.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified APB5 peripheral(s) clock in sleep mode.
 * @note   This function enables the clock for one or more APB5 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB5 peripheral clock enable request in sleep mode.
 * @param  peripheral    Specifies the APB5 peripheral(s) clock to be enabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_PCLKLPEN5MASKS
 */
void RCC_enableApb5PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->PCLKLPEN5.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified APB6 peripheral(s) clock in sleep mode.
 * @note   This function enables the clock for one or more APB6 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB6 peripheral clock enable request in sleep mode.
 * @param  peripheral    Specifies the APB6 peripheral(s) clock to be enabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_PCLKLPEN6MASKS
 */
void RCC_enableApb6PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->PCLKLPEN6.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Enable the specified APB8 peripheral(s) clock in sleep mode.
 * @note   This function enables the clock for one or more APB8 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB8 peripheral clock enable request in sleep mode.
 * @param  peripheral    Specifies the APB8 peripheral(s) clock to be enabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_PCLKLPEN8MASKS
 */
void RCC_enableApb8PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    SET_BIT(RCC->PCLKLPEN8.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified AHB1 peripheral(s) clock in sleep mode.
 * @note   This function disables the clock for one or more AHB1 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific AHB1 peripheral clock disable request in sleep mode.
 * @param  peripheral    Specifies the AHB1 peripheral(s) clock to be disabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_HCLKLPEN1MASKS
 */
void RCC_disableAhb1PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->HCLKLPEN1.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified AHB2 peripheral(s) clock in sleep mode.
 * @note   This function disables the clock for one or more AHB2 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific AHB2 peripheral clock disable request in sleep mode.
 * @param  peripheral    Specifies the AHB2 peripheral(s) clock to be disabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_HCLKLPEN2MASKS
 */
void RCC_disableAhb2PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->HCLKLPEN2.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified APB1 peripheral(s) clock in sleep mode.
 * @note   This function disables the clock for one or more APB1 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB1 peripheral clock disable request in sleep mode.
 * @param  peripheral    Specifies the APB1 peripheral(s) clock to be disabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_PCLKLPEN1MASKS
 */
void RCC_disableApb1PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->PCLKLPEN1.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified APB2 peripheral(s) clock in sleep mode.
 * @note   This function disables the clock for one or more APB2 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB2 peripheral clock disable request in sleep mode.
 * @param  peripheral    Specifies the APB2 peripheral(s) clock to be disabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_PCLKLPEN2MASKS
 */
void RCC_disableApb2PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->PCLKLPEN2.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified APB3 peripheral(s) clock in sleep mode.
 * @note   This function disables the clock for one or more APB3 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB3 peripheral clock disable request in sleep mode.
 * @param  peripheral    Specifies the APB3 peripheral(s) clock to be disabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_PCLKLPEN3MASKS
 */
void RCC_disableApb3PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->PCLKLPEN3.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified APB5 peripheral(s) clock in sleep mode.
 * @note   This function disables the clock for one or more APB5 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB5 peripheral clock disable request in sleep mode.
 * @param  peripheral    Specifies the APB5 peripheral(s) clock to be disabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_PCLKLPEN5MASKS
 */
void RCC_disableApb5PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->PCLKLPEN5.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified APB6 peripheral(s) clock in sleep mode.
 * @note   This function disables the clock for one or more APB6 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB6 peripheral clock disable request in sleep mode.
 * @param  peripheral    Specifies the APB6 peripheral(s) clock to be disabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_PCLKLPEN6MASKS
 */
void RCC_disableApb6PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->PCLKLPEN6.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Disable the specified APB8 peripheral(s) clock in sleep mode.
 * @note   This function disables the clock for one or more APB8 peripherals in sleep mode based on the provided bitmask.
 *         Each bit in the bitmask corresponds to a specific APB8 peripheral clock disable request in sleep mode.
 * @param  peripheral    Specifies the APB8 peripheral(s) clock to be disabled in sleep mode.
 *                        This parameter is a combination of values from @ref RCC_PCLKLPEN8MASKS
 */
void RCC_disableApb8PeripheralClockInSleepMode (uint32_t peripheral)
{
    RCC_unlockRccRegister();
    CLEAR_BIT(RCC->PCLKLPEN8.WORDVAL, peripheral);
    RCC_lockRccRegister();
}

/**
 * @brief  Configure the High-Speed External Crystal Oscillator (HXTL) settings.
 * @note   This function configures the HXTL based on the provided configuration parameters.
 *         It ensures that the system clock is not using HXTL before disabling it and re-enabling it with new settings.
 * @param  config        Specifies the configuration settings for the HXTL.
 *                        This parameter is a combination of values from @ref HXTLCONFIG
 * @param  hxtlBypass    Specifies whether to enable or disable the HXTL bypass mode.
 *                        This parameter can be one of the values from @ref RCC_HXTLBYPASSSEL
 * @param  hxtlSts       Specifies whether to enable or disable the HXTL.
 *                        This parameter can be ENABLE or DISABLE from @ref RCC_FUNON
 * @return Returns 0 if the hxtl configuration is successful, otherwise returns 1.
 */
uint32_t RCC_configHxtl (uint32_t config, RCC_HxtlBypassSel hxtlBypass, RCC_FunOn hxtlSts)
{
    uint32_t wait_time;
    uint32_t status;

    RCC_unlockRccRegister();

    status = 1;

    if ((RCC_readSoftwareClockSwitchStatus() == RCC_SYSCLKSTATUS_HXTL) || \
        ((RCC_readSoftwareClockSwitchStatus() == RCC_SYSCLKSTATUS_PLL) && (RCC_readPllClockSource() == RCC_PLLSOURCE_HXTL)))
    {
        if ((RCC_enableMirc2Oscillator() == 0) && (RCC_setClock(RCC_SYSCLKSOURCE_MIRC2) == 0))
        {
            RCC_unlockRccRegister();
            RCC_disableHxtl();
            wait_time = HXTL_READY_TIME;
            while ((RCC_readHxtlRdyFlag() != 0) && (--wait_time));
            if (wait_time)
            {
                status = 0;
            }
        }
    }
    else
    {
        RCC_disableHxtl();
        wait_time = HXTL_READY_TIME;
        while ((RCC_readHxtlRdyFlag() != 0) && (--wait_time));
        if (wait_time)
        {
            status = 0;
        }
    }

    if ((status == 0) && (hxtlSts == RCC_FUN_ON))
    {
        /* Configure HXTL */
        WRITE_REG(RCC->HXTLCR.WORDVAL, (config | RCC_HTXLCTRL_KEY));

        RCC_enableHxtl();
        if (hxtlBypass == RCC_HXTL_BYPASS)
        {
            RCC_enableHxtlBypass();
        }
        else
        {
            RCC_disableHxtlBypass();
        }
        wait_time = HXTL_READY_TIME;
        while ((RCC_readHxtlRdyFlag() != 1) && (--wait_time));
        if (wait_time == 0)
        {
            status = 1;
        }
    }

    RCC_lockRccRegister();

    return status;
}

/**
 * @brief  Configure the MIRC2 Oscillator Stop Detection.
 * @note   This function configures the MIRC2 oscillator stop detection based on the provided status.
 * @param  config    Specifies the configuration settings for the MIRC2.
 *                    This parameter is a combination of values from @ref RCC_MIRC1MIRC2CYCSELECTION
 * @param  mcdSts    Specifies the enable or disable status of the MCD (Main Clock Divider).
 *                    This parameter can be any value of @ref RCC_FUNON
 */
void RCC_configMcd (RCC_Mirc1Mirc2CycSelection config, RCC_FunOn mcdSts)
{
    RCC_unlockRccRegister();

    if (mcdSts == RCC_FUN_ON)
    {
        RCC_selectMirc1Mirc2Cyc((RCC_Mirc1Mirc2CycSelection)(config));
        RCC_enableMcd();
    }
    else
    {
        RCC_disableMcd();
    }

    RCC_lockRccRegister();
}

/**
 * @brief  Clear the RCC reset flag.
 * @note   This function clears the chip reset flag in the RCC register.
 *         It first unlocks the RCC register, clears the reset flag, and then locks the RCC register
 *         to prevent accidental changes.
 */
void RCC_clearRccFlag (void)
{
    RCC_unlockRccRegister();
    RCC_removeChipRstFlag();
    RCC_lockRccRegister();
}
