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
/**************************** GPIO Configurations *****************************/
/* EPWM1_A - GPIO Settings */
#define GPIO_PIN_EPWM1_A            0
#define myEPWM1_EPWMA_GPIO          GPIO_0
#define myEPWM1_EPWMA_PIN_CONFIG    GPIO_0_EPWM1_A
/* EPWM1_B - GPIO Settings */
#define GPIO_PIN_EPWM1_B            1
#define myEPWM1_EPWMB_GPIO          GPIO_1
#define myEPWM1_EPWMB_PIN_CONFIG    GPIO_1_EPWM1_B
/**************************** GPIO Configurations *****************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Functions
 ******************************************************************************/
void GPIO_init(void);
void Device_enablePeripheralsInDualCore(void);



#ifdef __cplusplus
}
#endif


#endif /* __PERIPHERAL_CONFIG_H__ */
