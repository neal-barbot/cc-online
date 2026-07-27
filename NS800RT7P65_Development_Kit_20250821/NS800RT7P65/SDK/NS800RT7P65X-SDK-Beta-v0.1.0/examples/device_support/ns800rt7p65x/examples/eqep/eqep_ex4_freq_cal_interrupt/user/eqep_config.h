/**
 * @file       eqep_config.h
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/05/27
 * @brief      Header file of eqep_config.c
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

#ifndef __EQEP_CONFIG_H__
#define __EQEP_CONFIG_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define myEQEP                 EQEP3
#define myEQEP_IRQn            EQEP3_IRQn


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * \brief  Board EQEP1 Initialization.
 * \note   Call this function in the application to initialize the EQEP1
 *         on the board.
 */
void EQEP_init (void);


#ifdef __cplusplus
}
#endif


#endif /* __EQEP_CONFIG_H__ */
