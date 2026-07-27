/**
  * @file       dac.h
  * @author     bilang.xiong
  * @version    v1.0.0
  * @date       2025/5/20
  * @brief      Header file for NS800RT7xxx dac module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|bilang.xiong|2025/5/20|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __DAC_H__
#define __DAC_H__


#ifdef __cplusplus
extern "C" {
#endif


#if defined (NS800RT7P65X)
  #include "NS800RTxxxx.h"
  #include "NS800RT7xxx_TI_dac.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/** @defgroup DAC_EXPORTED_TYPES DAC Exported Types
  * @{
  * @brief  Macro definitions are used with all files publicly about 'DAC' module.
  */

/** @defgroup DAC_LOADMODE DAC Load Mode
  * @{
  * @brief  Values that can be passed to DAC_setLoadMode() as the \e mode parameter.
  */
typedef enum {
    DAC_LOAD_SYSCLK  = 0U,    /*!< Load on next the SYSCLK rising edge */
    DAC_LOAD_PWMSYNC = 4U     /*!< Load on next PWMSYNC specified by SYNCSEL */
} DAC_LoadMode;

/**
  * @}
  */

/** @defgroup DAC_EPWMSYSNCSEL DAC EPWMxSYNC Signal Select
  * @{
  * @brief  Values that can be passed to DAC_setPWMSyncSignal() as the \e pwmSignal parameter.
  */
typedef enum {
    DAC_SYNCSEL_EPWM1 = 0U,    /*!< Load on next EPWM1SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM2,         /*!< Load on next EPWM2SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM3,         /*!< Load on next EPWM3SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM4,         /*!< Load on next EPWM4SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM5,         /*!< Load on next EPWM5SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM6,         /*!< Load on next EPWM6SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM7,         /*!< Load on next EPWM7SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM8,         /*!< Load on next EPWM8SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM9,         /*!< Load on next EPWM9SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM10,        /*!< Load on next EPWM10SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM11,        /*!< Load on next EPWM11SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM12,        /*!< Load on next EPWM12SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM13,        /*!< Load on next EPWM13SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM14,        /*!< Load on next EPWM14SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM15,        /*!< Load on next EPWM15SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM16,        /*!< Load on next EPWM16SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM17,        /*!< Load on next EPWM17SYNCPER specified by SYNCSEL */
    DAC_SYNCSEL_EPWM18         /*!< Load on next EPWM18SYNCPER specified by SYNCSEL */
} DAC_EpwmSyncSel;

/**
  * @}
  */

/** @defgroup DAC_GAINMODE DAC gain mode
  * @{
  * @brief  Values that can be passed to DAC_setGainMode() as the \e mode parameter.
  */
typedef enum {
    DAC_GAIN_1  = 0U,    /*!< The gain is 1 time. */
    DAC_GAIN_2  = 1U     /*!< The gain is 2 time. */
} DAC_GainMode;

/**
  * @}
  */

/** @defgroup DAC_REFSELMODE DAC reference voltage mode selection
  * @{
  * @brief  Values that can be passed to DAC_setDacVrefMode() as the \e mode parameter.
  */
typedef enum {
    DAC_REFSEL_VDAC    = 0U,    /*!< The gain is 1 time. */
    DAC_REFSEL_VREFHI  = 1U     /*!< The gain is 2 time. */
} DAC_RefSelMode;

/**
  * @}
  */

/** @defgroup DAC_REFSEL DAC reference voltage selection
  * @{
  * @brief  Values that can be passed to DAC_setDacVrefMode() as the \e mode parameter.
  */
typedef enum {
    DAC_REFSEL_1V65 = 0U,    /*!< Select 1.65V voltage.. */
    DAC_REFSEL_2V5 ,         /*!< Select 2.5V voltage.. */
    DAC_REFSEL_EXT           /*!< Select external voltage.. */
} DAC_RefSel;

/**
  * @}
  */

/** @defgroup DAC_DACTIME DAC Time Register
  * @{
  * @brief  The following are defines for the bit fields in the DACTIME register.
  */
#define DAC_TIME_DELAY_M     (0xFFFF0000UL)    /*!< DAC clock prescaler */
#define DAC_TIME_DELAY_S     (16UL)
#define DAC_TIME_SETTLE_M    (0x0000FFFFUL)    /*!< DAC EPWMSYNCPER select */
#define DAC_TIME_SETTLE_S    (0UL)

/**
  * @}
  */

/** @defgroup DAC_CTL DAC Control Register
  * @{
  * @brief  The following are defines for the bit fields in the DACCTL register.
  */
