/**
 * @file       peripheral_config.h
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/02
 * @brief      Header file of peripheral_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/02|create this file.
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
/* EPWM4_A - GPIO Settings */
#define GPIO_PIN_EPWM4_A                6
#define myEPWM4_EPWMA_GPIO              GPIO_6
#define myEPWM4_EPWMA_PIN_CONFIG        GPIO_6_EPWM4_A
/* EPWM4_B - GPIO Settings */
#define GPIO_PIN_EPWM4_B                7
#define myEPWM4_EPWMB_GPIO              GPIO_7
#define myEPWM4_EPWMB_PIN_CONFIG        GPIO_7_EPWM4_B
/* EPWM6_A - GPIO Settings */
#define GPIO_PIN_EPWM6_A                10
#define myEPWM6_EPWMA_GPIO              GPIO_10
#define myEPWM6_EPWMA_PIN_CONFIG        GPIO_10_EPWM6_A
/* EPWM6_B - GPIO Settings */
#define GPIO_PIN_EPWM6_B                11
#define myEPWM6_EPWMB_GPIO              GPIO_11
#define myEPWM6_EPWMB_PIN_CONFIG        GPIO_11_EPWM6_B
/* EPWM8_A - GPIO Settings */
#define GPIO_PIN_EPWM8_A                14
#define myEPWM8_EPWMA_GPIO              GPIO_14
#define myEPWM8_EPWMA_PIN_CONFIG        GPIO_14_EPWM8_A
/* EPWM8_B - GPIO Settings */
#define GPIO_PIN_EPWM8_B                15
#define myEPWM8_EPWMB_GPIO              GPIO_15
#define myEPWM8_EPWMB_PIN_CONFIG        GPIO_15_EPWM8_B
/* GPIO_24 - GPIO Settings */
#define myGPIO24                        GPIO_24
#define myGPIO24_GPIO_PIN_CONFIG        GPIO_24_GPIO24
/* GPIO_25 - GPIO Settings */
#define myGPIO25                        GPIO_25
#define myGPIO25_GPIO_PIN_CONFIG        GPIO_25_GPIO24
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
#define myEPWM4_BASE                    EPWM4
#define myEPWM6_BASE                    EPWM6
#define myEPWM8_BASE                    EPWM8
/**************************** EPWM Configurations *****************************/

/************************* INPUT XBAR Configurations **************************/

/************************* INPUT XBAR Configurations **************************/

/******************* ****** EPWM XBAR Configurations **************************/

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
void sync_init(void);


#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
