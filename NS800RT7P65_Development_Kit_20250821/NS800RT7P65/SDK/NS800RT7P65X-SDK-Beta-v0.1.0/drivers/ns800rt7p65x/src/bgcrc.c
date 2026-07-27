/**
  * @file       bgcrc.c
  * @author     bilang.xiong
  * @version    v1.0.0
  * @date       2025/05/20
  * @brief      Function file for NS800RT7xxx bgcrc module.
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
#include "bgcrc.h"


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
 * @brief  Calc BGCRC8
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns BGCRC Restlt
 */
uint8_t BGCRC_calcCrc8 (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC8);
    BGCRC_disableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0x00UL << 24;

    for (uint32_t i = 0; i < byteCnt; i++)
    {
        bgcrc->DATAIN.WORDVAL = ((uint32_t)pBuf[i]) << 24;
    }

    return (bgcrc->DATAOUT.WORDVAL >> 24);
}

/**
 * @brief  Calc BGCRC8ITU
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 */
uint8_t BGCRC_calcCrc8Itu (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC8ITU);
    BGCRC_disableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0x00UL << 24;

    for (uint32_t i = 0; i < byteCnt; i++)
    {
        bgcrc->DATAIN.WORDVAL = ((uint32_t)pBuf[i]) << 24;
    }

    return ((bgcrc->DATAOUT.WORDVAL >> 24) ^ 0x55);
}

/**
 * @brief  BGCRC8ROHC Calc
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 */
uint8_t BGCRC_calcCrc8Rohc (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC8ROHC);
    BGCRC_enableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0xFFUL << 24;

    for (uint32_t i = 0; i < byteCnt; i++)
    {
        bgcrc->DATAIN.WORDVAL = ((uint32_t)pBuf[i]) << 24;
    }

    return (bgcrc->DATAOUT.WORDVAL >> 24);
}

/**
 * @brief  Calc BGCRC16-IBM
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 */
uint16_t BGCRC_calcCrc16Ibm (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC16IBM);
    BGCRC_enableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0x00UL << 16;

    for (uint32_t i = 0; i < byteCnt; i++)
    {
        bgcrc->DATAIN.WORDVAL = ((uint32_t)pBuf[i]) << 24;
    }

    return (bgcrc->DATAOUT.WORDVAL >> 16);
}

/**
 * @brief  Calc BGCRC16-MAXIM
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 */
uint16_t BGCRC_calcCrc16Maxim (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC16MAXIM);
    BGCRC_enableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0x00UL << 16;

    for (uint32_t i = 0; i < byteCnt; i++)
    {
        bgcrc->DATAIN.WORDVAL = ((uint32_t)pBuf[i]) << 24;
    }

    return ((bgcrc->DATAOUT.WORDVAL >> 16) ^ 0xFFFFUL);
}

/**
 * @brief  Calc BGCRC16-USB
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 */
uint16_t BGCRC_calcCrc16Usb (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC16USB);
    BGCRC_enableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0xFFFFUL << 16;

    for (uint32_t i = 0; i < byteCnt; i++)
    {
        bgcrc->DATAIN.WORDVAL = ((uint32_t)pBuf[i]) << 24;
    }

    return ((bgcrc->DATAOUT.WORDVAL >> 16) ^ 0xFFFFUL);
}

/**
 * @brief  Calc BGCRC16-MODBUS
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 */
uint16_t BGCRC_calcCrc16Modbus (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC16MODBUS);
    BGCRC_enableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0xFFFFUL << 16;

    for (uint32_t i = 0; i < byteCnt; i++)
    {
        bgcrc->DATAIN.WORDVAL = ((uint32_t)pBuf[i]) << 24;
    }

    return (bgcrc->DATAOUT.WORDVAL >> 16);
}

/**
 * @brief  Calc BGCRC16-CCITT
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 */
uint16_t BGCRC_calcCrc16Ccitt (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC16CCITT);
    BGCRC_enableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0x00UL << 16;

    for (uint32_t i = 0; i < byteCnt; i++)
    {
        bgcrc->DATAIN.WORDVAL = ((uint32_t)pBuf[i]) << 24;
    }

    return (bgcrc->DATAOUT.WORDVAL >> 16);
}

