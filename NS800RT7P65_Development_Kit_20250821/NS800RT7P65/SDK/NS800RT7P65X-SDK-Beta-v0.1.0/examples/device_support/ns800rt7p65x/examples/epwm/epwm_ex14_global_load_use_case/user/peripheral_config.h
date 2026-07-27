/**
 * @file       peripheral_config.h
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/18
 * @brief      Header file of peripheral_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/18|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#ifndef __PERIPHERAL_CONFIG_H__
#define __PERIPHERAL_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "NS800RTxxxx.h"
#include "system_NS800RT7xxx.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
/**************************** GPIO Configurations *****************************/
/* EPWM1_A - GPIO Settings */
#define GPIO_PIN_EPWM1_A                0
#define myEPWM1_EPWMA_GPIO              GPIO_0
#define myEPWM1_EPWMA_PIN_CONFIG        GPIO_0_EPWM1_A
/* EPWM1_B - GPIO Settings */
#define GPIO_PIN_EPWM1_B                1
#define myEPWM1_EPWMB_GPIO              GPIO_1
#define myEPWM1_EPWMB_PIN_CONFIG        GPIO_1_EPWM1_B
/* EPWM2_A - GPIO Settings */
#define GPIO_PIN_EPWM2_A                2
#define myEPWM2_EPWMA_GPIO              GPIO_2
#define myEPWM2_EPWMA_PIN_CONFIG        GPIO_2_EPWM2_A
/* EPWM2_B - GPIO Settings */
#define GPIO_PIN_EPWM2_B                3
#define myEPWM2_EPWMB_GPIO              GPIO_3
#define myEPWM2_EPWMB_PIN_CONFIG        GPIO_3_EPWM2_B
/* EPWM3_A - GPIO Settings */
#define GPIO_PIN_EPWM3_A                4
#define myEPWM3_EPWMA_GPIO              GPIO_4
#define myEPWM3_EPWMA_PIN_CONFIG        GPIO_4_EPWM3_A
/* EPWM3_B - GPIO Settings */
#define GPIO_PIN_EPWM3_B                5
#define myEPWM3_EPWMB_GPIO              GPIO_5
#define myEPWM3_EPWMB_PIN_CONFIG        GPIO_5_EPWM3_B
/* GPIO_12 - GPIO Settings */
#define myGPIO12                        GPIO_12
#define myGPIO12_GPIO_PIN_CONFIG        GPIO_12_GPIO12
/**************************** GPIO Configurations *****************************/

/**************************** EPWM Configurations *****************************/
//#define EPWM_TZ_INTERRUPT               1
#define myEPWM1_BASE                    EPWM1
#define myEPWM1_TBPRD                   250
#define myEPWM1_COUNTER_MODE            EPWM_COUNTER_MODE_UP_DOWN
#define myEPWM1_TBPHS                   0
#define myEPWM1_CMPA                    112
#define myEPWM1_CMPB                    112
#define myEPWM1_CMPC                    0
#define myEPWM1_CMPD                    0
#define myEPWM1_DBRED                   40
#define myEPWM1_DBFED                   40
#define myEPWM1_TZA_ACTION              EPWM_TZ_ACTION_HIGH_Z
#define myEPWM1_TZB_ACTION              EPWM_TZ_ACTION_HIGH_Z
#define myEPWM1_INTERRUPT_SOURCE        EPWM_INT_TBCTR_ZERO
#define myEPWM2_BASE                    EPWM2
#define myEPWM2_TBPRD                   250
#define myEPWM2_COUNTER_MODE            EPWM_COUNTER_MODE_UP_DOWN
#define myEPWM2_TBPHS                   167
#define myEPWM2_CMPA                    112
#define myEPWM2_CMPB                    112
#define myEPWM2_CMPC                    0
#define myEPWM2_CMPD                    0
#define myEPWM2_DBRED                   40
#define myEPWM2_DBFED                   40
#define myEPWM2_TZA_ACTION              EPWM_TZ_ACTION_LOW
#define myEPWM2_TZB_ACTION              EPWM_TZ_ACTION_LOW
#define myEPWM2_CBC_SOURCES             EPWM_TZ_SIGNAL_DCAEVT2
#define myEPWM2_TZ_INTERRUPT_SOURCES    EPWM_TZ_INTERRUPT_CBC
#define myEPWM2_INTERRUPT_SOURCE        EPWM_INT_TBCTR_DISABLED
#define myEPWM3_BASE                    EPWM3
#define myEPWM3_TBPRD                   250
#define myEPWM3_COUNTER_MODE            EPWM_COUNTER_MODE_UP_DOWN
#define myEPWM3_TBPHS                   167
#define myEPWM3_CMPA                    112
#define myEPWM3_CMPB                    112
#define myEPWM3_CMPC                    0
#define myEPWM3_CMPD                    0
#define myEPWM3_DBRED                   40
#define myEPWM3_DBFED                   40
#define myEPWM3_TZA_ACTION              EPWM_TZ_ACTION_LOW
#define myEPWM3_TZB_ACTION              EPWM_TZ_ACTION_LOW
#define myEPWM3_OSHT_SOURCES            EPWM_TZ_SIGNAL_OSHT1
#define myEPWM3_TZ_INTERRUPT_SOURCES    EPWM_TZ_INTERRUPT_OST
#define myEPWM3_INTERRUPT_SOURCE        EPWM_INT_TBCTR_DISABLED
/**************************** EPWM Configurations *****************************/

/************************* INPUT XBAR Configurations **************************/
#define myOUTPUTXBARBASE               (XBAR_TypeDef *)EPWMXBARA_BASE
#define myINPUTXBARBASE                (XBAR_TypeDef *)EPWMXBARA_BASE
#define myINPUTXBARINPUT0_SOURCE        (12U)    /* XBAR_INPUT_GPIO_A_12 */
#define myINPUTXBARINPUT0_INPUT         XBAR_INPUT1
/************************* INPUT XBAR Configurations **************************/

/******************* ****** EPWM XBAR Configurations **************************/
#define myEPWMXBARABASE                 (XBAR_TypeDef *)EPWMXBARA_BASE
#define myEPWMXBAR4_ENABLED_MUXES       XBAR_MUX00
/******************* ****** CMPSS Configurations **************************/
#define myCMPSS1_BASE                   CMPSS1
#define myCMPSS1_HIGH_COMP_BASE         CMPSS1
#define myCMPSS1_LOW_COMP_BASE          CMPSS1
#define CMPSS_INSRC_DAC                 (0x0000U)
#define CMPSS_INSRC_PIN                 (0x0001U)
#define CMPSS_RAMP_CLOCK_DIV1           (0x0U)
/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Functions
 ******************************************************************************/
void peripheral_init(void);
void EPWM_init(void);
void GPIO_init(void);
void INPUTXBAR_init(void);
void EPWMXBAR_init(void);
void sync_init(void);
void CMPSS_init(void);
void OUTPUTXBAR_init(void);


#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
