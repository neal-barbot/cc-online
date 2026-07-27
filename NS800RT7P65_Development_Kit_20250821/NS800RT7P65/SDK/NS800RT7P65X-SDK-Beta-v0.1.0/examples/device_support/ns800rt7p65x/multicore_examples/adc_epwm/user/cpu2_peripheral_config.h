/**
 * @file       peripheral_config.h
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/07/02
 * @brief      Header file of peripheral_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/07/02|create this file.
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

/**************************** EPWM Configurations *****************************/
#define myEPWM1_BASE                EPWM1
#define myEPWM1_TBPRD               5200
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

/* ADC Configurations */
#define myADC_SAMPLE_WINDOW         8U
#define myADC0_BASE                 ((ADC_TypeDef *)ADCA_BASE)
#define myADC0_RESULT_BASE          ADCARESULT_BASE
#define myADC0_SOC0                 ADC_SOC_NUMBER0
#define myADC0_FORCE_SOC0           ADC_FORCE_SOC0
#define myADC0_TRIGGER_SOURCE_SOC0  ADC_TRIGGER_SW_ONLY
#define myADC0_CHANNEL_SOC0         ADC_CH_ADCIN0
#define myADC0_SOC1                 ADC_SOC_NUMBER1
#define myADC0_FORCE_SOC1           ADC_FORCE_SOC1
#define myADC0_TRIGGER_SOURCE_SOC1  ADC_TRIGGER_SW_ONLY
#define myADC0_CHANNEL_SOC1         ADC_CH_ADCIN1

/**************************** GPIO Configurations *****************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Functions
 ******************************************************************************/
void EPWM_init(void);
void ADC1_init(void);


#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
