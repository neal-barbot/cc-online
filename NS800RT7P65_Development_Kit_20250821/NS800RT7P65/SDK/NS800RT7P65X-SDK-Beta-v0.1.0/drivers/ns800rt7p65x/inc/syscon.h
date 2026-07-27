/**
  * @file       syscon.h
  * @author     wangxin & mengyutai
  * @version    v1.0.0
  * @date       2025/05/27
  * @brief      Header file for NS800RT7xxx SYSCON module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|wangxin & mengyutai|2025/05/27|modified according to user manual of dallas.
  * <h2><center>&copy; Copyright (c) 2025 Chipsine Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __SYSCON_H__
#define __SYSCON_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"
#if defined (NS800RT7P65X)
  #include "NS800RT7xxx_TI_syscon.h"
#endif


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/** @defgroup SYSCON_EXPORTED_TYPES SYSCON Exported Types
  * @{
  * @brief  Macro definitions are used with all files publicly about 'SYSCON' module.
  */

/** @defgroup SYSCON_SPI1SSNSEL SYSCON Spi1 SSN Pin Select
  * @{
  * @brief  Macro definitions about SYSCON spi1 ssn pin select.
  *         Values that can be passed to SYSCON_setSpissnCr() as the \e ssn1 parameter.
  */
typedef enum {
    SYSCON_SPI1SSN_SEL_HIGH = 0U,    /*!< fixed high level */
    SYSCON_SPI1SSN_SEL_PA19,         /*!< PA19 */
    SYSCON_SPI1SSN_SEL_PB3,          /*!< PB3 */
    SYSCON_SPI1SSN_SEL_PB25,         /*!< PB25 */
    SYSCON_SPI1SSN_SEL_PB29,         /*!< PB29 */
    SYSCON_SPI1SSN_SEL_PG13          /*!< PG13 */
} SYSCON_Spi1ssnSel;

/**
  * @}
  */

/** @defgroup SYSCON_SPI2SSNSEL SYSCON Spi2 SSN Pin Select
  * @{
  * @brief  Macro definitions about SYSCON spi2 ssn pin select.
  *         Values that can be passed to SYSCON_setSpissnCr() as the \e ssn2 parameter.
  */
typedef enum {
    SYSCON_SPI2SSN_SEL_HIGH = 0U,    /*!< fixed high level */
    SYSCON_SPI2SSN_SEL_PA23,         /*!< PA23 */
    SYSCON_SPI2SSN_SEL_PA27,         /*!< PA27 */
    SYSCON_SPI2SSN_SEL_PB27,         /*!< PB27 */
    SYSCON_SPI2SSN_SEL_PC2,          /*!< PC2 */
    SYSCON_SPI2SSN_SEL_PF17,         /*!< PF17  */
    SYSCON_SPI2SSN_SEL_PG8,          /*!< PG8 */
    SYSCON_SPI2SSN_SEL_PG12          /*!< PG12 */
} SYSCON_Spi2ssnSel;

/**
  * @}
  */

/** @defgroup SYSCON_SPI3SSNSEL SYSCON Spi3 SSN Pin Select
  * @{
  * @brief  Macro definitions about SYSCON spi3 ssn pin select.
  *         Values that can be passed to SYSCON_setSpissnCr() as the \e ssn3 parameter.
  */
typedef enum {
    SYSCON_SPI3SSN_SEL_HIGH = 0U,    /*!< fixed high level */
    SYSCON_SPI3SSN_SEL_PA31,         /*!< PA31 */
    SYSCON_SPI3SSN_SEL_PB21,         /*!< PB21 */
    SYSCON_SPI3SSN_SEL_PC8,          /*!< PC8 */
    SYSCON_SPI3SSN_SEL_PD7,          /*!< PD7 */
    SYSCON_SPI3SSN_SEL_PG8,          /*!< PG8 */
    SYSCON_SPI3SSN_SEL_PG31          /*!< PG31 */
} SYSCON_Spi3ssnSel;

/**
  * @}
  */
  
/** @defgroup SYSCON_SPI4SSNSEL SYSCON Spi4 SSN Pin Select
  * @{
  * @brief  Macro definitions about SYSCON spi4 ssn pin select.
  *         Values that can be passed to SYSCON_setSpissnCr() as the \e ssn4 parameter.
  */
typedef enum {
    SYSCON_SPI4SSN_SEL_HIGH = 0U,    /*!< fixed high level */
    SYSCON_SPI4SSN_SEL_PA31,         /*!< PA31 */
    SYSCON_SPI4SSN_SEL_PB1,          /*!< PB1 */
    SYSCON_SPI4SSN_SEL_PB13,         /*!< PB13 */
    SYSCON_SPI4SSN_SEL_PC25,         /*!< PC25 */
    SYSCON_SPI4SSN_SEL_PC30          /*!< PC30 */
} SYSCON_Spi4ssnSel;

/**
  * @}
  */

/** @defgroup SYSCON_EXTIPINSEL SYSCON EXTI Pin Select
  * @{
  * @brief  Macro definitions about SYSCON EXTI pin select.
  *         Values that can be passed to SYSCON_setExtiSel() as the \e pinSel parameter.
  */
typedef enum {
    SYSCON_EXTI_PINSEL_0 = 0U,    /*!< pin select 0 */
    SYSCON_EXTI_PINSEL_1,         /*!< pin select 1 */
    SYSCON_EXTI_PINSEL_2,         /*!< pin select 2 */
    SYSCON_EXTI_PINSEL_3,         /*!< pin select 3 */
    SYSCON_EXTI_PINSEL_4,         /*!< pin select 4 */
    SYSCON_EXTI_PINSEL_5,         /*!< pin select 5 */
    SYSCON_EXTI_PINSEL_6,         /*!< pin select 6 */
    SYSCON_EXTI_PINSEL_7,         /*!< pin select 7 */
    SYSCON_EXTI_PINSEL_8,         /*!< pin select 8 */
    SYSCON_EXTI_PINSEL_9,         /*!< pin select 9 */
    SYSCON_EXTI_PINSEL_10,        /*!< pin select 10 */
    SYSCON_EXTI_PINSEL_11,        /*!< pin select 11 */
    SYSCON_EXTI_PINSEL_12,        /*!< pin select 12 */
    SYSCON_EXTI_PINSEL_13,        /*!< pin select 13 */
    SYSCON_EXTI_PINSEL_14,        /*!< pin select 14 */
    SYSCON_EXTI_PINSEL_15         /*!< pin select 15 */
} SYSCON_ExtiPinSel;

/**
  * @}
  */

/** @defgroup SYSCON_EXTISEL SYSCON EXTI Select
  * @{
  * @brief  Macro definitions about SYSCON EXTI select.
  *         Values that can be passed to SYSCON_setExtiSel() as the \e sel parameter.
  */
typedef enum {
    SYSCON_EXTISEL_0 = 0U,    /*!< exti select 0 */
    SYSCON_EXTISEL_1,         /*!< exti select 1 */
    SYSCON_EXTISEL_2,         /*!< exti select 2 */
    SYSCON_EXTISEL_3,         /*!< exti select 3 */
    SYSCON_EXTISEL_4,         /*!< exti select 4 */
    SYSCON_EXTISEL_5,         /*!< exti select 5 */
    SYSCON_EXTISEL_6,         /*!< exti select 6 */
    SYSCON_EXTISEL_7,         /*!< exti select 7 */
    SYSCON_EXTISEL_8,         /*!< exti select 8 */
    SYSCON_EXTISEL_9,         /*!< exti select 9 */
    SYSCON_EXTISEL_10,        /*!< exti select 10 */
    SYSCON_EXTISEL_11,        /*!< exti select 11 */
    SYSCON_EXTISEL_12,        /*!< exti select 12 */
    SYSCON_EXTISEL_13,        /*!< exti select 13 */
    SYSCON_EXTISEL_14,        /*!< exti select 14 */
    SYSCON_EXTISEL_15         /*!< exti select 15 */
} SYSCON_ExtiSel;

/**
  * @}
  */

/** @defgroup SYSCON_SYNCOUTCRSEL SYSCON SYNCOUT Control
  * @{
  * @brief  Macro definitions about SYSCON SYNCOUT control.
  *         Values that can be passed to SYSCON_setSynCoutSel() as the \e sel parameter.
  */
typedef enum {
    SYSCON_SYNCOUTSEL_EPWM1 = 0U,       /*!< EPWM1 */
    SYSCON_SYNCOUTSEL_EPWM2,            /*!< EPWM2 */
    SYSCON_SYNCOUTSEL_EPWM3,            /*!< EPWM3 */
    SYSCON_SYNCOUTSEL_EPWM4,            /*!< EPWM4 */
    SYSCON_SYNCOUTSEL_EPWM5,            /*!< EPWM5 */
    SYSCON_SYNCOUTSEL_EPWM6,            /*!< EPWM6 */
    SYSCON_SYNCOUTSEL_EPWM7,            /*!< EPWM7 */
    SYSCON_SYNCOUTSEL_EPWM8,            /*!< EPWM8 */
    SYSCON_SYNCOUTSEL_EPWM9,            /*!< EPWM9 */
    SYSCON_SYNCOUTSEL_EPWM10,           /*!< EPWM10 */
    SYSCON_SYNCOUTSEL_EPWM11,           /*!< EPWM11 */
    SYSCON_SYNCOUTSEL_EPWM12,           /*!< EPWM12 */
    SYSCON_SYNCOUTSEL_EPWM13,           /*!< EPWM13 */
    SYSCON_SYNCOUTSEL_EPWM14,           /*!< EPWM14 */
    SYSCON_SYNCOUTSEL_EPWM15,           /*!< EPWM15 */
    SYSCON_SYNCOUTSEL_EPWM16,           /*!< EPWM16 */
    SYSCON_SYNCOUTSEL_EPWM17,           /*!< EPWM17 */
    SYSCON_SYNCOUTSEL_ECAP1 = 0x18U,    /*!< ECAP1 */
    SYSCON_SYNCOUTSEL_ECAP2,            /*!< ECAP2 */
    SYSCON_SYNCOUTSEL_ECAP3,            /*!< ECAP3 */
    SYSCON_SYNCOUTSEL_ECAP4,            /*!< ECAP4 */
    SYSCON_SYNCOUTSEL_ECAP5,            /*!< ECAP5 */
    SYSCON_SYNCOUTSEL_ECAP6,            /*!< ECAP6 */
    SYSCON_SYNCOUTSEL_ECAP7             /*!< ECAP7 */
} SYSCON_SyncoutCrSel;

/**
  * @}
  */

/** @defgroup SYSCON_EPWMSOCAEN SYSCON EPWMSOCA Enable Bit
  * @{
  * @brief  Macro definitions about SYSCON EPWMSOCA enable.
  *         Values that can be passed to SYSCON_enableEpwmSocA() as the \e epwmNum parameter.
  */
typedef enum {
    SYSCON_EPWM1SOCAEN = 0U,    /*!< EPWM1SOCAEN */
    SYSCON_EPWM2SOCAEN,         /*!< EPWM2SOCAEN */
    SYSCON_EPWM3SOCAEN,         /*!< EPWM3SOCAEN */
    SYSCON_EPWM4SOCAEN,         /*!< EPWM4SOCAEN */
    SYSCON_EPWM5SOCAEN,         /*!< EPWM5SOCAEN */
    SYSCON_EPWM6SOCAEN,         /*!< EPWM6SOCAEN */
    SYSCON_EPWM7SOCAEN,         /*!< EPWM7SOCAEN */
    SYSCON_EPWM8SOCAEN,         /*!< EPWM8SOCAEN */
    SYSCON_EPWM9SOCAEN,         /*!< EPWM9SOCAEN */
    SYSCON_EPWM10SOCAEN,        /*!< EPWM10SOCAEN */
    SYSCON_EPWM11SOCAEN,        /*!< EPWM11SOCAEN */
    SYSCON_EPWM12SOCAEN,        /*!< EPWM12SOCAEN */
    SYSCON_EPWM13SOCAEN,        /*!< EPWM13SOCAEN */
    SYSCON_EPWM14SOCAEN,        /*!< EPWM14SOCAEN */
    SYSCON_EPWM15SOCAEN,        /*!< EPWM15SOCAEN */
    SYSCON_EPWM16SOCAEN,        /*!< EPWM16SOCAEN */
    SYSCON_EPWM17SOCAEN,        /*!< EPWM17SOCAEN */
    SYSCON_EPWM18SOCAEN         /*!< EPWM18SOCAEN */
} SYSCON_EpwmSocAEn;

