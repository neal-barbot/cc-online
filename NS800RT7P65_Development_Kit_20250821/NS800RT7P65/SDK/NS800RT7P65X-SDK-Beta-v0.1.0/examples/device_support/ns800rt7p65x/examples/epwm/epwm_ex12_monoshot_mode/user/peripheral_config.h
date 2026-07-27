/**
 * @file       peripheral_config.h
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/05/30
 * @brief      Header file of peripheral_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/05/30|create this file.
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
#define GPIO_PIN_EPWM1_A            0
#define myEPWM1_EPWMA_GPIO          GPIO_0
#define myEPWM1_EPWMA_PIN_CONFIG    GPIO_0_EPWM1_A
/* EPWM2_A - GPIO Settings */
#define GPIO_PIN_EPWM2_A            2
#define myEPWM2_EPWMA_GPIO          GPIO_2
#define myEPWM2_EPWMA_PIN_CONFIG    GPIO_2_EPWM2_A
/**************************** GPIO Configurations *****************************/

/**************************** EPWM Configurations *****************************/
#define myEPWM1_BASE                EPWM1
#define myEPWM1_TBPRD               2000
#define myEPWM1_COUNTER_MODE        EPWM_COUNTER_MODE_UP_DOWN
#define myEPWM1_TBPHS               0
#define myEPWM1_CMPA                50
#define myEPWM1_CMPB                1950
#define myEPWM1_CMPC                0
#define myEPWM1_CMPD                0
#define myEPWM1_DBRED               0
#define myEPWM1_DBFED               0
#define myEPWM1_TZA_ACTION          EPWM_TZ_ACTION_HIGH_Z
#define myEPWM1_TZB_ACTION          EPWM_TZ_ACTION_HIGH_Z
#define myEPWM1_INTERRUPT_SOURCE    EPWM_INT_TBCTR_ZERO
#define myEPWM2_BASE                EPWM2
#define myEPWM2_TBPRD               2000
#define myEPWM2_COUNTER_MODE        EPWM_COUNTER_MODE_UP_DOWN
#define myEPWM2_TBPHS               0
#define myEPWM2_CMPA                50
#define myEPWM2_CMPB                50
#define myEPWM2_CMPC                0
#define myEPWM2_CMPD                0
#define myEPWM2_DBRED               0
#define myEPWM2_DBFED               0
#define myEPWM2_TZA_ACTION          EPWM_TZ_ACTION_HIGH_Z
#define myEPWM2_TZB_ACTION          EPWM_TZ_ACTION_HIGH_Z
#define myEPWM2_INTERRUPT_SOURCE    EPWM_INT_TBCTR_ZERO
/**************************** EPWM Configurations *****************************/

/**************************** XBAR Configurations *****************************/
#define myINPUTXBARBASE             (XBAR_TypeDef *)EPWMXBARA_BASE
#define myINPUTXBARINPUT0_SOURCE    2U    /* XBAR_INPUT_GPIO_A_12 */
#define myINPUTXBARINPUT0_INPUT     XBAR_INPUT5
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
void sync_init(void);

#ifndef __XBAR_H__

#define XBAR_INPUT_GPIO_A_02    2U
#define XBAR_INPUT5             4U

static inline void XBAR_setInputPin (XBAR_TypeDef *xbar, uint32_t input, uint32_t pin)
{
      MODIFY_REG(xbar->INPUTXSEL[input].WORDVAL, XBAR_INPUTXSEL_SELECT_Msk, pin);
}

#endif

#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
