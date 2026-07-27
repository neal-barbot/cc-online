/**
  * @file       anass.h
  * @author     zhoukai
  * @version    v1.0.0
  * @date       2025/05/22
  * @brief      Header file for NS800RT7xxx anass module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|zhoukai|2025/5/22|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __ANASS_H__
#define __ANASS_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"
#if defined (NS800RT7P65X)
  #include "NS800RT7xxx_TI_anass.h"
#endif


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/** @defgroup ANASS_EXPORTED_TYPES ANASS Exported Types
  * @{
  * @brief  Macro definitions are used with all files publicly about 'ANASS' module.
  */
  
/** @defgroup ANASS_CMPHPMUXSELECT ANASS CMPSS HP Mux Sel  
  * @{
  * @brief  Macro definitions about ANASS cmpss hp mux select
  *         Values that can be passed to ANASS_selectCMPHPMux() as the \e select parameter.
  */ 
typedef enum {
    ANASS_CMPHPMUX_SELECT_1  = 0U,     /*!< CMPHPMUX select 1 */
    ANASS_CMPHPMUX_SELECT_2  = 3U,     /*!< CMPHPMUX select 2 */
    ANASS_CMPHPMUX_SELECT_3  = 6U,     /*!< CMPHPMUX select 3 */
    ANASS_CMPHPMUX_SELECT_4  = 9U,     /*!< CMPHPMUX select 4 */
    ANASS_CMPHPMUX_SELECT_5  = 12U,    /*!< CMPHPMUX select 5 */
    ANASS_CMPHPMUX_SELECT_6  = 15U,    /*!< CMPHPMUX select 6 */
    ANASS_CMPHPMUX_SELECT_7  = 18U,    /*!< CMPHPMUX select 7 */
    ANASS_CMPHPMUX_SELECT_8  = 21U,    /*!< CMPHPMUX select 8 */
    ANASS_CMPHPMUX_SELECT_9  = 24U,    /*!< CMPHPMUX select 9 */
    ANASS_CMPHPMUX_SELECT_10 = 27U,    /*!< CMPHPMUX select 10 */
    ANASS_CMPHPMUX_SELECT_11 = 30U     /*!< CMPHPMUX select 11 */
} ANASS_CMPHPMuxSelect;                                      

/**
 * @}
 */
 
/** @defgroup ANASS_CMPLPMUXSELECT ANASS CMPSS LP Mux Sel 
  * @{
  * @brief  Macro definitions about ANASS cmpss lp mux select
  *         Values that can be passed to ANASS_selectCMPLPMux() as the \e select parameter.
  */                                                              
typedef enum {                                                            
    ANASS_CMPLPMUX_SELECT_1  = 0U,     /*!< CMPLPMUX select 1 */
    ANASS_CMPLPMUX_SELECT_2  = 3U,     /*!< CMPLPMUX select 2 */
    ANASS_CMPLPMUX_SELECT_3  = 6U,     /*!< CMPLPMUX select 3 */
    ANASS_CMPLPMUX_SELECT_4  = 9U,     /*!< CMPLPMUX select 4 */
    ANASS_CMPLPMUX_SELECT_5  = 12U,    /*!< CMPLPMUX select 5 */
    ANASS_CMPLPMUX_SELECT_6  = 15U,    /*!< CMPLPMUX select 6 */
    ANASS_CMPLPMUX_SELECT_7  = 18U,    /*!< CMPLPMUX select 7 */
    ANASS_CMPLPMUX_SELECT_8  = 21U,    /*!< CMPLPMUX select 8 */
    ANASS_CMPLPMUX_SELECT_9  = 24U,    /*!< CMPLPMUX select 9 */
    ANASS_CMPLPMUX_SELECT_10 = 27U,    /*!< CMPLPMUX select 10 */
    ANASS_CMPLPMUX_SELECT_11 = 30U     /*!< CMPLPMUX select 11 */
} ANASS_CMPLPMuxSelect;

/**
 * @}
 */
 
/** @defgroup ANASS_CMPHNMUXSELECT ANASS CMPSS HN Mux Sel
  * @{
  * @brief  Macro definitions about ANASS cmpss hn mux select
  *         Values that can be passed to ANASS_selectCMPHNMux() as the \e select parameter.
  */ 
typedef enum {                                          
    ANASS_CMPHNMUX_SELECT_1  = 0x1UL,      /*!< CMPHNMUX select 1 */
    ANASS_CMPHNMUX_SELECT_2  = 0x2UL,      /*!< CMPHNMUX select 2 */
    ANASS_CMPHNMUX_SELECT_3  = 0x4UL,      /*!< CMPHNMUX select 3 */
    ANASS_CMPHNMUX_SELECT_4  = 0x8UL,      /*!< CMPHNMUX select 4 */
    ANASS_CMPHNMUX_SELECT_5  = 0x10UL,     /*!< CMPHNMUX select 5 */
    ANASS_CMPHNMUX_SELECT_6  = 0x20UL,     /*!< CMPHNMUX select 6 */
    ANASS_CMPHNMUX_SELECT_7  = 0x40UL,     /*!< CMPHNMUX select 7 */
    ANASS_CMPHNMUX_SELECT_8  = 0x80UL,     /*!< CMPHNMUX select 8 */
    ANASS_CMPHNMUX_SELECT_9  = 0x100UL,    /*!< CMPHNMUX select 9 */
    ANASS_CMPHNMUX_SELECT_10 = 0x200UL,    /*!< CMPHNMUX select 10 */
    ANASS_CMPHNMUX_SELECT_11 = 0x400UL     /*!< CMPHNMUX select 11 */
} ANASS_CMPHNMuxSelect;

/**
 * @}
 */
 
/** @defgroup ANASS_CMPLNMUXSELECT ANASS CMPSS LN Mux Sel
  * @{
  * @brief  Macro definitions about ANASS cmpss ln mux select
  *         Values that can be passed to ANASS_selectCMPLNMux() as the \e select parameter.
  */
