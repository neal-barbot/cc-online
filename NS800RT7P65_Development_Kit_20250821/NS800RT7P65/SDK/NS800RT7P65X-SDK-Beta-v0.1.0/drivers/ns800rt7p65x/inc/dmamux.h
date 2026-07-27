/**
  * @file       dmamux.h
  * @author     yangjun
  * @version    v1.0.0
  * @date       2025/05/16
  * @brief      Header file for NS800RT7xxx dmamux module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|yangjun|2025/05/16|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __DMAMUX_H__
#define __DMAMUX_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/** @defgroup  DMAMUX_EXPORTED_TYPES DMAMUX Exported Types
  * @{
  * @brief  Macro definitions are used with all files publicly about 'DMAMUX' module.
  */

/** @defgroup DMAMUX1_REQ DMAMUX Dmamux1 Req Source
  * @{.
  * @brief  Macro definitions about DMAMUX dmamux1 request source.
  *         Values that can be passed to DMAMUX_setSource() as the \e source parameter.
  */
typedef enum {
    DMAMUX1_ADCA1_REQ = 0U,     /*!< ADCA1 REQUEST */
    DMAMUX1_ADCA2_REQ,          /*!< ADCA2 REQUEST */
    DMAMUX1_ADCA3_REQ,          /*!< ADCA3 REQUEST */
    DMAMUX1_ADCA4_REQ,          /*!< ADCA4 REQUEST */
    DMAMUX1_ADCA5_REQ,          /*!< ADCA5 REQUEST */
    DMAMUX1_ADCB1_REQ,          /*!< ADCB1 REQUEST */
    DMAMUX1_ADCB2_REQ,          /*!< ADCB2 REQUEST */
    DMAMUX1_ADCB3_REQ,          /*!< ADCB3 REQUEST */
    DMAMUX1_ADCB4_REQ,          /*!< ADCB4 REQUEST */
    DMAMUX1_ADCB5_REQ,          /*!< ADCB5 REQUEST */
    DMAMUX1_ADCC1_REQ,          /*!< ADCC1 REQUEST */
    DMAMUX1_ADCC2_REQ,          /*!< ADCC2 REQUEST */
    DMAMUX1_ADCC3_REQ,          /*!< ADCC3 REQUEST */
    DMAMUX1_ADCC4_REQ,          /*!< ADCC4 REQUEST */
    DMAMUX1_ADCC5_REQ,          /*!< ADCC5 REQUEST */
    DMAMUX1_ADCD1_REQ,          /*!< ADCD1 REQUEST */
    DMAMUX1_ADCD2_REQ,          /*!< ADCD2 REQUEST */
    DMAMUX1_ADCD3_REQ,          /*!< ADCD3 REQUEST */
    DMAMUX1_ADCD4_REQ,          /*!< ADCD4 REQUEST */
    DMAMUX1_ADCD5_REQ,          /*!< ADCD5 REQUEST */
    DMAMUX1_EPWM1_SOCA_REQ,     /*!< EPWM1_SOCA REQUEST */
    DMAMUX1_EPWM2_SOCA_REQ,     /*!< EPWM2_SOCA REQUEST */
    DMAMUX1_EPWM3_SOCA_REQ,     /*!< EPWM3_SOCA REQUEST */
    DMAMUX1_EPWM4_SOCA_REQ,     /*!< EPWM4_SOCA REQUEST */
    DMAMUX1_EPWM5_SOCA_REQ,     /*!< EPWM5_SOCA REQUEST */
    DMAMUX1_EPWM6_SOCA_REQ,     /*!< EPWM6_SOCA REQUEST */
    DMAMUX1_EPWM7_SOCA_REQ,     /*!< EPWM7_SOCA REQUEST */
    DMAMUX1_EPWM8_SOCA_REQ,     /*!< EPWM8_SOCA REQUEST */
    DMAMUX1_EPWM9_SOCA_REQ,     /*!< EPWM9_SOCA REQUEST */
    DMAMUX1_EPWM10_SOCA_REQ,    /*!< EPWM10_SOCA REQUEST */
    DMAMUX1_EPWM11_SOCA_REQ,    /*!< EPWM11_SOCA REQUEST */
    DMAMUX1_EPWM12_SOCA_REQ,    /*!< EPWM12_SOCA REQUEST */
    DMAMUX1_EPWM13_SOCA_REQ,    /*!< EPWM13_SOCA REQUEST */
    DMAMUX1_EPWM14_SOCA_REQ,    /*!< EPWM14_SOCA REQUEST */
    DMAMUX1_EPWM15_SOCA_REQ,    /*!< EPWM15_SOCA REQUEST */
    DMAMUX1_EPWM16_SOCA_REQ,    /*!< EPWM16_SOCA REQUEST */
    DMAMUX1_EPWM17_SOCA_REQ,    /*!< EPWM17_SOCA REQUEST */
    DMAMUX1_EPWM18_SOCA_REQ,    /*!< EPWM18_SOCA REQUEST */
    DMAMUX1_EPWM1_SOCB_REQ,     /*!< EPWM1_SOCB REQUEST */
    DMAMUX1_EPWM2_SOCB_REQ,     /*!< EPWM2_SOCB REQUEST */
    DMAMUX1_EPWM3_SOCB_REQ,     /*!< EPWM3_SOCB REQUEST */
    DMAMUX1_EPWM4_SOCB_REQ,     /*!< EPWM4_SOCB REQUEST */
    DMAMUX1_EPWM5_SOCB_REQ,     /*!< EPWM5_SOCB REQUEST */
    DMAMUX1_EPWM6_SOCB_REQ,     /*!< EPWM6_SOCB REQUEST */
    DMAMUX1_EPWM7_SOCB_REQ,     /*!< EPWM7_SOCB REQUEST */
    DMAMUX1_EPWM8_SOCB_REQ,     /*!< EPWM8_SOCB REQUEST */
    DMAMUX1_EPWM9_SOCB_REQ,     /*!< EPWM9_SOCB REQUEST */
    DMAMUX1_EPWM10_SOCB_REQ,    /*!< EPWM10_SOCB REQUEST */
    DMAMUX1_EPWM11_SOCB_REQ,    /*!< EPWM11_SOCB REQUEST */
    DMAMUX1_EPWM12_SOCB_REQ,    /*!< EPWM12_SOCB REQUEST */
    DMAMUX1_EPWM13_SOCB_REQ,    /*!< EPWM13_SOCB REQUEST */
    DMAMUX1_EPWM14_SOCB_REQ,    /*!< EPWM14_SOCB REQUEST */
    DMAMUX1_EPWM15_SOCB_REQ,    /*!< EPWM15_SOCB REQUEST */
    DMAMUX1_EPWM16_SOCB_REQ,    /*!< EPWM16_SOCB REQUEST */
    DMAMUX1_EPWM17_SOCB_REQ,    /*!< EPWM17_SOCB REQUEST */
    DMAMUX1_EPWM18_SOCB_REQ,    /*!< EPWM18_SOCB REQUEST */
    DMAMUX1_ECAP1_REQ,          /*!< ECAP1 REQUEST */
    DMAMUX1_ECAP2_REQ,          /*!< ECAP2 REQUEST */
    DMAMUX1_ECAP3_REQ,          /*!< ECAP3 REQUEST */
    DMAMUX1_ECAP4_REQ,          /*!< ECAP4 REQUEST */
    DMAMUX1_ECAP5_REQ,          /*!< ECAP5 REQUEST */
    DMAMUX1_ECAP6_REQ,          /*!< ECAP6 REQUEST */
    DMAMUX1_ECAP7_REQ,          /*!< ECAP7 REQUEST */
    DMAMUX1_EPG_REQ,            /*!< EPG  REQUEST */
    DMAMUX1_SDFMA1_REQ,         /*!< SDFMA1 REQUEST */
    DMAMUX1_SDFMA2_REQ,         /*!< SDFMA2 REQUEST */
    DMAMUX1_SDFMA3_REQ,         /*!< SDFMA3 REQUEST */
    DMAMUX1_SDFMA4_REQ,         /*!< SDFMA4 REQUEST */
    DMAMUX1_SDFMB1_REQ,         /*!< SDFMB1 REQUEST */
    DMAMUX1_SDFMB2_REQ,         /*!< SDFMB2 REQUEST */
    DMAMUX1_SDFMB3_REQ,         /*!< SDFMB3 REQUEST */
    DMAMUX1_SDFMB4_REQ,         /*!< SDFMB4 REQUEST */
    DMAMUX1_SDFMC1_REQ,         /*!< SDFMC1 REQUEST */
    DMAMUX1_SDFMC2_REQ,         /*!< SDFMC2 REQUEST */
    DMAMUX1_SDFMC3_REQ,         /*!< SDFMC3 REQUEST */
    DMAMUX1_SDFMC4_REQ,         /*!< SDFMC4 REQUEST */
    DMAMUX1_SDFMD1_REQ,         /*!< SDFMD1 REQUEST */
    DMAMUX1_SDFMD2_REQ,         /*!< SDFMD2 REQUEST */
    DMAMUX1_SDFMD3_REQ,         /*!< SDFMD3 REQUEST */
    DMAMUX1_SDFMD4_REQ,         /*!< SDFMD4 REQUEST */
    DMAMUX1_PQ_REQ,             /*!< PQ REQUEST */
    DMAMUX1_SPI1TX_REQ,         /*!< SPI1TX REQUEST */
    DMAMUX1_SPI1RX_REQ,         /*!< SPI1RX REQUEST */
    DMAMUX1_SPI2TX_REQ,         /*!< SPI2TX REQUEST */
    DMAMUX1_SPI2RX_REQ,         /*!< SPI2RX REQUEST */
    DMAMUX1_SPI3TX_REQ,         /*!< SPI3TX REQUEST */
    DMAMUX1_SPI3RX_REQ,         /*!< SPI3RX REQUEST */
    DMAMUX1_SPI4TX_REQ,         /*!< SPI4TX REQUEST */
    DMAMUX1_SPI4RX_REQ,         /*!< SPI4RX REQUEST */
    DMAMUX1_LIN1_TX_REQ,        /*!< LIN1 TX REQUEST */
    DMAMUX1_LIN2_TX_REQ,        /*!< LIN2 TX REQUEST */
    DMAMUX1_LIN1_RX_REQ,        /*!< LIN1 RX REQUEST */
    DMAMUX1_LIN2_RX_REQ,        /*!< LIN2 RX REQUEST */
    DMAMUX1_CAN1_REQ,           /*!< CAN1 REQUEST */
    DMAMUX1_CANFD1_REQ,         /*!< CANFD REQUEST */
    DMAMUX1_CANFD2_REQ,         /*!< CANFD REQUEST */
    DMAMUX1_AES_RX_REQ,         /*!< AES RX REQUEST */
    DMAMUX1_AES_TX_REQ,         /*!< AES TX REQUEST */
    DMAMUX1_I2C1_TX_REQ,        /*!< I2C1 TX REQUEST */
    DMAMUX1_I2C1_RX_REQ,        /*!< I2C1 RX REQUEST */
    DMAMUX1_I2C2_TX_REQ,        /*!< I2C2 TX REQUEST */
    DMAMUX1_I2C2_RX_REQ,        /*!< I2C2 RX REQUEST */
    DMAMUX1_PMBUS_TX_REQ,       /*!< PMBUS TX REQUEST */
    DMAMUX1_PMBUS_RX_REQ,       /*!< PMBUS RX REQUEST */
    DMAMUX1_UART1_TX_REQ,       /*!< UART1 TX REQUEST */
    DMAMUX1_UART2_TX_REQ,       /*!< UART2 TX REQUEST */
    DMAMUX1_UART3_TX_REQ,       /*!< UART3 TX REQUEST */
    DMAMUX1_UART4_TX_REQ,       /*!< UART3 TX REQUEST */
    DMAMUX1_UART1_RX_REQ,       /*!< UART1 RX REQUEST */
    DMAMUX1_UART2_RX_REQ,       /*!< UART2 RX REQUEST */
    DMAMUX1_UART3_RX_REQ,       /*!< UART3 RX REQUEST */
    DMAMUX1_UART4_RX_REQ,       /*!< UART3 RX REQUEST */
    DMAMUX1_TIM1_TRIGGER_REQ,   /*!< TIM1 RIGGER REQUEST */
    DMAMUX1_TIM1_COM_REQ,       /*!< TIM1 COM REQUEST */
    DMAMUX1_TIM1_CC4_REQ,       /*!< TIM1 CC4 REQUEST */
    DMAMUX1_TIM1_CC3_REQ,       /*!< TIM1 CC3 REQUEST */
    DMAMUX1_TIM1_CC2_REQ,       /*!< TIM1 CC2 REQUEST */
    DMAMUX1_TIM1_CC1_REQ,       /*!< TIM1 CC1 REQUEST */
    DMAMUX1_TIM1_UPDA_REQ,      /*!< TIM1 UPDA REQUEST */
    DMAMUX1_TIM2_TRIGGER_REQ,   /*!< TIM2 RIGGER REQUEST */
    DMAMUX1_TIM2_COM_REQ,       /*!< TIM2 COM REQUEST */
    DMAMUX1_TIM2_CC4_REQ,       /*!< TIM2 CC4 REQUEST */
    DMAMUX1_TIM2_CC3_REQ,       /*!< TIM2 CC3 REQUEST */
    DMAMUX1_TIM2_CC2_REQ,       /*!< TIM2 CC2 REQUEST */
    DMAMUX1_TIM2_CC1_REQ,       /*!< TIM2 CC1 REQUEST */
    DMAMUX1_TIM2_UPDA_REQ,      /*!< TIM2 UPDA REQUEST */
    DMAMUX1_CPU1_XINT1_REQ,     /*!< CPU1 XINT1 REQUEST */
    DMAMUX1_CPU1_XINT2_REQ,     /*!< CPU1 XINT2 REQUEST */
    DMAMUX1_CPU1_XINT3_REQ,     /*!< CPU1 XINT3 REQUEST */
    DMAMUX1_CPU1_XINT4_REQ,     /*!< CPU1 XINT4 REQUEST */
    DMAMUX1_CPU1_XINT5_REQ,     /*!< CPU1 XINT5 REQUEST */
    DMAMUX1_CPU2_XINT1_REQ,     /*!< CPU2 XINT1 REQUEST */
    DMAMUX1_CPU2_XINT2_REQ,     /*!< CPU2 XINT2 REQUEST */
    DMAMUX1_CPU2_XINT3_REQ,     /*!< CPU2 XINT3 REQUEST */
    DMAMUX1_CPU2_XINT4_REQ,     /*!< CPU2 XINT4 REQUEST */
    DMAMUX1_CPU2_XINT5_REQ,     /*!< CPU2 XINT5 REQUEST */
    DMAMUX1_CLB1_REQ,           /*!< CLB1 REQUEST */
    DMAMUX1_CLB2_REQ,           /*!< CLB2 REQUEST */
    DMAMUX1_CLB3_REQ,           /*!< CLB3 REQUEST */
    DMAMUX1_CLB4_REQ,           /*!< CLB4 REQUEST */
    DMAMUX1_CLB5_REQ,           /*!< CLB5 REQUEST */
    DMAMUX1_CLB6_REQ            /*!< CLB6 REQUEST */
} DMAMUX1_Req;

