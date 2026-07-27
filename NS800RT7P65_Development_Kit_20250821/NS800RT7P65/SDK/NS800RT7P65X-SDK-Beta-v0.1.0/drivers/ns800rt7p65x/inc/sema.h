/**
  * @file       sema.h
  * @author     Alex-J
  * @version    v1.0.0
  * @date       2025/06/03
  * @brief      Function file for NS800RT7xxx SEMA module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|Alex-J|2025/06/03|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __SEMA_H__
#define __SEMA_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/

/** @defgroup SEMA_EXPORTED_TYPES SEMA Exported Types
  * @{
  * @brief  Macro definitions are used with all files publicly about 'SEMA' module.
  */

/** @defgroup SEMA_GATEx_REGBIT SEMA GATEx register bits (x = 0~15)
  * @{
  * @brief  Macro definitions about SEMA_GATEx register bits definition.
  */
#define SEMA_GATEx_GTFSM_S    (0UL)      /*!< GTFSM Bit Position (Bit 0) */
#define SEMA_GATEx_GTFSM_M    (0xfUL)    /*!< GTFSM (Bitfield-Mask: 0x0f) */

/**
  * @}
  */

/** @defgroup SEMA_RSTGT_R_REGBIT SEMA RSTGT_R register bits 
  * @{
  * @brief  Macro definitions about SEMA_RSTGT_R register bits definition.
  */
#define SEMA_RSTGT_R_RSTGTN_S    (0UL)         /*!< RSTGTN Bit Position (Bit 0) */
#define SEMA_RSTGT_R_RSTGTN_M    (0xffUL)      /*!< RSTGTN (Bitfield-Mask: 0xff) */
#define SEMA_RSTGT_R_RSTGMS_S    (8UL)         /*!< RSTGMS Bit Position (Bit 8) */
#define SEMA_RSTGT_R_RSTGMS_M    (0xf00UL)     /*!< RSTGMS (Bitfield-Mask: 0x0f) */
#define SEMA_RSTGT_R_RSTGSM_S    (12UL)        /*!< RSTGSM Bit Position (Bit 12) */
#define SEMA_RSTGT_R_RSTGSM_M    (0x3000UL)    /*!< RSTGSM (Bitfield-Mask: 0x03) */

/**
  * @}
  */

/** @defgroup SEMA_RSTGT_W_REGBIT SEMA RSTGT_W register bits 
  * @{
  * @brief  Macro definitions about SEMA_RSTGT_W register bits definition.
  */
#define SEMA_RSTGT_W_RSTGTN_S    (0UL)         /*!< RSTGTN Bit Position (Bit 0) */
#define SEMA_RSTGT_W_RSTGTN_M    (0xffUL)      /*!< RSTGTN (Bitfield-Mask: 0xff) */
#define SEMA_RSTGT_W_RSTGDP_S    (8UL)         /*!< RSTGDP Bit Position (Bit 8) */
#define SEMA_RSTGT_W_RSTGDP_M    (0xff00UL)    /*!< RSTGDP (Bitfield-Mask: 0xff) */

/**
  * @}
  */

/** @defgroup SEMA_GATENUM SEMA Module's Gate Number
  * @{
  * @brief  Values are used to select the gate index number
  *         of the SEMA.
  */