#define DAC_CTL_SYNCSEL_M     (0x000000F0UL)    /*!< DAC EPWMSYNCPER select */
#define DAC_CTL_SYNCSEL_S     (0x4UL)
#define DAC_CTL_GAINMODE_M    (0x00000008UL)    /*!< DAC buffer enable/disable */
#define DAC_CTL_GAINMODE_S    (0x3UL)           
#define DAC_CTL_LOADMODE      (0x00000004UL)    /*!< DACVALA load mode */
#define DAC_CTL_EN            (0x00000002UL)    /*!< DAC module enable/disable */
#define DAC_CTL_REFSEL_M      (0x00000001UL)    /*!< DAC module enable/disable */
#define DAC_CTL_REFSEL_S      (0x0UL)


/**
  * @}
  */

/** @defgroup DAC_VAL DAC value Register
  * @{
  * @brief  The following are defines for the bit fields in the DACVALA/DACVALS/DACTRIM register.
  */
#define DAC_VALS_M    (0x00000FFFUL)    /*!< DAC shadow output code */
#define DAC_VALA_M    (0x00000FFFUL)    /*!< DAC active output code */
#define DAC_TRIM_M    (0x000000FFUL)    /*!< DAC trim value */

/**
  * @}
  */

/** @defgroup DAC_LOCK_KEY DAC Lock Key
  * @{
  * @brief  DAC Lock Key.
  */
#define DAC_LOCK_KEY    (0x0000A000UL)    /*!< DAC lock key */

/**
  * @}
  */

/** @defgroup DAC_LOCKCTRL DAC Lock Control
  * @{
  * @brief  Values that defines for the \e reg parameter of the DAC_lockRegister() and
  *         DAC_isRegisterLocked() functions.
  */
#define DAC_LOCK_CTL     (0x00000001UL)    /*!< Lock the control register */
#define DAC_LOCK_VALS    (0x00000002UL)    /*!< Lock the shadow value register */
#define DAC_LOCK_TIME    (0x00000004UL)    /*!< Lock the time register */
#define DAC_LOCK_TRIM    (0x00000008UL)    /*!< Lock the offset trim register */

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
  * \brief  Set the DAC load mode.
  * \param  base  the DAC module base address.
  *                - DAC1: DAC1 module
  *                - DAC3: DAC3 module
  * \param  mode  the DAC selected load mode.
  *                This parameter can be any value of @ref DAC_LOADMODE
  */
static inline void DAC_setLoadMode (DAC_TypeDef *base, DAC_LoadMode mode)
{
    MODIFY_REG(base->DACCTL.WORDVAL, DAC_CTL_LOADMODE, (uint32_t)mode);
}

/**
  * \brief  Set the DAC PWMSYNC Signal
  * \param  base       the DAC module base address.
  *                     - DAC1: DAC1 module
  *                     - DAC3: DAC3 module
  * \param  pwmSignal  the selected PWMx sync signal
  *                     This parameter can be any value of @ref DAC_EPWMSYSNCSEL
  */
static inline void DAC_setPWMSyncSignal (DAC_TypeDef *base, DAC_EpwmSyncSel pwmSignal)
{
    MODIFY_REG(base->DACCTL.WORDVAL, DAC_CTL_SYNCSEL_M, ((uint32_t)pwmSignal << DAC_CTL_SYNCSEL_S));
}

/**
  * \brief  Set the DAC data update delay.
  * \param  base  the DAC module base address.
  *                - DAC1: DAC1 module
  *                - DAC3: DAC3 module
  * \param  time   the selected prescaler
  *                This parameter can be set one value that range from 0x0 to 0xFFFF
  */
static inline void DAC_setDetaDelayTime (DAC_TypeDef *base, uint32_t time)
{
    MODIFY_REG(base->DACTIME.WORDVAL, DAC_TIME_DELAY_M, ((uint32_t)time << DAC_TIME_DELAY_S));
}

/**
  * \brief  Set the DAC settling time.
  * \param  base  the DAC module base address.
  *                - DAC1: DAC1 module
  *                - DAC3: DAC3 module
  * \param  time   the selected prescaler
  *                 This parameter can be set one value that range from 0x0 to 0xFFFF
  */
static inline void DAC_setSettlingTime (DAC_TypeDef *base, uint32_t time)
{
    MODIFY_REG(base->DACTIME.WORDVAL, DAC_TIME_SETTLE_M, ((uint32_t)time << DAC_TIME_SETTLE_S));
}

/**
  * \brief  Set the DAC gain mode.
  * \param  base  the DAC module base address.
  *                - DAC1: DAC1 module
  *                - DAC3: DAC3 module
  * \param  gain   the selected prescaler
  *                 This parameter can be any value of @ref DAC_GAINMODE
  */
static inline void DAC_setGainMode (DAC_TypeDef *base, DAC_GainMode gain)
{
    MODIFY_REG(base->DACCTL.WORDVAL, DAC_CTL_GAINMODE_M, ((uint32_t)gain << DAC_CTL_GAINMODE_S));
}