typedef enum {                                          
    ANASS_CMPLNMUX_SELECT_1  = 0x1UL,      /*!< CMPLNMUX select 1 */
    ANASS_CMPLNMUX_SELECT_2  = 0x2UL,      /*!< CMPLNMUX select 2 */
    ANASS_CMPLNMUX_SELECT_3  = 0x4UL,      /*!< CMPLNMUX select 3 */
    ANASS_CMPLNMUX_SELECT_4  = 0x8UL,      /*!< CMPLNMUX select 4 */
    ANASS_CMPLNMUX_SELECT_5  = 0x10UL,     /*!< CMPLNMUX select 5 */
    ANASS_CMPLNMUX_SELECT_6  = 0x20UL,     /*!< CMPLNMUX select 6 */
    ANASS_CMPLNMUX_SELECT_7  = 0x40UL,     /*!< CMPLNMUX select 7 */
    ANASS_CMPLNMUX_SELECT_8  = 0x80UL,     /*!< CMPLNMUX select 8 */
    ANASS_CMPLNMUX_SELECT_9  = 0x100UL,    /*!< CMPLNMUX select 9 */
    ANASS_CMPLNMUX_SELECT_10 = 0x200UL,    /*!< CMPLNMUX select 10 */
    ANASS_CMPLNMUX_SELECT_11 = 0x400UL     /*!< CMPLNMUX select 11 */
} ANASS_CMPLNMuxSelect;

/**
 * @}
 */
 
/** @defgroup ANASS_INTERNALTESTCTL ANASS Internal Test Ctl
  * @{
  * @brief  Macro definitions about ANASS internal test control
  *         Values that can be passed to ANASS_selectInternalTest() as the \e select parameter.
  */
typedef enum {                                          
    ANASS_INTERNALTEST_NONE = 0x0UL,       /*!< INTERNALTEST node select none */
    ANASS_INTERNALTEST_CORE_VDD,           /*!< INTERNALTEST node select Core VDD */
    ANASS_INTERNALTEST_VDDA,               /*!< INTERNALTEST node select VDDA */
    ANASS_INTERNALTEST_VSSA,               /*!< INTERNALTEST node select VSSA */
    ANASS_INTERNALTEST_VREFLOA,            /*!< INTERNALTEST node select VREFLOA */
    ANASS_INTERNALTEST_VREFLOB,            /*!< INTERNALTEST node select VREFLOB */
    ANASS_INTERNALTEST_VREFLOC,            /*!< INTERNALTEST node select VREFLOC */
    ANASS_INTERNALTEST_CMPSS1_H,           /*!< INTERNALTEST node select CMPSS1 high DAC */
    ANASS_INTERNALTEST_CMPSS1_L,           /*!< INTERNALTEST node select CMPSS1 low DAC  */
    ANASS_INTERNALTEST_CMPSS2_H,           /*!< INTERNALTEST node select CMPSS2 high DAC */
    ANASS_INTERNALTEST_CMPSS2_L,           /*!< INTERNALTEST node select CMPSS2 low DAC  */
    ANASS_INTERNALTEST_CMPSS3_H,           /*!< INTERNALTEST node select CMPSS3 high DAC */
    ANASS_INTERNALTEST_CMPSS3_L,           /*!< INTERNALTEST node select CMPSS3 low DAC  */
    ANASS_INTERNALTEST_CMPSS4_H,           /*!< INTERNALTEST node select CMPSS4 high DAC */
    ANASS_INTERNALTEST_CMPSS4_L,           /*!< INTERNALTEST node select CMPSS4 low DAC  */
    ANASS_INTERNALTEST_CMPSS5_H,           /*!< INTERNALTEST node select CMPSS5 high DAC */
    ANASS_INTERNALTEST_CMPSS5_L,           /*!< INTERNALTEST node select CMPSS5 low DAC  */
    ANASS_INTERNALTEST_CMPSS6_H,           /*!< INTERNALTEST node select CMPSS6 high DAC */
    ANASS_INTERNALTEST_CMPSS6_L,           /*!< INTERNALTEST node select CMPSS6 low DAC  */
    ANASS_INTERNALTEST_CMPSS7_H,           /*!< INTERNALTEST node select CMPSS7 high DAC */
    ANASS_INTERNALTEST_CMPSS7_L,           /*!< INTERNALTEST node select CMPSS7 low DAC  */
    ANASS_INTERNALTEST_CMPSS8_H,           /*!< INTERNALTEST node select CMPSS8 high DAC */
    ANASS_INTERNALTEST_CMPSS8_L,           /*!< INTERNALTEST node select CMPSS8 low DAC  */
    ANASS_INTERNALTEST_CMPSS9_H,           /*!< INTERNALTEST node select CMPSS9 high DAC */
    ANASS_INTERNALTEST_CMPSS9_L,           /*!< INTERNALTEST node select CMPSS9 low DAC  */
    ANASS_INTERNALTEST_CMPSS10_H,          /*!< INTERNALTEST node select CMPSS10 high DAC */
    ANASS_INTERNALTEST_CMPSS10_L,          /*!< INTERNALTEST node select CMPSS10 low DAC */
    ANASS_INTERNALTEST_CMPSS11_H,          /*!< INTERNALTEST node select CMPSS11 high DAC */
    ANASS_INTERNALTEST_CMPSS11_L,          /*!< INTERNALTEST node select CMPSS11 low DAC */
    ANASS_INTERNALTEST_VSS = 0x2BUL,       /*!< INTERNALTEST node select VSS */
    ANASS_INTERNALTEST_VREFLOD = 0x2FUL    /*!< INTERNALTEST node select VREFLOD */
} ANASS_InternalTestCtl;

/**
 * @}
 */
 
/** @defgroup ANASS_ADCSOCFRCGB ANASS ADC Global SOC Force
  * @{
  * @brief  Macro definitions about ANASS ADC global soc force
  *         Values that can be passed to ANASS_configADCSocForceGlobal() as the \e select parameter.
  */
