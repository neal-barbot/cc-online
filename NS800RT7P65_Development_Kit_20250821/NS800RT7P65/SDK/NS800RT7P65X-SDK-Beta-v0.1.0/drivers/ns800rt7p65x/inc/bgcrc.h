/**
  * @file       bgcrc.h
  * @author     bilang.xiong
  * @version    v1.0.0
  * @date       2025/05/20
  * \brief      Header file for NS800RT7xxx bgcrc module.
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
#ifndef __BGCRC_H__
#define __BGCRC_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"
#if defined (NS800RT7P65X)
  #include "NS800RT7xxx_TI_bgcrc.h"
#endif


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/** @defgroup BGCRC _EXPORTED_TYPES BGCRC  Exported Types
  * @{
  * @brief  Macro definitions are used with all files publicly about 'BGCRC ' module.
  */

/** @defgroup BGCRC _CR_REG_BITS BGCRC  CR Register Bit Fields
  * @{
  * @brief  Macro definitions about the bit fields in the BGCRC  CR register definition.
  */
#define BGCRC_CR_GPS       (0x00000007UL)    /*!< GPS (Bitfield-Mask: 0x07)    */
#define BGCRC_CR_LMS       (0x00000040UL)    /*!< LMS (Bitfield-Mask: 0x01)    */
#define BGCRC_CR_DORCLR    (0x00000080UL)    /*!< DORCLR (Bitfield-Mask: 0x01) */
#define BGCRC_CR_CRCMWR    (0x00004000UL)    /*!< CRCMWR (Bitfield-Mask: 0x01) */
#define BGCRC_CR_CRCMEN    (0x00008000UL)    /*!< CRCMEN (Bitfield-Mask: 0x01) */

/**
  * @}
  */

/** @defgroup BGCRC_MONITOR BGCRC Monitor On/Off
  * @{
  * @brief  Macro definitions about BGCRC monitor On/Off.
  */
typedef enum {
    BGCRC_MONITOR_DISABLE = 0UL,   /*!< BGCRC Monitor Disable */
    BGCRC_MONITOR_ENABLE          /*!< BGCRC Monitor Enable  */
} BGCRC_Monitor;

/**
  * @}
  */

/** @defgroup BGCRC_MONITORMODE BGCRC Monitor Mode
  * @{
  * @brief  Macro definitions about BGCRC monitor mode.
  */
typedef enum {
    BGCRC_MONITORMODE_READ  = 0UL,   /*!< BGCRC Monitor Read memery */
    BGCRC_MONITORMODE_WRITE         /*!< BGCRC Monitor Write memery */
} BGCRC_MonitorMode;

/**
  * @}
  */

/** @defgroup BGCRC_BITSREVERSE BGCRC Bits Reverse
  * @{
  * @brief  Macro definitions about BGCRC Bits Reverse.
  */
typedef enum {
    BGCRC_BITSREVERSE_ENABLE  = 0UL,   /*!< BGCRC Bits Reverse Enable */
    BGCRC_BITSREVERSE_DISABLE         /*!< BGCRC Bits Reverse Off */
} BGCRC_BitsReverse;

/**
  * @}
  */

/** @defgroup BGCRC_POLY BGCRC Poly
  * @{
  * @brief  Macro definitions about BGCRC Poly.
  */
typedef enum {
    BGCRC_POLY_CRC8        = 1UL,   /*!< BGCRC Poly 0x7        */
    BGCRC_POLY_CRC8ITU     = 1UL,   /*!< BGCRC Poly 0x7        */
    BGCRC_POLY_CRC8ROHC    = 1UL,   /*!< BGCRC Poly 0x7        */
    BGCRC_POLY_CRC16IBM    = 2UL,   /*!< BGCRC Poly 0x8005     */
    BGCRC_POLY_CRC16MAXIM  = 2UL,   /*!< BGCRC Poly 0x8005     */
    BGCRC_POLY_CRC16USB    = 2UL,   /*!< BGCRC Poly 0x8005     */
    BGCRC_POLY_CRC16MODBUS = 2UL,   /*!< BGCRC Poly 0x8005     */
    BGCRC_POLY_CRC16CCITT  = 3UL,   /*!< BGCRC Poly 0x1021     */
    BGCRC_POLY_CRC16X25    = 3UL,   /*!< BGCRC Poly 0x1021     */
    BGCRC_POLY_CRC16XMODEM = 3UL,   /*!< BGCRC Poly 0x1021     */
    BGCRC_POLY_CRC32       = 4UL,   /*!< BGCRC Poly 0x04C11DB7 */
    BGCRC_POLY_CRC32MPEG2  = 4UL,   /*!< BGCRC Poly 0x04C11DB7 */
    BGCRC_POLY_CRC32C      = 5UL    /*!< BGCRC Poly 0x1EDC6F41 */
} BGCRC_Poly;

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
  * \brief  Enable BGCRC monter.
  * \param  bgcrc    BGCRCx pointer to a BGCRC_TypeDef structure
  *                 - BGCRC1: BGCRC1 base address index
  *                 - BGCRC2: BGCRC2 base address index
  */
