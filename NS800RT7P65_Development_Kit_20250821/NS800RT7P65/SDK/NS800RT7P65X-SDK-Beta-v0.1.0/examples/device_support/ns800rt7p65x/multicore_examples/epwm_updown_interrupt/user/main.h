/**
 * @file       main.h
 * @author     yangjun, Alex-J
 * @version    v1.0.1
 * @date       2025/03/03
 * @brief      Header file of main.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2024/09/29|create this file.
 * v1.0.1|Alex-J|2025/03/03|Modify this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#ifndef __MAIN_H__
#define __MAIN_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "board.h"
#include "common.h"
#if(DUAL_CORE_NUMBER == 1)
#include "cpu1_peripheral_config.h"
#endif
#if(DUAL_CORE_NUMBER == 2)
#include "cpu2_peripheral_config.h"
#endif
#include "device.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/




#ifdef __cplusplus
}
#endif


#endif /* __MAIN_H__ */