typedef enum {     
    ANASS_ADCSOCFRCGB_SOC_0 = 0UL,    /*!< Select SOC0 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_1,          /*!< Select SOC1 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_2,          /*!< Select SOC2 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_3,          /*!< Select SOC3 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_4,          /*!< Select SOC4 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_5,          /*!< Select SOC5 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_6,          /*!< Select SOC6 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_7,          /*!< Select SOC7 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_8,          /*!< Select SOC8 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_9,          /*!< Select SOC9 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_10,         /*!< Select SOC10 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_11,         /*!< Select SOC11 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_12,         /*!< Select SOC12 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_13,         /*!< Select SOC13 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_14,         /*!< Select SOC14 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_15,         /*!< Select SOC15 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_16,         /*!< Select SOC16 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_17,         /*!< Select SOC17 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_18,         /*!< Select SOC18 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_19,         /*!< Select SOC19 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_20,         /*!< Select SOC20 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_21,         /*!< Select SOC21 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_22,         /*!< Select SOC22 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_23,         /*!< Select SOC23 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_24,         /*!< Select SOC24 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_25,         /*!< Select SOC25 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_26,         /*!< Select SOC26 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_27,         /*!< Select SOC27 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_28,         /*!< Select SOC28 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_29,         /*!< Select SOC29 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_30,         /*!< Select SOC30 as Global Software Trig */
    ANASS_ADCSOCFRCGB_SOC_31          /*!< Select SOC31 as Global Software Trig */
} ANASS_ADCGlobalSocForce;

/**
 * @}
 */
 
/** @defgroup ANASS_ADCSOCFRCGBSEL ANASS ADC SOC FRC Global Select
  * @{
  * @brief  Macro definitions about ANASS ADC soc frc global select
  *         Values that can be passed to ANASS_selectADCSocForceGlobal() as the \e select parameter.
  */
typedef enum {     
    ANASS_ADCSOCFRCGB_SEL_ADC_A = 0x01UL,    /*!< Select ADCA as Global Software Trig */
    ANASS_ADCSOCFRCGB_SEL_ADC_B = 0x02UL,    /*!< Select ADCB as Global Software Trig */
    ANASS_ADCSOCFRCGB_SEL_ADC_C = 0x04UL,    /*!< Select ADCC as Global Software Trig */
    ANASS_ADCSOCFRCGB_SEL_ADC_D = 0x08UL     /*!< Select ADCD as Global Software Trig */
} ANASS_ADCGlobalSocForceSelect;

/**
 * @}
 */
 
/** @defgroup ANASS_AGPIOCTRL ANASS AGPIO Function Ctrl
  * @{
  * @brief  Macro definitions about ANASS AGPIO function ctrl
  *         Values that can be passed to ANASS_configAGpio() as the \e select parameter.
  */
typedef enum {     
    ANASS_AGPIOCTRL_GPIO_28  = 28U,     /*!< Select GPIO28 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_29  = 29U,     /*!< Select GPIO29 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_30  = 30U,     /*!< Select GPIO30 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_31  = 31U,     /*!< Select GPIO31 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_32  = 32U,     /*!< Select GPIO32 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_198 = 198U,    /*!< Select GPIO198 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_199 = 199U,    /*!< Select GPIO199 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_200 = 200U,    /*!< Select GPIO200 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_201 = 201U,    /*!< Select GPIO201 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_202 = 202U,    /*!< Select GPIO202 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_203 = 203U,    /*!< Select GPIO203 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_204 = 204U,    /*!< Select GPIO204 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_205 = 205U,    /*!< Select GPIO205 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_206 = 206U,    /*!< Select GPIO206 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_207 = 207U,    /*!< Select GPIO207 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_208 = 208U,    /*!< Select GPIO208 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_209 = 209U,    /*!< Select GPIO209 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_210 = 210U,    /*!< Select GPIO210 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_211 = 211U,    /*!< Select GPIO211 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_212 = 212U,    /*!< Select GPIO212 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_213 = 213U,    /*!< Select GPIO213 as AGPIO function */
    ANASS_AGPIOCTRL_GPIO_219 = 219U     /*!< Select GPIO219 as AGPIO function */
} ANASS_AGPIOCtrl;

/**
 * @}
 */
 
/** @defgroup ANASS_ADCSYNC ANASS ADC Sync
  * @{
  * @brief  Macro definitions about ANASS ADC Sync
  *         Values that can be passed to ANASS_setADCSync() as the \e select parameter.
  */
typedef enum {     
    ANASS_ADCSYNC_ADC_A = 0x01UL,    /*!< Confirm ADCA Clock frequency division phase synchronization */
    ANASS_ADCSYNC_ADC_B = 0x02UL,    /*!< Confirm ADCB Clock frequency division phase synchronization */
    ANASS_ADCSYNC_ADC_C = 0x04UL,    /*!< Confirm ADCC Clock frequency division phase synchronization */
    ANASS_ADCSYNC_ADC_D = 0x08UL     /*!< Confirm ADCD Clock frequency division phase synchronization */
} ANASS_ADCSync;

/**
 * @}
 */
 
/** @defgroup CONFIGLOCK ANASS Configuration Lock Register Bits
  * @{
  * @brief  Macro definitions about CONFIGLOCK register bits definition.
  */
#define ANASS_CONFIGLOCK_AGPIOCTRL    (0x8UL)    /*!< Locks all AGPIOCTRL Register */

/**
 * @}
 */

/** @defgroup ANASS_ANAREFCTL ANASS Analog Reference Control Register Bits
  * @{
  * @brief  Macro definitions about ANAREFCTL register bits definition.
  */
#define ANASS_ANAREFCTL_ANAREFSEL     (0x1UL)        /*!< INTERNAL OR EXTERENAL SEL */
#define ANASS_ANAREFCTL_REF2P5        (0x100UL)      /*!< VREF2.5V */
#define ANASS_ANAREFCTL_DISCHARGE     (0x10000UL)    /*!< DISCHARGE */
#define ANASS_ANAREFCTL_VREFHIA0P9    (0x20000UL)    /*!< VREFHIA0P9 */
#define ANASS_ANAREFCTL_VREFHIB0P9    (0x40000UL)    /*!< VREFHIB0P9 */
#define ANASS_ANAREFCTL_VREFHIC0P9    (0x80000UL)    /*!< VREFHIC0P9 */