/**
  * \brief  Set the DAC VREF.
  * \param  base  the DAC module base address.
  *                - DAC1: DAC1 module
  *                - DAC3: DAC3 module
  * \param  vref   the selected prescaler
  *                 This parameter can be any value of @ref DAC_REFSEL
  */
static inline void DAC_setDacVrefMode (DAC_TypeDef *base, DAC_RefSelMode vrefmodesel)
{

    MODIFY_REG(base->DACCTL.WORDVAL, DAC_CTL_REFSEL_M, ((uint32_t)vrefmodesel << DAC_CTL_REFSEL_S));
    
}

/**
  * \brief Get the DAC active output value
  * \param base  the DAC module base address.
  *               - DAC1: DAC1 module
  *               - DAC3: DAC3 module
  * \return Returns the DAC active output value.
  */
static inline uint16_t DAC_getActiveValue (DAC_TypeDef *base)
{
    return (uint16_t)(READ_REG(base->DACVALA.WORDVAL) & DAC_VALA_M);
}

/**
  * \brief Set the DAC shadow output value
  * \param base   the DAC module base address.
  *                - DAC1: DAC1 module
  *                - DAC3: DAC3 module
  * \param value  the 12-bit code to be loaded into the active value register
  *                This parameter can be set one value that range from 0x0 to 0xFFF
  */
static inline void DAC_setShadowValue (DAC_TypeDef *base, uint16_t value)
{
    WRITE_REG(base->DACVALS.WORDVAL, (value & DAC_VALS_M));
}

/**
  * \brief Get the DAC shadow Output Value
  * \param base  the DAC module base address.
  *               - DAC1: DAC1 module
  *               - DAC3: DAC3 module
  * \return Returns the DAC active output value.
  */
static inline uint16_t DAC_getShadowValue (DAC_TypeDef *base)
{
    return (uint16_t)(READ_REG(base->DACVALS.WORDVAL) & DAC_VALS_M);
}


/**
  * \brief Enable the DAC module
  * \param base  the DAC module base address.
  *               - DAC1: DAC1 module
  *               - DAC3: DAC3 module
  */
static inline void DAC_enableModule (DAC_TypeDef *base)
{
    SET_BIT(base->DACCTL.WORDVAL, DAC_CTL_EN);
}

/**
  * \brief Disable the DAC module
  * \param base  the DAC module base address.
  *               - DAC1: DAC1 module
  *               - DAC3: DAC3 module
  */
static inline void DAC_disableModule (DAC_TypeDef *base)
{
    CLEAR_BIT(base->DACCTL.WORDVAL, DAC_CTL_EN);
}

/**
  * \brief Set DAC offset trim
  * \param base    the DAC module base address.
  *                 - DAC1: DAC1 module
  *                 - DAC3: DAC3 module
  * \param offset  the specified value for the offset trim
  *                 This parameter can be set one value that range from -128 to 127
  */
static inline void DAC_setOffsetTrim (DAC_TypeDef *base, int8_t offset)
{
    WRITE_REG(base->DACTRIM.WORDVAL, ((uint32_t)offset & DAC_TRIM_M));
}

/**
  * \brief Get DAC offset trim
  * \param base  the DAC module base address.
  *               - DAC1: DAC1 module
  *               - DAC3: DAC3 module
  * \return Returns the DAC offset trim value.
  */
static inline int8_t DAC_getOffsetTrim (DAC_TypeDef *base)
{
    return (int8_t)(READ_REG(base->DACTRIM.WORDVAL) & DAC_TRIM_M);
}

/**
  * \brief Lock write-access to DAC register
  * \note  This function locks the write-access to the specified DAC register. Only a
  *        system reset can unlock the register once locked.
  * \note  Multiple configs can be set together.
  * \param base  the DAC module base address.
  *               - DAC1: DAC1 module
  *               - DAC3: DAC3 module
  * \param reg   the selected DAC registers
  *               This parameter can be any value of @ref DAC_LOCKCTRL
  */
static inline void DAC_lockRegister (DAC_TypeDef *base, uint32_t reg)
{
    SET_BIT(base->DACLOCK.WORDVAL, (DAC_LOCK_KEY | reg));
}

/**
  * \brief Check if DAC register is locked
  * \param base  the DAC module base address.
  *               - DAC1: DAC1 module
  *               - DAC3: DAC3 module
  * \param reg   the selected DAC register locks to check
  *               This parameter can be any value of @ref DAC_LOCKCTRL
  * \return Returns the DAC register lock status.
  *          \b true if any of the registers specified are locked
  *          \b false if all specified registers aren't locked
  */
static inline uint32_t DAC_isRegisterLocked(DAC_TypeDef *base, uint32_t reg)
{
    return READ_BIT(base->DACLOCK.WORDVAL, reg)? 1UL : 0UL;
}


#endif


#ifdef __cplusplus
}
#endif


#endif /* __DAC_H__ */
