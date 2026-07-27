/**
 * @file       peripheral_config.h
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/04
 * @brief      Header file of peripheral_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/04|create this file.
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
/**************************** EPWM Configurations *****************************/

/**************************** XBAR Configurations *****************************/
#define myEPWMXBAR0                         (XBAR_TypeDef *)EPWMXBARA_BASE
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
void EPWMXBAR_init(void);

#ifndef __XBAR_H__

#define XBAR_INPUT_GPIO_A_12    12U
#define XBAR_INPUT1             0U

static inline void XBAR_setInputPin (XBAR_TypeDef *xbar, uint32_t input, uint32_t pin)
{
      MODIFY_REG(xbar->INPUTXSEL[input].WORDVAL, XBAR_INPUTXSEL_SELECT_Msk, pin);
}

#endif

#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
