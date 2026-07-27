/**
 * @file       ecap_config.h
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
 * v1.0.0|wangyi|2025/03/18|Modify this file.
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

#define myADC1_BASE                 ((ADC_TypeDef *)ADCC_BASE)
#define myADC1_RESULT_BASE          ADCCRESULT_BASE
#define myADC1_SOC0                 ADC_SOC_NUMBER0
#define myADC1_FORCE_SOC0           ADC_FORCE_SOC0
#define myADC1_TRIGGER_SOURCE_SOC0  ADC_TRIGGER_EPWM1_SOCA
#define myADC1_CHANNEL_SOC0         ADC_CH_ADCIN2
#define myADC1_SOC1                 ADC_SOC_NUMBER1
#define myADC1_FORCE_SOC1           ADC_FORCE_SOC1
#define myADC1_TRIGGER_SOURCE_SOC1  ADC_TRIGGER_EPWM1_SOCA
#define myADC1_CHANNEL_SOC1         ADC_CH_ADCIN3
#define myADC1_SOC2                 ADC_SOC_NUMBER2
#define myADC1_FORCE_SOC2           ADC_FORCE_SOC2
#define myADC1_TRIGGER_SOURCE_SOC2  ADC_TRIGGER_EPWM1_SOCA
#define myADC1_CHANNEL_SOC2         ADC_CH_ADCIN4

/* EPWM Configurations */

/* GPIO Configurations */


//ATTR
#define DMA_TCD_TO_ATTR_DSIZE_S     0U
#define DMA_TCD_TO_ATTR_DSIZE_M     0x7U
#define DMA_TCD_TO_ATTR_DMOD_S      3U
#define DMA_TCD_TO_ATTR_DMOD_M      0xF8U
#define DMA_TCD_TO_ATTR_SSIZE_S     8U
#define DMA_TCD_TO_ATTR_SSIZE_M     0x700U
#define DMA_TCD_TO_ATTR_SMOD_S      11U
#define DMA_TCD_TO_ATTR_SMOD_M      0xF800U

/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/
void peripheral_init(void);
void EPWM_init(void);
void myADC0_init(void);
void myADC1_init(void);
void ADC_init(void);


#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
