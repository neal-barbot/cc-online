/**
 * @file       peripheral_config.h
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/05/28
 * @brief      Header file of peripheral_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/05/28|create this file.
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
#define GPIO_PIN_EPWM1_A                    0
#define myEPWM1_EPWMA_GPIO                  GPIO_0
#define myEPWM1_EPWMA_PIN_CONFIG            GPIO_0_EPWM1_A
/* EPWM2_A - GPIO Settings */
#define GPIO_PIN_EPWM2_A                    2
#define myEPWM2_EPWMA_GPIO                  GPIO_2
#define myEPWM2_EPWMA_PIN_CONFIG            GPIO_2_EPWM2_A
/* GPIO_12 - GPIO Settings */
#define myGPIO12                            GPIO_12
#define myGPIO12_GPIO_PIN_CONFIG            GPIO_12_GPIO12
/**************************** GPIO Configurations *****************************/

/**************************** EPWM Configurations *****************************/
//#define EPWM_TZ_INTERRUPT                   1
#define myEPWM1_BASE                        EPWM1
#define myEPWM1_TBPRD                       12000
#define myEPWM1_COUNTER_MODE                EPWM_COUNTER_MODE_UP_DOWN
#define myEPWM1_TBPHS                       0
#define myEPWM1_CMPA                        6000
#define myEPWM1_CMPB                        0
#define myEPWM1_CMPC                        0
#define myEPWM1_CMPD                        0
#define myEPWM1_DBRED                       0
#define myEPWM1_DBFED                       0
#define myEPWM1_TZA_ACTION                  EPWM_TZ_ACTION_HIGH
#define myEPWM1_TZB_ACTION                  EPWM_TZ_ACTION_HIGH_Z
#define myEPWM1_OSHT_SOURCES                EPWM_TZ_SIGNAL_OSHT1
#define myEPWM1_TZ_INTERRUPT_SOURCES        EPWM_TZ_INTERRUPT_OST
#define myEPWM1_INTERRUPT_SOURCE            EPWM_INT_TBCTR_DISABLED

#define myEPWM2_BASE                        EPWM2
#define myEPWM2_TBPRD                       6000
#define myEPWM2_COUNTER_MODE                EPWM_COUNTER_MODE_UP_DOWN
#define myEPWM2_TBPHS                       0
#define myEPWM2_CMPA                        3000
#define myEPWM2_CMPB                        0
#define myEPWM2_CMPC                        0
#define myEPWM2_CMPD                        0
#define myEPWM2_DBRED                       0
#define myEPWM2_DBFED                       0
#define myEPWM2_TZA_ACTION                  EPWM_TZ_ACTION_HIGH
#define myEPWM2_TZB_ACTION                  EPWM_TZ_ACTION_HIGH_Z
#define myEPWM2_CBC_SOURCES                 EPWM_TZ_SIGNAL_CBC1
#define myEPWM2_TZ_INTERRUPT_SOURCES        EPWM_TZ_INTERRUPT_CBC
#define myEPWM2_INTERRUPT_SOURCE            EPWM_INT_TBCTR_DISABLED
/**************************** EPWM Configurations *****************************/

/**************************** XBAR Configurations *****************************/
#define myINPUTXBARBASE                     (XBAR_TypeDef *)EPWMXBARA_BASE
#define myINPUTXBARINPUT0_SOURCE            12U    /* XBAR_INPUT_GPIO_A_12 */
#define myINPUTXBARINPUT0_INPUT             XBAR_INPUT1
/**************************** XBAR Configurations *****************************/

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

#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