/**
  * @}
  */

/** @defgroup SYSCON_EPWMSOCBEN SYSCON EPWMSOCB Enable Bit
  * @{
  * @brief  Macro definitions about SYSCON EPWMSOCB enable.
  *         Values that can be passed to SYSCON_enableEpwmSocB() as the \e epwmNum parameter.
  */
typedef enum {
    SYSCON_EPWM1SOCBEN = 0U,    /*!< EPWM1SOCBEN */
    SYSCON_EPWM2SOCBEN,         /*!< EPWM2SOCBEN */
    SYSCON_EPWM3SOCBEN,         /*!< EPWM3SOCBEN */
    SYSCON_EPWM4SOCBEN,         /*!< EPWM4SOCBEN */
    SYSCON_EPWM5SOCBEN,         /*!< EPWM5SOCBEN */
    SYSCON_EPWM6SOCBEN,         /*!< EPWM6SOCBEN */
    SYSCON_EPWM7SOCBEN,         /*!< EPWM7SOCBEN */
    SYSCON_EPWM8SOCBEN,         /*!< EPWM8SOCBEN */
    SYSCON_EPWM9SOCBEN,         /*!< EPWM9SOCBEN */
    SYSCON_EPWM10SOCBEN,        /*!< EPWM10SOCBEN */
    SYSCON_EPWM11SOCBEN,        /*!< EPWM11SOCBEN */
    SYSCON_EPWM12SOCBEN,        /*!< EPWM12SOCBEN */
    SYSCON_EPWM13SOCBEN,        /*!< EPWM13SOCBEN */
    SYSCON_EPWM14SOCBEN,        /*!< EPWM14SOCBEN */
    SYSCON_EPWM15SOCBEN,        /*!< EPWM15SOCBEN */
    SYSCON_EPWM16SOCBEN,        /*!< EPWM16SOCBEN */
    SYSCON_EPWM17SOCBEN,        /*!< EPWM17SOCBEN */
    SYSCON_EPWM18SOCBEN         /*!< EPWM18SOCBEN */
} SYSCON_EpwmSocBEn;

/**
  * @}
  */

/** @defgroup SYSCON_DOZEMODULEID SYSCON Peripheral DOZE Request Register
  * @{
  * @brief  Macro definitions about SYSCON Peripheral doze Request.
  *         Values that can be passed to SYSCON_setPDozeReq() as the \e id parameter.
  */
typedef enum {
    MODULE_DOZE_CAN1 = 0U,       /*!< CAN1 */
    MODULE_DOZE_CANFD1,          /*!< CANFD1 */
    MODULE_DOZE_CANFD2,          /*!< CANFD2 */
    MODULE_DOZE_LPUART1 = 8U,    /*!< LPUART1 */
    MODULE_DOZE_LPUART2,         /*!< LPUART2 */
    MODULE_DOZE_LPUART3,         /*!< LPUART3 */
    MODULE_DOZE_LPUART4,         /*!< LPUART4 */
    MODULE_DOZE_LPI2C1,          /*!< LPI2C1 */
    MODULE_DOZE_LPI2C2,          /*!< LPI2C2 */
    MODULE_DOZE_LPI2C3           /*!< LPI2C3 */
} SYSCON_DozeModuleId;

/**
  * @}
  */

/** @defgroup SYSCON_STOPMODULEID SYSCON Peripheral STOP Request Register
  * @{
  * @brief  Macro definitions about SYSCON Peripheral stop Request.
  *         Values that can be passed to SYSCON_setPStopReq() as the \e id parameter.
  */
typedef enum {
    MODULE_STOP_CAN1 = 0U,    /*!< CAN1 */
    MODULE_STOP_CANFD1,       /*!< CANFD1 */
    MODULE_STOP_CANFD2,       /*!< CANFD2 */
    MODULE_STOP_EMIF,         /*!< EMIF */
    MODULE_STOP_DMA1,         /*!< DMA1 */
    MODULE_STOP_DMA2,         /*!< DMA2 */
    MODULE_STOP_LIN1,         /*!< LIN1 */
    MODULE_STOP_LIN2,         /*!< LIN2 */
    MODULE_STOP_LPUART,       /*!< LPUART1 */
    MODULE_STOP_LPUART2,      /*!< LPUART2 */
    MODULE_STOP_LPUART3,      /*!< LPUART3 */
    MODULE_STOP_LPUART4,      /*!< LPUART4 */
    MODULE_STOP_LPI2C1,       /*!< LPI2C1 */
    MODULE_STOP_LPI2C2,       /*!< LPI2C2 */
    MODULE_STOP_LPI2C3,       /*!< LPI2C3 */
    MODULE_STOP_TRNG          /*!< TRNG */
} SYSCON_StopModuleId;

/**
  * @}
  */

/** @defgroup SYSCON_COMMON_MACRO SYSCON Common Macro
  * @{
  * @brief  Macro definitions about SYSCON unlcok/lock definition.
  */
#define SYSCON_DEFAULT_KEY         (0x5A690000UL)    /*!< Default key */
#define SYSCON_DEFAULT_KEY_MASK    (0xFFFF0000UL)    /*!< Default key Mask */

/**
  * @}
  */

/** @defgroup SYSCON_SPISSNCR SYSCON SPI SSN Select Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON spi ssn select register definition.
  */
#define SYSCON_SPISSNCR_SPI1SSN_SEL_S    (0UL)        /*!< SPI1 SSN signal input source */
#define SYSCON_SPISSNCR_SPI1SSN_SEL_M    (0x7UL)      /*!< SPI1SSN Mask */
#define SYSCON_SPISSNCR_SPI2SSN_SEL_S    (4UL)        /*!< SPI2 SSN signal input source */
#define SYSCON_SPISSNCR_SPI2SSN_SEL_M    (0x70UL)     /*!< SPI2SSN Mask */
#define SYSCON_SPISSNCR_SPI3SSN_SEL_S    (8U)         /*!< SPI3 SSN signal input source */
#define SYSCON_SPISSNCR_SPI3SSN_SEL_M    (0x700U)     /*!< SPI3SSN Mask */
#define SYSCON_SPISSNCR_SPI4SSN_SEL_S    (12U)        /*!< SPI4 SSN signal input source */
#define SYSCON_SPISSNCR_SPI4SSN_SEL_M    (0x7000U)    /*!< SPI4SSN Mask */

/**
  * @}
  */

/** @defgroup SYSCON_EXTICR1 SYSCON EXTI Control 1 Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON EXTI control 1 register definition.
  */
#define SYSCON_EXTICR1_EXTI0SEL_S    (0UL)             /*!< EXTI0 select */
#define SYSCON_EXTICR1_EXTI0SEL_M    (0xFUL)           /*!< EXTI0SEL Mask */
#define SYSCON_EXTICR1_EXTI1SEL_S    (4UL)             /*!< EXTI1 select */
#define SYSCON_EXTICR1_EXTI1SEL_M    (0xF0UL)          /*!< EXTI1SEL Mask */
#define SYSCON_EXTICR1_EXTI2SEL_S    (8UL)             /*!< EXTI2 select */
#define SYSCON_EXTICR1_EXTI2SEL_M    (0xF00UL)         /*!< EXTI2SEL Mask */
#define SYSCON_EXTICR1_EXTI3SEL_S    (12UL)            /*!< EXTI3 select */
#define SYSCON_EXTICR1_EXTI3SEL_M    (0xF000UL)        /*!< EXTI3SEL Mask */
#define SYSCON_EXTICR1_EXTI4SEL_S    (16UL)            /*!< EXTI4 select */
#define SYSCON_EXTICR1_EXTI4SEL_M    (0xF0000UL)       /*!< EXTI4SEL Mask */
#define SYSCON_EXTICR1_EXTI5SEL_S    (20UL)            /*!< EXTI5 select */
#define SYSCON_EXTICR1_EXTI5SEL_M    (0xF00000UL)      /*!< EXTI5SEL Mask */
#define SYSCON_EXTICR1_EXTI6SEL_S    (24UL)            /*!< EXTI6 select */
#define SYSCON_EXTICR1_EXTI6SEL_M    (0xF000000UL)     /*!< EXTI6SEL Mask */
#define SYSCON_EXTICR1_EXTI7SEL_S    (28UL)            /*!< EXTI7 select */
#define SYSCON_EXTICR1_EXTI7SEL_M    (0xF0000000UL)    /*!< EXTI7SEL Mask */

/**
  * @}
  */

/** @defgroup SYSCON_EXTICR2 SYSCON EXTI Control 2 Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON EXTI control 2 register definition.
  */
#define SYSCON_EXTICR2_EXTI8SEL_S     (0UL)             /*!< EXTI8 select */
#define SYSCON_EXTICR2_EXTI8SEL_M     (0xFUL)           /*!< EXTI8SEL Mask */
#define SYSCON_EXTICR2_EXTI9SEL_S     (4UL)             /*!< EXTI9 select */
#define SYSCON_EXTICR2_EXTI9SEL_M     (0xF0UL)          /*!< EXTI9SEL Mask */
#define SYSCON_EXTICR2_EXTI10SEL_S    (8UL)             /*!< EXTI10 select */
#define SYSCON_EXTICR2_EXTI10SEL_M    (0xF00UL)         /*!< EXTI10SEL Mask */
#define SYSCON_EXTICR2_EXTI11SEL_S    (12UL)            /*!< EXTI11 select */
#define SYSCON_EXTICR2_EXTI11SEL_M    (0xF000UL)        /*!< EXTI11SEL Mask */
#define SYSCON_EXTICR2_EXTI12SEL_S    (16UL)            /*!< EXTI12 select */
#define SYSCON_EXTICR2_EXTI12SEL_M    (0xF0000UL)       /*!< EXTI12SEL Mask */
#define SYSCON_EXTICR2_EXTI13SEL_S    (20UL)            /*!< EXTI13 select */
#define SYSCON_EXTICR2_EXTI13SEL_M    (0xF00000UL)      /*!< EXTI13SEL Mask */
#define SYSCON_EXTICR2_EXTI14SEL_S    (24UL)            /*!< EXTI14 select */
#define SYSCON_EXTICR2_EXTI14SEL_M    (0xF000000UL)     /*!< EXTI14SEL Mask */
#define SYSCON_EXTICR2_EXTI15SEL_S    (28UL)            /*!< EXTI15 select */
#define SYSCON_EXTICR2_EXTI15SEL_M    (0xF0000000UL)    /*!< EXTI15SEL Mask */

/**
  * @}
  */

/** @defgroup SYSCON_EPWMBRKCR SYSCON EPWM Clock Fail Brake Control Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON EPWM clock fail brake control register definition.
  */
#define SYSCON_EPWMBRKCR_CLKFAILBRKEN_S      (0UL)             /*!< EPWM clock fail brake control bit */
#define SYSCON_EPWMBRKCR_CLKFAILBRKEN_M      (0x1UL)           /*!< EPWM CLKFAILBRKEN Mask */
#define SYSCON_EPWMBRKCR_HXTLSTOPBRKEN_S     (1UL)             /*!< HXTL STOP EPWM clock fail brake control bit */
#define SYSCON_EPWMBRKCR_HXTLSTOPBRKEN_M     (0x2UL)           /*!< HXTLSTOPBRKEN Mask */
#define SYSCON_EPWMBRKCR_MIRC2STOPBRKEN_S    (2UL)             /*!< MIRC2 STOP EPWM clock fail brake control bit */
#define SYSCON_EPWMBRKCR_MIRC2STOPBRKEN_M    (0x4UL)           /*!< MIRC2STOPBRKEN Mask */
#define SYSCON_EPWMBRKCR_KEY_S               (16UL)            /*!< Key bit */
#define SYSCON_EPWMBRKCR_KEY_M               (0xFFFF0000UL)    /*!< Key Mask */

/**
  * @}
  */

/** @defgroup SYSCON_SYNCOUTCR SYSCON SYNCOUT Control Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON SYNCOUT control register definition.
  */
