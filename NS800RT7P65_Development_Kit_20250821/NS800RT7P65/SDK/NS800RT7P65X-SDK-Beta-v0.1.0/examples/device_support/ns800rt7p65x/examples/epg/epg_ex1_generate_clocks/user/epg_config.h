/**
 * @file       epg_config.h
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/05/27
 * @brief      Header file of epg_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.1|Alex-J|2025/05/27|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#ifndef __EPG_CONFIG_H__
#define __EPG_CONFIG_H__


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

/**
 * \brief  Board EPG Initialization.
 * \note   Call this function in the application to initialize the EPG
 *         on the board.
 */
void EPG_init (void);


#ifdef __cplusplus
}
#endif


#endif /* __EPG_CONFIG_H__ */