/**
 * @}
 */
 
/** @defgroup ANASS_CMPHPMXSEL ANASS CMPSS HP Mux Sel
  * @{
  * @brief  Macro definitions about CMPHPMXSEL register bits definition.
  */
#define ANASS_CMPHPMXSEL_CMP1HPMXSEL_S     (0UL)             /*!< CMP1HPMXSEL bits */
#define ANASS_CMPHPMXSEL_CMP1HPMXSEL_M     (0x7UL)           /*!< CMP1HPMXSEL mask bits */
#define ANASS_CMPHPMXSEL_CMP2HPMXSEL_S     (3UL)             /*!< CMP2HPMXSEL bits */                       
#define ANASS_CMPHPMXSEL_CMP2HPMXSEL_M     (0x38UL)          /*!< CMP2HPMXSEL mask bits */
#define ANASS_CMPHPMXSEL_CMP3HPMXSEL_S     (6UL)             /*!< CMP3HPMXSEL bits */                      
#define ANASS_CMPHPMXSEL_CMP3HPMXSEL_M     (0x1C0UL)         /*!< CMP3HPMXSEL mask bits */
#define ANASS_CMPHPMXSEL_CMP4HPMXSEL_S     (9UL)             /*!< CMP4HPMXSEL bits */                      
#define ANASS_CMPHPMXSEL_CMP4HPMXSEL_M     (0xE00UL)         /*!< CMP4HPMXSEL mask bits */
#define ANASS_CMPHPMXSEL_CMP5HPMXSEL_S     (12U)             /*!< CMP5HPMXSEL bits */                     
#define ANASS_CMPHPMXSEL_CMP5HPMXSEL_M     (0x700UL)         /*!< CMP5HPMXSEL mask bits */
#define ANASS_CMPHPMXSEL_CMP6HPMXSEL_S     (15UL)            /*!< CMP6HPMXSEL bits */                      
#define ANASS_CMPHPMXSEL_CMP6HPMXSEL_M     (0x38000UL)       /*!< CMP6HPMXSEL mask bits */
#define ANASS_CMPHPMXSEL_CMP7HPMXSEL_S     (18UL)            /*!< CMP7HPMXSEL bits */                      
#define ANASS_CMPHPMXSEL_CMP7HPMXSEL_M     (0x1C0000UL)      /*!< CMP7HPMXSEL mask bits */
#define ANASS_CMPHPMXSEL_CMP8HPMXSEL_S     (21UL)            /*!< CMP8HPMXSEL bits */                      
#define ANASS_CMPHPMXSEL_CMP8HPMXSEL_M     (0xE00000UL)      /*!< CMP8HPMXSEL mask bits */
#define ANASS_CMPHPMXSEL_CMP9HPMXSEL_S     (24UL)            /*!< CMP9HPMXSEL bits */                      
#define ANASS_CMPHPMXSEL_CMP9HPMXSEL_M     (0x7000000UL)     /*!< CMP9HPMXSEL mask bits */
#define ANASS_CMPHPMXSEL_CMP10HPMXSEL_S    (27UL)            /*!< CMP10HPMXSEL bits */                      
#define ANASS_CMPHPMXSEL_CMP10HPMXSEL_M    (0x38000000UL)    /*!< CMP10HPMXSEL mask bits */

/**
 * @}
 */
 
/** @defgroup ANASS_CMPHPMXSEL1 ANASS CMPSS HP Mux Sel1
  * @{
  * @brief  Macro definitions about CMPHPMXSEL1 register bits definition.
  */
#define ANASS_CMPHPMXSEL_CMP11HPMXSEL_S    (0UL)      /*!< CMP11HPMXSEL bits */
#define ANASS_CMPHPMXSEL_CMP11HPMXSEL_M    (0x7UL)    /*!< CMP11HPMXSEL mask bits */

/**
 * @}
 */
 
/** @defgroup ANASS_CMPLPMXSEL ANASS CMPSS LP Mux Sel
  * @{
  * @brief  Macro definitions about CMPLPMXSEL register bits definition.
  */
#define ANASS_CMPLPMXSEL_CMP1LPMXSEL_S     (0UL)             /*!< CMP1LPMXSEL bits */
#define ANASS_CMPLPMXSEL_CMP1LPMXSEL_M     (0x7UL)           /*!< CMP1LPMXSEL mask bits */
#define ANASS_CMPLPMXSEL_CMP2LPMXSEL_S     (3UL)             /*!< CMP2LPMXSEL bits */                      
#define ANASS_CMPLPMXSEL_CMP2LPMXSEL_M     (0x38UL)          /*!< CMP2LPMXSEL mask bits */
#define ANASS_CMPLPMXSEL_CMP3LPMXSEL_S     (6UL)             /*!< CMP3LPMXSEL bits */                      
#define ANASS_CMPLPMXSEL_CMP3LPMXSEL_M     (0x1C0UL)         /*!< CMP3LPMXSEL mask bits */
#define ANASS_CMPLPMXSEL_CMP4LPMXSEL_S     (9UL)             /*!< CMP4LPMXSEL bits */                      
#define ANASS_CMPLPMXSEL_CMP4LPMXSEL_M     (0xE00UL)         /*!< CMP4LPMXSEL mask bits */
#define ANASS_CMPLPMXSEL_CMP5LPMXSEL_S     (12UL)            /*!< CMP5LPMXSEL bits */                      
#define ANASS_CMPLPMXSEL_CMP5LPMXSEL_M     (0x700UL)         /*!< CMP5LPMXSEL mask bits */
#define ANASS_CMPLPMXSEL_CMP6LPMXSEL_S     (16UL)            /*!< CMP6LPMXSEL bits */                      
#define ANASS_CMPLPMXSEL_CMP6LPMXSEL_M     (0x70000UL)       /*!< CMP6LPMXSEL mask bits */
#define ANASS_CMPLPMXSEL_CMP7LPMXSEL_S     (18UL)            /*!< CMP7LPMXSEL bits */                      
#define ANASS_CMPLPMXSEL_CMP7LPMXSEL_M     (0x1C0000UL)      /*!< CMP7LPMXSEL mask bits */
#define ANASS_CMPLPMXSEL_CMP8LPMXSEL_S     (21UL)            /*!< CMP8LPMXSEL bits */                      
#define ANASS_CMPLPMXSEL_CMP8LPMXSEL_M     (0xE00000UL)      /*!< CMP8LPMXSEL mask bits */
#define ANASS_CMPLPMXSEL_CMP9LPMXSEL_S     (24UL)            /*!< CMP9LPMXSEL bits */                      
#define ANASS_CMPLPMXSEL_CMP9LPMXSEL_M     (0x7000000UL)     /*!< CMP9LPMXSEL mask bits */
#define ANASS_CMPLPMXSEL_CMP10LPMXSEL_S    (27UL)            /*!< CMP10LPMXSEL bits */                      
#define ANASS_CMPLPMXSEL_CMP10LPMXSEL_M    (0x38000000UL)    /*!< CMP10LPMXSEL mask bits */

