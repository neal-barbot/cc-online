/**
 * @file       peripheral_config.h
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/03/18
 * @brief      Header file of peripheral_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|wangyi|2025/03/18|create this file.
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
/* ADC Configurations */

#define myADC_SAMPLE_WINDOW         8U
#define myADC0_BASE                 ADCA
#define myADC0_RESULT_BASE          ADCARESULT_BASE
#define myADC0_SOC0                 ADC_SOC_NUMBER0
#define myADC0_FORCE_SOC0           ADC_FORCE_SOC0
#define myADC0_TRIGGER_SOURCE_SOC0  ADC_TRIGGER_SW_ONLY
#define myADC0_CHANNEL_SOC0         ADC_CH_ADCIN0
#define myADC0_SOC1                 ADC_SOC_NUMBER1
#define myADC0_FORCE_SOC1           ADC_FORCE_SOC1
#define myADC0_TRIGGER_SOURCE_SOC1  ADC_TRIGGER_SW_ONLY
#define myADC0_CHANNEL_SOC1         ADC_CH_ADCIN1

/* EPWM Configurations */

/* GPIO Configurations */
#define myGPIO0                     GPIO_PIN_0

/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/
void peripheral_init(void);
void ADC_init(void);
void myADC0_init(void);
void GPIO_init(void);
void myGPIO0_init(void);
void INPUTXBAR_init(void);
void myINPUTXBARINPUT0_init(void);

#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