#define SYSCON_SYNCOUTCR_SYNCOUTSEL_S    (0UL)             /*!< SYNCOUT selection bit */
#define SYSCON_SYNCOUTCR_SYNCOUTSEL_M    (0x1FUL)          /*!< SYNCOUTSEL Mask */
#define SYSCON_SYNCOUTCR_SYNCOUTOE_S     (5UL)             /*!< SYNCOUT output enabled bit*/
#define SYSCON_SYNCOUTCR_SYNCOUTOE_M     (0x20UL)          /*!< SYNCOUTOE Mask*/
#define SYSCON_SYNCOUTCR_SYNCOUTCYC_S    (8UL)             /*!< The SYNCOUT extension PCLK CYCLE count */
#define SYSCON_SYNCOUTCR_SYNCOUTCYC_M    (0x1F00UL)        /*!< SYNCOUTCYC Mask */
#define SYSCON_SYNCOUTCR_SYNCOUTST       (0x8000UL)        /*!< SYNCOUT Mask */
#define SYSCON_SYNCOUTCR_KEY_S           (16UL)            /*!< Key bit */
#define SYSCON_SYNCOUTCR_KEY_M           (0xFFFF0000UL)    /*!< Key Mask */

/**
  * @}
  */

/** @defgroup SYSCON_SOCAOUT SYSCON SOCAOUT Control Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON SOCAOUT control register definition.
  */
#define SYSCON_SOCAOUTCR_EPWM1SOCAEN     (0x1UL)           /*!< EPWM1SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM2SOCAEN     (0x2UL)           /*!< EPWM2SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM3SOCAEN     (0x4UL)           /*!< EPWM3SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM4SOCAEN     (0x8UL)           /*!< EPWM4SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM5SOCAEN     (0x10UL)          /*!< EPWM5SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM6SOCAEN     (0x20UL)          /*!< EPWM6SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM7SOCAEN     (0x40UL)          /*!< EPWM7SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM8SOCAEN     (0x80UL)          /*!< EPWM8SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM9SOCAEN     (0x100UL)         /*!< EPWM9SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM10SOCAEN    (0x200UL)         /*!< EPWM10SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM11SOCAEN    (0x400UL)         /*!< EPWM11SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM12SOCAEN    (0x800UL)         /*!< EPWM12SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM13SOCAEN    (0x1000UL)        /*!< EPWM13SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM14SOCAEN    (0x2000UL)        /*!< EPWM14SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM15SOCAEN    (0x4000UL)        /*!< EPWM15SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM16SOCAEN    (0x8000UL)        /*!< EPWM16SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM17SOCAEN    (0x10000UL)       /*!< EPWM17SOCAEN */
#define SYSCON_SOCAOUTCR_EPWM18SOCAEN    (0x20000UL)       /*!< EPWM18SOCAEN */
#define SYSCON_SOCAOUTCR_ADCSOCAOE_S     (20UL)            /*!< ADCSOCAOE_S */
#define SYSCON_SOCAOUTCR_ADCSOCAOE_M     (0x100000UL)      /*!< ADCSOCAOE Mask */
#define SYSCON_SOCAOUTCR_SOCAOUTST       (0x400000UL)      /*!< SOCAOUTST */
#define SYSCON_SOCAOUTCR_SOCAOUTCYC_S    (24UL)            /*!< SOCAOUTCYC_S */
#define SYSCON_SOCAOUTCR_SOCAOUTCYC_M    (0x1F000000UL)    /*!< SOCAOUTCYC Mask */

/**
  * @}
  */
  
/** @defgroup SYSCON_SOCAOUT SYSCON SOCBOUT Control Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON SOCBOUT control register definition.
  */
#define SYSCON_SOCBOUTCR_EPWM1SOCBEN     (0x1UL)           /*!< EPWM1SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM2SOCBEN     (0x2UL)           /*!< EPWM2SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM3SOCBEN     (0x4UL)           /*!< EPWM3SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM4SOCBEN     (0x8UL)           /*!< EPWM4SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM5SOCBEN     (0x10UL)          /*!< EPWM5SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM6SOCBEN     (0x20UL)          /*!< EPWM6SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM7SOCBEN     (0x40UL)          /*!< EPWM7SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM8SOCBEN     (0x80UL)          /*!< EPWM8SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM9SOCBEN     (0x100UL)         /*!< EPWM9SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM10SOCBEN    (0x200UL)         /*!< EPWM10SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM11SOCBEN    (0x400UL)         /*!< EPWM11SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM12SOCBEN    (0x800UL)         /*!< EPWM12SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM13SOCBEN    (0x1000UL)        /*!< EPWM13SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM14SOCBEN    (0x2000UL)        /*!< EPWM14SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM15SOCBEN    (0x4000UL)        /*!< EPWM15SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM16SOCBEN    (0x8000UL)        /*!< EPWM16SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM17SOCBEN    (0x10000UL)       /*!< EPWM17SOCBEN */
#define SYSCON_SOCBOUTCR_EPWM18SOCBEN    (0x20000UL)       /*!< EPWM18SOCBEN */
#define SYSCON_SOCBOUTCR_ADCSOCBOE_S     (20UL)            /*!< ADCSOCBOE_S */
#define SYSCON_SOCBOUTCR_ADCSOCBOE_M     (0x100000UL)      /*!< ADCSOCBOE Mask */
#define SYSCON_SOCBOUTCR_SOCBOUTST       (0x400000UL)      /*!< SOCBOUTST */
#define SYSCON_SOCBOUTCR_SOCBOUTCYC_S    (24UL)            /*!< SOCBOUTCYC_S */
#define SYSCON_SOCBOUTCR_SOCBOUTCYC_M    (0x1F000000UL)    /*!< SOCBOUTCYC Mask */

/**
  * @}
  */

/** @defgroup SYSCON_TIMBREAKCR SYSCON TIM Brake Control Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON TIM brake control register definition.
  */
#define SYSCON_TIMBREAKCR_TIM1BRKOUTCFG           (0x1UL)           /*!< TIM1BRKOUTCFG */
#define SYSCON_TIMBREAKCR_TIM1DSLPBRKEN           (0x2UL)           /*!< TIM1DSLPBRKEN */
#define SYSCON_TIMBREAKCR_TIM1CLKFAILBRKEN        (0x4UL)           /*!< TIM1CLKFAILBRKEN */
#define SYSCON_TIMBREAKCR_TIM2BRKOUTCFG           (0x10UL)          /*!< TIM2BRKOUTCFG */
#define SYSCON_TIMBREAKCR_TIM2DSLPBRKEN           (0x20UL)          /*!< TIM2DSLPBRKEN */
#define SYSCON_TIMBREAKCR_TIM2CLKFAILBRKEN        (0x40UL)          /*!< TIM2CLKFAILBRKEN */
#define SYSCON_TIMBREAKCR_TIM1HXTLSTOPBRKEN       (0x100UL)         /*!< TIM1HXTLSTOPBRKEN */
#define SYSCON_TIMBREAKCR_TIM1MIRCPU2STOPBRKEN    (0x200UL)         /*!< TIM1MIRCPU2STOPBRKEN */
#define SYSCON_TIMBREAKCR_TIM2HXTLSTOPBRKEN       (0x1000UL)        /*!< TIM2HXTLSTOPBRKEN */
#define SYSCON_TIMBREAKCR_TIM2MIRCPU2STOPBRKEN    (0x2000UL)        /*!< TIM2MIRCPU2STOPBRKEN */
#define SYSCON_TIMBREAKCR_KEY_S                   (16UL)            /*!< Key Bit */
#define SYSCON_TIMBREAKCR_KEY_M                   (0xFFFF0000UL)    /*!< Key Mask */

/**
  * @}
  */

/** @defgroup SYSCON_CANSWRCR SYSCON CAN Software Reset Control Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON CAN software reset control register definition.
  */
#define SYSCON_CANSWRCR_CAN1SWR      (0x1UL)           /*!< CAN1 software reset bit */
#define SYSCON_CANSWRCR_CANFD1SWR    (0x2UL)           /*!< CANFD1 software reset bit */
#define SYSCON_CANSWRCR_CANFD2SWR    (0x4UL)           /*!< CANFD2 software reset bit */
#define SYSCON_CANSWRCR_KEY_S        (16UL)            /*!< Key Bit */
#define SYSCON_CANSWRCR_KEY_M        (0xFFFF0000UL)    /*!< Key Mask */

/**
  * @}
  */

/** @defgroup SYSCON_NMICFG SYSCON NMI Configuration Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON NMI configuration register definition.
  */
#define SYSCON_NMICFG_NMIEN    (0x1UL)           /*!< NMI enable bit */
#define SYSCON_NMICFG_KEY_S    (16UL)            /*!< Key Bit */
#define SYSCON_NMICFG_KEY_M    (0xFFFF0000UL)    /*!< Key Mask */

/**
  * @}
  */

/** @defgroup SYSCON_NMIFLG SYSCON NMI Flag Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON NMI flag register definition.
  */
#define SYSCON_NMIFLG_NMIINT                 (0x1UL)          /*!< NMI interrupt flag bit */
#define SYSCON_NMIFLG_CLOCKFAIL              (0x2UL)          /*!< CLOCK FAIL flag */
#define SYSCON_NMIFLG_Flash_ECCERR           (0x4UL)          /*!< Flash_ECCERR flag */
#define SYSCON_NMIFLG_SRAM1_PARERR           (0x8UL)          /*!< SRAM1_ECCERR flag */
#define SYSCON_NMIFLG_SRAM2_ECCERR           (0x10UL)         /*!< SRAM2_ECCERR flag */
#define SYSCON_NMIFLG_DTCM_ECCERR            (0x20UL)         /*!< DTCM _ECCERR flag */
#define SYSCON_NMIFLG_ITCM_ECCERR            (0x40UL)         /*!< ITCM_ECCERR flag */
#define SYSCON_NMIFLG_SMPU_ERR               (0x200UL)        /*!< SMPU_ERR flag */
#define SYSCON_NMIFLG_LVD_NMI                (0x400UL)        /*!< LVD_NMI flag */
#define SYSCON_NMIFLG_CAN1NCE                (0x1000UL)       /*!< CAN1 NCE flag */
#define SYSCON_NMIFLG_CAN2NCE                (0x2000UL)       /*!< CAN2 NCE flag */
#define SYSCON_NMIFLG_CAN3NCE                (0x2000UL)       /*!< CAN3 NCE flag */
#define SYSCON_NMIFLG_SW_ERR                 (0x8000UL)       /*!< SW_ERR flag */
#define SYSCON_NMIFLG_CLB1_NMI               (0x10000UL)      /*!< CLB1_NMI flag */
#define SYSCON_NMIFLG_CLB2_NMI               (0x20000UL)      /*!< CLB2_NMI flag */
#define SYSCON_NMIFLG_CLB3_NMI               (0x40000UL)      /*!< CLB3_NMI flag */
#define SYSCON_NMIFLG_CLB4_NMI               (0x80000UL)      /*!< CLB4_NMI flag */
#define SYSCON_NMIFLG_CLB5_NMI               (0x100000UL)     /*!< CLB5_NMI flag */
#define SYSCON_NMIFLG_CLB6_NMI               (0x200000UL)     /*!< CLB6_NMI flag */
#define SYSCON_NMIFLG_CPU2_WWDGRST           (0x1000000UL)    /*!< CPU2_WWDGRST flag */
#define SYSCON_NMIFLG_CLB1_CPU2_IWDGRST      (0x2000000UL)    /*!< CLB1_CPU2_IWDGRST flag */
#define SYSCON_NMIFLG_CLB1_CPU2_NMIWDTRST    (0x4000000UL)    /*!< CLB1_CPU2_NMIWDTRST flag */
#define SYSCON_NMIFLG_CLB1_CPU2_LOCKUPRST    (0x8000000UL)    /*!< CLB1_CPU2_LOCKUPRST flag */


/**
  * @}
  */

/** @defgroup SYSCON_NMIFLGCLR SYSCON NMI Flag Clear Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON NMI flag clear register definition.
  */
