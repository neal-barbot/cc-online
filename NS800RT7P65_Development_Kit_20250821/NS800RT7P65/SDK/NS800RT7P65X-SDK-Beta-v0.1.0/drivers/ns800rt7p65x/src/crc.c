/**
  * @file       crc.c
  * @author     yutai.meng
  * @version    v1.0.0
  * @date       2025/07/07
  * @brief      Function file for NS800RT7xxx crc module.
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
#include "crc.h"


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
  * @brief  Calc 16-bits CRC Algorithm
  * @param  crc      CRC pointer to a CRC_TypeDef structure
  *                   - CRC1: CRC1 base address index
  *                   - CRC2: CRC2 base address index
  * @param  seed     The 16 bits seed
  * @param  poly     Polynomial
  * @param  pBuf     Pointer to the 16 bits data to be calculated
  * @param  byteCnt  The quantity of 16 bits data to be calculated
  * @param  xortype  Select whether the output data is automatically XORed with 0xFFFF
  * @param  rtype    Select the transposition mode of the input data
  * @param  wtype    Select the transposition mode of the output data
  * @return Returns  CRC Restlt
  */
uint16_t CRC_calcCrc16Algorithm(CRC_TypeDef *crc, uint16_t seed, uint16_t poly, uint16_t *pBuf, uint32_t byteCnt, CRC_XorType xortype, CRC_ReadingTransType rtype, CRC_WritingTransType wtype)
{
    CRC_clearDATA(crc);
    CRC_clearGPOLY(crc);
    CRC_selectDataWidth(crc, CRC_DATAWIDTH_16BITS);
    CRC_selectXorType(crc, xortype);
    CRC_selectReadingTransType(crc, rtype);
    CRC_selectWritingTransType(crc, wtype);
    __DSB();

    WRITE_REG(crc->GPOLY.WORDVAL, poly);
    __DSB();
    CRC_selectDataRegType(crc, CRC_DATAREGTYPE_SEED);
    __DSB();
    WRITE_REG(crc->DATA.WORDVAL, seed);
    __DSB();

    CRC_selectDataRegType(crc, CRC_DATAREGTYPE_DATA);
    __DSB();
    for (uint32_t i = 0; i < byteCnt; i++)
    {
        WRITE_REG(crc->DATA.WORDVAL, pBuf[i]);
    }

    return READ_REG(crc->DATA.WORDVAL);
}

/**
  * @brief  Calc 32-bits CRC Algorithm
  * @param  crc      CRC pointer to a CRC_TypeDef structure
  *                   - CRC: CRC base address index
  * @param  seed     The 32 bits seed
  * @param  poly     Polynomial
  * @param  pBuf     Pointer to the 32 bits data to be calculated
  * @param  byteCnt  The quantity of 32 bits data to be calculated
  * @param  xortype  Select whether the output data is automatically XORed with 0xFFFF
  * @param  rtype    Select the transposition mode of the input data
  * @param  wtype    Select the transposition mode of the output data
  * @return Returns  CRC Restlt
  */
uint32_t CRC_calcCrc32Algorithm(CRC_TypeDef *crc, uint32_t seed, uint32_t poly, uint32_t *pBuf, uint32_t byteCnt, CRC_XorType xortype, CRC_ReadingTransType rtype, CRC_WritingTransType wtype)
{
    CRC_clearDATA(crc);
    CRC_clearGPOLY(crc);
    CRC_selectDataWidth(crc, CRC_DATAWIDTH_32BITS);
    CRC_selectXorType(crc, xortype);
    CRC_selectReadingTransType(crc, rtype);
    CRC_selectWritingTransType(crc, wtype);
    __DSB();

    WRITE_REG(crc->GPOLY.WORDVAL, poly);
    __DSB();
    CRC_selectDataRegType(crc, CRC_DATAREGTYPE_SEED);
    __DSB();
    WRITE_REG(crc->DATA.WORDVAL, seed);
    __DSB();

    CRC_selectDataRegType(crc, CRC_DATAREGTYPE_DATA);
    __DSB();
    for (uint32_t i = 0; i < byteCnt; i++)
    {
        WRITE_REG(crc->DATA.WORDVAL, pBuf[i]);
    }

    return READ_REG(crc->DATA.WORDVAL);
}