typedef enum {
    SEMA_GATE_3 = 0U,    /*!< Gate 3 Index */
    SEMA_GATE_2,         /*!< Gate 2 Index */
    SEMA_GATE_1,         /*!< Gate 1 Index */
    SEMA_GATE_0,         /*!< Gate 0 Index */
    SEMA_GATE_7,         /*!< Gate 7 Index */
    SEMA_GATE_6,         /*!< Gate 6 Index */
    SEMA_GATE_5,         /*!< Gate 5 Index */
    SEMA_GATE_4,         /*!< Gate 4 Index */
    SEMA_GATE_11,        /*!< Gate 11 Index */
    SEMA_GATE_10,        /*!< Gate 10 Index */
    SEMA_GATE_9,         /*!< Gate 9 Index */
    SEMA_GATE_8,         /*!< Gate 8 Index */
    SEMA_GATE_15,        /*!< Gate 15 Index */
    SEMA_GATE_14,        /*!< Gate 14 Index */
    SEMA_GATE_13,        /*!< Gate 13 Index */
    SEMA_GATE_12         /*!< Gate 12 Index */
} SEMA_GateNum;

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
 * \brief  Lock Gate via the SEMA_GATEx Register.
 * \note   This function locks the gate via the SEMA_GATEx Register.
 *           (x = 0~15)
 * \param  sema       sema pointer to a SEMA_TypeDef structure
 *                      - SEMA: SEMA base address index
 * \param  gateNum    a value that index of gate 
 */
static inline void SEMA_lockGate (SEMA_TypeDef *sema, SEMA_GateNum gateNum)
{
    uint8_t lockVal           = (uint8_t)READ_BIT(MCM->CPUID.WORDVAL, 0x3) + 1;
    volatile uint8_t *regAddr = (volatile uint8_t *)(&sema->GATE3.reg + gateNum);

    WRITE_REG(TYPE8(regAddr), lockVal);
}

/**
 * \brief  Unlock Gate via the SEMA_GATEx Register.
 * \note   This function unlocks the gate via the SEMA_GATEx Register.
 *           (x = 0~15)
 * \param  sema       sema pointer to a SEMA_TypeDef structure
 *                      - SEMA: SEMA base address index
 * \param  gateNum    a value that index of gate 
 */
static inline void SEMA_unlockGate (SEMA_TypeDef *sema, SEMA_GateNum gateNum)
{
    volatile uint8_t *regAddr = (volatile uint8_t *)(&sema->GATE3.reg + gateNum);

    WRITE_REG(TYPE8(regAddr), 0x0);
}

/**
 * \brief  Get the Gate State via the SEMA_GATEx Register.
 * \note   This function gets the gate state via the SEMA_GATEx Register.
 *           (x = 0~15)
 * \param  sema       sema pointer to a SEMA_TypeDef structure
 *                      - SEMA: SEMA base address index
 * \param  gateNum    a value that index of gate 
 * 
 * \return Returns the gate state.
 */
static inline uint8_t SEMA_getGateState (SEMA_TypeDef *sema, SEMA_GateNum gateNum)
{
    volatile uint8_t *regAddr = (volatile uint8_t *)(&sema->GATE3.reg + gateNum);

    return ((uint8_t)TYPE8(regAddr));
}

/**
 * \brief  Get the Reset Gate State via the SEMA_RSTGT_R Register.
 * \note   This function gets the reset gate state via the SEMA_RSTGT_R Register.
 * \param  sema    sema pointer to a SEMA_TypeDef structure
 *                   - SEMA: SEMA base address index
 * 
 * \return Returns the reset gate state.
 */
static inline uint16_t SEMA_getResetGateRead (SEMA_TypeDef *sema)
{
    return (uint16_t)(sema->RSTGT_R.reg);
}

/**
 * \brief  Set Gate Write via the SEMA_RSTGT_W Register.
 * \note   This function sets the gate write via the SEMA_RSTGT_W Register.
 * \param  sema   sema pointer to a SEMA_TypeDef structure
 *                  - SEMA: SEMA base address index
 * \param  num    a value that the gate to be reset
 */
static inline void SEMA_setResetGateWrite (SEMA_TypeDef *sema, uint8_t num)
{
    WRITE_REG(sema->RSTGT_W.reg, 0xE2U << 8);
    __DSB();
    WRITE_REG(sema->RSTGT_W.reg, ((uint16_t)num | (0x1DU << 8)));
    __DSB();
}


#ifdef __cplusplus
}
#endif

#endif /* __SEMA_H__ */