/**
 * @}
 */
 
/** @defgroup ANASS_CMPLPMXSEL1 ANASS CMPSS LP Mux Sel1
  * @{
  * @brief  Macro definitions about CMPLPMXSEL1 register bits definition.
  */
#define ANASS_CMPLPMXSEL_CMP11LPMXSEL_S    (0UL)      /*!< CMP11LPMXSEL bits */
#define ANASS_CMPLPMXSEL_CMP11LPMXSEL_M    (0x7UL)    /*!< CMP11LPMXSEL mask bits */

/**
 * @}
 */
 
/** @defgroup ANASS_CMPHNMXSEL ANASS CMPSS HN Mux Sel
  * @{
  * @brief  Macro definitions about CMPHNMXSEL register bits definition.
  */
#define ANASS_CMPHNMXSEL_CMP1HNMXSEL     (0x1UL)      /*!< CMP1HNMXSEL bits */
#define ANASS_CMPHNMXSEL_CMP2HNMXSEL     (0x2UL)      /*!< CMP2HNMXSEL bits */
#define ANASS_CMPHNMXSEL_CMP3HNMXSEL     (0x4UL)      /*!< CMP3HNMXSEL bits */
#define ANASS_CMPHNMXSEL_CMP4HNMXSEL     (0x8UL)      /*!< CMP4HNMXSEL bits */
#define ANASS_CMPHNMXSEL_CMP5HNMXSEL     (0x10UL)     /*!< CMP5HNMXSEL bits */
#define ANASS_CMPHNMXSEL_CMP6HNMXSEL     (0x20UL)     /*!< CMP6HNMXSEL bits */
#define ANASS_CMPHNMXSEL_CMP7HNMXSEL     (0x40UL)     /*!< CMP7HNMXSEL bits */
#define ANASS_CMPHNMXSEL_CMP8HNMXSEL     (0x80UL)     /*!< CMP8HNMXSEL bits */
#define ANASS_CMPHNMXSEL_CMP9HNMXSEL     (0x100UL)    /*!< CMP9HNMXSEL bits */
#define ANASS_CMPHNMXSEL_CMP10HNMXSEL    (0x200UL)    /*!< CMP10HNMXSEL bits */
#define ANASS_CMPHNMXSEL_CMP11HNMXSEL    (0x400UL)    /*!< CMP11HNMXSEL bits */

/**
 * @}
 */
 
/** @defgroup ANASS_CMPLNMXSEL ANASS CMPSS LN Mux Sel
  * @{
  * @brief  Macro definitions about CMPLNMXSEL register bits definition.
  */
#define ANASS_CMPLNMXSEL_CMP1LNMXSEL     (0x1UL)      /*!< CMP1LNMXSEL bits */
#define ANASS_CMPLNMXSEL_CMP2LNMXSEL     (0x2UL)      /*!< CMP2LNMXSEL bits */
#define ANASS_CMPLNMXSEL_CMP3LNMXSEL     (0x4UL)      /*!< CMP3LNMXSEL bits */
#define ANASS_CMPLNMXSEL_CMP4LNMXSEL     (0x8UL)      /*!< CMP4LNMXSEL bits */
#define ANASS_CMPLNMXSEL_CMP5LNMXSEL     (0x10UL)     /*!< CMP5LNMXSEL bits */
#define ANASS_CMPLNMXSEL_CMP6LNMXSEL     (0x20UL)     /*!< CMP6LNMXSEL bits */
#define ANASS_CMPLNMXSEL_CMP7LNMXSEL     (0x40UL)     /*!< CMP7LNMXSEL bits */
#define ANASS_CMPLNMXSEL_CMP8LNMXSEL     (0x80UL)     /*!< CMP8LNMXSEL bits */
#define ANASS_CMPLNMXSEL_CMP9LNMXSEL     (0x100UL)    /*!< CMP9LNMXSEL bits */
#define ANASS_CMPLNMXSEL_CMP10LNMXSEL    (0x200UL)    /*!< CMP10LNMXSEL bits */
#define ANASS_CMPLNMXSEL_CMP11LNMXSEL    (0x400UL)    /*!< CMP11LNMXSEL bits */

/**
 * @}
 */
 
/** @defgroup ANASS_LOCK ANASS Lock Register
  * @{
  * @brief  Macro definitions about LOCK register bits definition.
  */
#define ANASS_LOCK_ANAREFCTL      (0x2UL)       /*!< ANAREFCTL Register lock bit */
#define ANASS_LOCK_CMPHPMXSEL     (0x20UL)      /*!< CMPHPMXSEL Register lock bit */
#define ANASS_LOCK_CMPLPMXSEL     (0x40UL)      /*!< CMPLPMXSEL Register lock bit */
#define ANASS_LOCK_CMPHNMXSEL     (0x80UL)      /*!< CMPHNMXSEL Register lock bit */
#define ANASS_LOCK_CMPLNMXSEL     (0x100UL)     /*!< CMPLNMXSEL Register lock bit */
#define ANASS_LOCK_CMPHPMXSEL1    (0x800UL)     /*!< CMPHPMXSEL1 Register lock bit */
#define ANASS_LOCK_CMPLPMXSEL1    (0x1000UL)    /*!< CMPLPMXSEL1 Register lock bit */

