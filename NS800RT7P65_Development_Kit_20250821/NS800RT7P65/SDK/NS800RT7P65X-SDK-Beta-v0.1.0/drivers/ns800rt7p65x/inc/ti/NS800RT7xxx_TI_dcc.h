/**
  * @file       NS800RT7xxx_TI_dcc.h
  * @author     bilang.xiong
  * @version    v1.0.0
  * @date       2025/05/20
  * @brief      Header file for NS800RT7xxx dcc module(TI).
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|bilang.xiong|2025/05/20|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __NS800RT7XXX_TI_DCC_H__
#define __NS800RT7XXX_TI_DCC_H__


#ifdef __cplusplus
extern "C" {
#endif


#if defined (NS800RT7P65X)
  #include "NS800RT7P65x.h"
#endif


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/* The following are defines for the DCC register offsets */
#define DCC_O_CR        (0x00UL)    /* CR */
#define DCC_O_REFCON    (0x04UL)    /* REFCON */
#define DCC_O_REFCNT    (0x08UL)    /* REFCNT */
#define DCC_O_CALCNT    (0x0CUL)    /* CALCNT */
#define DCC_O_IFR       (0x10UL)    /* IFR */
#define DCC_O_ICLR      (0x14UL)    /* ICLR */
#define DCC_O_HTCR      (0x1CUL)    /* HTCR */
#define DCC_O_LTCR      (0x20UL)    /* LTCR */

/* The following are defines for the bit fileds in the CR register */
#define DCC_CR_TRIM_START      (0x1UL)
#define DCC_CR_REFCLK_SEL_S    (1UL)
#define DCC_CR_REFCLK_SEL_M    (0x3EUL)
#define DCC_CR_MON_EN          (0x80UL)
#define DCC_CR_RST_IE          (0x100UL)
#define DCC_CR_CLKEN           (0x200UL)
#define DCC_CR_IRQ_EN          (0x400UL)
#define DCC_CR_CALCLK_SEL_S    (11UL)
#define DCC_CR_CALCLK_SEL_M    (0xF800UL)

/* The following are defines for the bit fileds in the REFCON register */
#define DCC_REFCON_RCNTVAL_S    (0UL)
#define DCC_REFCON_RCNTVAL_M    (0xFFFFFFFFUL)

/* The following are defines for the bit fileds in the REFCNT register */
#define DCC_REFCNT_REFCNT_S    (0UL)
#define DCC_REFCNT_REFCNT_M    (0xFFFFFFFFUL)

/* The following are defines for the bit fileds in the CALCNT register */
#define DCC_CALCNT_CALCNT_S    (0UL)
#define DCC_CALCNT_CALCNT_M    (0xFFFFFFFFUL)

/* The following are defines for the bit fileds in the IFR register */
#define DCC_IFR_STOP          (0x1UL)
#define DCC_IFR_CALCNT_OVF    (0x2UL)
#define DCC_IFR_CLK_FAULT     (0x4UL)

/* The following are defines for the bit fileds in the ICLR register */
#define DCC_ICLR_CLK_FAULT_CLR    (0x2UL)

/* The following are defines for the bit fileds in the HTCR register */
#define DCC_HTCR_HTCR_S    (0UL)
#define DCC_HTCR_HTCR_M    (0xFFFFFFFFUL)

/* The following are defines for the bit fileds in the LTCR register */
#define DCC_LTCR_LTCR_S    (0UL)
#define DCC_LTCR_LTCR_M    (0xFFFFFFFFUL)


#ifdef __cplusplus
}
#endif


#endif   /* __NS800RT7XXX_TI_DCC_H__ */
