/**
 * @file       ecap_config.h
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/05/14
 * @brief      Header file of ecap_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/05/14|create this file.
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
 /* Input GPIO Settings */
#define myGPIO16                    GPIO_16
/* OUTPUTXBAR Configurations */
#define myINPUTXBARINPUT7_SOURCE    GPIO_PIN_16
#define myINPUTXBARINPUT7_INPUT     XBAR_INPUT7
/* ECAP Configurations */
#define myECAP1                     ECAP1


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/
void ECAP_init(void);
void myECAP1_init(void);
void GPIO_init(void);
void myOUTPUTXBAR7_init(void);
void OUTPUTXBAR_init(void);


#ifdef __cplusplus
}
#endif


#endif /* __EQEP_CONFIG_H__ */
