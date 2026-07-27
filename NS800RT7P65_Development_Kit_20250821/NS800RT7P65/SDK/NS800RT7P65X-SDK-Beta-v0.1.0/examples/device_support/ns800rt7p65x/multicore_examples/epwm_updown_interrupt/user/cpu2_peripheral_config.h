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
#define myEPWM2_BASE                EPWM2
#define myEPWM2_TBPRD               5200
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
/**************************** GPIO Configurations *****************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Functions
 ******************************************************************************/
void peripheral_init(void);
void EPWM_init(void);


#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