/**
  * @}
  */

/** @defgroup DMAMUX2_REQ DMAMUX Dmamux2 Req Source
  * @{
  * @brief  Macro definitions about DMAMUX dmamux2 request source.
  *         Values that can be passed to DMAMUX_setSource() as the \e source parameter.
  */
typedef enum {
    DMAMUX2_ADCA1_REQ = 0U,     /*!< ADCA1 REQUEST */
    DMAMUX2_ADCA2_REQ,          /*!< ADCA2 REQUEST */
    DMAMUX2_ADCA3_REQ,          /*!< ADCA3 REQUEST */
    DMAMUX2_ADCA4_REQ,          /*!< ADCA4 REQUEST */
    DMAMUX2_ADCA5_REQ,          /*!< ADCA5 REQUEST */
    DMAMUX2_ADCB1_REQ,          /*!< ADCB1 REQUEST */
    DMAMUX2_ADCB2_REQ,          /*!< ADCB2 REQUEST */
    DMAMUX2_ADCB3_REQ,          /*!< ADCB3 REQUEST */
    DMAMUX2_ADCB4_REQ,          /*!< ADCB4 REQUEST */
    DMAMUX2_ADCB5_REQ,          /*!< ADCB5 REQUEST */
    DMAMUX2_ADCC1_REQ,          /*!< ADCC1 REQUEST */
    DMAMUX2_ADCC2_REQ,          /*!< ADCC2 REQUEST */
    DMAMUX2_ADCC3_REQ,          /*!< ADCC3 REQUEST */
    DMAMUX2_ADCC4_REQ,          /*!< ADCC4 REQUEST */
    DMAMUX2_ADCC5_REQ,          /*!< ADCC5 REQUEST */
    DMAMUX2_ADCD1_REQ,          /*!< ADCD1 REQUEST */
    DMAMUX2_ADCD2_REQ,          /*!< ADCD2 REQUEST */
    DMAMUX2_ADCD3_REQ,          /*!< ADCD3 REQUEST */
    DMAMUX2_ADCD4_REQ,          /*!< ADCD4 REQUEST */
    DMAMUX2_ADCD5_REQ,          /*!< ADCD5 REQUEST */
    DMAMUX2_EPWM1_SOCA_REQ,     /*!< EPWM1_SOCA REQUEST */
    DMAMUX2_EPWM2_SOCA_REQ,     /*!< EPWM2_SOCA REQUEST */
    DMAMUX2_EPWM3_SOCA_REQ,     /*!< EPWM3_SOCA REQUEST */
    DMAMUX2_EPWM4_SOCA_REQ,     /*!< EPWM4_SOCA REQUEST */
    DMAMUX2_EPWM5_SOCA_REQ,     /*!< EPWM5_SOCA REQUEST */
    DMAMUX2_EPWM6_SOCA_REQ,     /*!< EPWM6_SOCA REQUEST */
    DMAMUX2_EPWM7_SOCA_REQ,     /*!< EPWM7_SOCA REQUEST */
    DMAMUX2_EPWM8_SOCA_REQ,     /*!< EPWM8_SOCA REQUEST */
    DMAMUX2_EPWM9_SOCA_REQ,     /*!< EPWM9_SOCA REQUEST */
    DMAMUX2_EPWM10_SOCA_REQ,    /*!< EPWM10_SOCA REQUEST */
    DMAMUX2_EPWM11_SOCA_REQ,    /*!< EPWM11_SOCA REQUEST */
    DMAMUX2_EPWM12_SOCA_REQ,    /*!< EPWM12_SOCA REQUEST */
    DMAMUX2_EPWM13_SOCA_REQ,    /*!< EPWM13_SOCA REQUEST */
    DMAMUX2_EPWM14_SOCA_REQ,    /*!< EPWM14_SOCA REQUEST */
    DMAMUX2_EPWM15_SOCA_REQ,    /*!< EPWM15_SOCA REQUEST */
    DMAMUX2_EPWM16_SOCA_REQ,    /*!< EPWM16_SOCA REQUEST */
    DMAMUX2_EPWM17_SOCA_REQ,    /*!< EPWM17_SOCA REQUEST */
    DMAMUX2_EPWM18_SOCA_REQ,    /*!< EPWM18_SOCA REQUEST */
    DMAMUX2_EPWM1_SOCB_REQ,     /*!< EPWM1_SOCB REQUEST */
    DMAMUX2_EPWM2_SOCB_REQ,     /*!< EPWM2_SOCB REQUEST */
    DMAMUX2_EPWM3_SOCB_REQ,     /*!< EPWM3_SOCB REQUEST */
    DMAMUX2_EPWM4_SOCB_REQ,     /*!< EPWM4_SOCB REQUEST */
    DMAMUX2_EPWM5_SOCB_REQ,     /*!< EPWM5_SOCB REQUEST */
    DMAMUX2_EPWM6_SOCB_REQ,     /*!< EPWM6_SOCB REQUEST */
    DMAMUX2_EPWM7_SOCB_REQ,     /*!< EPWM7_SOCB REQUEST */
    DMAMUX2_EPWM8_SOCB_REQ,     /*!< EPWM8_SOCB REQUEST */
    DMAMUX2_EPWM9_SOCB_REQ,     /*!< EPWM9_SOCB REQUEST */
    DMAMUX2_EPWM10_SOCB_REQ,    /*!< EPWM10_SOCB REQUEST */
    DMAMUX2_EPWM11_SOCB_REQ,    /*!< EPWM11_SOCB REQUEST */
    DMAMUX2_EPWM12_SOCB_REQ,    /*!< EPWM12_SOCB REQUEST */
    DMAMUX2_EPWM13_SOCB_REQ,    /*!< EPWM13_SOCB REQUEST */
    DMAMUX2_EPWM14_SOCB_REQ,    /*!< EPWM14_SOCB REQUEST */
    DMAMUX2_EPWM15_SOCB_REQ,    /*!< EPWM15_SOCB REQUEST */
    DMAMUX2_EPWM16_SOCB_REQ,    /*!< EPWM16_SOCB REQUEST */
    DMAMUX2_EPWM17_SOCB_REQ,    /*!< EPWM17_SOCB REQUEST */
    DMAMUX2_EPWM18_SOCB_REQ,    /*!< EPWM18_SOCB REQUEST */
    DMAMUX2_ECAP1_REQ,          /*!< ECAP1 REQUEST */
    DMAMUX2_ECAP2_REQ,          /*!< ECAP2 REQUEST */
    DMAMUX2_ECAP3_REQ,          /*!< ECAP3 REQUEST */
    DMAMUX2_ECAP4_REQ,          /*!< ECAP4 REQUEST */
    DMAMUX2_ECAP5_REQ,          /*!< ECAP5 REQUEST */
    DMAMUX2_ECAP6_REQ,          /*!< ECAP6 REQUEST */
    DMAMUX2_ECAP7_REQ,          /*!< ECAP7 REQUEST */
    DMAMUX2_EPG_REQ,            /*!< EPG  REQUEST */
    DMAMUX2_SDFMA1_REQ,         /*!< SDFMA1 REQUEST */
    DMAMUX2_SDFMA2_REQ,         /*!< SDFMA2 REQUEST */
    DMAMUX2_SDFMA3_REQ,         /*!< SDFMA3 REQUEST */
    DMAMUX2_SDFMA4_REQ,         /*!< SDFMA4 REQUEST */
    DMAMUX2_SDFMB1_REQ,         /*!< SDFMB1 REQUEST */
    DMAMUX2_SDFMB2_REQ,         /*!< SDFMB2 REQUEST */
    DMAMUX2_SDFMB3_REQ,         /*!< SDFMB3 REQUEST */
    DMAMUX2_SDFMB4_REQ,         /*!< SDFMB4 REQUEST */
    DMAMUX2_SDFMC1_REQ,         /*!< SDFMC1 REQUEST */
    DMAMUX2_SDFMC2_REQ,         /*!< SDFMC2 REQUEST */
    DMAMUX2_SDFMC3_REQ,         /*!< SDFMC3 REQUEST */
    DMAMUX2_SDFMC4_REQ,         /*!< SDFMC4 REQUEST */
    DMAMUX2_SDFMD1_REQ,         /*!< SDFMD1 REQUEST */
    DMAMUX2_SDFMD2_REQ,         /*!< SDFMD2 REQUEST */
    DMAMUX2_SDFMD3_REQ,         /*!< SDFMD3 REQUEST */
    DMAMUX2_SDFMD4_REQ,         /*!< SDFMD4 REQUEST */
    DMAMUX2_PG_REQ,             /*!< PQ REQUEST */
    DMAMUX2_SPI1TX_REQ,         /*!< SPI1TX REQUEST */
    DMAMUX2_SPI1RX_REQ,         /*!< SPI1RX REQUEST */
    DMAMUX2_SPI2TX_REQ,         /*!< SPI2TX REQUEST */
    DMAMUX2_SPI2RX_REQ,         /*!< SPI2RX REQUEST */
    DMAMUX2_SPI3TX_REQ,         /*!< SPI3TX REQUEST */
    DMAMUX2_SPI3RX_REQ,         /*!< SPI3RX REQUEST */
    DMAMUX2_SPI4TX_REQ,         /*!< SPI4TX REQUEST */
    DMAMUX2_SPI4RX_REQ,         /*!< SPI4RX REQUEST */
    DMAMUX2_LIN1_TX_REQ,        /*!< LIN1 TX REQUEST */
    DMAMUX2_LIN2_TX_REQ,        /*!< LIN2 TX REQUEST */
    DMAMUX2_LIN1_RX_REQ,        /*!< LIN1 RX REQUEST */
    DMAMUX2_LIN2_RX_REQ,        /*!< LIN2 RX REQUEST */
    DMAMUX2_CAN1_REQ,           /*!< CAN1 REQUEST */
    DMAMUX2_CANFD1_REQ,         /*!< CANFD REQUEST */
    DMAMUX2_CANFD2_REQ,         /*!< CANFD REQUEST */
    DMAMUX2_AES_RX_REQ,         /*!< AES RX REQUEST */
    DMAMUX2_AES_TX_REQ,         /*!< AES TX REQUEST */
    DMAMUX2_I2C1_TX_REQ,        /*!< I2C1 TX REQUEST */
    DMAMUX2_I2C1_RX_REQ,        /*!< I2C1 RX REQUEST */
    DMAMUX2_I2C2_TX_REQ,        /*!< I2C2 TX REQUEST */
    DMAMUX2_I2C2_RX_REQ,        /*!< I2C2 RX REQUEST */
    DMAMUX2_PMBUS_TX_REQ,       /*!< PMBUS TX REQUEST */
    DMAMUX2_PMBUS_RX_REQ,       /*!< PMBUS RX REQUEST */
    DMAMUX2_UART1_TX_REQ,       /*!< UART1 TX REQUEST */
    DMAMUX2_UART2_TX_REQ,       /*!< UART2 TX REQUEST */
    DMAMUX2_UART3_TX_REQ,       /*!< UART3 TX REQUEST */
    DMAMUX2_UART4_TX_REQ,       /*!< UART3 TX REQUEST */
    DMAMUX2_UART1_RX_REQ,       /*!< UART1 RX REQUEST */
    DMAMUX2_UART2_RX_REQ,       /*!< UART2 RX REQUEST */
    DMAMUX2_UART3_RX_REQ,       /*!< UART3 RX REQUEST */
    DMAMUX2_UART4_RX_REQ,       /*!< UART3 RX REQUEST */
    DMAMUX2_TIM1_TRIGGER_REQ,   /*!< TIM1 RIGGER REQUEST */
    DMAMUX2_TIM1_COM_REQ,       /*!< TIM1 COM REQUEST */
    DMAMUX2_TIM1_CC4_REQ,       /*!< TIM1 CC4 REQUEST */
    DMAMUX2_TIM1_CC3_REQ,       /*!< TIM1 CC3 REQUEST */
    DMAMUX2_TIM1_CC2_REQ,       /*!< TIM1 CC2 REQUEST */
    DMAMUX2_TIM1_CC1_REQ,       /*!< TIM1 CC1 REQUEST */
    DMAMUX2_TIM1_UPDA_REQ,      /*!< TIM1 UPDA REQUEST */
    DMAMUX2_TIM2_TRIGGER_REQ,   /*!< TIM2 RIGGER REQUEST */
    DMAMUX2_TIM2_COM_REQ,       /*!< TIM2 COM REQUEST */
    DMAMUX2_TIM2_CC4_REQ,       /*!< TIM2 CC4 REQUEST */
    DMAMUX2_TIM2_CC3_REQ,       /*!< TIM2 CC3 REQUEST */
    DMAMUX2_TIM2_CC2_REQ,       /*!< TIM2 CC2 REQUEST */
    DMAMUX2_TIM2_CC1_REQ,       /*!< TIM2 CC1 REQUEST */
    DMAMUX2_TIM2_UPDA_REQ,      /*!< TIM2 UPDA REQUEST */
    DMAMUX2_CPU1_XINT1_REQ,     /*!< CPU1 XINT1 REQUEST */
    DMAMUX2_CPU1_XINT2_REQ,     /*!< CPU1 XINT2 REQUEST */
    DMAMUX2_CPU1_XINT3_REQ,     /*!< CPU1 XINT3 REQUEST */
    DMAMUX2_CPU1_XINT4_REQ,     /*!< CPU1 XINT4 REQUEST */
    DMAMUX2_CPU1_XINT5_REQ,     /*!< CPU1 XINT5 REQUEST */
    DMAMUX2_CPU2_XINT1_REQ,     /*!< CPU2 XINT1 REQUEST */
    DMAMUX2_CPU2_XINT2_REQ,     /*!< CPU2 XINT2 REQUEST */
    DMAMUX2_CPU2_XINT3_REQ,     /*!< CPU2 XINT3 REQUEST */
    DMAMUX2_CPU2_XINT4_REQ,     /*!< CPU2 XINT4 REQUEST */
    DMAMUX2_CPU2_XINT5_REQ,     /*!< CPU2 XINT5 REQUEST */
    DMAMUX2_CLB1_REQ,           /*!< CLB1 REQUEST */
    DMAMUX2_CLB2_REQ,           /*!< CLB2 REQUEST */
    DMAMUX2_CLB3_REQ,           /*!< CLB3 REQUEST */
    DMAMUX2_CLB4_REQ,           /*!< CLB4 REQUEST */
    DMAMUX2_CLB5_REQ,           /*!< CLB5 REQUEST */
    DMAMUX2_CLB6_REQ            /*!< CLB6 REQUEST */
} DMAMUX2_Req;

