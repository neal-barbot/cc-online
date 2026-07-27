/**
  * @file       dcc.h
  * @author     bilang.xiong
  * @version    v1.0.0
  * @date       2025/05/20
  * @brief      Function file for NS800RT7xxx dcc module.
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
#ifndef __DCC_H__
#define __DCC_H__


#ifdef __cplusplus
extern "C"
{
#endif


#include "NS800RTxxxx.h"
#if defined (NS800RT7P65X)
  #include "NS800RT7xxx_TI_dcc.h"
#endif

#include <stdbool.h>


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/** @defgroup DCC_EXPORTED_TYPES DCC Exported Types
  * @{
  * @brief Macro definitions are used with all files publicly about 'DCC' module.
  */
  
/** @defgroup DCC_CLKSOURCENUM DCC definition about clock sourec
  * @{
  * @brief  Macro definitions about the bit fields in the DCC CR register definition.
  * @note   Values that can be passed to as the \e DCC_setClockRefAndCalSel().
  */
typedef enum {
    DCC_CLK_MIRC1 = 0U,        /*!< DCC CLK MIRC1 */
    DCC_CLK_MIRC2,             /*!< DCC CLK MIRC2 */
    DCC_CLK_LIRC,              /*!< DCC CLK LIRC */
    DCC_CLK_HXT,               /*!< DCC CLK HXT */
    DCC_CLK_PLL,               /*!< DCC CLK PLL */
    DCC_CLK_INPUT15,           /*!< DCC CLK INPUT15 */
    DCC_CLK_INPUT16,           /*!< DCC CLK INPUT16 */
    DCC_CLK_AUXCLKIN,          /*!< DCC CLK AUXCLKIN */
    DCC_CLK_CPU1_SYSCLK,       /*!< DCC CLK CPU1_SYSCLK */
    DCC_CLK_CPU2_SYSCLK,       /*!< DCC CLK CPU2_SYSCLK */
    DCC_CLK_DMA1CLK,           /*!< DCC CLK DMA1CLK */
    DCC_CLK_DMA2CLK,           /*!< DCC CLK DMA2CLK */
    DCC_CLK_EPWMCLK,           /*!< DCC CLK EPWMCLK */
    DCC_CLK_SPI_UART_CLK,      /*!< DCC CLK SPI and UART Clock */
    DCC_CLK_ADC_CLK,           /*!< DCC CLK ADC Clock */
    DCC_CLK_IWDG1_CPU1,        /*!< DCC CLK IWDG1CLK (CPU1) */
    DCC_CLK_IWDG1_CPU2,        /*!< DCC CLK IWDG1CLK (CPU2) */
    DCC_CLK_IWDG2,             /*!< DCC CLK IWDG2CLK */
    DCC_CLK_WWDG_CPU1,         /*!< DCC CLK WWDGCLK (CPU1) */
    DCC_CLK_WWDG_CPU2,         /*!< DCC CLK WWDGCLK (CPU2) */
    DCC_CLK_CAN1,              /*!< DCC CLK CAN1CLK */
    DCC_CLK_CANFD1,            /*!< DCC CLK CANFD1CLK */
    DCC_CLK_CANFD2,            /*!< DCC CLK CANFD2CLK */
    DCC_CLK_FLASH,             /*!< DCC CLK FLASH Clock */
    DCC_CLK_INPUT11,           /*!< DCC CLK INPUT11 */
    DCC_CLK_INPUT12,           /*!< DCC CLK INPUT12 */
} DCC_ClkSourceNum;


/**
  * @}
  */

/** @defgroup DCC_FAULTINT DCC definition about fault flag
  * @{
  * @brief  Macro definitions about the bit fields in the DCC IFR/ICLR register definition.
  * @note   Values that can be passed to as the \e DCC inturrupt DCC_INT.
  */
