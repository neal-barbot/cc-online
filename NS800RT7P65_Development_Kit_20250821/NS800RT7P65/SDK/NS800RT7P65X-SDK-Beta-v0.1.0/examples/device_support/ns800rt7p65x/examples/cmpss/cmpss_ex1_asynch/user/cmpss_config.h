/**
 * @file       cmpss_config.h
 * @author     wangxin
 * @version    v1.0.0
 * @date       2025/03/21
 * @brief      Header file of lin_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.1|wangxin|2025/03/21|Modify this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#ifndef __LIN_CONFIG_H__
#define __LIN_CONFIG_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/


extern void CMPSS_initPin (void);
extern void CMPSS_init(void);
extern void OUTPUTXBAR_init(void);
extern void initEPWM(void);

#ifdef __cplusplus
}
#endif


#endif /* __LIN_CONFIG_H__ */
