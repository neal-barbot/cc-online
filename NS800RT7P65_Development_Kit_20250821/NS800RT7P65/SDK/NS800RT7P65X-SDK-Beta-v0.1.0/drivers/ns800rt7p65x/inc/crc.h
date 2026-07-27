/**
  * @file       NS800RT7xxx_TI_crc.h
  * @author     yutai.meng
  * @version    v1.0.0
  * @date       2025/07/07
  * @brief      Header file for NS800RT7xxx crc module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|yutai.meng|2025/07/07|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __CRC_H__
#define __CRC_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"
#if defined (NS800RT7P65X)
  #include "NS800RT7xxx_TI_crc.h"
#endif


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/** @defgroup CRC_EXPORTED_TYPES CRC Exported Types
  * @{
  * @brief  Macro definitions are used with all files publicly about 'CRC' module.
  */

/** @defgroup CRC_DATA_REG_BITS CRC DATA Register Bit Fields
  * @{
  * @brief  Macro definitions about the bit fields in the CRC DATA register definition.
  */

#define CRC_DATA_LL_S    (0UL)             /*!< CRC_DATA.LL (Bit 0) */
#define CRC_DATA_LL_M    (0x000000FFUL)    /*!< CRC_DATA.LL (Bitfield-Mask: 0xFF) */
#define CRC_DATA_LU_S    (8UL)             /*!< CRC_DATA.LU (Bit 8) */
#define CRC_DATA_LU_M    (0x0000FF00UL)    /*!< CRC_DATA.LU (Bitfield-Mask: 0xFF) */
#define CRC_DATA_HL_S    (16UL)            /*!< CRC_DATA.HL (Bit 16) */
#define CRC_DATA_HL_M    (0x00FF0000UL)    /*!< CRC_DATA.HL (Bitfield-Mask: 0xFF) */
#define CRC_DATA_HU_S    (24UL)            /*!< CRC_DATA.HU (Bit 24) */
#define CRC_DATA_HU_M    (0xFF000000UL)    /*!< CRC_DATA.HU (Bitfield-Mask: 0xFF) */

/**
  * @}
  */

/** @defgroup CRC_GPOLY_REG_BITS CRC GPOLY Register Bit Fields
  * @{
  * @brief  Macro definitions about the bit fields in the CRC GPOLY register definition.
  */

#define CRC_GPOLY_LOW_S     (0UL)             /*!< CRC_GPOLY.LOW (Bit 0) */
#define CRC_GPOLY_LOW_M     (0x0000FFFFUL)    /*!< CRC_GPOLY.LOW (Bitfield-Mask: 0xFFFF) */
#define CRC_GPOLY_HIGH_S    (16UL)            /*!< CRC_GPOLY.HIGH (Bit 16) */
#define CRC_GPOLY_HIGH_M    (0x0000FFFFUL)    /*!< CRC_GPOLY.HIGH (Bitfield-Mask: 0xFFFF) */

/**
  * @}
  */

/** @defgroup CRC_CTRL_REG_BITS CRC CTRL Register Bit Fields
  * @{
  * @brief  Macro definitions about the bit fields in the CRC CTRL register definition.
  */

#define CRC_CTRL_TCRC      (0x01000000UL)    /*!< CRC_CTRL.TCRC (Bitfield-Mask: 0x01) */
#define CRC_CTRL_WAS       (0x02000000UL)    /*!< CRC_CTRL.WAS (Bitfield-Mask: 0x01) */
#define CRC_CTRL_FXOR      (0x04000000UL)    /*!< CRC_CTRL.FXOR (Bitfield-Mask: 0x01) */
#define CRC_CTRL_TOTR_S    (28UL)            /*!< CRC_CTRL.TOTR (Bit 28) */
#define CRC_CTRL_TOTR_M    (0x30000000UL)    /*!< CRC_CTRL.TOTR (Bitfield-Mask: 0x03) */
#define CRC_CTRL_TOT_S     (30UL)            /*!< CRC_CTRL.TOTR (Bit 30) */
#define CRC_CTRL_TOT_M     (0xC0000000UL)    /*!< CRC_CTRL.TOT (Bitfield-Mask: 0x03) */

/**
  * @}
  */

/** @defgroup CRC_DATAWIDTH CRC Data Width
  * @{
  * @brief  Macro definitions about CRC data width.
  */

typedef enum {
    CRC_DATAWIDTH_16BITS = 0UL,    /*!< CRC Data Width 16 bits */
    CRC_DATAWIDTH_32BITS           /*!< CRC Data Width 32 bits */
} CRC_DataWidth;

/**
  * @}
  */

/** @defgroup CRC_DATAREGTYPE CRC Data Register Type
  * @{
  * @brief  Macro definitions about CRC data register type.
  */