/**
 * @brief  Calc BGCRC16-CCITTFALSE
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 */
uint16_t BGCRC_calcCrc16CcittFalse (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC16CCITT);
    BGCRC_disableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0xFFFFUL << 16;

    for (uint32_t i = 0; i < byteCnt; i++)
    {
        bgcrc->DATAIN.WORDVAL = ((uint32_t)pBuf[i]) << 24;
    }

    return (bgcrc->DATAOUT.WORDVAL >> 16);
}

/**
 * @brief  Calc BGCRC16-X25
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 */
uint16_t BGCRC_calcCrc16X25 (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC16X25);
    BGCRC_enableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0xFFFFUL << 16;

    for (uint32_t i = 0; i < byteCnt; i++)
    {
        bgcrc->DATAIN.WORDVAL = ((uint32_t)pBuf[i]) << 24;
    }

    return ((bgcrc->DATAOUT.WORDVAL >> 16) ^ 0xFFFFUL);
}

/**
 * @brief  Calc BGCRC16-XMODEM
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 */
uint16_t BGCRC_calcCrc16Xmodem (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC16XMODEM);
    BGCRC_disableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0x00UL << 16;

    for (uint32_t i = 0; i < byteCnt; i += 4)
    {
        bgcrc->DATAIN.WORDVAL = ((uint32_t)pBuf[i]) << 24;
    }

    return (bgcrc->DATAOUT.WORDVAL >> 16);
}

/**
 * @brief  Calc BGCRC32
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 * @note The value of byteCnt must be a multiple of 4.
 */
uint32_t BGCRC_calcCrc32 (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC32);
    BGCRC_enableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0xFFFFFFFFUL;

    for (uint32_t i = 0; i < byteCnt; i += 4)
    {
        bgcrc->DATAIN.WORDVAL = (((uint32_t)pBuf[i + 0]) << 0)  |\
                                (((uint32_t)pBuf[i + 1]) << 8)  |\
                                (((uint32_t)pBuf[i + 2]) << 16) |\
                                (((uint32_t)pBuf[i + 3]) << 24);
    }

    return (bgcrc->DATAOUT.WORDVAL ^ 0xFFFFFFFFUL);
}

/**
 * @brief  Calc BGCRC32-MEPG2
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 * @note The value of byteCnt must be a multiple of 4.
 */
uint32_t BGCRC_calcCrc32Mepg2 (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC32MPEG2);
    BGCRC_disableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0xFFFFFFFFUL;

    for (uint32_t i = 0; i < byteCnt; i += 4)
    {
        bgcrc->DATAIN.WORDVAL = (((uint32_t)pBuf[i + 3]) << 0)  |\
                                (((uint32_t)pBuf[i + 2]) << 8)  |\
                                (((uint32_t)pBuf[i + 1]) << 16) |\
                                (((uint32_t)pBuf[i + 0]) << 24);
    }

    return (bgcrc->DATAOUT.WORDVAL);
}

/**
 * @brief  Calc BGCRC32C
 * @param  bgcrc      BGCRCx pointer to a BGCRC_TypeDef structure
 *                   - BGCRC1: BGCRC1 base address index
 *                   - BGCRC2: BGCRC2 base address index
 * @param  pBuf     Pointer to the data to be calculated
 * @param  byteCnt  The quantity of data to be calculated
 * @return Returns  BGCRC Restlt
 * @note The value of byteCnt must be a multiple of 4.
 */
uint32_t BGCRC_calcCrc32C (BGCRC_TypeDef *bgcrc, uint8_t *pBuf, uint32_t byteCnt)
{
    BGCRC_clearDATAOUT(bgcrc);
    BGCRC_configPoly(bgcrc, BGCRC_POLY_CRC32C);
    BGCRC_enableBitsReverse(bgcrc);
    bgcrc->DATAOUT.WORDVAL = 0xFFFFFFFFUL;

    for (uint32_t i = 0; i < byteCnt; i += 4)
    {
        bgcrc->DATAIN.WORDVAL = (((uint32_t)pBuf[i + 0]) << 0)  |\
                              (((uint32_t)pBuf[i + 1]) << 8)  |\
                              (((uint32_t)pBuf[i + 2]) << 16) |\
                              (((uint32_t)pBuf[i + 3]) << 24);
    }

    return (bgcrc->DATAOUT.WORDVAL ^ 0xFFFFFFFFUL);
}
