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
 /* OUTPUTXBAR3 - GPIO Settings */
#define ECAP_APWM_GPIO5                     GPIO_5
#define GPIO_PIN_OUTPUTXBAR3                5
#define myOUTPUTXBAR0_OUTPUTXBAR_GPIO       5
#define myOUTPUTXBAR0_OUTPUTXBAR_PIN_CONFIG GPIO_5_OUTPUTXBAR3
/* ECAP Configurations */
#define myECAP0                             ECAP1

/* OUTPUTXBAR Configurations */
#define myOUTPUTXBAR0                       XBAR_OUTPUT3
#define myOUTPUTXBAR0_ENABLED_MUXES         (XBAR_MUX00)

/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/
void ECAP_init(void);
void myECAP0_init(void);
void GPIO_init(void);
void myOUTPUTXBAR0_init(void);
void Board_init(void);
void OUTPUTXBAR_init(void);
void PinMux_init(void);


#ifdef __cplusplus
}
#endif


#endif /* __EQEP_CONFIG_H__ */
