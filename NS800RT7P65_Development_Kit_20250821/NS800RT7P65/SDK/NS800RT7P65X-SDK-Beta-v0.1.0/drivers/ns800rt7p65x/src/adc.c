/**
  * @file       adc.c
  * @author     wangyi
  * @version    v1.0.0
  * @date       2025/05/15
  * @brief      Function file for NS800RT7xxx adc module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|wangyi|2025/05/15|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#include "adc.h"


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
  * @brief  Configures the ADC module's reference mode and offset trim
  * @note   In this device, the bandgaps are common for all the ADC instances,
  *         hence common Vref configuration needs to be done for all the ADCs. This
  *         API configures same Vref configuration for all the supported ADCs in the device.
  * @param  base          ADC base address
  *                        - ADCA: ADC A base address
  *                        - ADCB: ADC B base address
  *                        - ADCC: ADC C base address
  * @param  refMode       ADC reference Mode
  *                        This parameter can be one of the following @ref ADC_ReferenceMode:
  * @param  refVoltage    ADC reference Voltage
  *                        This parameter can be one of the following @ref ADC_ReferenceVoltage:
  */
void ADC_setVREF (ADC_TypeDef *base, ADC_ReferenceMode refMode, ADC_ReferenceVoltage refVoltage)
{
    ANASS_TypeDef* mPtr = (ANASS_TypeDef*)ANASS_BASE;

    /* Analog reference mode selection */
    if (refMode == ADC_REFERENCE_INTERNAL)
    {
        CLEAR_BIT(mPtr->ANAREFCTL.BIT.ANAREFSEL, 0x1UL);
    }
    else if ((refMode == ADC_REFERENCE_EXTERNAL))
    {
        SET_BIT(mPtr->ANAREFCTL.BIT.ANAREFSEL, 0x1UL);
    }

    /* Analog reference voltage level selection */
    if (refVoltage == ADC_REFERENCE_1_65V)
    {
        CLEAR_BIT(mPtr->ANAREFCTL.BIT.ANAREF2P5SEL, 0x1UL);
	    MODIFY_REG(base->ANACTL.WORDVAL, ADC_ANACTL_SGAIN_Msk, ((0x1UL << ADC_ANACTL_SGAIN_Pos)));
    }
    else if ((refVoltage == ADC_REFERENCE_2_5V))
    {
        SET_BIT(mPtr->ANAREFCTL.BIT.ANAREF2P5SEL, 0x1UL);
		MODIFY_REG(base->ANACTL.WORDVAL, ADC_ANACTL_SGAIN_Msk, ((0x2UL << ADC_ANACTL_SGAIN_Pos)));
    }
    else if((refVoltage == ADC_REFERENCE_3_3V))
    {
        CLEAR_BIT(mPtr->ANAREFCTL.BIT.ANAREF2P5SEL, 0x1UL);
		MODIFY_REG(base->ANACTL.WORDVAL, ADC_ANACTL_SGAIN_Msk, ((0x2UL << ADC_ANACTL_SGAIN_Pos)));
    } 
    else 
    {
        CLEAR_BIT(mPtr->ANAREFCTL.BIT.ANAREF2P5SEL, 0x1UL);
		MODIFY_REG(base->ANACTL.WORDVAL, ADC_ANACTL_SGAIN_Msk, ((0x2UL << ADC_ANACTL_SGAIN_Pos)));
    }

    /* Only single-ended input mode is supported */
	  CLEAR_BIT(base->ANACTL.BIT.SDIF, 0x1UL);

    /* normal mode*/
    CLEAR_BIT(base->ANATRIM.BIT.DISH, 0x1UL);
//    CLEAR_BIT(base->ANATRIM.BIT.DISH_PGA, 0x1UL);

    /* Set ADC offset trim for the all the ADC instances*/
    ADC_setOffsetTrimAll(refMode, refVoltage);
}

/**
  * @brief  Configures the offset trim for the desired ADC instance
  * @note   This function loads the offset trims for the desired ADC instance.
  * @param  base       ADC base address
  *                     - ADCA: ADC A base address
  *                     - ADCB: ADC B base address
  *                     - ADCC: ADC C base address
  * @param  refMode    ADC reference Mode
  *                     This parameter can be one of the following @ref ADC_ReferenceMode:
  */
void ADC_setOffsetTrim (ADC_TypeDef *base, ADC_ReferenceMode refMode)
{
    /* Configures the offset trim for the desired ADC instance */
    if (refMode == ADC_REFERENCE_INTERNAL)
    {
        MODIFY_REG(base->TRIMPN.WORDVAL, ADC_ADCTRIM_TRIMOFFSET_MASK,
                   (((8UL | (1UL << 5UL)) << 8UL) & ADC_ADCTRIM_TRIMOFFSET_MASK));
    }
}

/**
  * @brief  Configures All the offset trim for all the ADC instances
  * @note   This function loads the offset trims for all the ADC instances.
  * @param  refMode       ADC reference Mode
  *                        This parameter can be one of the following @ref ADC_ReferenceMode:
  * @param  refVoltage    ADC reference Voltage
  *                        This parameter can be one of the following @ref ADC_ReferenceVoltage:
  */