typedef enum {
    CRC_DATAREGTYPE_DATA = 0UL,    /*!< CRC Data Register Type Data */
    CRC_DATAREGTYPE_SEED           /*!< CRC Data Register Type Seed */
} CRC_DataRegType;

/**
  * @}
  */

/** @defgroup CRC_XORTYPE CRC Xor Type
  * @{
  * @brief  Macro definitions about CRC xor type.
  */

typedef enum {
    CRC_XORTYPE_DISABLE = 0UL,    /*!< CRC Xor Type Disable */
    CRC_XORTYPE_ENABLE            /*!< CRC Xor Type Enable */
} CRC_XorType;

/**
  * @}
  */

/** @defgroup CRC_READINGTRANSTYPE CRC Reading Transposition Type
  * @{
  * @brief  Macro definitions about CRC reading transposition type.
  */

typedef enum {
    CRC_READINGTRANSTYPE_DISABLE = 0UL,    /*!< CRC Reading Transposition Type Disable */
    CRC_READINGTRANSTYPE_BITS_IN_BYTE,     /*!< CRC Reading Transposition Type Bits Within Each Byte Order */
    CRC_READINGTRANSTYPE_FULL_BITS,        /*!< CRC Reading Transposition Type All Bits Order */
    CRC_READINGTRANSTYPE_BYTES,            /*!< CRC Reading Transposition Type Bytes Order */
} CRC_ReadingTransType;

/**
  * @}
  */

/** @defgroup CRC_WRITINGTRANSTYPE CRC Writing Transposition Type
  * @{
  * @brief  Macro definitions about CRC writing transposition type.
  */

typedef enum {
    CRC_WRITINGTRANSTYPE_DISABLE = 0UL,    /*!< CRC Writing Transposition Type Disable */
    CRC_WRITINGTRANSTYPE_BITS_IN_BYTE,     /*!< CRC Writing Transposition Type Bits Within Each Byte Order */
    CRC_WRITINGTRANSTYPE_FULL_BITS,        /*!< CRC Writing Transposition Type All Bits Order */
    CRC_WRITINGTRANSTYPE_BYTES,            /*!< CRC Writing Transposition Type Bytes Order */
} CRC_WritingTransType;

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
  * \brief  Clear CRC DATA register.
  * \param  crc    CRC pointer to a CRC_TypeDef structure
  *                 - CRC1: CRC1 base address index
  *                 - CRC2: CRC2 base address index
  */
static inline void CRC_clearDATA (CRC_TypeDef *crc)
{
    WRITE_REG(crc->DATA.WORDVAL, 0x0U);
}

/**
  * \brief  Clear CRC GPOLY register.
  * \param  crc    CRC pointer to a CRC_TypeDef structure
  *                 - CRC1: CRC1 base address index
  *                 - CRC2: CRC2 base address index
  */
static inline void CRC_clearGPOLY (CRC_TypeDef *crc)
{
    WRITE_REG(crc->GPOLY.WORDVAL, 0x0U);
}

/**
  * \brief  Select CRC data width .
  * \param  crc    CRC pointer to a CRC_TypeDef structure
  *                 - CRC1: CRC1 base address index
  *                 - CRC2: CRC2 base address index
  */
static inline void CRC_selectDataWidth (CRC_TypeDef *crc, CRC_DataWidth width)
{
    if (width == CRC_DATAWIDTH_16BITS)
    {
        CLEAR_BIT(crc->CTRL.WORDVAL, CRC_CTRL_TCRC);
    }
    else
    {
        SET_BIT(crc->CTRL.WORDVAL, CRC_CTRL_TCRC);
    }
}

/**
  * \brief  Select CRC data register type as data or seed.
  * \param  crc    CRC pointer to a CRC_TypeDef structure
  *                 - CRC1: CRC1 base address index
  *                 - CRC2: CRC2 base address index
  */
static inline void CRC_selectDataRegType (CRC_TypeDef *crc, CRC_DataRegType type)
{
    if (type == CRC_DATAREGTYPE_DATA)
    {
        CLEAR_BIT(crc->CTRL.WORDVAL, CRC_CTRL_WAS);
    }
    else
    {
        SET_BIT(crc->CTRL.WORDVAL, CRC_CTRL_WAS);
    }
}

/**
  * \brief  Disable the function of outputting XOR data.
  * \param  crc    CRC pointer to a CRC_TypeDef structure
  *                 - CRC1: CRC1 base address index
  *                 - CRC2: CRC2 base address index
  */
static inline void CRC_selectXorType (CRC_TypeDef *crc, CRC_XorType type)
{
    if (type == CRC_XORTYPE_DISABLE)
    {
        CLEAR_BIT(crc->CTRL.WORDVAL, CRC_CTRL_FXOR);
    }
    else
    {
        SET_BIT(crc->CTRL.WORDVAL, CRC_CTRL_FXOR);
    }
}