#define SYSCON_NMIFLGCLR_NMIINT            (0x1UL)          /*!< nmi interrupt flag clear bit */
#define SYSCON_NMIFLGCLR_CLOCKFAIL         (0x2UL)          /*!< CLOCK FAIL flag clear bit */
#define SYSCON_NMIFLGCLR_Flash_ECCERR      (0x4UL)          /*!< Flash_ECCERR flag clear bit */
#define SYSCON_NMIFLGCLR_SRAM1_ECCERR      (0x8UL)          /*!< SRAM1_ECCERR flag clear bit */
#define SYSCON_NMIFLGCLR_SRAM2_ECCERR      (0x10UL)         /*!< SRAM2_ECCERR flag clear bit */
#define SYSCON_NMIFLGCLR_DTCM_ECCERR       (0x20UL)         /*!< DTCM_ECCERR flag clear bit */
#define SYSCON_NMIFLGCLR_ITCM_ECCERR       (0x40UL)         /*!< ITCM_ECCERR flag clear bit */
#define SYSCON_NMIFLGCLR_SMPU_ERR          (0x200UL)        /*!< SMPU_ERR flag clear bit */
#define SYSCON_NMIFLGCLR_LVD_NMI           (0x400UL)        /*!< LVD_NMI flag clear bit */
#define SYSCON_NMIFLGCLR_CAN1NCE           (0x1000UL)       /*!< CAN1NCE flag clear bit */
#define SYSCON_NMIFLGCLR_CAN2NCE           (0x2000UL)       /*!< CAN2NCE flag clear bit */
#define SYSCON_NMIFLGCLR_CAN3NCE           (0x4000UL)       /*!< CAN3NCE flag clear bit */
#define SYSCON_NMIFLGCLR_SW_ERR            (0x8000UL)       /*!< SW_ERR flag clear bit */
#define SYSCON_NMIFLGCLR_CLB1_NMI          (0x10000UL)      /*!< CLB1_NMI flag clear bit */
#define SYSCON_NMIFLGCLR_CLB2_NMI          (0x20000UL)      /*!< CLB2_NMI flag clear bit */
#define SYSCON_NMIFLGCLR_CLB3_NMI          (0x40000UL)      /*!< CLB3_NMI flag clear bit */
#define SYSCON_NMIFLGCLR_CLB4_NMI          (0x80000UL)      /*!< CLB4_NMI flag clear bit */
#define SYSCON_NMIFLGCLR_CLB5_NMI          (0x100000UL)     /*!< CLB5_NMI flag clear bit */
#define SYSCON_NMIFLGCLR_CLB6_NMI          (0x200000UL)     /*!< CLB6_NMI flag clear bit */
#define SYSCON_NMIFLGCLR_CPU2_WWDGRST      (0x1000000UL)    /*!< CPU2_WWDGRST flag clear bit */
#define SYSCON_NMIFLGCLR_CPU2_IWDGRST      (0x2000000UL)    /*!< CPU2_IWDGRST flag clear bit */
#define SYSCON_NMIFLGCLR_CPU2_NMIWDTRST    (0x4000000UL)    /*!< CPU2_NMIWDTRST flag clear bit */
#define SYSCON_NMIFLGCLR_CPU2_LOCKUPRST    (0x8000000UL)    /*!< CPU2_LOCKUPRST flag clear bit */

/**
  * @}
  */

/** @defgroup SYSCON_NMIFLGFRC SYSCON NMI Flag Force Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON NMI flag force register definition.
  */
#define SYSCON_NMIFLGFRC_CLOCKFAIL         (0x2UL)          /*!< CLOCK FAIL flag force bit */
#define SYSCON_NMIFLGFRC_Flash_ECCERR      (0x4UL)          /*!< Flash_ECCERR flag force bit */
#define SYSCON_NMIFLGFRC_SRAM1_PARERR      (0x8UL)          /*!< SRAM1_PARERR flag force bit */
#define SYSCON_NMIFLGFRC_SRAM2_ECCERR      (0x10UL)         /*!< SRAM2_ECCERR flag force bit */
#define SYSCON_NMIFLGFRC_DTCM_ECCERR       (0x20UL)         /*!< DTCM_ECCERR flag force bit */
#define SYSCON_NMIFLGFRC_ITCM_ECCERR       (0x40UL)         /*!< ITCM_ECCERR flag force bit */
#define SYSCON_NMIFLGFRC_SMPU_ERR          (0x200UL)        /*!< SMPU_ERR flag force bit */
#define SYSCON_NMIFLGFRC_LVD_NMI           (0x400UL)        /*!< LVD_NMI flag force bit */
#define SYSCON_NMIFLGFRC_CAN1NCE           (0x1000UL)       /*!< CAN1NCE flag force bit */
#define SYSCON_NMIFLGFRC_CAN2NCE           (0x2000UL)       /*!< CAN2NCE flag force bit */
#define SYSCON_NMIFLGFRC_CAN3NCE           (0x4000UL)       /*!< CAN3NCE flag force bit */
#define SYSCON_NMIFLGFRC_SW_ERR            (0x8000UL)       /*!< SW_ERR flag force bit */
#define SYSCON_NMIFLGFRC_CLB1_NMI          (0x10000UL)      /*!< CLB1_NMI flag force bit */
#define SYSCON_NMIFLGFRC_CLB2_NMI          (0x20000UL)      /*!< CLB2_NMI flag force bit */
#define SYSCON_NMIFLGFRC_CLB3_NMI          (0x40000UL)      /*!< CLB3_NMI flag force bit */
#define SYSCON_NMIFLGFRC_CLB4_NMI          (0x80000UL)      /*!< CLB4_NMI flag force bit */
#define SYSCON_NMIFLGFRC_CLB5_NMI          (0x100000UL)     /*!< CLB5_NMI flag force bit */
#define SYSCON_NMIFLGFRC_CLB6_NMI          (0x200000UL)     /*!< CLB6_NMI flag force bit */
#define SYSCON_NMIFLGFRC_CPU2_WWDGRST      (0x1000000UL)    /*!< CPU2_WWDGRST flag force bit */
#define SYSCON_NMIFLGFRC_CPU2_IWDGRST      (0x2000000UL)    /*!< CPU2_IWDGRST flag force bit */
#define SYSCON_NMIFLGFRC_CPU2_NMIWDTRST    (0x4000000UL)    /*!< CPU2_NMIWDTRST flag force bit */
#define SYSCON_NMIFLGFRC_CPU2_LOCKUPRST    (0x8000000UL)    /*!< CPU2_LOCKUPRST flag force bit */

/**
  * @}
  */

/** @defgroup SYSCON_NMIWDGCNT SYSCON NMIWDG Counter Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON NMI watchdog counter register definition.
  */
#define SYSCON_NMIWDGCNT_NMIWDGCNT_S    (0UL)         /*!< NMI Watchdog Counter bit */
#define SYSCON_NMIWDGCNT_NMIWDGCNT_M    (0xFFFFUL)    /*!< NMI Watchdog Counter mask bit */

/**
  * @}
  */

/** @defgroup SYSCON_NMIWDGPRD SYSCON NMIWDG Period Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON NMI watchdog period register definition.
  */
#define SYSCON_NMIWDGPRD_NMIWDGPRD_S    (0UL)             /*!< NMI Watchdog Period bit */
#define SYSCON_NMIWDGPRD_NMIWDGPRD_M    (0xFFFFUL)        /*!< NMI Watchdog Period mask bit */
#define SYSCON_NMIWDGPRD_KEY_S          (16UL)            /*!< Key Bit */
#define SYSCON_NMIWDGPRD_KEY_M          (0xFFFF0000UL)    /*!< Key Mask */

/**
  * @}
  */

/** @defgroup SYSCON_NMISHDFLG SYSCON NMI Shadow Flag Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON NMI shadow flag register definition.
  */
#define SYSCON_NMISHDFLG_CLOCKFAIL         (0x2UL)          /*!< CLOCKFAIL shadow NMI flag */
#define SYSCON_NMISHDFLG_Flash_ECCERR      (0x4UL)          /*!< Flash_ECCERR shadow NMI flag */
#define SYSCON_NMISHDFLG_SRAM1_ECCERR      (0x8UL)          /*!< SRAM1_PARERR shadow NMI flag */
#define SYSCON_NMISHDFLG_SRAM2_ECCERR      (0x10UL)         /*!< SRAM2_ECCERR shadow NMI flag */
#define SYSCON_NMISHDFLG_DTCM_ECCERR       (0x20UL)         /*!< DTCM_ECCERR shadow NMI flag */
#define SYSCON_NMISHDFLG_ITCM_ECCERR       (0x40UL)         /*!< ITCM_ECCERR shadow NMI flag */
#define SYSCON_NMISHDFLG_SMPU_ERR          (0x200UL)        /*!< SMPU_ERR shadow NMI flag */
#define SYSCON_NMISHDFLG_LVD_NMI           (0x400UL)        /*!< LVD_NMI shadow NMI flag */
#define SYSCON_NMISHDFLG_CAN1NCE           (0x1000UL)       /*!< CAN1NCE shadow NMI flag */
#define SYSCON_NMISHDFLG_CAN2NCE           (0x2000UL)       /*!< CAN2NCE shadow NMI flag */
#define SYSCON_NMISHDFLG_CAN3NCE           (0x4000UL)       /*!< CAN3NCE shadow NMI flag */
#define SYSCON_NMISHDFLG_SW_ERR            (0x8000UL)       /*!< SW_ERR shadow NMI flag */
#define SYSCON_NMISHDFLG_CLB1_NMI          (0x10000UL)      /*!< CLB1_NMI shadow NMI flag */
#define SYSCON_NMISHDFLG_CLB2_NMI          (0x20000UL)      /*!< CLB2_NMI shadow NMI flag */
#define SYSCON_NMISHDFLG_CLB3_NMI          (0x40000UL)      /*!< CLB3_NMI shadow NMI flag */
#define SYSCON_NMISHDFLG_CLB4_NMI          (0x80000UL)      /*!< CLB4_NMI shadow NMI flag */
#define SYSCON_NMISHDFLG_CLB5_NMI          (0x100000UL)     /*!< CLB5_NMI shadow NMI flag */
#define SYSCON_NMISHDFLG_CLB6_NMI          (0x200000UL)     /*!< CLB6_NMI shadow NMI flag */
#define SYSCON_NMISHDFLG_CPU2_WWDGRST      (0x1000000UL)    /*!< CPU2_WWDGRST shadow NMI flag */
#define SYSCON_NMISHDFLG_CPU2_IWDGRST      (0x2000000UL)    /*!< CPU2_IWDGRST shadow NMI flag */
#define SYSCON_NMISHDFLG_CPU2_NMIWDTRST    (0x4000000UL)    /*!< CPU2_NMIWDTRST shadow NMI flag */
#define SYSCON_NMISHDFLG_CPU2_LOCKUPRST    (0x8000000UL)    /*!< CPU2_LOCKUPRST shadow NMI flag */

/**
  * @}
  */

/** @defgroup SYSCON_SYSEALLOW1 SYSCON System Eallow Register 1
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON system eallow 1 register definition.
  */
#define SYSCON_SYSEALLOW1_EPWM1EALLOW     (0x1UL)           /*!< EPWM1 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM2EALLOW     (0x2UL)           /*!< EPWM2 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM3EALLOW     (0x4UL)           /*!< EPWM3 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM4EALLOW     (0x8UL)           /*!< EPWM4 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM5EALLOW     (0x10UL)          /*!< EPWM5 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM6EALLOW     (0x20UL)          /*!< EPWM6 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM7EALLOW     (0x40UL)          /*!< EPWM7 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM8EALLOW     (0x80UL)          /*!< EPWM8 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM9EALLOW     (0x1UL)           /*!< EPWM9 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM10EALLOW    (0x2UL)           /*!< EPWM10 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM11EALLOW    (0x4UL)           /*!< EPWM11 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM12EALLOW    (0x8UL)           /*!< EPWM12 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM13EALLOW    (0x10UL)          /*!< EPWM13 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM14EALLOW    (0x20UL)          /*!< EPWM14 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM15EALLOW    (0x40UL)          /*!< EPWM15 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM16EALLOW    (0x80UL)          /*!< EPWM16 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM17EALLOW    (0x40UL)          /*!< EPWM17 EALLOW bit */
#define SYSCON_SYSEALLOW1_EPWM18EALLOW    (0x80UL)          /*!< EPWM18 EALLOW bit */
#define SYSCON_SYSEALLOW1_ECAP1EALLOW     (0x1000000UL)     /*!< ECAP1 EALLOW bit */
#define SYSCON_SYSEALLOW1_ECAP2EALLOW     (0x2000000UL)     /*!< ECAP2 EALLOW bit */
#define SYSCON_SYSEALLOW1_ECAP3EALLOW     (0x4000000UL)     /*!< ECAP3 EALLOW bit */
#define SYSCON_SYSEALLOW1_ECAP4EALLOW     (0x8000000UL)     /*!< ECAP4 EALLOW bit */
#define SYSCON_SYSEALLOW1_ECAP5EALLOW     (0x10000000UL)    /*!< ECAP5 EALLOW bit */
#define SYSCON_SYSEALLOW1_ECAP6EALLOW     (0x20000000UL)    /*!< ECAP6 EALLOW bit */
#define SYSCON_SYSEALLOW1_ECAP7EALLOW     (0x40000000UL)    /*!< ECAP7 EALLOW bit */

/**
  * @}
  */

/** @defgroup SYSCON_SYSEALLOW2 SYSCON System Eallow Register 2
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON system eallow 2 register definition.
  */