void ADC_setOffsetTrimAll (ADC_ReferenceMode refMode, ADC_ReferenceVoltage refVoltage)
{
    uint32_t offsetShiftVal;

    /* Offset trim for internal VREF 3.3V is unique and stored in upper byte. */
    if ((refMode == ADC_REFERENCE_INTERNAL) && (refVoltage == ADC_REFERENCE_3_3V))
    {
        offsetShiftVal = 8U;
    }
    else
    {
        offsetShiftVal = 0U;
    }
    MODIFY_REG(ADCA->TRIMPN.WORDVAL, ADC_ADCTRIM_TRIMOFFSET_MASK, ((offsetShiftVal << 8UL) & ADC_ADCTRIM_TRIMOFFSET_MASK));

    MODIFY_REG(ADCB->TRIMPN.WORDVAL, ADC_ADCTRIM_TRIMOFFSET_MASK, ((offsetShiftVal << 8UL) & ADC_ADCTRIM_TRIMOFFSET_MASK));

    MODIFY_REG(ADCC->TRIMPN.WORDVAL, ADC_ADCTRIM_TRIMOFFSET_MASK, ((offsetShiftVal << 8UL) & ADC_ADCTRIM_TRIMOFFSET_MASK));
}

/**
  * @brief  Sets the windowed trip limits for a PPB.
  * @note   This function sets the windowed trip limits for a PPB. These values set
  *         the digital comparator trip high and low limits.
  *         The trip limits are used to determine when the PPB is tripped.
  * @param  base           ADC base address
  *                         - ADCA: ADC A base address
  *                         - ADCB: ADC B base address
  *                         - ADCC: ADC C base address
  * @param  ppbNumber      ADC PPB Number
  *                         This parameter can be one of the following @ref ADC_PPBNumbe:
  * @param  sybol          ADC PPB Symbol
  *                         This parameter can be one of the following @ref ADC_PPBSymbol:
  * @param  tripHiLimit    ADC PPB Trip Hi Limit,tripHiLimit is the value is the digital comparator trip high limit.
  * @param  tripLoLimit    ADC PPB Trip Lo Limit,tripLoLimit is the value is the digital comparator trip low limit.
  */
void ADC_setPPBTripLimits (ADC_TypeDef *base, ADC_PPBNumber ppbNumber, ADC_PPBSymbol sybol, uint32_t tripHiLimit, uint32_t tripLoLimit)
{
    MODIFY_REG(TYPE32(&(base->PPB1TRIPHI.WORDVAL) + (ppbNumber * 6UL)), ADC_PPBTRIP_SYBOL_MASK, \
               ((sybol << ADC_PPBTRIPSIGN_OFFSET) & ADC_PPBTRIP_SYBOL_MASK));
    MODIFY_REG(TYPE32(&(base->PPB1TRIPHI.WORDVAL) + (ppbNumber * 6UL)), ADC_PPBTRIP_MASK, (tripHiLimit & ADC_PPBTRIP_MASK));

    MODIFY_REG(TYPE32(&(base->PPB1TRIPLO.WORDVAL) + (ppbNumber * 6UL)), ADC_PPBTRIP_SYBOL_MASK, \
               ((sybol << ADC_PPBTRIPSIGN_OFFSET) & ADC_PPBTRIP_SYBOL_MASK));
    MODIFY_REG(TYPE32(&(base->PPB1TRIPLO.WORDVAL) + (ppbNumber * 6UL)), ADC_PPBTRIP_MASK, (tripLoLimit & ADC_PPBTRIP_MASK));
}


/**
  * \brief  Configures the trigger repeater.
  * \param  base         ADC base address
  *                       - ADCA: ADC A base address
  *                       - ADCB: ADC B base address
  *                       - ADCC: ADC C base address
  * \param  repInstance  ADC repeater instance
  *             
  * \param  config    ADC desired repeater configuration
  * 
  * \return None
  * 
  */
void
ADC_configureRepeater(ADC_TypeDef *base, uint16_t repInstance,
                      ADC_RepeaterConfig *config)
{

    __IO uint32_t *addr;
	
    addr = (uint32_t *)(&(base->REP1CTL.WORDVAL) + ((uint32_t)repInstance * 4U));

    MODIFY_REG(*addr, (ADC_REP1CTL_TRIGGER_Msk | ADC_REP1CTL_MODE_Msk | ADC_REP1CTL_SYNCINSEL_Msk), \
                      (((uint32_t)config->repMode) |
                      ((uint32_t)config->repTrigger << ADC_REP1CTL_TRIGGER_Pos) |
                      ((uint32_t)config->repSyncin << ADC_REP1CTL_SYNCINSEL_Pos)));	

    MODIFY_REG(TYPE32(&(base->REP1N.WORDVAL)), (ADC_REP1N_NSEL_Msk), \
                      (config->repCount));							

    MODIFY_REG(TYPE32(&(base->REP1PHASE.WORDVAL)), (ADC_REP1PHASE_PHASE_Msk), \
                      (config->repPhase));						
                      													
    MODIFY_REG(TYPE32(&(base->REP1SPREAD.WORDVAL)), (ADC_REP1SPREAD_SPREAD_Msk), \
                      (config->repSpread));																			

}
