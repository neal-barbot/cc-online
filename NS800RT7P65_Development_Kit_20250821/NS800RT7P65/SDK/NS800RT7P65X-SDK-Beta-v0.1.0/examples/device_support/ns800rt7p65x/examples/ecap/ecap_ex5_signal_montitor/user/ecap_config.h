/**
 * @file       ecap_config.h
 * @author     Alex-J
 * @version    v1.0.1
 * @date       2025/05/28
 * @brief      Header file of ecap_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|shizequn|2025/03/18|Modify this file.
 * v1.0.1|Alex-J|2025/05/28|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#ifndef __ECAP_CONFIG_H__
#define __ECAP_CONFIG_H__


#ifdef __cplusplus
extern "C" {
#endif

#include "NS800RTxxxx.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
 /* OUTPUTXBAR3 - GPIO Settings */
#define myINPUTXBARINPUT0_SOURCE            GPIO_PIN_16
#define myINPUTXBARINPUT0_INPUT             XBAR_INPUT7

/* ECAP Configurations */
#define myECAP                             ECAP1

/* EPWM Configurations */
#define myEPWM                             EPWM1

/* EPWMXBAR0 Configurations */
#define myEPWMXBAR0                         XBAR_TRIPA1




/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/
void Peripheral_init (void);
void ECAP_init (void);
void GPIO_init (void);
void INPUTXBAR_init (void);
void myINPUTXBARINPUT0_init (void);
void SYNC_init (void);
void EPWM_init (void);
void EPWMXBAR_init (void);


#ifdef __cplusplus
}
#endif


#endif /* __ECAP_CONFIG_H__ */