/**
 * @}
 */
 
/** @defgroup ANASS_INTERNALTESTCTL ANASS Internal Test Node Control Register
  * @{
  * @brief  Macro definitions about INTERNALTESTCTL register bits definition.
  */
#define ANASS_INTERNALTESTCTL_TESTSEL_S    (0UL)             /*!< Test select bits */
#define ANASS_INTERNALTESTCTL_TESTSEL_M    (0x3FUL)          /*!< Test select mask bits */
#define ANASS_INTERNALTESTCTL_KEY          (0xA5A50000UL)    /*!< Write permissions key */
#define ANASS_INTERNALTESTCTL_KEY_S        (16UL)            /*!< Write permissions key bits */
#define ANASS_INTERNALTESTCTL_KEY_M        (0xFFFF0000UL)    /*!< Write permissions key mask bits */

/**
 * @}
 */

/** @defgroup ANASS_AGPIOCTRLA ANASS AGPIO Control Register
  * @{
  * @brief  Macro definitions about AGPIOCTRLA register bits definition.
  */
#define ANASS_AGPIOCTRLA_GPIO28    (0x10000000UL)    /*!< GPIO28 bit */
#define ANASS_AGPIOCTRLA_GPIO29    (0x20000000UL)    /*!< GPIO29 bit */
#define ANASS_AGPIOCTRLA_GPIO30    (0x40000000UL)    /*!< GPIO30 bit */
#define ANASS_AGPIOCTRLA_GPIO31    (0x80000000UL)    /*!< GPIO31 bit */

/**
 * @}
 */
 
/** @defgroup ANASS_AGPIOCTRLB ANASS AGPIO Control Register
  * @{
  * @brief  Macro definitions about AGPIOCTRLB register bits definition.
  */
#define ANASS_AGPIOCTRLB_GPIO32    (0x1UL)    /*!< GPIO32 bit */

/**
 * @}
 */
 
/** @defgroup ANASS_AGPIOCTRLG ANASS AGPIO Control Register
  * @{
  * @brief  Macro definitions about AGPIOCTRLG register bits definition.
  */
#define ANASS_AGPIOCTRLG_GPIO198    (0x40UL)         /*!< GPIO198 bit */
#define ANASS_AGPIOCTRLG_GPIO199    (0x80UL)         /*!< GPIO199 bit */
#define ANASS_AGPIOCTRLG_GPIO200    (0x100UL)        /*!< GPIO200 bit */
#define ANASS_AGPIOCTRLG_GPIO201    (0x200UL)        /*!< GPIO201 bit */
#define ANASS_AGPIOCTRLG_GPIO202    (0x400UL)        /*!< GPIO202 bit */
#define ANASS_AGPIOCTRLG_GPIO203    (0x800UL)        /*!< GPIO203 bit */
#define ANASS_AGPIOCTRLG_GPIO204    (0x1000UL)       /*!< GPIO204 bit */
#define ANASS_AGPIOCTRLG_GPIO205    (0x2000UL)       /*!< GPIO205 bit */
#define ANASS_AGPIOCTRLG_GPIO206    (0x4000UL)       /*!< GPIO206 bit */
#define ANASS_AGPIOCTRLG_GPIO207    (0x8000UL)       /*!< GPIO207 bit */
#define ANASS_AGPIOCTRLG_GPIO208    (0x10000UL)      /*!< GPIO208 bit */
#define ANASS_AGPIOCTRLG_GPIO209    (0x20000UL)      /*!< GPIO209 bit */
#define ANASS_AGPIOCTRLG_GPIO210    (0x40000UL)      /*!< GPIO210 bit */
#define ANASS_AGPIOCTRLG_GPIO211    (0x80000UL)      /*!< GPIO211 bit */
#define ANASS_AGPIOCTRLG_GPIO212    (0x100000UL)     /*!< GPIO212 bit */
#define ANASS_AGPIOCTRLG_GPIO213    (0x200000UL)     /*!< GPIO213 bit */
#define ANASS_AGPIOCTRLG_GPIO219    (0x8000000UL)    /*!< GPIO219 bit */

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
  * \brief  Locks all AGPIOCTRL Register.
  */
static inline void ANASS_configLock (void)
{
    SET_BIT(ANASS->CONFIGLOCK.WORDVAL, ANASS_CONFIGLOCK_AGPIOCTRL);
}

/**
  * \brief  VRBUF Discharge Enable.
  * \param  enable    VRBUF Discharge Enable.
  *                    - 0: No effect
  *                    - 1: Discharge
  */
static inline void ANASS_enableDischarge (bool enable)
{
    if (enable)
    {
        SET_BIT(ANASS->ANAREFCTL.WORDVAL, ANASS_ANAREFCTL_DISCHARGE);
    }
    else
    {
        CLEAR_BIT(ANASS->ANAREFCTL.WORDVAL, ANASS_ANAREFCTL_DISCHARGE);
    }
}

/**
  * \brief  Set the analog voltage reference selection to internal.
  */
static inline void ANASS_setAnalogReferenceInternal (void)
{
    CLEAR_BIT(ANASS->ANAREFCTL.WORDVAL, ANASS_ANAREFCTL_ANAREFSEL);
}

/**
  * \brief  Set the analog voltage reference selection to external.
  */
static inline void ANASS_setAnalogReferenceExternal (void)
{
    SET_BIT(ANASS->ANAREFCTL.WORDVAL, ANASS_ANAREFCTL_ANAREFSEL);
}

/**
  * \brief  Set the internal analog voltage reference selection to 2.5V.
  */
static inline void ANASS_setAnalogReference2P5 (void)
{
    SET_BIT(ANASS->ANAREFCTL.WORDVAL, ANASS_ANAREFCTL_REF2P5);
}

/**
  * \brief  Set the internal analog voltage reference selection to 1.65V.
  */