#define SYSCON_SYSEALLOW2_ADCPU1EALLOW     (0x1UL)           /*!< ADCPU1 EALLOW bit */
#define SYSCON_SYSEALLOW2_ADCPU2EALLOW     (0x2UL)           /*!< ADCPU2 EALLOW bit */
#define SYSCON_SYSEALLOW2_ADC3EALLOW       (0x4UL)           /*!< ADC3 EALLOW bit */
#define SYSCON_SYSEALLOW2_ADC4EALLOW       (0x8UL)           /*!< ADC4 EALLOW bit */
#define SYSCON_SYSEALLOW2_DACPU1EALLOW     (0x10UL)          /*!< DACPU1 EALLOW bit */
#define SYSCON_SYSEALLOW2_DACPU2EALLOW     (0x20UL)          /*!< DACPU2 EALLOW bit */
#define SYSCON_SYSEALLOW2_SDFM1EALLOW      (0x100UL)         /*!< SDFM1 EALLOW bit */
#define SYSCON_SYSEALLOW2_SDFM2EALLOW      (0x200UL)         /*!< SDFM2 EALLOW bit */
#define SYSCON_SYSEALLOW2_SDFM3EALLOW      (0x400UL)         /*!< SDFM3 EALLOW bit */
#define SYSCON_SYSEALLOW2_SDFM4EALLOW      (0x800UL)         /*!< SDFM4 EALLOW bit */
#define SYSCON_SYSEALLOW2_ANASSEALLOW      (0x1000UL)        /*!< ANASSEALLOW EALLOW bit */
#define SYSCON_SYSEALLOW2_XBAREALLOW       (0x8000UL)        /*!< XBAREALLOW EALLOW bit */
#define SYSCON_SYSEALLOW2_CMPSS1EALLOW     (0x100UL)         /*!< CMPSS1 EALLOW bit */
#define SYSCON_SYSEALLOW2_CMPSS2EALLOW     (0x200UL)         /*!< CMPSS2 EALLOW bit */
#define SYSCON_SYSEALLOW2_CMPSS3EALLOW     (0x400UL)         /*!< CMPSS3 EALLOW bit */
#define SYSCON_SYSEALLOW2_CMPSS4EALLOW     (0x800UL)         /*!< CMPSS4 EALLOW bit */
#define SYSCON_SYSEALLOW2_CMPSS5EALLOW     (0x1000UL)        /*!< CMPSS5 EALLOW bit */
#define SYSCON_SYSEALLOW2_CMPSS6EALLOW     (0x2000UL)        /*!< CMPSS6 EALLOW bit */
#define SYSCON_SYSEALLOW2_CMPSS7EALLOW     (0x4000UL)        /*!< CMPSS7 EALLOW bit */
#define SYSCON_SYSEALLOW2_CMPSS8EALLOW     (0x8000UL)        /*!< CMPSS8 EALLOW bit */
#define SYSCON_SYSEALLOW2_CMPSS9EALLOW     (0x8000UL)        /*!< CMPSS9 EALLOW bit */
#define SYSCON_SYSEALLOW2_CMPSS10EALLOW    (0x10000UL)       /*!< CMPSS10 EALLOW bit */
#define SYSCON_SYSEALLOW2_CMPSS11EALLOW    (0x20000UL)       /*!< CMPSS11 EALLOW bit */
#define SYSCON_SYSEALLOW2_UPPEALLOW        (0x10000000UL)    /*!< UPPEALLOW EALLOW bit */
#define SYSCON_SYSEALLOW2_FMUEALLOW        (0x40000000UL)    /*!< FMUEALLOW bit */

/**
  * @}
  */

/** @defgroup SYSCON_SYSEALLOW3 SYSCON System Eallow Register 3
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON system eallow 3 register definition.
  */
#define SYSCON_SYSEALLOW3_GPIOAEALLOW   (0x1UL)      /*!< GPIOA EALLOW bit */
#define SYSCON_SYSEALLOW3_GPIOBEALLOW   (0x2UL)      /*!< GPIOB EALLOW bit */
#define SYSCON_SYSEALLOW3_GPIOCEALLOW   (0x4UL)      /*!< GPIOC EALLOW bit */
#define SYSCON_SYSEALLOW3_GPIODEALLOW   (0x8UL)      /*!< GPIOD EALLOW bit */
#define SYSCON_SYSEALLOW3_GPIOEEALLOW   (0x10UL)     /*!< GPIOE EALLOW bit */
#define SYSCON_SYSEALLOW3_GPIOFEALLOW   (0x20UL)     /*!< GPIOF EALLOW bit */
#define SYSCON_SYSEALLOW3_GPIOGEALLOW   (0x40UL)     /*!< GPIOG EALLOW bit */
#define SYSCON_SYSEALLOW3_GPIOHEALLOW   (0x80UL)     /*!< GPIOH EALLOW bit */
#define SYSCON_SYSEALLOW3_CLB1EALLOW    (0x10UL)     /*!< CLB1 EALLOW bit */
#define SYSCON_SYSEALLOW3_CLB2EALLOW    (0x20UL)     /*!< CLB2 EALLOW bit */
#define SYSCON_SYSEALLOW3_CLB3EALLOW    (0x40UL)     /*!< CLB3 EALLOW bit */
#define SYSCON_SYSEALLOW3_CLB4EALLOW    (0x100UL)    /*!< CLB4 EALLOW bit */
#define SYSCON_SYSEALLOW3_CLB5EALLOW    (0x200UL)    /*!< CLB5 EALLOW bit */
#define SYSCON_SYSEALLOW3_CLB6EALLOW    (0x400UL)    /*!< CLB6 EALLOW bit */

/**
  * @}
  */

/** @defgroup SYSCON_CPU2RESCTL SYSCON CPU2 Reset Control Register
  * @{
  * @brief  Macro definitions about the bit fields in the SYSCON system eallow 3 register definition.
  */

#define SYSCON_CPU2RESCTL_CPU2RESCTL_RST    (0x1UL)       /*!< CPU2 RESET CONTROL bit */
#define SYSCON_CPU2RESCTL_KEY_S             (16UL)        /*!< Key Bit */
#define SYSCON_CPU2RESCTL_KEY_M             (0xFFFFUL)    /*!< Key Mask */

/**
  * @}
  */

/** @defgroup SYSCON_UNLOCK SYSCON UnLock Register
  * @{
  * @brief  Macro definitions about writing register UNLOCK
  */
#define SYSCON_LOCK      SYSCON->UNLOCK.WORDVAL = 0x55AA6698; __DSB()
#define SYSCON_UNLOCK    SYSCON->UNLOCK.WORDVAL = 0x55AA6699; __DSB()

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
  * \brief  Cortex-M7 LookUp enable bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setCfgR0 (SYSCON_TypeDef *syscon, bool en)
{
    WRITE_REG(syscon->CFGR0.WORDVAL, SYSCON_DEFAULT_KEY | (uint32_t)en);
}

/**
  * \brief  Set SPI SSN Select .
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  ssn1      SSN1 sel
  *                    This parameter can be any value of @ref SYSCON_SPI1SSNSEL.
  * \param  ssn2      SSN2 sel
  *                    This parameter can be any value of @ref SYSCON_SPI2SSNSEL.
  * \param  ssn3      SSN3 sel
  *                    This parameter can be any value of @ref SYSCON_SPI3SSNSEL.
  * \param  ssn4      SSN4 sel
  *                    This parameter can be any value of @ref SYSCON_SPI4SSNSEL.
  */
static inline void SYSCON_setSpiSsnCr (SYSCON_TypeDef *syscon, \
                                       SYSCON_Spi1ssnSel ssn1, \
                                       SYSCON_Spi2ssnSel ssn2, \
                                       SYSCON_Spi3ssnSel ssn3, \
                                       SYSCON_Spi4ssnSel ssn4)
{
    WRITE_REG(syscon->SPISSNCR.WORDVAL, SYSCON_DEFAULT_KEY | \
              (uint32_t)(ssn4 << SYSCON_SPISSNCR_SPI4SSN_SEL_S) | \
              (uint32_t)(ssn3 << SYSCON_SPISSNCR_SPI3SSN_SEL_S) | \
              (uint32_t)(ssn2 << SYSCON_SPISSNCR_SPI2SSN_SEL_S) | \
              (uint32_t)(ssn1 << SYSCON_SPISSNCR_SPI1SSN_SEL_S));
              
}

/**
  * \brief  Set the EXTI pin select.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  sel       Exti sel.
  *                    This parameter can be any value of @ref SYSCON_EXTISEL.
  * \param  pinsel    Exti pin sel.
  *                    This parameter can be any value of @ref SYSCON_EXTIPINSEL.
  */
static inline void SYSCON_setExtiSel (SYSCON_TypeDef *syscon, SYSCON_ExtiSel sel, SYSCON_ExtiPinSel pinSel)
{
    volatile uint32_t *pExtiCr = (volatile uint32_t *)(&(syscon->EXTICR1) + (sel >> 3));
    uint32_t shift = (sel & 0x7UL) << 2;

    MODIFY_REG(*pExtiCr, SYSCON_EXTICR1_EXTI0SEL_M << shift, pinSel << shift);
}

/**
  * \brief  Set the EPWM clock fail brake.
  * \param  syscon            The base address of the SYSCON module.
  *                            - SYSCON: SYSCON base address index
  * \param  clockFailBrken    CLKFAIL(CLK_TRIM)  EPWM clock fail brake control bit.
  *                            - 0: clock fail brake disabled.
  *                            - 1: clock fail brake enabled.
  * \param  hxtlStopBrken     HXTL STOP EPWM clock fail brake control bit.
  *                            - 0: clock fail brake disabled.
  *                            - 1: clock fail brake enabled.
  * \param mirc2StopBrken     MIRC2 STOP EPWM clock fail brake control bit.
  *                            - 0: clock fail brake disabled.
  *                            - 1: clock fail brake enabled.
  */
static inline void SYSCON_setEpwmBrkCr (SYSCON_TypeDef *syscon, \
                                        uint8_t clockFailBrken, \
                                        uint8_t hxtlStopBrken, \
                                        uint8_t mirc2StopBrken)
{
    WRITE_REG(syscon->EPWMBRKCR.WORDVAL, SYSCON_DEFAULT_KEY | \
              (clockFailBrken << SYSCON_EPWMBRKCR_CLKFAILBRKEN_S) | \
              (hxtlStopBrken << SYSCON_EPWMBRKCR_HXTLSTOPBRKEN_S) | \
              (mirc2StopBrken << SYSCON_EPWMBRKCR_MIRC2STOPBRKEN_S));
}

/**
  * \brief  Set the SYNCOUT Control.
  * \param  syscon        The base address of the SYSCON module.
  *                        - SYSCON: SYSCON base address index
  * \param  synCoutCyc    The SYNCOUT extension PCLK CYCLE count.
  *                        - uint8_t: 0x00 - 0x07
  * \param  synCoutOe     SYNCOUT output enabled.
  *                        - 0: SYNCOUT output disabled.
  *                        - 1: SYNCOUT output enabled.
  * \param  sel           SYNCOUT selection bit.
  *                        This parameter can be any value of @ref SYSCON_SYNCOUTCRSEL.
  */
static inline void SYSCON_setSynCoutSel (SYSCON_TypeDef *syscon, \
                                         uint8_t synCoutCyc, \
                                         uint8_t synCoutOe, \
                                         SYSCON_SyncoutCrSel synCoutSel)
{
    WRITE_REG(syscon->SYNCOUTCR.WORDVAL, SYSCON_DEFAULT_KEY | \
              (synCoutCyc << SYSCON_SYNCOUTCR_SYNCOUTCYC_S) | \
              (synCoutOe << SYSCON_SYNCOUTCR_SYNCOUTOE_S) | \
              (synCoutSel << SYSCON_SYNCOUTCR_SYNCOUTSEL_S));
}

/**
  * \brief  Get the SYNCOUT Control.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \return Returns the SYNCOUT widening status bit.
  *                    - bool: 0/1
  */
static inline bool SYSCON_getSynCoutSt (SYSCON_TypeDef *syscon)
{
    return (READ_BIT(syscon->SYNCOUTCR.WORDVAL, SYSCON_SYNCOUTCR_SYNCOUTST) != 0UL);
}

/**
  * \brief  Set the SOCAOUT extension PCLK CYCLE count.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  cyc       CYCLE count.
  *                    - uint8_t: 0x00 - 0x07
  */