typedef enum {
    DCC_CLK_MIRC1_INT = 0U,        /*!< DCC CLK MIRC1 */
    DCC_CLK_MIRC2_INT,             /*!< DCC CLK MIRC2 */
    DCC_CLK_LIRC_INT,              /*!< DCC CLK LIRC */
    DCC_CLK_HXT_INT,               /*!< DCC CLK HXT */
    DCC_CLK_PLL_INT,               /*!< DCC CLK PLL */
    DCC_CLK_INPUT15_INT,           /*!< DCC CLK INPUT15 */
    DCC_CLK_INPUT16_INT,           /*!< DCC CLK INPUT16 */
    DCC_CLK_AUXCLKIN_INT,          /*!< DCC CLK AUXCLKIN */
    DCC_CLK_CPU1_SYSCLK_INT,       /*!< DCC CLK CPU1_SYSCLK */
    DCC_CLK_CPU2_SYSCLK_INT,       /*!< DCC CLK CPU2_SYSCLK */
    DCC_CLK_DMA1CLK_INT,           /*!< DCC CLK DMA1CLK */
    DCC_CLK_DMA2CLK_INT,           /*!< DCC CLK DMA2CLK */
    DCC_CLK_EPWMCLK_INT,           /*!< DCC CLK EPWMCLK */
    DCC_CLK_SPI_UART_CLK_INT,      /*!< DCC CLK SPI and UART Clock */
    DCC_CLK_ADC_CLK_INT,           /*!< DCC CLK ADC Clock */
    DCC_CLK_IWDG1_CPU1_INT,        /*!< DCC CLK IWDG1CLK (CPU1) */
    DCC_CLK_IWDG1_CPU2_INT,        /*!< DCC CLK IWDG1CLK (CPU2) */
    DCC_CLK_IWDG2_INT,             /*!< DCC CLK IWDG2CLK */
    DCC_CLK_WWDG_CPU1_INT,         /*!< DCC CLK WWDGCLK (CPU1) */
    DCC_CLK_WWDG_CPU2_INT,         /*!< DCC CLK WWDGCLK (CPU2) */
    DCC_CLK_CAN1_INT,              /*!< DCC CLK CAN1CLK */
    DCC_CLK_CANFD1_INT,            /*!< DCC CLK CANFD1CLK */
    DCC_CLK_CANFD2_INT,            /*!< DCC CLK CANFD2CLK */
    DCC_CLK_FLASH_INT,             /*!< DCC CLK FLASH Clock */
    DCC_CLK_INPUT11_INT,           /*!< DCC CLK INPUT11 */
    DCC_CLK_INPUT12_INT            /*!< DCC CLK INPUT12 */
} DCC_FaultInt;

/**
  * @}
  */

/** @defgroup DCC_STATEFLAG DCC definition about DCC fualt flag
  * @{
  * @brief  Macro definitions about the bit fields in the DCC IFR register definition.
  * @note   Values that can be passed to as the \e DCC_setClockRefAndCalSel() DCC_STATE.
  */
typedef enum {
    DCC_STOP_STATE          = 0x1U,           /*!< DCC STOP STATE */ 
    DCC_CALCNT_OVF_STATE    = 0x2U,           /*!< DCC CALCNT OVF STATE */
    DCC_CLK_FAULT_STATE     = 0x4U,           /*!< CLOCK FAULT STATE */
    DCC_ALL_FAULT_STATE     = 0x7U
} DCC_StateFlag;

/**
  * @}
  */

/** @defgroup DCC_MODE DCC interrupt or reset mode definition
  * @{
  * @brief  Macro definitions about the bit fields in the DCC CR register definition.
  * @note   Values that can be passed to as the \e DCC_setClockMonitor().
  */
typedef enum {
    DCC_INTERRTUP_MODE = 0U,    /*!< DCC INTERRTUP MODE */
    DCC_RESET_MODE              /*!< DCC RESET MODE */
} DCC_Mode;

/**
  * @}
  */

/**
  * @}
  */


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/
/**
 * \brief  Get the CALCNT register bits value
 * \param  dcc    DCC pointer to DCC_TypeDef structure
 *                 - DCC: DCC base address index
 * \return Returns the REFCNT register uint32_t data
 */
static inline uint32_t DCC_getCalCntValue (DCC_TypeDef *dcc)
{
    return READ_REG(dcc->CALCNT.WORDVAL);
}

/**
 * \brief  Get the REFCNT register bits value
 * \param  dcc    DCC pointer to DCC_TypeDef structure
 *                 - DCC: DCC base address index
 * \return Returns the REFCNT register uint32_t data
 */
static inline uint32_t DCC_getRefCntValue (DCC_TypeDef *dcc)
{
    return READ_REG(dcc->REFCNT.WORDVAL);
}

/**
 * \brief  DCC start counting with CR register start bit
 * \param  dcc    DCC pointer to DCC_TypeDef structure
 *                 - DCC: DCC base address index
 */
static inline void DCC_startCounting (DCC_TypeDef *dcc)
{
    /* Start */ 
    SET_BIT(dcc->CR.WORDVAL, DCC_CR_TRIM_START);
}

