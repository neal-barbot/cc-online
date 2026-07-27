/**
  * @file       NS800RT7xxx_TI_clb.h
  * @author     Favian
  * @version    v1.0.0
  * @date       2025/05/12
  * @brief      Header file for NS800RT7xxx clb module(TI).
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|Favian|2025/05/12|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __NS800RT7XXX_TI_CLB_H__
#define __NS800RT7XXX_TI_CLB_H__


#ifdef __cplusplus
extern "C" {
#endif


#if defined (NS800RT7P65X)
  #include "NS800RT7P65x.h"
#endif


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define CLB_configSPIBufferLoadSignal    CLB_configDataFIFOLoadSignal
#define CLB_configSPIBufferShift         CLB_configDataFIFOLoadShift
#define CLB_disableSPIBufferAccess       CLB_disableDataFIFOAccess
#define CLB_enableSPIBufferAccess        CLB_enableDataFIFOAccess


#ifdef __cplusplus
}
#endif


#endif /* __NS800RT7XXX_TI_CLB_H__ */