static inline void SYSCON_setSocAOutCyc (SYSCON_TypeDef *syscon, uint8_t cyc)
{
    MODIFY_REG(syscon->SOCAOUTCR.WORDVAL, SYSCON_SOCAOUTCR_SOCAOUTCYC_M, ((uint32_t)cyc << SYSCON_SOCAOUTCR_SOCAOUTCYC_S));
}

/**
  * \brief  ADCSOCA output enabled.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setSocAOE (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SOCAOUTCR.WORDVAL, SYSCON_SOCAOUTCR_ADCSOCAOE_M);
    }
    else
    {
        CLEAR_BIT(syscon->SOCAOUTCR.WORDVAL, SYSCON_SOCAOUTCR_ADCSOCAOE_M);
    }
}

/**
  * \brief  Set the EPWMSOCA enable/disable bit about EPWM.
  * \param  syscon     The base address of the SYSCON module.
  *                     - SYSCON: SYSCON base address index
  * \param  epwmNum    Epwm number.
  *                     This parameter can be any value of @ref SYSCON_EPWMSOCAEN.
  * \param  en         Enable or disable.
  *                     - bool: 0/1
  */
static inline void SYSCON_setEpwmSocAEn (SYSCON_TypeDef *syscon, SYSCON_EpwmSocAEn epwmNum, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SOCAOUTCR.WORDVAL, (SYSCON_SOCAOUTCR_EPWM1SOCAEN << epwmNum));
    }
    else
    {
        CLEAR_BIT(syscon->SOCAOUTCR.WORDVAL, (SYSCON_SOCAOUTCR_EPWM1SOCAEN << epwmNum));
    }
}

/**
  * \brief  Get the SOCAOUT widening status bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \return Returns the SOCAOUT widening status bit.
  *                    - 0: not during SOCAOUT widening
  *                    - 1: during SOCAOUT widenin
  */
static inline bool SYSCON_getSocAOutSt (SYSCON_TypeDef *syscon)
{
    return (READ_BIT(syscon->SOCAOUTCR.WORDVAL, SYSCON_SOCAOUTCR_SOCAOUTST) != 0UL);
}

/**
  * \brief  Set the SOCBOUT extension PCLK CYCLE count.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  cyc       CYCLE coun.
  *                    - uint8_t: 0x00 - 0x07
  */
static inline void SYSCON_setSocBOutCyc (SYSCON_TypeDef *syscon, uint8_t cyc)
{
    MODIFY_REG(syscon->SOCBOUTCR.WORDVAL, SYSCON_SOCBOUTCR_SOCBOUTCYC_M, ((uint32_t)cyc << SYSCON_SOCBOUTCR_SOCBOUTCYC_S));
}

/**
  * \brief  ADCSOCB output enabled.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setSocBOE (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SOCBOUTCR.WORDVAL, SYSCON_SOCBOUTCR_ADCSOCBOE_M);
    }
    else
    {
        CLEAR_BIT(syscon->SOCBOUTCR.WORDVAL, SYSCON_SOCBOUTCR_ADCSOCBOE_M);
    }
}

/**
  * \brief  Set the EPWMSOCB enable/disable bit about EPWM.
  * \param  syscon     The base address of the SYSCON module.
  *                     - SYSCON: SYSCON base address index
  * \param  epwmNum    Epwm number.
  *                     This parameter can be any value of @ref SYSCON_EPWMSOCBEN.
  * \param  en         Enable or disable.
  *                     - bool: 0/1
  */
static inline void SYSCON_setEpwmSocBEn (SYSCON_TypeDef *syscon, SYSCON_EpwmSocBEn epwmNum, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SOCBOUTCR.WORDVAL, (SYSCON_SOCBOUTCR_EPWM1SOCBEN << epwmNum));
    }
    else
    {
        CLEAR_BIT(syscon->SOCBOUTCR.WORDVAL, (SYSCON_SOCBOUTCR_EPWM1SOCBEN << epwmNum));
    }
}

/**
  * \brief  Get the SOCBOUT widening status bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \return Returns the SOCBOUT widening status bit.
  *                    - 0: not during SOCBOUT widening
  *                    - 1: during SOCBOUT widenin
  */
static inline bool SYSCON_getSocBOutSt (SYSCON_TypeDef *syscon)
{
    return (READ_BIT(syscon->SOCBOUTCR.WORDVAL, SYSCON_SOCBOUTCR_SOCBOUTST) != 0UL);
}

/**
  * \brief  Enable TIMER BASE Clock Synchronizatin.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        TBCLKSYNC enable bit.
  *                    - 0: TBCLKSYNC disabled
  *                    - 1: TBCLKSYNC enabled
  */
static inline void SYSCON_setTbClkSync (SYSCON_TypeDef *syscon, bool en)
{
    WRITE_REG(syscon->TBCLKSYNCCR.WORDVAL, SYSCON_DEFAULT_KEY | (uint32_t)en);
}

/**
  * \brief  Enable TIM1 Brake.
  * \param  syscon            The base address of the SYSCON module.
  *                            - SYSCON: SYSCON base address index
  * \param  mirc2StopBrken    mirc1 stop brken.
  *                            - bool: 0/1
  * \param  hxtlStopBrken     hxtl stop brken.
  *                            - bool: 0/1
  * \param  clkFailBrke       Enable the TIM1 clock fail break .
  *                            - bool: 0/1
  * \param  dlspBrken         Enable the TIM1 break when in deep sleep.
  *                            - bool: 0/1
  * \param  brkoutCfg         break output cfg.
  *                            - bool: 0/1
  */
static inline void SYSCON_setTim1Brake (SYSCON_TypeDef *syscon, \
                                        bool mircpu2StopBrken, \
                                        bool hxtlStopBrken, \
                                        bool clkFailBrke, \
                                        bool dlspBrken, \
                                        bool brkoutCfg)
{
    uint32_t value = 0UL;

    if (mircpu2StopBrken)
    {
        value |= SYSCON_TIMBREAKCR_TIM1MIRCPU2STOPBRKEN;
    }
    if (hxtlStopBrken)
    {
        value |= SYSCON_TIMBREAKCR_TIM1HXTLSTOPBRKEN;
    }
    if (clkFailBrke)
    {
        value |= SYSCON_TIMBREAKCR_TIM1CLKFAILBRKEN;
    }
    if (dlspBrken)
    {
        value |= SYSCON_TIMBREAKCR_TIM1DSLPBRKEN;
    }
    if (brkoutCfg)
    {
        value |= SYSCON_TIMBREAKCR_TIM1BRKOUTCFG;
    }
    MODIFY_REG(syscon->TIMBREAKCR.WORDVAL, SYSCON_TIMBREAKCR_KEY_M | SYSCON_TIMBREAKCR_TIM1BRKOUTCFG | \
               SYSCON_TIMBREAKCR_TIM1DSLPBRKEN | SYSCON_TIMBREAKCR_TIM1CLKFAILBRKEN | \
               SYSCON_TIMBREAKCR_TIM1HXTLSTOPBRKEN | SYSCON_TIMBREAKCR_TIM1MIRCPU2STOPBRKEN, SYSCON_DEFAULT_KEY | value);

}

/**
  * \brief  Enable TIM2 Brake.
  * \param  syscon            The base address of the SYSCON module.
  *                            - SYSCON: SYSCON base address index
  * \param  mirc2StopBrken    mirc1 stop brken.
  *                            - bool: 0/1
  * \param  hxtlStopBrken     hxtl stop brken.
  *                            - bool: 0/1
  * \param  clkFailBrke       Enable the TIM2 clock fail break .
  *                            - bool: 0/1
  * \param  dlspBrken         Enable the TIM2 break when in deep sleep.
  *                            - bool: 0/1
  * \param  brkoutCfg         break output cfg.
  *                            - bool: 0/1
  */
static inline void SYSCON_setTim2Brake (SYSCON_TypeDef *syscon, \
                                        uint8_t mircpu2StopBrken, \
                                        uint8_t hxtlStopBrken, \
                                        uint8_t clkFailBrke, \
                                        uint8_t dlspBrken, \
                                        uint8_t brkoutCfg)
{
    uint32_t value = 0UL;

    if (mircpu2StopBrken)
    {
        value |= SYSCON_TIMBREAKCR_TIM2MIRCPU2STOPBRKEN;
    }
    if (hxtlStopBrken)
    {
        value |= SYSCON_TIMBREAKCR_TIM2HXTLSTOPBRKEN;
    }
    if (clkFailBrke)
    {
        value |= SYSCON_TIMBREAKCR_TIM2CLKFAILBRKEN;
    }
    if (dlspBrken)
    {
        value |= SYSCON_TIMBREAKCR_TIM2DSLPBRKEN;
    }
    if (brkoutCfg)
    {
        value |= SYSCON_TIMBREAKCR_TIM2BRKOUTCFG;
    }
    MODIFY_REG(syscon->TIMBREAKCR.WORDVAL, SYSCON_TIMBREAKCR_KEY_M | SYSCON_TIMBREAKCR_TIM2BRKOUTCFG | \
               SYSCON_TIMBREAKCR_TIM2DSLPBRKEN | SYSCON_TIMBREAKCR_TIM2CLKFAILBRKEN | \
               SYSCON_TIMBREAKCR_TIM2HXTLSTOPBRKEN | SYSCON_TIMBREAKCR_TIM2MIRCPU2STOPBRKEN, SYSCON_DEFAULT_KEY | value);
}

/**
  * \brief  GPIOA Low Power Mode Wake Up Selecting.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  data      Value to the GPIOLPMSELA.
  *                    - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
static inline void SYSCON_setGpioLpmSelA (SYSCON_TypeDef *syscon, uint32_t data)
{
    WRITE_REG(syscon->GPIOLPMSELA.WORDVAL, data);
}

/**
  * \brief  GPIOB Low Power Mode Wake Up Selecting.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  data      Value to the GPIOLPMSELB.
  *                    - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
static inline void SYSCON_setGpioLpmSelB (SYSCON_TypeDef *syscon, uint32_t data)
{
    WRITE_REG(syscon->GPIOLPMSELB.WORDVAL, data);
}

/**
  * \brief  GPIOC Low Power Mode Wake Up Selecting.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  data      Value to the GPIOLPMSELC.
  *                    - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
static inline void SYSCON_setGpioLpmSelC (SYSCON_TypeDef *syscon, uint32_t data)
{
    WRITE_REG(syscon->GPIOLPMSELC.WORDVAL, data);
}

/**
  * \brief  GPIOD Low Power Mode Wake Up Selecting.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  data      Value to the GPIOLPMSELC.
  *                    - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
static inline void SYSCON_setGpioLpmSelD (SYSCON_TypeDef *syscon, uint32_t data)
{
    WRITE_REG(syscon->GPIOLPMSELD.WORDVAL, data);
}

/**
  * \brief  GPIOE Low Power Mode Wake Up Selecting.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  data      Value to the GPIOLPMSELC.
  *                    - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
static inline void SYSCON_setGpioLpmSelE (SYSCON_TypeDef *syscon, uint32_t data)
{
    WRITE_REG(syscon->GPIOLPMSELE.WORDVAL, data);
}

/**
  * \brief  GPIOF Low Power Mode Wake Up Selecting.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  data      Value to the GPIOLPMSELC.
  *                    - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
static inline void SYSCON_setGpioLpmSelF (SYSCON_TypeDef *syscon, uint32_t data)
{
    WRITE_REG(syscon->GPIOLPMSELF.WORDVAL, data);
}

/**
  * \brief  GPIOG Low Power Mode Wake Up Selecting.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  data      Value to the GPIOLPMSELC.
  *                    - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
static inline void SYSCON_setGpioLpmSelG (SYSCON_TypeDef *syscon, uint32_t data)
{
    WRITE_REG(syscon->GPIOLPMSELG.WORDVAL, data);
}

/**
  * \brief  GPIOH Low Power Mode Wake Up Selecting.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  data      Value to the GPIOLPMSELH.
  *                    - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
static inline void SYSCON_setGpioLpmSelH (SYSCON_TypeDef *syscon, uint32_t data)
{
    WRITE_REG(syscon->GPIOLPMSELH.WORDVAL, data);
}

/**
  * \brief  Set the CAN1 Software Reset.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  reset     CAN1 software reset bit.
  *                    - 0: CAN1 common mode.
  *                    - 1: CAN1 software reset bit.
  */