/**
  * @}
  */

/** @defgroup DMAMUX_CHCONFIG DMAMUX Channel Configuration
  * @{
  * @brief  Macro definitions about the bit fields in the DMAMUX channel configuration register definition.
  */
#define DMAMUX_CHCONFIG_SOURCE_S    (0UL)             /*!< Specifies DMA source */
#define DMAMUX_CHCONFIG_SOURCE_M    (0x000000FFUL)    /*!< SOURCE Mask */
#define DMAMUX_CHCONFIG_AON         (0x20000000UL)    /*!< Enables always-on function of DMA channels */
#define DMAMUX_CHCONFIG_TRIG        (0x40000000UL)    /*!< Enables periodic triggering of DMA channels */
#define DMAMUX_CHCONFIG_ENBL        (0x80000000UL)    /*!< Enables DMA channels */
#define DMAMUX_CHCONFIG_MASK        (0xE00000FFUL)    /*!< CHCONFIG byte Mask */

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
 * \brief  Enables the DMAMUX channel.
 * \param  dmamux     The base address of the DMAMUX module.
 *                     - DMAMUX1: DMAMUX1 base address index
 *                     - DMAMUX2: DMAMUX2 base address index
 * \param  channel    Channel num.
 *                     - uint8_t: channel num is range from 0 to 31
 */
