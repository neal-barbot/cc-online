/**
  * @file       device.c
  * @author     Alex-J
  * @version    v1.0.0
  * @date       2025/02/27
  * @brief      Device setup for NS800RTxxx examples.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|Alex-J|2025/02/27|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#include "device.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief  Function to initialize the device.
 * @note   Mainly initialize the system clock and enable all peripheral clocks.
 */
void Device_init(void)
{
    System_setClock();
#if (DUAL_CORE_ENABLE == 0)
    Device_enableAllPeripheralsInCpu1();
#endif
    Device_enableAllPeripherals();
}

/**
 * @brief  Set up clock source selection, PLL control, and clock dividers.
 */
void System_setClock (void)
{
    /* If CPU1 has been configured, do not repeat the configuration for CPU2. */
    if((MCM->CPUID.WORDVAL & 0x01) == 0x01)
    {
#ifdef SYSCLK_USE_PLL
#ifdef SYSCLK_SOURCE_USE_HXTL
        RCC_configHxtl(HXTL_CONFIG, RCC_HXTL_NORMAL, RCC_FUN_ON);
#endif
        RCC_configPll(PLL_CONFIG, PLL_EXT_CONFIG, RCC_FUN_ON);
    
        RCC_setClock(RCC_SYSCLKSOURCE_PLL);
#else  // !SYSCLK_USE_PLL
#ifdef SYSCLK_SOURCE_USE_HXTL
        RCC_configHxtl(HXTL_CONFIG, RCC_HXTL_NORMAL, RCC_FUN_ON);
        RCC_setClock(RCC_SYSCLKSOURCE_HXTL);
#endif // SYSCLK_SOURCE_USE_HXTL

#ifdef SYSCLK_SOURCE_USE_MIRC1
        RCC_setClock(RCC_SYSCLKSOURCE_MIRC1);
#endif // SYSCLK_SOURCE_USE_MIRC1

#ifdef SYSCLK_SOURCE_USE_MIRC2
        RCC_setClock(RCC_SYSCLKSOURCE_MIRC2);
#endif // SYSCLK_SOURCE_USE_MIRC2
#endif // SYSCLK_USE_PLL
        RCC_configClockDiv(SYSCLOCK_CFGR_DIV_CONFIG, SYSCLOCK_CFGR2_DIV_CONFIG);
    }
    /* update the system core clock value */
    SystemCoreClockUpdate();
    /* initialize systick(base time) */
    SysTick_Config(SystemCoreClock / SYSTICK_TIME_UNIT);
    /* systick interrupt control */
    Systick_setInterrupt(DISABLE);
}

#if (DUAL_CORE_ENABLE == 0)
/**
 * @brief  Enable CPU1 for  peripherals.
 */
void Device_enableAllPeripheralsInCpu1 (void)
{
    SYSCON->UNLOCK.WORDVAL = 0x55aa6699;

    SET_BIT(SYSCON->AHBCPUSELEN1.WORDVAL, 0x330);
    SET_BIT(SYSCON->AHBCPUSELEN2.WORDVAL, 0x7303);
    SET_BIT(SYSCON->APBCPUSELEN1.WORDVAL, 0xFF7FFFFF);
    SET_BIT(SYSCON->APBCPUSELEN2.WORDVAL, 0x7FF8F0F);
    SET_BIT(SYSCON->APBCPUSELEN3.WORDVAL, 0x300);
    SET_BIT(SYSCON->APBCPUSELEN5.WORDVAL, 0x1070F0F);
    SET_BIT(SYSCON->APBCPUSELEN6.WORDVAL, 0x1003F03);
    SET_BIT(SYSCON->APBCPUSELEN8.WORDVAL, 0x3FF0010);

    CLEAR_BIT(SYSCON->AHBCPUSEL1.WORDVAL, 0x330);
    CLEAR_BIT(SYSCON->AHBCPUSEL2.WORDVAL, 0x7303);
    CLEAR_BIT(SYSCON->APBCPUSEL1.WORDVAL, 0xFF7FFFFF);
    CLEAR_BIT(SYSCON->APBCPUSEL2.WORDVAL, 0x7FF8F0F);
    CLEAR_BIT(SYSCON->APBCPUSEL3.WORDVAL, 0x300);
    CLEAR_BIT(SYSCON->APBCPUSEL5.WORDVAL, 0x1070F0F);
    CLEAR_BIT(SYSCON->APBCPUSEL6.WORDVAL, 0x1003F03);
    CLEAR_BIT(SYSCON->APBCPUSEL8.WORDVAL, 0x3FF0010);

    SYSCON->UNLOCK.WORDVAL = 0x55aa6698;
}
#endif

