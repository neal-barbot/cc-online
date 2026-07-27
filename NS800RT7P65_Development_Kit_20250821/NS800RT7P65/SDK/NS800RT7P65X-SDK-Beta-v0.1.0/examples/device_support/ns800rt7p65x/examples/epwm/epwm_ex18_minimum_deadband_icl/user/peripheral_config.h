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
/* EPWM5_A - GPIO Settings */
#define GPIO_PIN_EPWM5_A                8
#define myEPWM5_EPWMA_GPIO              GPIO_8
#define myEPWM5_EPWMA_PIN_CONFIG        GPIO_8_EPWM5_A
/* EPWM5_B - GPIO Settings */
#define GPIO_PIN_EPWM5_B                9
#define myEPWM5_EPWMB_GPIO              GPIO_9
#define myEPWM5_EPWMB_PIN_CONFIG        GPIO_9_EPWM5_B
/* GPIO_12 - GPIO Settings */
#define myGPIO12                        GPIO_12
#define myGPIO12_GPIO_PIN_CONFIG        GPIO_12_GPIO12
/**************************** GPIO Configurations *****************************/

/**************************** EPWM Configurations *****************************/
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
#define myEPWM5_BASE                    EPWM5
#define myEPWM4_NO_MINDB_BASE           EPWM2
#define myEPWM5_NO_ICL_BASE             EPWM3
/******************* ****** EPWM XBAR Configurations **************************/
#define myICLXBARBASE                 (XBAR_TypeDef *)ICLXBAR_BASE
#define myICLXBARINPUT0_INPUT     XBAR_INPUT1
#define myICLXBARINPUT1_INPUT     XBAR_INPUT2
#define myICLXBARINPUT0_SOURCE    XBAR_ICL_EPWM4A_MINDB
#define myICLXBARINPUT1_SOURCE    XBAR_ICL_EPWM4B_MINDB
/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Functions
 ******************************************************************************/
void peripheral_init(void);
void EPWM_init(void);
void GPIO_init(void);
void ICLXBAR_init(void);
void sync_init(void);


#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