static inline void DMAMUX_enableChannel (DMAMUX_TypeDef *dmamux, uint8_t channel)
{
    SET_BIT(dmamux->CHCONFIG[channel].WORDVAL, DMAMUX_CHCONFIG_ENBL);
}

/**
 * \brief  Disable the DMAMUX channel.
 * \param  dmamux     The base address of the DMAMUX module.
 *                     - DMAMUX1: DMAMUX1 base address index
 *                     - DMAMUX2: DMAMUX2 base address index
 * \param  channel    Channel num.
 *                     - uint8_t: channel num is range from 0 to 31
 */
static inline void DMAMUX_disableChannel (DMAMUX_TypeDef *dmamux, uint8_t channel)
{
    CLEAR_BIT(dmamux->CHCONFIG[channel].WORDVAL, DMAMUX_CHCONFIG_ENBL);
}

/**
 * \brief  Enable the DMAMUX trigger function.
 * \param  dmamux     The base address of the DMAMUX module.
 *                     - DMAMUX1: DMAMUX1 base address index
 *                     - DMAMUX2: DMAMUX2 base address index
 * \param  channel    Channel num.
 *                     - uint8_t: channel num is range from 0 to 31
 */
static inline void DMAMUX_enableTrigger (DMAMUX_TypeDef *dmamux, uint8_t channel)
{
    SET_BIT(dmamux->CHCONFIG[channel].WORDVAL, DMAMUX_CHCONFIG_TRIG);
}