/**
 * @brief  Enable clocks for all peripherals.
 */
void Device_enableAllPeripherals (void)
{
    RCC_unlockRccRegister();

    RCC_enableAhb1PeripheralClock(RCC_AHB_UPPEN_M | RCC_AHB_EMIFEN_M |RCC_AHB_SEMAEN_M | RCC_AHB_MUEN_M |
                                   RCC_AHB_GPIOHEN_M | RCC_AHB_GPIOGEN_M |RCC_AHB_GPIOFEN_M |RCC_AHB_GPIOEEN_M |
                                   RCC_AHB_GPIODEN_M | RCC_AHB_GPIOCEN_M |RCC_AHB_GPIOBEN_M |RCC_AHB_GPIOAEN_M |
                                   RCC_AHB_EMATHEN_M |  RCC_AHB_QSPIEN_M |RCC_AHB_MMATHEN_M |RCC_AHB_DMA2EN_M |
                                   RCC_AHB_DMA1EN_M | RCC_AHB_DMAMUX2EN_M |RCC_AHB_DMAMUX1EN_M |RCC_AHB_SMPUEN_M |
                                   RCC_AHB_FMUEN_M);

    RCC_enableAhb2PeripheralClock(RCC_AHB_CANFD2EN_M |RCC_AHB_CANFD1EN_M |RCC_AHB_CAN1EN_M |RCC_AHB_LIN2EN_M |
                                  RCC_AHB_LIN1EN_M |RCC_AHB_BGCRC2EN_M |RCC_AHB_BGCRC1EN_M |RCC_AHB_CRC2EN_M |
                                  RCC_AHB_CRC1EN_M |RCC_AHB_AESEN_M |RCC_AHB_RNGEN_M);

    RCC_enableApb1PeripheralClock(RCC_APB_EPWM18EN_M |RCC_APB_EPWM17EN_M |RCC_APB_EQEP6EN_M |RCC_APB_EQEP5EN_M |
                                  RCC_APB_EQEP4EN_M |RCC_APB_EQEP3EN_M |RCC_APB_EQEP2EN_M |RCC_APB_EQEP1EN_M |
                                  RCC_APB_ECAP7EN_M |RCC_APB_ECAP6EN_M |RCC_APB_ECAP5EN_M |RCC_APB_ECAP4EN_M |
                                  RCC_APB_ECAP3EN_M |RCC_APB_ECAP2EN_M |RCC_APB_ECAP1EN_M |RCC_APB_EPWM16EN_M |
                                  RCC_APB_EPWM15EN_M |RCC_APB_EPWM14EN_M |RCC_APB_EPWM13EN_M |RCC_APB_EPWM12EN_M |
                                  RCC_APB_EPWM11EN_M |RCC_APB_EPWM10EN_M |RCC_APB_EPWM9EN_M |RCC_APB_EPWM8EN_M |
                                  RCC_APB_EPWM7EN_M |RCC_APB_EPWM6EN_M |RCC_APB_EPWM5EN_M |RCC_APB_EPWM4EN_M |
                                  RCC_APB_EPWM3EN_M |RCC_APB_EPWM2EN_M |RCC_APB_EPWM1EN_M);

    RCC_enableApb2PeripheralClock(RCC_APB_ANALOGTESTEN_M|RCC_APB_CMPSS11EN_M |RCC_APB_CMPSS10EN_M |RCC_APB_CMPSS9EN_M |
                                  RCC_APB_CMPSS8EN_M |RCC_APB_CMPSS7EN_M |RCC_APB_CMPSS6EN_M |RCC_APB_CMPSS5EN_M |
                                  RCC_APB_CMPSS4EN_M |RCC_APB_CMPSS3EN_M |RCC_APB_CMPSS2EN_M |RCC_APB_CMPSS1EN_M |
                                  RCC_APB_XBAREN_M |  RCC_APB_ADCDEN_M |RCC_APB_ADCCEN_M |RCC_APB_ADCBEN_M |
                                  RCC_APB_ADCAEN_M |RCC_APB_SDFM4EN_M |RCC_APB_SDFM3EN_M |RCC_APB_SDFM2EN_M |
                                  RCC_APB_SDFM1EN_M);

    RCC_enableApb3PeripheralClock(RCC_APB_ANALOGSSEN_M|RCC_APB_DAC3EN_M |RCC_APB_DAC1EN_M);

    RCC_enableApb5PeripheralClock(RCC_APB_DCC1EN_M |RCC_APB_CPUxWWDGEN_M |RCC_APB_EPGEN_M |RCC_APB_CORESIGHTEN_M |
                                  RCC_APB_PMBUSEN_M |RCC_APB_I2C2EN_M |RCC_APB_I2C1EN_M |
                                  RCC_APB_SPI4EN_M |RCC_APB_SPI3EN_M |RCC_APB_SPI2EN_M |RCC_APB_SPI1EN_M |
                                  RCC_APB_UART4EN_M |RCC_APB_UART3EN_M |RCC_APB_UART2EN_M |RCC_APB_UART1EN_M);

    RCC_enableApb6PeripheralClock(RCC_APB_DCC3EN_M |RCC_APB_DCC2EN_M |RCC_APB_BTIM2EN_M |RCC_APB_BTIM1EN_M |
                                  RCC_APB_CPUxSTIM3EN_M |RCC_APB_CPUxSTIM2EN_M |RCC_APB_CPUxSTIM1EN_M |
                                  RCC_APB_CLB6EN_M |RCC_APB_CLB5EN_M |RCC_APB_CLB4EN_M |RCC_APB_CLB3EN_M |
                                  RCC_APB_CLB2EN_M |RCC_APB_CLB1EN_M |RCC_APB_TIM2EN_M |RCC_APB_TIM1EN_M);

    RCC_enableApb8PeripheralClock(RCC_APB_ADCAGG2EN_M |RCC_APB_ADCAGG1EN_M |RCC_APB_ADCCHK8EN_M |RCC_APB_ADCCHK7EN_M |
                                  RCC_APB_ADCCHK6EN_M |RCC_APB_ADCCHK5EN_M |RCC_APB_ADCCHK4EN_M |RCC_APB_ADCCHK3EN_M |
                                  RCC_APB_ADCCHK2EN_M |RCC_APB_ADCCHK1EN_M |RCC_APB_AWKEN_M |RCC_APB_LPTIMEN_M |
                                  RCC_APB_IWDG2EN_M |RCC_APB_CPUxIWDG1EN_M |RCC_APB_PWREN_M);

    RCC_lockRccRegister();
}

