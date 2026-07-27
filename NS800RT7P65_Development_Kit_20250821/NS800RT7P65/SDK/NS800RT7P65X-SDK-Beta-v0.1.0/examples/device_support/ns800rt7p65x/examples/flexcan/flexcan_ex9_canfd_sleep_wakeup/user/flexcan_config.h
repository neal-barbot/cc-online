/**
 * @file       flexcan_config.h
 * @author     Gordon_zheng
 * @version    v1.0.0
 * @date       2025/05/24
 * @brief      Header file of flexcan_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Gordon_zheng|2025/05/24|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#ifndef __FLEXCAN_CONFIG_H__
#define __FLEXCAN_CONFIG_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"
#include "device.h"


#define CAN_USING_INTERNAL_CLOCK    (0UL)
#define CAN_USING_EXTERNAL_OSC      (1UL)
#define CAN_CLOCK_SELECTION         CAN_USING_EXTERNAL_OSC

#define CAN_FD_RX_MSG_BUF_ID     (0UL)
#define CAN_FD_RX_MSG_BUF_LEN    (1UL)

#define CAN_FD_TX_MSG_BUF_ID     (1UL)
#define CAN_FD_TX_MSG_BUF_LEN    (1UL)


extern FLEXCANDRV_Type canfdDrv;
extern void FLEXCAN_initCanfdGpio(void);
extern void FLEXCAN_initCanfdClock(void);
extern void FLEXCAN_initCanfdConfig(void);



#ifdef __cplusplus
}
#endif


#endif /* __FLEXCAN_CONFIG_H__ */