/**
 * \brief  Disable the DMAMUX trigger function.
 * \param  dmamux     The base address of the DMAMUX module.
 *                     - DMAMUX1: DMAMUX1 base address index
 *                     - DMAMUX2: DMAMUX2 base address index
 * \param  channel    Channel num.
 *                     - uint8_t: channel num is range from 0 to 31
 */
static inline void DMAMUX_disableTrigger (DMAMUX_TypeDef *dmamux, uint8_t channel)
{
    CLEAR_BIT(dmamux->CHCONFIG[channel].WORDVAL, DMAMUX_CHCONFIG_TRIG);
}

/**
 * \brief  Enable the DMAMUX always-on function.
 * \param  dmamux     The base address of the DMAMUX module.
 *                     - DMAMUX1: DMAMUX1 base address index
 *                     - DMAMUX2: DMAMUX2 base address index
 * \param  channel    Channel num.
 *                     - uint8_t: channel num is range from 0 to 31
 */
static inline void DMAMUX_enableAlwaysOn (DMAMUX_TypeDef *dmamux, uint8_t channel)
{
    SET_BIT(dmamux->CHCONFIG[channel].WORDVAL, DMAMUX_CHCONFIG_AON);
}

/**
 * \brief  Disable the DMAMUX always-on function.
 * \param  dmamux     The base address of the DMAMUX module.
 *                     - DMAMUX1: DMAMUX1 base address index
 *                     - DMAMUX2: DMAMUX2 base address index
 * \param  channel    Channel num.
 *                     - uint8_t: channel num is range from 0 to 31
 */