/**
  * \brief  Select CRC Transposition type when reading data.
  * \param  crc    CRC pointer to a CRC_TypeDef structure
  *                 - CRC1: CRC1 base address index
  *                 - CRC2: CRC2 base address index
  */
static inline void CRC_selectReadingTransType (CRC_TypeDef *crc, CRC_ReadingTransType type)
{
    if (type == CRC_READINGTRANSTYPE_DISABLE)
    {
        MODIFY_REG(crc->CTRL.WORDVAL, CRC_CTRL_TOTR_M, 0x0U << CRC_CTRL_TOTR_S);
    }
    else if (type == CRC_READINGTRANSTYPE_BITS_IN_BYTE)
    {
        MODIFY_REG(crc->CTRL.WORDVAL, CRC_CTRL_TOTR_M, 0x1U << CRC_CTRL_TOTR_S);
    }
    else if (type == CRC_READINGTRANSTYPE_FULL_BITS)
    {
        MODIFY_REG(crc->CTRL.WORDVAL, CRC_CTRL_TOTR_M, 0x2U << CRC_CTRL_TOTR_S);
    }
    else
    {
        MODIFY_REG(crc->CTRL.WORDVAL, CRC_CTRL_TOTR_M, 0x3U << CRC_CTRL_TOTR_S);
    }
}

/**
  * \brief  Select CRC Transposition type when writing data.
  * \param  crc    CRC pointer to a CRC_TypeDef structure
  *                 - CRC1: CRC1 base address index
  *                 - CRC2: CRC2 base address index
  */
static inline void CRC_selectWritingTransType (CRC_TypeDef *crc, CRC_WritingTransType type)
{
    if (type == CRC_WRITINGTRANSTYPE_DISABLE)
    {
        MODIFY_REG(crc->CTRL.WORDVAL, CRC_CTRL_TOT_M, 0x0U << CRC_CTRL_TOT_S);
    }
    else if (type == CRC_WRITINGTRANSTYPE_BITS_IN_BYTE)
    {
        MODIFY_REG(crc->CTRL.WORDVAL, CRC_CTRL_TOT_M, 0x1U << CRC_CTRL_TOT_S);
    }
    else if (type == CRC_WRITINGTRANSTYPE_FULL_BITS)
    {
        MODIFY_REG(crc->CTRL.WORDVAL, CRC_CTRL_TOT_M, 0x2U << CRC_CTRL_TOT_S);
    }
    else
    {
        MODIFY_REG(crc->CTRL.WORDVAL, CRC_CTRL_TOT_M, 0x3U << CRC_CTRL_TOT_S);
    }
}

/**
  * \brief  Calc 16-bits CRC Algorithm
  * \param  crc      CRC pointer to a CRC_TypeDef structure
  *                   - CRC1: CRC1 base address index
  *                   - CRC2: CRC2 base address index
  * \param  seed     The 16 bits seed
  * \param  poly     Polynomial
  * \param  pBuf     Pointer to the 16 bits data to be calculated
  * \param  byteCnt  The quantity of 16 bits data to be calculated
  * \param  xortype  Select whether the output data is automatically XORed with 0xFFFF
  * \param  rtype    Select the transposition mode of the input data
  * \param  wtype    Select the transposition mode of the output data
  * \return Returns  CRC Restlt
  */
extern uint16_t CRC_calcCrc16Algorithm(CRC_TypeDef *crc, uint16_t seed, uint16_t poly, uint16_t *pBuf, uint32_t byteCnt, CRC_XorType xortype, CRC_ReadingTransType rtype, CRC_WritingTransType wtype);

/**
  * \brief  Calc 32-bits CRC Algorithm
  * \param  crc      CRC pointer to a CRC_TypeDef structure
  *                   - CRC1: CRC1 base address index
  *                   - CRC2: CRC2 base address index
  * \param  seed     The 32 bits seed
  * \param  poly     Polynomial
  * \param  pBuf     Pointer to the 32 bits data to be calculated
  * \param  byteCnt  The quantity of 32 bits data to be calculated
  * \param  xortype  Select whether the output data is automatically XORed with 0xFFFF
  * \param  rtype    Select the transposition mode of the input data
  * \param  wtype    Select the transposition mode of the output data
  * \return Returns  CRC Restlt
  */
extern uint32_t CRC_calcCrc32Algorithm(CRC_TypeDef *crc, uint32_t seed, uint32_t poly, uint32_t *pBuf, uint32_t byteCnt, CRC_XorType xortype, CRC_ReadingTransType rtype, CRC_WritingTransType wtype);


#ifdef __cplusplus
}
#endif


#endif /* __CRC_H__ */
