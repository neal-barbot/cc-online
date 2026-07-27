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

#define MY_LIN_ID_0           0x04U
#define MY_LIN_ID_1           0x34U


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

extern void LIN_initPin (void);

extern void LIN_initSlaveReceiveDma(void);

extern void DMA_init (void);

extern void DMA_config (uint8_t *pDar, uint8_t size);

extern void DMA_startTransfer (void);


#ifdef __cplusplus
}
#endif


#endif /* __LIN_CONFIG_H__ */