/**
 * \brief  DCC stop counting with CR register start bit
 * \param  dcc    DCC pointer to DCC_TypeDef structure
 *                 - DCC: DCC base address index
 */
static inline void DCC_stopCounting (DCC_TypeDef *dcc)
{
    /* Stop */ 
    CLEAR_BIT(dcc->CR.WORDVAL, DCC_CR_TRIM_START);
}

/**
 * \brief  Get the IFR register state value
 * \param  dcc     DCC pointer to DCC_TypeDef structure
 *                  - DCC: DCC base address index
 * \param  flag    Monitor parameter about DCC state flag
 *                  - This parameter can be any value of @ref DCC_STATEFLAG
 * \return Returns the status of DCC IFR states flag:
 *                  - 1 : flag was set
 *                  - 0 : flag was not set
 */
static inline bool DCC_getStatusFlags (DCC_TypeDef *dcc, DCC_StateFlag flag)
{
    return READ_BIT(dcc->IFR.WORDVAL, flag);
}

/**
 * \brief  Clear the IFR register bits
 * \param  dcc     DCC pointer to DCC_TypeDef structure
 *                  - DCC: DCC base address index
 * \param  flag    Monitor parameter about DCC state flag
 *                  - This parameter can be any value of @ref DCC_STATEFLAG
 */
static inline void DCC_clearStatusFlags (DCC_TypeDef *dcc, DCC_StateFlag flag)
{
    SET_BIT(dcc->ICLR.WORDVAL, flag);
}

/**
 * \brief  Set the REFCON register bits
 * \param  dcc     DCC pointer to DCC_TypeDef structure
 *                  - DCC: DCC base address index
 * \param  data    Counting initial value
 *                  - This parameter can be any value from 0~0xFFFFFFFF
 */
static inline void DCC_setREFCON (DCC_TypeDef *dcc, uint32_t data)
{
    /* Set value to REFCON register */
    WRITE_REG(dcc->REFCON.WORDVAL, data);
}

/**
 * \brief  Set the HTCR register bits
 * \param  dcc     DCC pointer to DCC_TypeDef structure
 *                  - DCC: DCC base address index
 * \param  data    Higher limit range data
 *                  - This parameter can be any value from 0~0xFFFFFFFF
 */
static inline void DCC_setHTCR (DCC_TypeDef *dcc, uint32_t data)
{
    /* Set value to REFCON register */
    WRITE_REG(dcc->HTCR.WORDVAL, data);
}

/**
 * \brief  Set the LTCR register bits
 * \param  dcc     DCC pointer to DCC_TypeDef structure
 *                  - DCC: DCC base address index
 * \param  data    Lower limit range data
 *                  - This parameter can be any value from 0~0xFFFFFFFF
 */
static inline void DCC_setLTCR (DCC_TypeDef *dcc, uint32_t data)
{
    /* Set value to REFCON register */
    WRITE_REG(dcc->LTCR.WORDVAL, data);
}

/**
 * \brief  Set the DCC to monitor mode register bits
 * \param  base      DCC pointer to DCC_TypeDef structure
 *                    - DCC: DCC base address index
 * \param  refclk    Monitor parameter about reference clock
 *                    - This parameter can be any value of @ref DCC_CLKSOURCEENUM
 * \param  calclk    Monitor parameter about calibration clock 
 *                    - This parameter can be any value of @ref DCC_CLKSOURCEENUM
 */
static inline void DCC_setMonitorMode (DCC_TypeDef *dcc, DCC_ClkSourceNum refClk, DCC_ClkSourceNum calClk)
{
    /* Set Reference & Calibration clock */ 
    if (refClk != calClk)
    {
        CLEAR_BIT(dcc->CR.WORDVAL, DCC_CR_CALCLK_SEL_M | DCC_CR_REFCLK_SEL_M | \
                  DCC_CR_MON_EN | DCC_CR_CLKEN);
        SET_BIT(dcc->CR.WORDVAL, (refClk << DCC_CR_REFCLK_SEL_S) | \
               (calClk << DCC_CR_CALCLK_SEL_S) | DCC_CR_MON_EN | DCC_CR_CLKEN);
    }
}

/**
 * \brief  Set the DCC to trim mode register bits
 * \param  base      DCC pointer to DCC_TypeDef structure
 *                    - DCC: DCC base address index
 * \param  refclk    Trim parameter about reference clock
 *                    - This parameter can be any value of @ref DCC_CLKSOURCEENUM
 * \param  calclk    Trim parameter about calibration clock
 *                    - This parameter can be any value of @ref DCC_CLKSOURCEENUM
 */