static inline void DMAMUX_disableAlwaysOn (DMAMUX_TypeDef *dmamux, uint8_t channel)
{
    CLEAR_BIT(dmamux->CHCONFIG[channel].WORDVAL, DMAMUX_CHCONFIG_AON);
}

/**
 * \brief  Reset the DMAMUX channel.
 * \param  dmamux     The base address of the DMAMUX module.
 *                     - DMAMUX1: DMAMUX1 base address index
 *                     - DMAMUX2: DMAMUX2 base address index
 * \param  channel    Channel num.
 *                     - uint8_t: channel num is range from 0 to 31
 * \param  source     SOURCE specifies which DMA source.
 *                     This parameter can be any value of @ref DMAMUX1_REQ/DMAMUX2_REQ
 */
static inline void DMAMUX_setSource (DMAMUX_TypeDef *dmamux, uint8_t channel, uint8_t source)
{
    MODIFY_REG(dmamux->CHCONFIG[channel].WORDVAL, DMAMUX_CHCONFIG_SOURCE_M, source);
}

/**
 * \brief  Reset the DMAMUX all channel.
 * \param  dmamux    The base address of the DMAMUX module.
 *                    - DMAMUX1: DMAMUX1 base address index
 *                    - DMAMUX2: DMAMUX2 base address index
 */