static inline void BGCRC_enableMonitor (BGCRC_TypeDef *bgcrc)
{
    SET_BIT(bgcrc->CR.WORDVAL, BGCRC_CR_CRCMEN);
}

/**
  * \brief  Disable BGCRC monter.
  * \param  bgcrc    CRCx pointer to a BGCRC_TypeDef structure
  *                 - BGCRC1: BGCRC1 base address index
  *                 - BGCRC2: BGCRC2 base address index
  */
static inline void BGCRC_disableMonitor (BGCRC_TypeDef *bgcrc)
{
    CLEAR_BIT(bgcrc->CR.WORDVAL, BGCRC_CR_CRCMEN);
}

/**
  * \brief  Clear BGCRC DATAOUT register.
  * \param  bgcrc    CRCx pointer to a BGCRC_TypeDef structure
  *                 - BGCRC1: BGCRC1 base address index
  *                 - BGCRC2: BGCRC2 base address index
  */
static inline void BGCRC_clearDATAOUT (BGCRC_TypeDef *bgcrc)
{
    SET_BIT(bgcrc->CR.WORDVAL, BGCRC_CR_DORCLR);
}

/**
  * \brief  Enable BGCRC Bits Reverse.
  * \param  bgcrc    CRCx pointer to a BGCRC_TypeDef structure
  *                 - BGCRC1: BGCRC1 base address index
  *                 - BGCRC2: BGCRC2 base address index
  */
static inline void BGCRC_enableBitsReverse (BGCRC_TypeDef *bgcrc)
{
    CLEAR_BIT(bgcrc->CR.WORDVAL, BGCRC_CR_LMS);
}

/**
  * \brief  Disable BGCRC Bits Reverse.
  * \param  bgcrc    CRCx pointer to a BGCRC_TypeDef structure
  *                 - BGCRC1: BGCRC1 base address index
  *                 - BGCRC2: BGCRC2 base address index
  */
static inline void BGCRC_disableBitsReverse (BGCRC_TypeDef *bgcrc)
{
    SET_BIT(bgcrc->CR.WORDVAL, BGCRC_CR_LMS);
}

/**
  * \brief  Config BGCRC Poly.
  * \param  bgcrc    CRCx pointer to a BGCRC_TypeDef structure
  *                 - BGCRC1: BGCRC1 base address index
  *                 - BGCRC2: BGCRC2 base address index
  * \param  poly   Poly
  *                 This parameter can be any value of @ref BGCRC_Poly
  */
static inline void BGCRC_configPoly (BGCRC_TypeDef *bgcrc, BGCRC_Poly poly)
{
    MODIFY_REG(bgcrc->CR.WORDVAL, BGCRC_CR_GPS, poly);
}

/**
  * \brief  Calc BGCRC16-CCITT
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint16_t BGCRC_calcCrc16Ccitt (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC16-CCITTFALSE
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint16_t BGCRC_calcCrc16CcittFalse (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC16-IBM
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint16_t BGCRC_calcCrc16Ibm (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC16-MAXIM
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint16_t BGCRC_calcCrc16Maxim (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC16-USB
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint16_t BGCRC_calcCrc16Usb (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC16-MODBUS
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint16_t BGCRC_calcCrc16Modbus (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC16-X25
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint16_t BGCRC_calcCrc16X25 (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC16-XMODEM
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint16_t BGCRC_calcCrc16Xmodem (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC32
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint32_t BGCRC_calcCrc32 (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC32-MEPG2
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint32_t BGCRC_calcCrc32Mepg2 (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC32C
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint32_t BGCRC_calcCrc32C (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC8
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint8_t BGCRC_calcCrc8 (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC8ITU
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint8_t BGCRC_calcCrc8Itu (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);

/**
  * \brief  Calc BGCRC8ROHC
  * \param  bgcrc      CRCx pointer to a BGCRC_TypeDef structure
  *                   - BGCRC1: BGCRC1 base address index
  *                   - BGCRC2: BGCRC2 base address index
  * \param  pBuf     Pointer to the data to be calculated
  * \param  byteCnt  The quantity of data to be calculated
  * \return Returns BGCRC Restlt
  */
extern uint8_t BGCRC_calcCrc8Rohc (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt);


#ifdef __cplusplus
}
#endif


#endif /* __BGCRC_H__ */
