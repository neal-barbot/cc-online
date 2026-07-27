/**
 * @file       lin_config.h
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/03/21
 * @brief      Header file of lin_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.1|Alex-J|2025/03/21|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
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
#define LIN_NUM_1           0U
#define LIN_NUM_2           1U

#define LIN_SELECT_NUM      LIN_NUM_1

#if (LIN_SELECT_NUM == LIN_NUM_1)
#define MY_LIN_DEF          LIN1
#elif (LIN_SELECT_NUM == LIN_NUM_2)
#define MY_LIN_DEF          LIN2
#endif

#define LIN_SLAVE_NO_FILTER               0U
#define LIN_SLAVE_WITH_FILTER_LIST        1U
#define LIN_SLAVE_WITH_FILTER_MASK        2U

#define LIN_SLAVE_FILTER_MODE             LIN_SLAVE_NO_FILTER

#if (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_WITH_FILTER_LIST)
#define MY_LIN_ID_0           0x03U
#define MY_LIN_ID_1           0x33U

#elif (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_WITH_FILTER_MASK)
#define MY_LIN_ID_0           0x35U
#define MY_LIN_ID_0_MASK      0x0BU

#endif


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

extern void LIN_slaveRecvData(LIN_TypeDef *lin, uint8_t *data, uint8_t size);

extern void LIN_initPin (void);

#if (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_NO_FILTER)
extern void LIN_initSlaveReceive (void);
#elif (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_WITH_FILTER_LIST)
extern void LIN_initSlaveRecvFilterList (void);
#elif (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_WITH_FILTER_MASK)
extern void LIN_initSlaveRecvFilterMask (void);
#endif


#ifdef __cplusplus
}
#endif


#endif /* __LIN_CONFIG_H__ */
