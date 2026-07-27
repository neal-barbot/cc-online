/**
 * @file       peripheral_config.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/07/02
 * @brief      Funtion file for NS800RTxxx epwm example peripheral configuration.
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

#include "cpu1_peripheral_config.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/

/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief  GPIO Configurations
 */
void GPIO_init(void)
{
    /* EPWM1A  GPIO configuration */
    GPIO_setAnalogMode(myEPWM1_EPWMA_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM1_EPWMA_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM1_EPWMA_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM1_EPWMA_GPIO, GPIO_QUAL_SYNC);
    /* EPWM1B  GPIO configuration */
    GPIO_setAnalogMode(myEPWM1_EPWMB_GPIO, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(myEPWM1_EPWMB_PIN_CONFIG);
    GPIO_setPadConfig(myEPWM1_EPWMB_GPIO, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(myEPWM1_EPWMB_GPIO, GPIO_QUAL_SYNC);
}


#if (DUAL_CORE_ENABLE == 1)
/**
 * @brief  Enable CPU1 for  peripherals.
 */
void Device_enablePeripheralsInDualCore(void)
{
    SYSCON->UNLOCK.WORDVAL = 0x55aa6699;
    __DSB();

    /* select peripherals to cpu2 */
    SET_BIT(SYSCON->APBCPUSEL1.WORDVAL, 0x1);          /* Transfer ownership of EPWM1 to CPU2 */
    SET_BIT(SYSCON->APBCPUSEL2.WORDVAL, 0x100);        /* Transfer ownership of ADCA to CPU2 */

    /* enable peripherals selection */
    SET_BIT(SYSCON->AHBCPUSELEN1.WORDVAL, 0x10000);    /* enable GPIOA ownership selection */
    SET_BIT(SYSCON->AHBCPUSELEN2.WORDVAL, 0x100);      /* enable ADC1 ownership selection */
    SET_BIT(SYSCON->APBCPUSELEN1.WORDVAL, 0x1);        /* enable EPWM1 ownership selection */

    SYSCON->UNLOCK.WORDVAL = 0x55aa6698;
    __DSB();

    GPIO_setControllerCore(GPIOA, GPIO_PIN_0, GPIO_CORE_CPU2);    /* Transfer ownership of GPIO0 to CPU2 */
    GPIO_setControllerCore(GPIOA, GPIO_PIN_1, GPIO_CORE_CPU2);    /* Transfer ownership of GPIO1 to CPU2 */
}
#endif