/**
 * @brief  Unlock all peripheral registers.
 */
void Device_unlockPeriphReg (void)
{
    /*---------------- temporary code start ----------------*/
    /* Unlock SYSCON register writing function */
    SYSCON->UNLOCK.WORDVAL = 0x55AA6699;
    /* Enables register writing function about FMU/ECAP/EPWM/XBAR/CMPSS/SDFM/DAC/ANASS/ADC/PGA/GPIO */
    SYSCON->SYSEALLOW1.WORDVAL = 0x7FFFFFFF;
    SYSCON->SYSEALLOW2.WORDVAL = 0x7FFFFFFF;
    SYSCON->SYSEALLOW3.WORDVAL = 0x00001FFF;
    /* Lock SYSCON register writing function */
    SYSCON->UNLOCK.WORDVAL = 0x55AA6698;
    /*---------------- temporary code end -----------------*/
}

/**
 * @brief  Disable clocks for all peripherals.
 */
void Device_disableAllPeripherals (void)
{
    RCC_unlockRccRegister();

    RCC_disableAhb1PeripheralClock(RCC_AHB_UPPEN_M | RCC_AHB_EMIFEN_M |RCC_AHB_SEMAEN_M | RCC_AHB_MUEN_M |
                                   RCC_AHB_GPIOHEN_M | RCC_AHB_GPIOGEN_M |RCC_AHB_GPIOFEN_M |RCC_AHB_GPIOEEN_M |
                                   RCC_AHB_GPIODEN_M | RCC_AHB_GPIOCEN_M |RCC_AHB_GPIOBEN_M |RCC_AHB_GPIOAEN_M |
                                   RCC_AHB_EMATHEN_M |  RCC_AHB_QSPIEN_M |RCC_AHB_MMATHEN_M |RCC_AHB_DMA2EN_M |
                                   RCC_AHB_DMA1EN_M | RCC_AHB_DMAMUX2EN_M |RCC_AHB_DMAMUX1EN_M |RCC_AHB_SMPUEN_M |
                                   RCC_AHB_FMUEN_M);

    RCC_disableAhb2PeripheralClock(RCC_AHB_CANFD2EN_M |RCC_AHB_CANFD1EN_M |RCC_AHB_CAN1EN_M |RCC_AHB_LIN2EN_M |
                                   RCC_AHB_LIN1EN_M |RCC_AHB_BGCRC2EN_M |RCC_AHB_BGCRC1EN_M |RCC_AHB_CRC2EN_M |
                                   RCC_AHB_CRC1EN_M |RCC_AHB_AESEN_M |RCC_AHB_RNGEN_M);

    RCC_disableApb1PeripheralClock(RCC_APB_EPWM18EN_M |RCC_APB_EPWM17EN_M |RCC_APB_EQEP6EN_M |RCC_APB_EQEP5EN_M |
                                   RCC_APB_EQEP4EN_M |RCC_APB_EQEP3EN_M |RCC_APB_EQEP2EN_M |RCC_APB_EQEP1EN_M |
                                   RCC_APB_ECAP7EN_M |RCC_APB_ECAP6EN_M |RCC_APB_ECAP5EN_M |RCC_APB_ECAP4EN_M |
                                   RCC_APB_ECAP3EN_M |RCC_APB_ECAP2EN_M |RCC_APB_ECAP1EN_M |RCC_APB_EPWM16EN_M |
                                   RCC_APB_EPWM15EN_M |RCC_APB_EPWM14EN_M |RCC_APB_EPWM13EN_M |RCC_APB_EPWM12EN_M |
                                   RCC_APB_EPWM11EN_M |RCC_APB_EPWM10EN_M |RCC_APB_EPWM9EN_M |RCC_APB_EPWM8EN_M |
                                   RCC_APB_EPWM7EN_M |RCC_APB_EPWM6EN_M |RCC_APB_EPWM5EN_M |RCC_APB_EPWM4EN_M |
                                   RCC_APB_EPWM3EN_M |RCC_APB_EPWM2EN_M |RCC_APB_EPWM1EN_M);

    RCC_disableApb2PeripheralClock(RCC_APB_ANALOGTESTEN_M|RCC_APB_CMPSS11EN_M |RCC_APB_CMPSS10EN_M |RCC_APB_CMPSS9EN_M |
                                   RCC_APB_CMPSS8EN_M |RCC_APB_CMPSS7EN_M |RCC_APB_CMPSS6EN_M |RCC_APB_CMPSS5EN_M |
                                   RCC_APB_CMPSS4EN_M |RCC_APB_CMPSS3EN_M |RCC_APB_CMPSS2EN_M |RCC_APB_CMPSS1EN_M |
                                   RCC_APB_XBAREN_M |  RCC_APB_ADCDEN_M |RCC_APB_ADCCEN_M |RCC_APB_ADCBEN_M |
                                   RCC_APB_ADCAEN_M |RCC_APB_SDFM4EN_M |RCC_APB_SDFM3EN_M |RCC_APB_SDFM2EN_M |
                                   RCC_APB_SDFM1EN_M);

    RCC_disableApb3PeripheralClock(RCC_APB_ANALOGSSEN_M|RCC_APB_DAC3EN_M |RCC_APB_DAC1EN_M);

    RCC_disableApb5PeripheralClock(RCC_APB_DCC1EN_M |RCC_APB_CPUxWWDGEN_M |RCC_APB_EPGEN_M |RCC_APB_CORESIGHTEN_M |
                                   RCC_APB_PMBUSEN_M |RCC_APB_I2C2EN_M |RCC_APB_I2C1EN_M |
                                   RCC_APB_SPI4EN_M |RCC_APB_SPI3EN_M |RCC_APB_SPI2EN_M |RCC_APB_SPI1EN_M |
                                   RCC_APB_UART4EN_M |RCC_APB_UART3EN_M |RCC_APB_UART2EN_M |RCC_APB_UART1EN_M);

    RCC_disableApb6PeripheralClock(RCC_APB_DCC3EN_M |RCC_APB_DCC2EN_M |RCC_APB_BTIM2EN_M |RCC_APB_BTIM1EN_M |
                                   RCC_APB_CPUxSTIM3EN_M |RCC_APB_CPUxSTIM2EN_M |RCC_APB_CPUxSTIM1EN_M |
                                   RCC_APB_CLB6EN_M |RCC_APB_CLB5EN_M |RCC_APB_CLB4EN_M |RCC_APB_CLB3EN_M |
                                   RCC_APB_CLB2EN_M |RCC_APB_CLB1EN_M |RCC_APB_TIM2EN_M |RCC_APB_TIM1EN_M);

    RCC_disableApb8PeripheralClock(RCC_APB_ADCAGG2EN_M |RCC_APB_ADCAGG1EN_M |RCC_APB_ADCCHK8EN_M |RCC_APB_ADCCHK7EN_M |
                                   RCC_APB_ADCCHK6EN_M |RCC_APB_ADCCHK5EN_M |RCC_APB_ADCCHK4EN_M |RCC_APB_ADCCHK3EN_M |
                                   RCC_APB_ADCCHK2EN_M |RCC_APB_ADCCHK1EN_M |RCC_APB_AWKEN_M |RCC_APB_LPTIMEN_M |
                                   RCC_APB_IWDG2EN_M |RCC_APB_CPUxIWDG1EN_M |RCC_APB_PWREN_M);
    RCC_lockRccRegister();
}

/**
 * @brief  Lock all peripheral registers.
 */
void Device_lockPeriphReg (void)
{
    /*---------------- temporary code start ----------------*/
    /* Unlock SYSCON register writing function */
    SYSCON->UNLOCK.WORDVAL = 0x55AA6699;
    /* Enables register writing function about FMU/ECAP/EPWM/XBAR/CMPSS/SDFM/DAC/ANASS/ADC/PGA/GPIO */
    SYSCON->SYSEALLOW1.WORDVAL = 0x00000000;
    SYSCON->SYSEALLOW2.WORDVAL = 0x00000000;
    SYSCON->SYSEALLOW3.WORDVAL = 0x00000000;
    /* Lock SYSCON register writing function */
    SYSCON->UNLOCK.WORDVAL = 0x55AA6698;
    /*---------------- temporary code end -----------------*/
}
