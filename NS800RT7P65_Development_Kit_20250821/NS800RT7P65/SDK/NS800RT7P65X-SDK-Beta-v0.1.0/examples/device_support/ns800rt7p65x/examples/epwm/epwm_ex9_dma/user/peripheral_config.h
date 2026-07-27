/**
 * @file       peripheral_config.h
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/09
 * @brief      Header file of peripheral_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/09|create this file.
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
/* EPWM1_B - GPIO Settings */
#define GPIO_PIN_EPWM1_B                    1
#define myEPWM1_EPWMB_GPIO                  GPIO_1
#define myEPWM1_EPWMB_PIN_CONFIG            GPIO_1_EPWM1_B
/**************************** GPIO Configurations *****************************/

/**************************** EPWM Configurations *****************************/
//#define EPWM_TZ_INTERRUPT                   1
#define myEPWM1_BASE                        EPWM1
#define myEPWM1_TBPRD                       20000U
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
#define EPWM_O_TBPRD                        0x18C
#define EPWM_O_CMPA                         0x1AA
/**************************** DMA Configurations *****************************/
#define EDMA_CHANNEL_0                      0
#define EDMA_CHANNEL_1                      1

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Functions
 ******************************************************************************/
void peripheral_init(void);
void EPWM_init(void);
void GPIO_init(void);


#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
