/**
  * @file       dcc.c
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
#include  "dcc.h"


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
 * @brief  Set the Clock DCC monitor function
 * @param  dcc       DCC pointer to DCC_TypeDef structure
 *                    - DCC: DCC base address index
 * @param  refclk    DCC CR register REFCLK_SEL value
 *                    - This parameter can be any value of @ref DCC_CLKSOURCENUM
 * @param  calClk    DCC CR register CALCLK_SEL value
 *                    - This parameter can be any value of @ref DCC_CLKSOURCENUM
 * @param  rstEn     DCC CR register RST_IE value
 *                    - This parameter can be any value of @ref DCC_MODE
 * @param  refCon    DCC DCC_REFCNT register value
 *                    - This parameter can be any value from 0~0xFFFFFFFF
 * @param  htCr      DCC DCC_REFCNT register value
 *                    - This parameter can be any value from 0~0xFFFFFFFF
 * @param  ltCr      DCC DCC_REFCNT register value
 *                    - This parameter can be any value from 0~0xFFFFFFFF
 * @return Returns the DCC monitor mode status set whether success
 *                    - uint8_t : 0x66: set success
 *                                0x55: set fasle
 */
uint8_t DCC_setClockMonitor (DCC_TypeDef *dcc, DCC_ClkSourceNum refClk, DCC_ClkSourceNum calClk, \
                             DCC_Mode rstEn, uint32_t refCon, uint32_t htCr, uint32_t ltCr)
{
    if (refClk != calClk)
    {
        /* Set Reference clock, set Calibration clock, set DCCEN  */ 
        SET_BIT(dcc->CR.WORDVAL, (refClk << DCC_CR_REFCLK_SEL_S) | \
               (calClk << DCC_CR_CALCLK_SEL_S) | DCC_CR_CLKEN);
        WRITE_REG(dcc->REFCON.WORDVAL, refCon);
        WRITE_REG(dcc->HTCR.WORDVAL, htCr);
        WRITE_REG(dcc->LTCR.WORDVAL, ltCr);
        /* Set Monitor Mode */ 
        SET_BIT(dcc->CR.WORDVAL, DCC_CR_MON_EN);
        
        if (rstEn == DCC_INTERRTUP_MODE)
        {
            /* disable reset-mode */ 
            CLEAR_BIT(dcc->CR.WORDVAL, DCC_CR_RST_IE);
            /* select interrupt-mode */ 
            SET_BIT(dcc->CR.WORDVAL, DCC_CR_IRQ_EN);
        }
        else
        {
            /* enable reset-mode */
            SET_BIT(dcc->CR.WORDVAL, DCC_CR_RST_IE);
            /* disable interrupt-mode */ 
            CLEAR_BIT(dcc->CR.WORDVAL, DCC_CR_IRQ_EN);
        }
        /* Start */
        SET_BIT(dcc->CR.WORDVAL, DCC_CR_TRIM_START);
    }
    else
    {
        return 0x55UL;
    }
    return 0x66UL;
}

/**
 * @brief  Set the Clock DCC trim function
 * @param  dcc          DCC pointer to DCC_TypeDef structure
 *                       - DCC: DCC base address index
 * @param  refclk       DCC CR register REFCLK_SEL value
 *                       - This parameter can be any value of @ref DCC_CLKSOURCENUM
 * @param  calClk       DCC CR register CALCLK_SEL value
 *                       - This parameter can be any value of @ref DCC_CLKSOURCENUM
 * @param  refCon       DCC DCC_REFCNT register value
 *                       - This parameter can be any value from 0~0xFFFFFFFF
 * @param  irqEnable    DCC CR register IRQ_EN value
 *                       - 0:DISABLE IRQ
 *                       - 1:ENABLE IRQ
 * @return Returns the DCC trim mode status set whether success
 *                       - uint8_t : 0x66: set success
 *                                   0x55: set fasle
 */
uint8_t DCC_setClockTrim (DCC_TypeDef *dcc, DCC_ClkSourceNum refClk, DCC_ClkSourceNum calClk, \
                          uint32_t refCon, bool irqEnable)
{
    if (refClk != calClk)
    {
        /* Clear DCC Mode register */
        CLEAR_BIT(dcc->CR.WORDVAL, DCC_CR_MON_EN);
        /* disable reset-mode */ 
        CLEAR_BIT(dcc->CR.WORDVAL, DCC_CR_RST_IE);
        /* Set Reference clock, set Calibration clock, set Trim Mode */
        SET_BIT(dcc->CR.WORDVAL, (refClk << DCC_CR_REFCLK_SEL_S) | \
               (calClk << DCC_CR_CALCLK_SEL_S) | DCC_CR_CLKEN );
        /* Set value to REFCON register the start data */
        WRITE_REG(dcc->REFCON.WORDVAL, refCon);
        /* If DCC need set interrupt function */
        if (irqEnable)
        {
            /* select interrupt-mode enable */ 
            SET_BIT(dcc->CR.WORDVAL, DCC_CR_IRQ_EN);
        }
        else
        {
            /* disable interrupt-mode */ 
            CLEAR_BIT(dcc->CR.WORDVAL, DCC_CR_IRQ_EN);
        }
        /* Start to trim mode clock counting */ 
        SET_BIT(dcc->CR.WORDVAL, DCC_CR_TRIM_START);
    }
    else
    {
        return 0x55UL;
    }
    return 0x66UL;
}