static inline void ANASS_setAnalogReference1P65 (void)
{
    CLEAR_BIT(ANASS->ANAREFCTL.WORDVAL, ANASS_ANAREFCTL_REF2P5);
}

/**
  * \brief  VREFHIA 0.9 Partial Pressure Enable.
  * \param  enable    VREFHIA 0.9 Partial Pressure Enable.
  *                    - 0: Disable
  *                    - 1: Enable
  */
static inline void ANASS_configVrefHA0P9 (bool enable)
{
    if (enable)
    {
        SET_BIT(ANASS->ANAREFCTL.WORDVAL, ANASS_ANAREFCTL_VREFHIA0P9);
    }
    else
    {
        CLEAR_BIT(ANASS->ANAREFCTL.WORDVAL, ANASS_ANAREFCTL_VREFHIA0P9);
    }
}

/**
  * \brief  VREFHIB 0.9 Partial Pressure Enable.
  * \param  enable    VREFHIB 0.9 Partial Pressure Enable.
  *                    - 0: Disable
  *                    - 1: Enable
  */
static inline void ANASS_configVrefHB0P9 (bool enable)
{
    if (enable)
    {
        SET_BIT(ANASS->ANAREFCTL.WORDVAL, ANASS_ANAREFCTL_VREFHIB0P9);
    }
    else
    {
        CLEAR_BIT(ANASS->ANAREFCTL.WORDVAL, ANASS_ANAREFCTL_VREFHIB0P9);
    }
}

/**
  * \brief  VREFHIC 0.9 Partial Pressure Enable.
  * \param  enable    VREFHIC 0.9 Partial Pressure Enable.
  *                    - 0: Disable
  *                    - 1: Enable
  */
static inline void ANASS_configVrefHC0P9 (bool enable)
{
    if (enable)
    {
        SET_BIT(ANASS->ANAREFCTL.WORDVAL, ANASS_ANAREFCTL_VREFHIC0P9);
    }
    else
    {
        CLEAR_BIT(ANASS->ANAREFCTL.WORDVAL, ANASS_ANAREFCTL_VREFHIC0P9);
    }
}

/**
  * \brief  Select the value for CMPHPMXSEL.
  * \param  select    select is of type ANASS_CMPHPMuxSelect.
  *                    This parameter can be any value of @ref ANASS_CMPHPMUXSELECT
  * \param  value     CMPSS HP Mux Sel
  *                    - uint8_t: 0,1,2,3,4,5,6
  */
static inline void ANASS_selectCMPHPMux (ANASS_CMPHPMuxSelect select, uint8_t value)
{  
    if (ANASS_CMPHPMUX_SELECT_11 == select)
    {
        WRITE_REG(ANASS->CMPHPMXSEL1.WORDVAL, (uint32_t)(value << (uint32_t)ANASS_CMPHPMXSEL_CMP11HPMXSEL_S));
    }
    else
    {
        MODIFY_REG(ANASS->CMPHPMXSEL.WORDVAL, (uint32_t)(ANASS_CMPHPMXSEL_CMP1HPMXSEL_M << (uint32_t) select), \
                   (uint32_t)(value << (uint32_t)select));
    }                                     
}

/**
  * \brief  Select the value for CMPLPMXSEL.
  * \param  select    select is of type ANASS_CMPLPMuxSelect.
  *                    This parameter can be any value of @ref ANASS_CMPLPMUXSELECT
  * \param  value     CMPSS LP Mux Sel
  *                    - uint8_t: 0,1,2,3,4,5,6
  */
static inline void ANASS_selectCMPLPMux (ANASS_CMPLPMuxSelect select, uint8_t value)
{
    if (ANASS_CMPLPMUX_SELECT_11 == select)
    {
        WRITE_REG(ANASS->CMPLPMXSEL1.WORDVAL, (uint32_t)(value << (uint32_t)ANASS_CMPLPMXSEL_CMP11LPMXSEL_S));
    }
    else
    {
        MODIFY_REG(ANASS->CMPLPMXSEL.WORDVAL, (uint32_t)(ANASS_CMPLPMXSEL_CMP1LPMXSEL_M << (uint32_t) select), \
                   (uint32_t)(value << (uint32_t)select));
    }
}

/**
  * \brief  Select the value for CMPHNMXSEL.
  * \param  select    select is of type ANASS_CMPHNMuxSelect.
  *                    This parameter can be can be any value of @ref ANASS_CMPHNMUXSELECT.
  * \param  value     value is 0 or 1.
  *                    - 0: clear
  *                    - 1: set
  */
static inline void ANASS_selectCMPHNMuxValue (ANASS_CMPHNMuxSelect select, bool value)
{
    if (value)
    {
        SET_BIT(ANASS->CMPHNMXSEL.WORDVAL, (uint32_t)select);
    }
    else
    {
        CLEAR_BIT(ANASS->CMPHNMXSEL.WORDVAL, (uint32_t)select);
    }
}

/**
  * \brief  Select the value for CMPLNMXSEL.
  * \param  select    select is of type ANASS_CMPLNMuxSelect.
  *                    This parameter can be can be any value of @ref ANASS_CMPLNMUXSELECT.
  * \param  value     value is 0 or 1.
  *                    - 0: clear
  *                    - 1: set
  */
static inline void ANASS_selectCMPLNMuxValue (ANASS_CMPLNMuxSelect select, bool value)
{
    if (value)
    {
        SET_BIT(ANASS->CMPLNMXSEL.WORDVAL, (uint32_t)select);
    }
    else
    {
        CLEAR_BIT(ANASS->CMPLNMXSEL.WORDVAL, (uint32_t)select);
    }
}

/**
  * \brief  Locks the analog reference control register.
  */
static inline void ANASS_lockANAREF (void)
{
    SET_BIT(ANASS->LOCK.WORDVAL, ANASS_LOCK_ANAREFCTL);
}

/**
  * \brief  Locks the CMPHPMXSEL control register.
  */