static inline void SYSCON_resetCan1 (SYSCON_TypeDef *syscon, bool reset)
{
    if (reset)
    {
        MODIFY_REG(syscon->CANSWRCR.WORDVAL, SYSCON_DEFAULT_KEY_MASK | SYSCON_CANSWRCR_CAN1SWR, \
                   SYSCON_DEFAULT_KEY | SYSCON_CANSWRCR_CAN1SWR);
    }
    else
    {
        MODIFY_REG(syscon->CANSWRCR.WORDVAL, SYSCON_DEFAULT_KEY_MASK | SYSCON_CANSWRCR_CAN1SWR, SYSCON_DEFAULT_KEY);
    }
}

/**
  * \brief  Set the CANFD1 Software Reset.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  reset     CANFD software reset bit.
  *                    - 0: CAN2 common mode.
  *                    - 1: CAN2 software reset bit.
  */
static inline void SYSCON_resetCanfd1 (SYSCON_TypeDef *syscon, bool reset)
{
    if (reset)
    {
        MODIFY_REG(syscon->CANSWRCR.WORDVAL, SYSCON_DEFAULT_KEY_MASK | SYSCON_CANSWRCR_CANFD1SWR, \
                   SYSCON_DEFAULT_KEY | SYSCON_CANSWRCR_CANFD1SWR);
    }
    else
    {
        MODIFY_REG(syscon->CANSWRCR.WORDVAL, SYSCON_DEFAULT_KEY_MASK | SYSCON_CANSWRCR_CANFD1SWR, SYSCON_DEFAULT_KEY);
    }
}

/**
  * \brief  Set the CANFD2 Software Reset.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  reset     CANFD software reset bit.
  *                    - 0: CAN3 common mode.
  *                    - 1: CAN3 software reset bit.
  */
static inline void SYSCON_resetCanfd2 (SYSCON_TypeDef *syscon, bool reset)
{
    if (reset)
    {
        MODIFY_REG(syscon->CANSWRCR.WORDVAL, SYSCON_DEFAULT_KEY_MASK | SYSCON_CANSWRCR_CANFD2SWR, \
                   SYSCON_DEFAULT_KEY | SYSCON_CANSWRCR_CANFD2SWR);
    }
    else
    {
        MODIFY_REG(syscon->CANSWRCR.WORDVAL, SYSCON_DEFAULT_KEY_MASK | SYSCON_CANSWRCR_CANFD2SWR, SYSCON_DEFAULT_KEY);
    }
}

/**
  * \brief  Enable the NMI Global interrupt bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_enableNmiGlobalInterrupt (SYSCON_TypeDef *syscon, bool en)
{
    WRITE_REG(syscon->NMICFG.WORDVAL, SYSCON_DEFAULT_KEY | (uint32_t)en);
}

/**
  * \brief  Read the current state of NMI interrupt.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \return Returns Value of NMIFLG register.
  *                    - uint32_t: 0x0 - 0xFFFFFFFF
  */
static inline uint32_t SYSCON_getNmiStatus (SYSCON_TypeDef *syscon)
{
    return(READ_REG(syscon->NMIFLG.WORDVAL));
}

/**
  * \brief  Read the current state of individual NMI interrupts.
  * \param  syscon      The base address of the SYSCON module.
  *                      - SYSCON: SYSCON base address index
  * \param  nmiflags    The bit format of this parameter is same as of the NMIFLG register.
  *                      - SYSCON_NMIFLG_NMIINT
  *                      - SYSCON_NMIFLG_CLOCKFAIL
  *                      - SYSCON_NMIFLG_Flash_ECCERR
  *                      - SYSCON_NMIFLG_SRAM1_ECCERR
  *                      - SYSCON_NMIFLG_SRAM2_ECCERR
  *                      - SYSCON_NMIFLG_DTCM_ECCERR
  *                      - SYSCON_NMIFLG_ITCM_ECCERR
  *                      - SYSCON_NMIFLG_SMPU_ERR
  *                      - SYSCON_NMIFLG_LVD_NMI
  *                      - SYSCON_NMIFLG_CAN1NCE
  *                      - SYSCON_NMIFLG_CANFD1NCE
  *                      - SYSCON_NMIFLG_CANFD2NCE
  *                      - SYSCON_NMIFLG_SW_ERR
  *                      - SYSCON_NMIFLG_CLB1_NMI
  *                      - SYSCON_NMIFLG_CLB2_NMI
  *                      - SYSCON_NMIFLG_CLB3_NMI
  *                      - SYSCON_NMIFLG_CLB4_NMI
  *                      - SYSCON_NMIFLG_CLB5_NMI
  *                      - SYSCON_NMIFLG_CLB6_NMI
  *                      - SYSCON_NMIFLG_CPU2_NMIWDTRST
  *                      - SYSCON_NMIFLG_CPU2_WWDGRST
  *                      - SYSCON_NMIFLG_CPU2_IWDG1RST
  *                      - SYSCON_NMIFLG_CPU2_LOCKUPRST
  *                      - SYSCON_NMIFLG_CPU2_SOFTRST
  * \return Returns the Value of 1 or 0.
  *                      - bool: 0/1
  */
static inline bool SYSCON_isNmiFlagSet (SYSCON_TypeDef *syscon, uint32_t nmiFlags)
{
    return((READ_REG(syscon->NMIFLG.WORDVAL) & nmiFlags) != 0UL);
}

/**
  * \brief  Function to clear individual NMI interrupts.
  * \param  syscon      The base address of the SYSCON module.
  *                      - SYSCON: SYSCON base address index
  * \param  nmiflags    nmiFlags Bit mask of the NMI interrupts that user wants to clear.
  *                      - SYSCON_NMIFLG_NMIINT
  *                      - SYSCON_NMIFLG_CLOCKFAIL
  *                      - SYSCON_NMIFLG_Flash_ECCERR
  *                      - SYSCON_NMIFLG_SRAM1_ECCERR
  *                      - SYSCON_NMIFLG_SRAM2_ECCERR
  *                      - SYSCON_NMIFLG_DTCM_ECCERR
  *                      - SYSCON_NMIFLG_ITCM_ECCERR
  *                      - SYSCON_NMIFLG_SMPU_ERR
  *                      - SYSCON_NMIFLG_LVD_NMI
  *                      - SYSCON_NMIFLG_CANFDNCE
  *                      - SYSCON_NMIFLG_CAN1NCE
  *                      - SYSCON_NMIFLG_CANFD1NCE
  *                      - SYSCON_NMIFLG_CANFD2NCE
  *                      - SYSCON_NMIFLG_SW_ERR
  *                      - SYSCON_NMIFLG_CLB1_NMI
  *                      - SYSCON_NMIFLG_CLB2_NMI
  *                      - SYSCON_NMIFLG_CLB3_NMI
  *                      - SYSCON_NMIFLG_CLB4_NMI
  *                      - SYSCON_NMIFLG_CLB5_NMI
  *                      - SYSCON_NMIFLG_CLB6_NMI
  *                      - SYSCON_NMIFLG_CPU2_NMIWDTRST
  *                      - SYSCON_NMIFLG_CPU2_WWDGRST
  *                      - SYSCON_NMIFLG_CPU2_IWDG1RST
  *                      - SYSCON_NMIFLG_CPU2_LOCKUPRST
  *                      - SYSCON_NMIFLG_CPU2_SOFTRST
  */
static inline void SYSCON_clearNmiStatus (SYSCON_TypeDef *syscon, uint32_t nmiFlags)
{
    WRITE_REG(syscon->NMIFLGCLR.WORDVAL, nmiFlags);
}

/**
  * \brief  Clear all the NMI Flags that are currently set.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  */
static inline void SYSCON_clearAllNmiFlags (SYSCON_TypeDef *syscon)
{
    uint32_t nmiFlags;

    nmiFlags = SYSCON_getNmiStatus(syscon);
    WRITE_REG(syscon->NMIFLGCLR.WORDVAL, nmiFlags);
}

/**
  * \brief  Function to force individual NMI interrupt fail flags.
  * \param  syscon      The base address of the SYSCON module.
  *                      - SYSCON: SYSCON base address index
  * \param  nmiFlags    nmiFlags Bit mask of the NMI interrupts that user wants to force.
  *                      - SYSCON_NMIFLGFRC_CLOCKFAIL
  *                      - SYSCON_NMIFLGFRC_Flash_ECCERR
  *                      - SYSCON_NMIFLGFRC_SRAM1_ECCERR
  *                      - SYSCON_NMIFLGFRC_SRAM2_ECCERR
  *                      - SYSCON_NMIFLGFRC_DTCM_ECCERR
  *                      - SYSCON_NMIFLGFRC_ITCM_ECCERR
  *                      - SYSCON_NMIFLGFRC_SMPU_ERR
  *                      - SYSCON_NMIFLGFRC_LVD_NMI
  *                      - SYSCON_NMIFLGFRC_CANFDNCE
  *                      - SYSCON_NMIFLGFRC_CAN1NCE
  *                      - SYSCON_NMIFLGFRC_CANFD1NCE
  *                      - SYSCON_NMIFLGFRC_CANFD2NCE
  *                      - SYSCON_NMIFLGFRC_SW_ERR
  *                      - SYSCON_NMIFLGFRC_CLB1_NMI
  *                      - SYSCON_NMIFLGFRC_CLB2_NMI
  *                      - SYSCON_NMIFLGFRC_CLB3_NMI
  *                      - SYSCON_NMIFLGFRC_CLB4_NMI
  *                      - SYSCON_NMIFLGFRC_CLB5_NMI
  *                      - SYSCON_NMIFLGFRC_CLB6_NMI
  *                      - SYSCON_NMIFLGFRC_CPU2_NMIWDTRST
  *                      - SYSCON_NMIFLGFRC_CPU2_WWDGRST
  *                      - SYSCON_NMIFLGFRC_CPU2_IWDG1RST
  *                      - SYSCON_NMIFLGFRC_CPU2_LOCKUPRST
  *                      - SYSCON_NMIFLGFRC_CPU2_SOFTRST
  */
static inline void SYSCON_forceNmiFlags (SYSCON_TypeDef *syscon, uint32_t nmiFlags)
{
    WRITE_REG(syscon->NMIFLGFRC.WORDVAL, nmiFlags);
}

/**
  * \brief  Gets the NMI watchdog counter value.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \return Returns the NMI watchdog counter register's current value.
  *                    - uint16_t: 0x00-0xFFFF
  */
static inline uint16_t SYSCON_getNmiWatchdogCounter (SYSCON_TypeDef *syscon)
{
    return((uint16_t)syscon->NMIWDGCNT.WORDVAL);
}

/**
  * \brief  Sets the NMI watchdog period value.
  * \param  syscon      The base address of the SYSCON module.
  *                      - SYSCON: SYSCON base address index
  * \param  wdPeriod    wdPeriod is the 16-bit value at which a reset is generated.
  *                      - uint16_t: 0x00 - 0xFFFF
  */
static inline void SYSCON_setNmiWatchdogPeriod (SYSCON_TypeDef *syscon, uint16_t wdPeriod)
{
    WRITE_REG(syscon->NMIWDGPRD.WORDVAL, SYSCON_DEFAULT_KEY | wdPeriod);
}

/**
  * \brief  Gets the NMI watchdog period value.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \return Returns the NMI watchdog period register's current value.
  *                    - uint16_t: 0x00 - 0xFFFF
  */
static inline uint16_t SYSCON_getNmiWatchdogPeriod (SYSCON_TypeDef *syscon)
{
    return((uint16_t)syscon->NMIWDGPRD.WORDVAL);
}

/**
  * \brief  Read the current state of individual NMI interrupts.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \return Returns the value of NMISHDFLG register.
  *                    - uint32_t: 0x0 - 0xFFFFFFFF
  */
static inline uint32_t SYSCON_getNmiShadowFlagStatus (SYSCON_TypeDef *syscon)
{
    return(syscon->NMISHDFLG.WORDVAL);
}