static inline void DMAMUX_resetAllChannel (DMAMUX_TypeDef *dmamux)
{
    for (uint32_t channel = 0; channel < 32; channel ++)
    {
        WRITE_REG(dmamux->CHCONFIG[channel].WORDVAL, 0UL);
    }
}

/**
 * \brief  Reset the DMAMUX channel.
 * \param  dmamux     The base address of the DMAMUX module.
 *                     - DMAMUX1: DMAMUX1 base address index
 *                     - DMAMUX2: DMAMUX2 base address index
 * \param  channel    Channel num.
 *                     - uint8_t: channel num is range from 0 to 31
 */
static inline void DMAMUX_resetChannel (DMAMUX_TypeDef *dmamux, uint8_t channel)
{
    CLEAR_BIT(dmamux->CHCONFIG[channel].WORDVAL, DMAMUX_CHCONFIG_MASK);
}

/**
 * \brief  Initializes the DMAMUX peripheral.
 * \param  dmamux    The base address of the DMAMUX module.
 *                    - DMAMUX1: DMAMUX1 base address index
 *                    - DMAMUX2: DMAMUX2 base address index
 */
extern void DMAMUX_configModule (DMAMUX_TypeDef *dmamux);


#ifdef __cplusplus
}
#endif


#endif /* __DMAMUX_H__ */