static inline void ANASS_lockCMPHPMux (void)
{
    SET_BIT(ANASS->LOCK.WORDVAL, ANASS_LOCK_CMPHPMXSEL);
}

/**
  * \brief  Locks the CMPLPMXSEL control register.
  */
static inline void ANASS_lockCMPLPMux (void)
{
    SET_BIT(ANASS->LOCK.WORDVAL, ANASS_LOCK_CMPLPMXSEL);
}

/**
  * \brief  Locks the CMPHNMXSEL control register.
  */
static inline void ANASS_lockCMPHNMux (void)
{
    SET_BIT(ANASS->LOCK.WORDVAL, ANASS_LOCK_CMPHNMXSEL);
}

/**
  * \brief  Locks the CMPLNMXSEL control register.
  */
static inline void ANASS_lockCMPLNMux (void)
{
    SET_BIT(ANASS->LOCK.WORDVAL, ANASS_LOCK_CMPLNMXSEL);
}

/**
  * \brief  Locks the CMPHPMXSEL1 control register.
  */
static inline void ANASS_lockCMPHPMux1 (void)
{
    SET_BIT(ANASS->LOCK.WORDVAL, ANASS_LOCK_CMPHPMXSEL1);
}

/**
  * \brief  Locks the CMPLPMXSEL1 control register.
  */
static inline void ANASS_lockCMPLPMux1 (void)
{
    SET_BIT(ANASS->LOCK.WORDVAL, ANASS_LOCK_CMPLPMXSEL1);
}

/**
  * \brief  Config the Internal test control register.
  * \param  internalNode    Decide which node connect to ADC internal test.
  *                          This parameter can be any value of @ref ANASS_InternalTestCtl
  */
static inline void ANASS_selectInternalTest (ANASS_InternalTestCtl internalNode)
{
    WRITE_REG(ANASS->INTERNALTESTCTL.WORDVAL, (ANASS_INTERNALTESTCTL_KEY | (uint32_t)internalNode));
}

/**
  * \brief  Config the  ADC global SOC force register.
  * \param  soc_Pos    Indicate which SOC is selected for global SW trigger.
  *                     This parameter can be any value of @ref ANASS_ADCGlobalSocForce
  * \param  enable     Decide whether select soc force global SW trigger or not.
  *                     - 0: Disable
  *                     - 1: Enable
  */
static inline void ANASS_configADCSocForceGlobal (ANASS_ADCGlobalSocForce soc_Pos, bool enable)
{
    if(enable)
    {
        SET_BIT(ANASS->ADCSOCFRCGB.WORDVAL, (uint32_t)(0x01 << (uint32_t)soc_Pos));
    }
    else
    {
        CLEAR_BIT(ANASS->ADCSOCFRCGB.WORDVAL, (uint32_t)(0x01 << (uint32_t)soc_Pos));
    }
}

/**
  * \brief  Select the  ADC global SOC force register.
  * \param  adc_Num    Indicate which ADC is selected for global SW trigger.
  *                     This parameter can be any value of @ref ANASS_ADCGlobalSocForceSelect
  * \param  enable     Decide whether select adc force global SW trigger or not.
  *                     - 0: Disable
  *                     - 1: Enable
  */
static inline void ANASS_selectADCSocForceGlobal (ANASS_ADCGlobalSocForceSelect adc_Num, bool enable)
{
    if(enable)
    {
        SET_BIT(ANASS->ADCSOCFRCGBSEL.WORDVAL, (uint32_t)adc_Num);
    }
    else
    {
        CLEAR_BIT(ANASS->ADCSOCFRCGBSEL.WORDVAL, (uint32_t)adc_Num);
    }
}

/**
  * \brief  Enable GPIO as AGPIO function.
  * \param  pin    Decide which GPIO select as AGPIO function.
  *                 This parameter can be any value of @ref ANASS_AGPIOCtrl
  */
static inline void ANASS_enableAGpio (ANASS_AGPIOCtrl pin)
{
    uint16_t pinPos = pin % 32;
    if(pin <= ANASS_AGPIOCTRL_GPIO_31 )
    {
        SET_BIT(ANASS->AGPIOCTRLA.WORDVAL, (uint32_t)(0x01UL << pinPos));
    }
    else if(pin == ANASS_AGPIOCTRL_GPIO_32 )
    {
        SET_BIT(ANASS->AGPIOCTRLB.WORDVAL, (uint32_t)(0x01UL << pinPos));
    }
    else if(pin >= ANASS_AGPIOCTRL_GPIO_198 )
    {
        SET_BIT(ANASS->AGPIOCTRLG.WORDVAL, (uint32_t)(0x01UL << pinPos));
    }
}

/**
  * \brief  Disable GPIO as AGPIO function.
  * \param  pin    Decide which GPIO disable AGPIO function.
  *                 This parameter can be any value of @ref ANASS_AGPIOCtrl
  */
static inline void ANASS_disableAGpio (ANASS_AGPIOCtrl pin)
{
    uint16_t pinPos = pin % 32;
    if(pin <= ANASS_AGPIOCTRL_GPIO_31 )
    {
        SET_BIT(ANASS->AGPIOCTRLA.WORDVAL, (uint32_t)(0x01UL << pinPos));
    }
    else if(pin == ANASS_AGPIOCTRL_GPIO_32 )
    {
        SET_BIT(ANASS->AGPIOCTRLB.WORDVAL, (uint32_t)(0x01UL << pinPos));
    }
    else if(pin >= ANASS_AGPIOCTRL_GPIO_198 )
    {
        SET_BIT(ANASS->AGPIOCTRLG.WORDVAL, (uint32_t)(0x01UL << pinPos));
    }
}

/**
  * \brief  Set ADC synchronous register.
  * \param  adc_Num    Indicate which ADC is selected for global SW trigger.
  *                     This parameter can be any value of @ref ANASS_ADCSync
  */
static inline void ANASS_setADCSync (ANASS_ADCSync adc_Num)
{
    SET_BIT(ANASS->ADCSYNC.WORDVAL, (uint32_t)adc_Num);
}


#ifdef __cplusplus
}
#endif


#endif /* __ANASS_H__ */
