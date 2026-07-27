/**
 * @file       ecap_config.h
 * @author     Alex-J
 * @version    v1.0.1
 * @date       2025/03/18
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
#define DEVICE_SYSCLK_FREQ                  200000000U  //200MHz
#define PWM_FREQUENCY                       10000U      // 10 Khz
#define PWM_DUTY                            0.5f        // 50% duty
#define PWM_PHASE_SHIFT                     0.3f        // 30% Phase shift
#define PWM_PRD_VAL                         DEVICE_SYSCLK_FREQ / PWM_FREQUENCY
#define PWM_CMP_VAL                         (uint32_t)(PWM_DUTY * PWM_PRD_VAL)
#define PWM_PHASE_VAL                       (uint32_t)(PWM_PHASE_SHIFT * PWM_PRD_VAL)

/* OUTPUTXBAR3 - GPIO Settings */
#define ECAP0_APWM_GPIO5                    GPIO_5
#define GPIO_PIN_OUTPUTXBAR3                5
#define myOUTPUTXBAR0_OUTPUTXBAR_GPIO       5
#define myOUTPUTXBAR0_OUTPUTXBAR_PIN_CONFIG GPIO_5_OUTPUTXBAR3
/* OUTPUTXBAR4 - GPIO Settings */
#define ECAP1_APWM_GPIO6                    GPIO_6
#define GPIO_PIN_OUTPUTXBAR4                6
#define myOUTPUTXBAR1_OUTPUTXBAR_GPIO       6
#define myOUTPUTXBAR1_OUTPUTXBAR_PIN_CONFIG GPIO_6_OUTPUTXBAR4
/* ECAP Configurations */
#define myECAP0                             ECAP1
#define myECAP0_SIGNAL_MUNIT_BASE           ECAP1SIGNALMONITORING_BASE
#define myECAP1                             ECAP2
#define myECAP1_SIGNAL_MUNIT_BASE           ECAP2SIGNALMONITORING_BASE
/* OUTPUTXBAR Configurations */
#define myOUTPUTXBAR0                       XBAR_OUTPUT3
#define myOUTPUTXBAR0_ENABLED_MUXES         (XBAR_MUX00)
#define myOUTPUTXBAR1                       XBAR_OUTPUT4
#define myOUTPUTXBAR1_ENABLED_MUXES         (XBAR_MUX02)


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/
void ECAP_init(void);
void myECAP0_init(void);
void myECAP1_init(void);
void myECAP_GPIO_init(void);
void myOUTPUTXBAR0_init(void);
void myOUTPUTXBAR1_init(void);
void OUTPUTXBAR_init(void);


#ifdef __cplusplus
}
#endif


#endif /* __ECAP_CONFIG_H__ */
