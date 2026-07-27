/**
 * @file       peripheral_config.h
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/03
 * @brief      Header file of peripheral_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/03|create this file.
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
/* OUTPUTXBAR1 - GPIO Settings */
#define myOUTPUTXBAR0_OUTPUTXBAR_PIN_CONFIG GPIO_24_OUTPUTXBAR1
/* OUTPUTXBAR2 - GPIO Settings */
#define myOUTPUTXBAR1_OUTPUTXBAR_PIN_CONFIG GPIO_25_OUTPUTXBAR2
/* LEDs */
#define DEVICE_GPIO_PIN_LED1        GPIO_31             /* GPIO number for LED1 */
#define DEVICE_GPIO_PIN_LED2        GPIO_34             /* GPIO number for LED2 */
/**************************** GPIO Configurations *****************************/

/**************************** EPWM Configurations *****************************/
//#define EPWM_TZ_INTERRUPT               1
#define myEPWM1_BASE                    EPWM1
#define myEPWM1_TBPRD                   325
#define myEPWM1_COUNTER_MODE            EPWM_COUNTER_MODE_UP_DOWN
#define myEPWM1_TBPHS                   0
#define myEPWM1_CMPA                    178
#define myEPWM1_CMPB                    178
#define myEPWM1_CMPC                    0
#define myEPWM1_CMPD                    0
#define myEPWM1_DBRED                   20
#define myEPWM1_DBFED                   20
#define myEPWM1_TZA_ACTION              EPWM_TZ_ACTION_HIGH_Z
#define myEPWM1_TZB_ACTION              EPWM_TZ_ACTION_HIGH_Z
#define myEPWM1_INTERRUPT_SOURCE        EPWM_INT_TBCTR_ZERO
#define myEPWM2_BASE                    EPWM2
#define myEPWM2_TBPRD                   325
#define myEPWM2_COUNTER_MODE            EPWM_COUNTER_MODE_UP_DOWN
#define myEPWM2_TBPHS                   217
#define myEPWM2_CMPA                    178
#define myEPWM2_CMPB                    178
#define myEPWM2_CMPC                    0
#define myEPWM2_CMPD                    0
#define myEPWM2_DBRED                   20
#define myEPWM2_DBFED                   20
#define myEPWM2_TZA_ACTION              EPWM_TZ_ACTION_LOW
#define myEPWM2_TZB_ACTION              EPWM_TZ_ACTION_LOW
#define myEPWM2_CBC_SOURCES             EPWM_TZ_SIGNAL_DCAEVT2
#define myEPWM2_TZ_INTERRUPT_SOURCES    EPWM_TZ_INTERRUPT_CBC
#define myEPWM2_INTERRUPT_SOURCE        EPWM_INT_TBCTR_DISABLED
#define myEPWM3_BASE                    EPWM3
#define myEPWM3_TBPRD                   325
#define myEPWM3_COUNTER_MODE            EPWM_COUNTER_MODE_UP_DOWN
#define myEPWM3_TBPHS                   217
#define myEPWM3_CMPA                    178
#define myEPWM3_CMPB                    178
#define myEPWM3_CMPC                    0
#define myEPWM3_CMPD                    0
#define myEPWM3_DBRED                   20
#define myEPWM3_DBFED                   20
#define myEPWM3_TZA_ACTION              EPWM_TZ_ACTION_LOW
#define myEPWM3_TZB_ACTION              EPWM_TZ_ACTION_LOW
#define myEPWM3_OSHT_SOURCES            EPWM_TZ_SIGNAL_OSHT1
#define myEPWM3_TZ_INTERRUPT_SOURCES    EPWM_TZ_INTERRUPT_OST
#define myEPWM3_INTERRUPT_SOURCE        EPWM_INT_TBCTR_DISABLED
/**************************** EPWM Configurations *****************************/

/************************* INPUT XBAR Configurations **************************/
#define myOUTPUTXBARBASE           (XBAR_TypeDef *)EPWMXBARA_BASE
#define myINPUTXBARBASE            (XBAR_TypeDef *)EPWMXBARA_BASE
#define myINPUTXBARINPUT0_SOURCE    0
#define myINPUTXBARINPUT0_INPUT     XBAR_INPUT1
#define myINPUTXBARINPUT1_SOURCE    2
#define myINPUTXBARINPUT1_INPUT     XBAR_INPUT2
#define myOUTPUTXBAR0               XBAR_OUTPUT1
#define myOUTPUTXBAR1               XBAR_OUTPUT2
/************************* INPUT XBAR Configurations **************************/

/******************* ****** EPWM XBAR Configurations **************************/
#define myEPWMXBARABASE                 (XBAR_TypeDef *)EPWMXBARA_BASE

/******************* ****** EPWM XBAR Configurations **************************/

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
void OUTPUTXBAR_init(void);


#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