static inline void DCC_setTrimMode (DCC_TypeDef *dcc, DCC_ClkSourceNum refclk, DCC_ClkSourceNum calclk)
{
    /* Set Reference & Calibration clock */ 
    if (refclk != calclk)
    {
        CLEAR_BIT(dcc->CR.WORDVAL, DCC_CR_CALCLK_SEL_M | DCC_CR_REFCLK_SEL_M | \
                  DCC_CR_MON_EN | DCC_CR_CLKEN);
        SET_BIT(dcc->CR.WORDVAL, (refclk << DCC_CR_REFCLK_SEL_S) | \
               (calclk << DCC_CR_CALCLK_SEL_S) | DCC_CR_CLKEN);
    }
}

/**
 * \brief  DCC enable interrupt register in DCC module 
 * \param  dcc    DCC pointer to DCC_TypeDef structure
 *                 - DCC: DCC base address index
 */
static inline void DCC_enableInterrupt (DCC_TypeDef *dcc)
{
    CLEAR_BIT(dcc->CR.WORDVAL, (DCC_CR_RST_IE | DCC_CR_IRQ_EN));
    SET_BIT(dcc->CR.WORDVAL, DCC_CR_IRQ_EN);
}

/**
 * \brief  DCC disable interrupt register in DCC module 
 * \param  dcc    DCC pointer to DCC_TypeDef structure
 *                 - DCC: DCC base address index
 */
static inline void DCC_disableInterrupt (DCC_TypeDef *dcc)
{
    CLEAR_BIT(dcc->CR.WORDVAL, (DCC_CR_RST_IE | DCC_CR_IRQ_EN));
}

/**
 * \brief  Set the DCC to monitor mode function
 * \param  dcc       DCC pointer to DCC_TypeDef structure
 *                    - DCC: DCC base address index
 * \param  refclk    DCC CR register REFCLK_SEL value
 *                    - This parameter can be any value of @ref DCC_CLKSOURCENUM
 * \param  calClk    DCC CR register CALCLK_SEL value
 *                    - This parameter can be any value of @ref DCC_CLKSOURCENUM
 * \param  rstEn     DCC CR register RST_IE value
 *                    - This parameter can be any value of @ref DCC_MODE
 * \param  refCon    DCC DCC_REFCNT register value
 *                    - This parameter can be any value from 0~0xFFFFFFFF
 * \param  htCr      DCC DCC_REFCNT register value
 *                    - This parameter can be any value from 0~0xFFFFFFFF
 * \param  ltCr      DCC DCC_REFCNT register value
 *                    - This parameter can be any value from 0~0xFFFFFFFF
 * @return Returns the DCC monitor mode status set whether success 
 *                    - uint8_t : 0x66: set success
 *                                0x55: set fasle
 */
extern uint8_t DCC_setClockMonitor (DCC_TypeDef *dcc, DCC_ClkSourceNum refClk, DCC_ClkSourceNum calClk, \
                                    DCC_Mode rstEn, uint32_t refCon, uint32_t htCr, uint32_t ltCr);

/**
 * \brief  Set the Clock DCC trim function
 * \param  dcc          DCC pointer to DCC_TypeDef structure
 *                       - DCC: DCC base address index
 * \param  refclk       DCC CR register REFCLK_SEL value
 *                       - This parameter can be any value of @ref DCC_CLKSOURCENUM
 * \param  calClk       DCC CR register CALCLK_SEL value
 *                       - This parameter can be any value of @ref DCC_CLKSOURCENUM
 * \param  refCon       DCC DCC_REFCNT register value
 *                       - This parameter can be any value from 0~0xFFFFFFFF
 * \param  irqEnable    DCC CR register IRQ_EN value
 *                       - 0:DISABLE IRQ
 *                       - 1:ENABLE IRQ
 * \return Returns the DCC trim mode status set whether success 
 *                       - uint8_t : 0x66: set success
 *                                   0x55: set fasle
 */
extern uint8_t DCC_setClockTrim (DCC_TypeDef *dcc, DCC_ClkSourceNum refClk, DCC_ClkSourceNum calClk, \
                                 uint32_t refCon, bool irqEnable);


#ifdef __cplusplus
}
#endif


#endif /* __DCC_H__ */