/**
  * \brief  Check if the individual NMI shadow flags are set.
  * \param  syscon      The base address of the SYSCON module.
  *                      - SYSCON: SYSCON base address index
  * \param  nmiFlags    nmiFlags Bit mask of the NMI shadow flag.
  *                      - SYSCON_NMISHDFLG_CLOCKFAIL
  *                      - SYSCON_NMISHDFLG_Flash_ECCERR
  *                      - SYSCON_NMISHDFLG_SRAM1_PARERR
  *                      - SYSCON_NMISHDFLG_SRAM2_ECCERR
  *                      - SYSCON_NMISHDFLG_DTCM_ECCERR
  *                      - SYSCON_NMISHDFLG_ITCM_ECCERR
  *                      - SYSCON_NMISHDFLG_SMPU_ERR
  *                      - SYSCON_NMISHDFLG_LVD_NMI
  *                      - SYSCON_NMISHDFLG_CAN1NCE
  *                      - SYSCON_NMISHDFLG_CANFD1NCE
  *                      - SYSCON_NMISHDFLG_CANFD2NCE
  *                      - SYSCON_NMISHDFLG_SW_ERR
  *                      - SYSCON_NMISHDFLG_CLB1_NMI
  *                      - SYSCON_NMISHDFLG_CLB2_NMI
  *                      - SYSCON_NMISHDFLG_CLB3_NMI
  *                      - SYSCON_NMISHDFLG_CLB4_NMI
  *                      - SYSCON_NMISHDFLG_CLB5_NMI
  *                      - SYSCON_NMISHDFLG_CLB6_NMI
  *                      - SYSCON_NMISHDFLG_CPU2_NMIWDTRST
  *                      - SYSCON_NMISHDFLG_CPU2_WWDGRST
  *                      - SYSCON_NMISHDFLG_CPU2_IWDGRST
  *                      - SYSCON_NMISHDFLG_CPU2_LOCKUPRST
  *                      - SYSCON_NMISHDFLG_CPU2_SOFTRST
  * \return Returns the current state of NMI shadow flags.
  *                      - 1: any of the NMI asked for in the parameter bit mask is set.
  *                      - 0: none of the NMI requested in the parameter bit mask are.
  */
static inline bool SYSCON_isNmiShadowFlagSet (SYSCON_TypeDef *syscon, uint32_t nmiFlags)
{
    return((syscon->NMISHDFLG.WORDVAL & nmiFlags) != 0UL);
}

/**
  * \brief  Set the Peripheral DOZE Request.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  id        Peripheral module id.
  *                    This parameter can be any value of @ref SYSCON_DOZEMODULEID.
  * \param  req       DOZE request.
  *                    - 0: Common mode
  *                    - 1: DOZE request
  */
static inline void SYSCON_setPDozeReq (SYSCON_TypeDef *syscon, SYSCON_DozeModuleId id, bool req)
{
    if (req)
    {
        MODIFY_REG(syscon->PDOZEREQR.WORDVAL, SYSCON_DEFAULT_KEY_MASK | (uint32_t)(1UL << id), \
                   SYSCON_DEFAULT_KEY | (uint32_t)(1UL << id));
    }
    else
    {
        MODIFY_REG(syscon->PDOZEREQR.WORDVAL, SYSCON_DEFAULT_KEY_MASK | (uint32_t)(1UL << id), SYSCON_DEFAULT_KEY);
    }
}

/**
  * \brief  Set the Peripheral STOP Request.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  id        Peripheral module id.
  *                    This parameter can be any value of @ref SYSCON_STOPMODULEID.
  * \param  req       STOP request.
  *                    - 0: Common mode
  *                    - 1: STOP request
  */
static inline void SYSCON_setPStopReq (SYSCON_TypeDef *syscon, SYSCON_StopModuleId id, bool req)
{
    if (req)
    {
        MODIFY_REG(syscon->PSTOPREQR.WORDVAL, SYSCON_DEFAULT_KEY_MASK | (uint32_t)(1UL << id), \
                   SYSCON_DEFAULT_KEY | (uint32_t)(1UL << id));
    }
    else
    {
        MODIFY_REG(syscon->PSTOPREQR.WORDVAL, SYSCON_DEFAULT_KEY_MASK | (uint32_t)(1UL << id), SYSCON_DEFAULT_KEY);
    }
}

/**
  * \brief  Get the Peripheral STOP Acknowledge.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  id        Peripheral module id.
  *                    This parameter can be any value of @ref SYSCON_STOPMODULEID.
  * \return Returns the stop acknowledgeBit.
  *                    - 1: stop acknowledge.
  *                    - 0: common mode.
  */
static inline bool SYSCON_getPStopAck (SYSCON_TypeDef *syscon, SYSCON_StopModuleId id)
{
    return ((READ_REG(syscon->PSTOPACKR.WORDVAL) & (uint32_t)(1UL << id)) != 0UL);
}

/**
  * \brief  Set the EPWM1 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm1Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM1EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM1EALLOW);
    }
}

/**
  * \brief  Set the EPWM2 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm2Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM2EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM2EALLOW);
    }
}

/**
  * \brief  Set the EPWM3 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm3Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM3EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM3EALLOW);
    }
}

/**
  * \brief  Set the EPWM4 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm4Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM4EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM4EALLOW);
    }
}

/**
  * \brief  Set the EPWM5 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm5Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM5EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM5EALLOW);
    }
}

/**
  * \brief  Set the EPWM6 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm6Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM6EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM6EALLOW);
    }
}

/**
  * \brief  Set the EPWM7 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm7Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM7EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM7EALLOW);
    }
}

/**
  * \brief  Set the EPWM8 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm8Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM8EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM8EALLOW);
    }
}

/**
  * \brief  Set the EPWM9 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm9Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM9EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM9EALLOW);
    }
}

/**
  * \brief  Set the EPWM10 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm10Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM10EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM10EALLOW);
    }
}

/**
  * \brief  Set the EPWM11 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm11Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM11EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM11EALLOW);
    }
}

/**
  * \brief  Set the EPWM12 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm12Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM12EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM12EALLOW);
    }
}

/**
  * \brief  Set the EPWM13 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm13Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM13EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM13EALLOW);
    }
}

/**
  * \brief  Set the EPWM14 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm14Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM14EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM14EALLOW);
    }
}

/**
  * \brief  Set the EPWM15 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm15Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM15EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM15EALLOW);
    }
}

/**
  * \brief  Set the EPWM16 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm16Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM16EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM16EALLOW);
    }
}

/**
  * \brief  Set the EPWM17 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm17Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM17EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM17EALLOW);
    }
}

/**
  * \brief  Set the EPWM18 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEpwm18Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM18EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_EPWM18EALLOW);
    }
}

/**
  * \brief  Set the ECAP1 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEcap1Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP1EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP1EALLOW);
    }
}

/**
  * \brief  Set the ECAP2 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEcap2Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP2EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP2EALLOW);
    }
}

/**
  * \brief  Set the ECAP3 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEcap3Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP3EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP3EALLOW);
    }
}

/**
  * \brief  Set the ECAP4 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEcap4Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP4EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP4EALLOW);
    }
}

/**
  * \brief  Set the ECAP5 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEcap5Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP5EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP5EALLOW);
    }
}

/**
  * \brief  Set the ECAP6 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEcap6Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP6EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP6EALLOW);
    }
}

/**
  * \brief  Set the ECAP7 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setEcap7Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP7EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW1.WORDVAL, SYSCON_SYSEALLOW1_ECAP7EALLOW);
    }
}

/**
  * \brief  Set the ADCPU1 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setAdcpu1Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_ADCPU1EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_ADCPU1EALLOW);
    }
}

/**
  * \brief  Set the ADCPU2 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setAdcpu2Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_ADCPU2EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_ADCPU2EALLOW);
    }
}

/**
  * \brief  Set the ADC3 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setAdc3Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_ADC3EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_ADC3EALLOW);
    }
}

/**
  * \brief  Set the ADC4 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setAdc4Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_ADC4EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_ADC4EALLOW);
    }
}

/**
  * \brief  Set the DACPU1 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setDacpu1Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_DACPU1EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_DACPU1EALLOW);
    }
}

/**
  * \brief  Set the DACPU2 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setDacpu2Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_DACPU2EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_DACPU2EALLOW);
    }
}

/**
  * \brief  Set the SDFM1 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setSdfm1Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_SDFM1EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_SDFM1EALLOW);
    }
}

/**
  * \brief  Set the SDFM2 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setSdfm2Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_SDFM2EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_SDFM2EALLOW);
    }
}

/**
  * \brief  Set the SDFM3 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setSdfm3Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_SDFM3EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_SDFM3EALLOW);
    }
}

/**
  * \brief  Set the SDFM4 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setSdfm4Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_SDFM4EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_SDFM4EALLOW);
    }
}

/**
  * \brief  Set the ANASS eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setAnassEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_ANASSEALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_ANASSEALLOW);
    }
}

/**
  * \brief  Set the XBAR eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setXbarEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_XBAREALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_XBAREALLOW);
    }
}

/**
  * \brief  Set the CMPSS1 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setCmpss1Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS1EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS1EALLOW);
    }
}

/**
  * \brief  Set the CMPSS2 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setCmpss2Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS2EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS2EALLOW);
    }
}

/**
  * \brief  Set the CMPSS3 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setCmpss3Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS3EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS3EALLOW);
    }
}

/**
  * \brief  Set the CMPSS4 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setCmpss4Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS4EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS4EALLOW);
    }
}

/**
  * \brief  Set the CMPSS5 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setCmpss5Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS5EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS5EALLOW);
    }
}

/**
  * \brief  Set the CMPSS6 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setCmpss6Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS6EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS6EALLOW);
    }
}

/**
  * \brief  Set the CMPSS7 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setCmpss7Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS7EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS7EALLOW);
    }
}

/**
  * \brief  Set the CMPSS8 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setCmpss8Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS8EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS8EALLOW);
    }
}

/**
  * \brief  Set the CMPSS9 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setCmpss9Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS9EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS9EALLOW);
    }
}

/**
  * \brief  Set the CMPSS10 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setCmpssEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS10EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS10EALLOW);
    }
}

/**
  * \brief  Set the CMPSS11 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setCmpss11Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS11EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_CMPSS11EALLOW);
    }
}

/**
  * \brief  Set the UPP eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setUppEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_UPPEALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_UPPEALLOW);
    }
}

/**
  * \brief  Set the FMU eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setFmuEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_FMUEALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW2.WORDVAL, SYSCON_SYSEALLOW2_FMUEALLOW);
    }
}

/**
  * \brief  Set the GPIOA eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setGpioAEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOAEALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOAEALLOW);
    }
}

/**
  * \brief  Set the GPIOB eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setGpioBEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOBEALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOBEALLOW);
    }
}

/**
  * \brief  Set the GPIOC eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setGpioCEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOCEALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOCEALLOW);
    }
}

/**
  * \brief  Set the GPIOD eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setGpioDEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIODEALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIODEALLOW);
    }
}

/**
  * \brief  Set the GPIOE eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setGpioEEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOEEALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOEEALLOW);
    }
}

/**
  * \brief  Set the GPIOF eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setGpioFEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOFEALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOFEALLOW);
    }
}

/**
  * \brief  Set the GPIOG eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setGpioGEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOGEALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOGEALLOW);
    }
}

/**
  * \brief  Set the GPIOH eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setGpioHEallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOHEALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_GPIOHEALLOW);
    }
}

/**
  * \brief  Set the CLB1 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setClb1Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_CLB1EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_CLB1EALLOW);
    }
}

/**
  * \brief  Set the CLB2 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setClb2Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_CLB2EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_CLB2EALLOW);
    }
}

/**
  * \brief  Set the CLB3 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setClb3Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_CLB3EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_CLB3EALLOW);
    }
}

/**
  * \brief  Set the CLB4 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setClb4Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_CLB4EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_CLB4EALLOW);
    }
}

/**
  * \brief  Set the CLB5 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setClb5Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_CLB5EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_CLB5EALLOW);
    }
}

/**
  * \brief  Set the CLB6 eallow bit.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  * \param  en        Enable or disable.
  *                    - bool: 0/1
  */
static inline void SYSCON_setClb6Eallow (SYSCON_TypeDef *syscon, bool en)
{
    if (en)
    {
        SET_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_CLB6EALLOW);
    }
    else
    {
        CLEAR_BIT(syscon->SYSEALLOW3.WORDVAL, SYSCON_SYSEALLOW3_CLB6EALLOW);
    }
}

/**
  * \brief  Reset Core2.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  */
static inline void SYSCON_resetCore2 (SYSCON_TypeDef *syscon)
{
    WRITE_REG(syscon->CPU2RESCTL.WORDVAL, (0xA5A5UL << SYSCON_CPU2RESCTL_KEY_S) | SYSCON_CPU2RESCTL_CPU2RESCTL_RST);
}

/**
  * \brief  Release Core2.
  * \param  syscon    The base address of the SYSCON module.
  *                    - SYSCON: SYSCON base address index
  */
static inline void SYSCON_releaseCore2 (SYSCON_TypeDef *syscon)
{
    WRITE_REG(syscon->CPU2RESCTL.WORDVAL, (0xA5A5UL << SYSCON_CPU2RESCTL_KEY_S));
}


#ifdef __cplusplus
}
#endif


#endif /* __SYSCON_H__ */
