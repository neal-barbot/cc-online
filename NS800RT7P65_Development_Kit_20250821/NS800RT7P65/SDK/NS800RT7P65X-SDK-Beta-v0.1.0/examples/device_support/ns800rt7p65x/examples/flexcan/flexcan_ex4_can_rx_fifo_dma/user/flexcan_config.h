/**
 * @file       flexcan_config.h
 * @author     Gordon_zheng
 * @version    v1.0.0
 * @date       2025/05/20
 * @brief      Header file of flexcan_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Gordon_zheng|2025/05/20|Modify this file.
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
#include "edma.h"
#include "dmamux.h"


#define CAN_USING_INTERNAL_CLOCK    (0UL)
#define CAN_USING_EXTERNAL_OSC      (1UL)
#define CAN_CLOCK_SELECTION         CAN_USING_EXTERNAL_OSC

#define CAN_STD_RX_MSG_BUF_ID     (0UL)
#define CAN_STD_RX_MSG_BUF_LEN    (1UL)

#define CAN_STD_TX_MSG_BUF_ID     (1UL)
#define CAN_STD_TX_MSG_BUF_LEN    (1UL)

extern volatile uint32_t dmaDataBuf[4];
extern FLEXCANDRV_Type can1Drv;
extern void FLEXCAN_initGpio (void);
extern void FLEXCAN_initClock (void);
extern void FLEXCAN_initConfig (void);
extern void LegacyFifoDmaConfig (uint32_t *rxBufSrcAdd, uint32_t *rxBufDestAdd, uint8_t size);

#ifdef __cplusplus
}
#endif


#endif /* __FLEXCAN_CONFIG_H__ */
