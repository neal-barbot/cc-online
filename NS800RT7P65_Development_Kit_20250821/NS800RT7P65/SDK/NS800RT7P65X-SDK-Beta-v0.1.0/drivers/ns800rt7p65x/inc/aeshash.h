/**
  * @file       aeshash.h
  * @author     yangjun
  * @version    v1.0.0
  * @date       2025/05/27
  * \brief      Header file for NS800RT7xxx aeshash module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|yangjun|2025/05/27|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __AESHASH_H__
#define __AESHASH_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/** @defgroup AESHASH_EXPORTED_TYPES AESHASH Exported Types
  * @{
  * @brief  Macro definitions are used with all files publicly about 'AESHASH' module.
  */

/** @defgroup AESHASH_CTRL_REG_BITS AESHASH CTRL Register Bit Fields
  * @{
  * @brief  Macro definitions about the bit fields in the AESHASH CTRL register definition.
  */
#define AESHASH_CTRL_MODE_M      (0x00000007UL)    /*!< MODE (Bitfield-Mask: 0x07)     */
#define AESHASH_CTRL_MODE_S      (0x00000000UL)
#define AESHASH_CTRL_INI         (0x00000010UL)    /*!< INI (Bitfield-Mask: 0x01)  */
#define AESHASH_CTRL_RELOAD      (0x00000020UL)    /*!< RELOAD (Bitfield-Mask: 0x01)   */
#define AESHASH_CTRL_DMAI        (0x00000100UL)    /*!< DMAI (Bitfield-Mask: 0x01)     */
#define AESHASH_CTRL_DMAO        (0x00000200UL)    /*!< DMAO (Bitfield-Mask: 0x01)     */
#define AESHASH_CTRL_HASHSWPB    (0x00001000UL)    /*!< HASHSWPB (Bitfield-Mask: 0x01) */

/**
 * @}
 */

/** @defgroup AESHASH_CRYPTCFG_REG_BITS AESHASH CRYPTCFG Register Bit Fields
  * @{
  * @brief  Macro definitions about the bit fields in the AESHASH CRYPTCFG register definition.
  */
#define AESHASH_CRYPTCFG_MSW1STOUT       (0x00000001UL)    /*!< MSW1STOUT (Bitfield-Mask: 0x01)  */
#define AESHASH_CRYPTCFG_SWAPKEY         (0x00000002UL)    /*!< SWAPKEY (Bitfield-Mask: 0x01)    */
#define AESHASH_CRYPTCFG_SWAPDAT         (0x00000004UL)    /*!< SWAPDAT (Bitfield-Mask: 0x01)    */
#define AESHASH_CRYPTCFG_MSW1ST          (0x00000008UL)    /*!< MSW1ST (Bitfield-Mask: 0x01)     */
#define AESHASH_CRYPTCFG_AESMODE_M       (0x00000030UL)    /*!< AESMODE (Bitfield-Mask: 0x03)    */
#define AESHASH_CRYPTCFG_AESMODE_S       (0x00000004UL)
#define AESHASH_CRYPTCFG_AESDECRYPT_M    (0x00000040UL)    /*!< AESDECRYPT (Bitfield-Mask: 0x01) */
#define AESHASH_CRYPTCFG_AESDECRYPT_S    (0x00000006UL)
#define AESHASH_CRYPTCFG_AESKEYSZ_M      (0x00000300UL)    /*!< AESKEYSZ (Bitfield-Mask: 0x03)   */
#define AESHASH_CRYPTCFG_AESKEYSZ_S      (0x00000008UL)
#define AESHASH_CRYPTCFG_AESCTRPOS_M     (0x00001c00UL)    /*!< AESCTRPOS (Bitfield-Mask: 0x07)  */
#define AESHASH_CRYPTCFG_AESCTRPOS_S     (0x0000000AUL)
#define AESHASH_CRYPTCFG_STREAMLAST      (0x00010000UL)    /*!< STREAMLAST (Bitfield-Mask: 0x01) */

/**
 * @}
 */

/** @defgroup AESHASH_STATUS_REG_BITS AESHASH STATUS Register Bit Fields
  * @{
  * @brief  Macro definitions about the bit fields in the AESHASH STATUS register definition.
  */
#define AESHASH_STATUS_WAITING    (0x0001UL)    /*!< WAITING (Bitfield-Mask: 0x01) */
#define AESHASH_STATUS_DIGEST     (0x0002UL)    /*!< DIGEST (Bitfield-Mask: 0x01)  */
#define AESHASH_STATUS_ERROR      (0x0004UL)    /*!< ERROR (Bitfield-Mask: 0x01)   */
#define AESHASH_STATUS_NEEDKEY    (0x0010UL)    /*!< NEEDKEY (Bitfield-Mask: 0x01) */
#define AESHASH_STATUS_NEEDIV     (0x0020UL)    /*!< NEEDIV (Bitfield-Mask: 0x01)  */

/**
  * @}
  */

/** @defgroup EQEP_QEPSTS_REGBIT EQEP QEPSTS register bits
 * @{
 * @brief  Macro definitions about EQEP QEPSTS register bits definition.
 */
#define AESHASH_INTENSET_WAITING    (0x1UL)    /*!< WAITING (Bitfield-Mask: 0x01) */
#define AESHASH_INTENSET_DIGEST     (0x2UL)    /*!< DIGEST (Bitfield-Mask: 0x01)  */
#define AESHASH_INTENSET_ERROR      (0x4UL)    /*!< ERROR (Bitfield-Mask: 0x01)   */

/**
 * @}
 */

/** @defgroup AESHASH_INTENCLR_REGBIT AESHASH INTENCLR register bits
 * @{
 * @brief  Macro definitions about AESHASH INTENCLR register bits definition.
 */
#define AESHASH_INTENCLR_WAITING    (0x1UL)    /*!< Need input data interrupt disable */
#define AESHASH_INTENCLR_DIGEST     (0x2UL)    /*!< Output data interrupt disable  */
#define AESHASH_INTENCLR_ERROR      (0x4UL)    /*!< ERROR interrupt disable   */

/**
 * @}
 */

/** @defgroup AESHASH_INTENCLR_REGBIT AESHASH INTENCLR register bits
 * @{
 * @brief  Macro definitions about AESHASH INTENCLR register bits definition.
 */
#define AESHASH_MEMCTRL_MASTER     (0x00000001UL)    /*!< AES-HASH AHB master enable bit    */
#define AESHASH_MEMCTRL_COUNT_M    (0x07ff0000UL)    /*!< AES-HASH AHB master read block cnt */
#define AESHASH_MEMCTRL_COUNT_S    (16)

/**
 * @}
 */

/** @defgroup AESHASH_DMAI AESHASH DMA_I On/Off
  * @{
  * @brief  Macro definitions about AESHASH DMA_I On/Off.
  */
typedef enum {
    AESHASH_DMAI_DISABLE = 0U,    /*!< AESHASH DMA_I Disable */
    AESHASH_DMAI_ENABLE           /*!< AESHASH DMA_I Enable  */
} AESHASH_Dmai;

/**
  * @}
  */

/** @defgroup AESHASH_DMAO AESHASH DMA_O On/Off
  * @{
  * @brief  Macro definitions about AESHASH DMA_O On/Off.
  */
typedef enum {
    AESHASH_DMAO_DISABLE = 0U,    /*!< AESHASH DMA_O Disable */
    AESHASH_DMAO_ENABLE           /*!< AESHASH DMA_O Enable  */
} AESHASH_Dmao;

/**
  * @}
  */

/** @defgroup AESHASH_OPERATIONMODE AESHASH Operation Mode
  * @{
  * @brief  Macro definitions about AESHASH operation mode.
  */
typedef enum {
    AESHASH_OPERATIONMODE_SHA1   = 1U,    /*!< AESHASH Operation mode SHA1   */
    AESHASH_OPERATIONMODE_SHA256 = 2U,    /*!< AESHASH Operation mode SHA256 */
    AESHASH_OPERATIONMODE_AES    = 4U     /*!< AESHASH Operation mode AES    */
} AESHASH_OperationMode;

/**
  * @}
  */

/** @defgroup AES_KEYSIZE AES Key Size
  * @{
  * @brief  Macro definitions about AES key size.
  */
typedef enum {
    AES_KEYSIZE_128 = 0U,    /*!< AES Key Size 128 */
    AES_KEYSIZE_192,         /*!< AES Key Size 192 */
    AES_KEYSIZE_256          /*!< AES Key Size 256 */
} AES_KeySize;

/**
  * @}
  */

/** @defgroup AES_BLOCKMODE AES Block Mode
  * @{
  * @brief  Macro definitions about AES block mode.
  */
typedef enum {
    AES_BLOCKMODE_ECB = 0U,    /*!< AES Block Mode ECB */
    AES_BLOCKMODE_CBC,         /*!< AES Block Mode CBC */
    AES_BLOCKMODE_CTR          /*!< AES Block Mode CTR */
} AES_BlockMode;

/**
  * @}
  */

/** @defgroup AES_CRYPTMODE AES Crypt Mode
  * @{
  * @brief  Macro definitions about AES crypt mode.
  */
typedef enum {
    AES_CRYPTMODE_ENC = 0U,    /*!< AES Crypt Mode Encrypt */
    AES_CRYPTMODE_DEC          /*!< AES Crypt Mode Decrypt */
} AES_CyptMode;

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
  * \brief  Config AESHASH operation mode.
  * \param  opmd   Operation Mode
  *                 This parameter can be any value of @ref AESHASH_OPERATIONMODE
  */
static inline void AESHASH_configOperationMode (AESHASH_OperationMode opmd)
{
    SET_BIT(AES->CTRL.WORDVAL, AESHASH_CTRL_INI);
    MODIFY_REG(AES->CTRL.WORDVAL, AESHASH_CTRL_MODE_M, ((uint32_t)opmd << AESHASH_CTRL_MODE_S));
}

/**
  * \brief  Initialize AES/HASH operation.
  */
static inline void AESHASH_initialize (void)
{
    SET_BIT(AES->CTRL.WORDVAL, AESHASH_CTRL_INI);
}

/**
  * \brief  Enable DMA write data to AES-HASH.
  */
static inline void AESHASH_enableDmaInput (void)
{
    SET_BIT(AES->CTRL.WORDVAL, AESHASH_CTRL_DMAI);
}

/**
  * \brief  Disable DMA write data to AES-HASH.
  */
static inline void AESHASH_disableDmaInput (void)
{
    CLEAR_BIT(AES->CTRL.WORDVAL, AESHASH_CTRL_DMAI);
}

/**
  * \brief  Enable DMA read data from AES-HASH.
  */
static inline void AESHASH_enableDmaOutput (void)
{
    SET_BIT(AES->CTRL.WORDVAL, AESHASH_CTRL_DMAO);
}

/**
  * \brief  Disable DMA read data from AES-HASH.
  */
static inline void AESHASH_disableDmaOutput (void)
{
    CLEAR_BIT(AES->CTRL.WORDVAL, AESHASH_CTRL_DMAO);
}

/**
  * \brief  Enable waiting interrupt.
  */
static inline void AESHASH_enableWaitingInterrupt (void)
{
    SET_BIT(AES->INTENSET.WORDVAL, AESHASH_INTENSET_WAITING);
}

/**
  * \brief  Disable waiting interrupt.
  */
static inline void AESHASH_disableWaitingInterrupt (void)
{
    SET_BIT(AES->INTENCLR.WORDVAL, AESHASH_INTENCLR_WAITING);
}

/**
  * \brief  Enable digest interrupt.
  */
static inline void AESHASH_enableDigestInterrupt (void)
{
    SET_BIT(AES->INTENSET.WORDVAL, AESHASH_INTENSET_DIGEST);
}

/**
  * \brief  Disable digest interrupt.
  */
static inline void AESHASH_disableDigestInterrupt (void)
{
    SET_BIT(AES->INTENCLR.WORDVAL, AESHASH_INTENCLR_DIGEST);
}

/**
  * \brief  Enable error interrupt.
  */
static inline void AESHASH_enableErrorInterrupt (void)
{
    SET_BIT(AES->INTENSET.WORDVAL, AESHASH_INTENSET_ERROR);
}

/**
  * \brief  Disable error interrupt.
  */
static inline void AESHASH_disableErrorInterrupt (void)
{
    SET_BIT(AES->INTENCLR.WORDVAL, AESHASH_INTENCLR_ERROR);
}

/**
  * \brief  AES-HASH work as AHB master.
  */
static inline void AESHASH_enableAhbMaster (void)
{
    SET_BIT(AES->MEMCTRL.WORDVAL, AESHASH_MEMCTRL_MASTER);
}

/**
  * \brief  AES-HASH work as AHB slave.
  */
static inline void AESHASH_disableAhbMaster (void)
{
    CLEAR_BIT(AES->MEMCTRL.WORDVAL, AESHASH_MEMCTRL_MASTER);
}

/**
  * \brief  config block count AES-HASH AHB Master need to process.
  */
static inline void AESHASH_configAhbMasterBlockCnt (uint16_t blkcnt)
{
    MODIFY_REG(AES->MEMCTRL.WORDVAL, AESHASH_MEMCTRL_COUNT_M, ((uint32_t)blkcnt << AESHASH_MEMCTRL_COUNT_S));
}

/**
  * \brief  config memery addr AES-HASH AHB Master read from.
  */
static inline void AESHASH_configAhbMasterAccessAddr (uint32_t addr)
{
    AES->MEMADDR.WORDVAL = addr;
}

/**
  * \brief  Config AES crypt mode.
  * \param  cymd   crypt Mode
  *                 This parameter can be any value of @ref AES_CRYPTMODE
  */
static inline void AESHASH_configAesCryptMode (AES_CyptMode cymd)
{
    MODIFY_REG(AES->CRYPTCFG.WORDVAL, AESHASH_CRYPTCFG_AESDECRYPT_M, ((uint32_t)cymd << AESHASH_CRYPTCFG_AESDECRYPT_S));
    SET_BIT(AES->CRYPTCFG.WORDVAL, 0xF);
}

/**
  * \brief  Config AES block mode.
  * \param  blkmd  Block Mode
  *                 This parameter can be any value of @ref AES_BLOCKMODE
  */
static inline void AESHASH_configAesBlockMode (AES_BlockMode blkmd)
{
    MODIFY_REG(AES->CRYPTCFG.WORDVAL, AESHASH_CRYPTCFG_AESMODE_M, ((uint32_t)blkmd << AESHASH_CRYPTCFG_AESMODE_S));
}

/**
  * \brief  Config AES key size.
  * \param  keysize  Key Size
  *                   This parameter can be any value of @ref AES_KEYSIZE
  */
static inline void AESHASH_configAesKeySize (AES_KeySize ksize)
{
    MODIFY_REG(AES->CRYPTCFG.WORDVAL, AESHASH_CRYPTCFG_AESKEYSZ_M, ((uint32_t)ksize << AESHASH_CRYPTCFG_AESKEYSZ_S));
}

/**
  * \brief  Write 1 data block (64 bytes) to HASH.
  * \param  pbuf  Pointer to data to be process, 64byte
  */
static inline void HASH_writeDataBlock (uint8_t *pbuf)
{
    for (uint32_t i = 0; i < 16; i++)
    {
        WRITE_REG(AES->INDATA.WORDVAL, *((uint32_t *)(pbuf + i * 4)));
    }
}

/**
  * \brief  Write 1 data block (16 bytes) to AES.
  * \param  pbuf  Pointer to data to be process, 16byte
  */
static inline void AES_writeDataBlock (uint8_t *pbuf)
{
    WRITE_REG(AES->INDATA.WORDVAL, *((uint32_t *)(pbuf + 0)));
    WRITE_REG(AES->INDATA.WORDVAL, *((uint32_t *)(pbuf + 4)));
    WRITE_REG(AES->INDATA.WORDVAL, *((uint32_t *)(pbuf + 8)));
    WRITE_REG(AES->INDATA.WORDVAL, *((uint32_t *)(pbuf + 12)));
}

/**
  * \brief  Read result block (16 bytes) from AES.
  * \param  pbuf  Pointer to result buffer, 16byte
  */
static inline void AES_readResultBlock (uint8_t *pbuf)
{
    *((uint32_t *)(pbuf + 0))  = __REV(AES->DIGEST00.WORDVAL);
    *((uint32_t *)(pbuf + 4))  = __REV(AES->DIGEST01.WORDVAL);
    *((uint32_t *)(pbuf + 8))  = __REV(AES->DIGEST02.WORDVAL);
    *((uint32_t *)(pbuf + 12)) = __REV(AES->DIGEST03.WORDVAL);
}

/**
  * \brief  AES ini
  * \param  cyptMode  AES Cypt mode
  *                    This parameter can be any value of @ref AES_CRYPTMODE
  * \param  keySize   AES Key size
  *                    This parameter can be any value of @ref AES_KEYSIZE
  * \param  blkMode   Block chain mode
  *                    This parameter can be any value of @ref AES_BLOCKMODE
  * \param  pKeyBuf   Pointer to Key, 16byte / 24byte / 32byte
  * \param  pIvNonce  Pointer to IV buffer(16 byte) in CBC mode
  *                   Pointer to Nonce buffer(16 byte) in CTR mode
  */
extern void AES_ini (AES_CyptMode cyptMode, AES_KeySize keySize, AES_BlockMode blkMode, uint8_t *pKeyBuf, uint8_t *pIvNonce);

/**
  * \brief  AES process block by polling
  * \param  pInputBlock   Pointer to the input message
  * \param  pOutputBlock  Pointer to the output message
  * \param  byteCnt       The quantity of data to be process
  * \note   The value of byteCnt must be a multiple of 16.
  */
extern void AES_processBlockByPolling (uint8_t *pInputBlock, uint8_t *pOutputBlock, uint32_t byteCnt);

/**
  * \brief  HASH ini
  * \param  oPMode    HASH Operation mode
  *                    This parameter can be any value of @ref AESHASH_OPERATIONMODE
  */
extern void HASH_ini (AESHASH_OperationMode oPMode);

/**
  * \brief  HASH process message by polling
  * \param  pMsgBuf   Pointer to the input message
  * \param  pHashBuf  Pointer to the hash result buffer
  * \param  byteCnt   The quantity of data to be process
  */
extern void HASH_processMessageByPolling (uint8_t *pMsgBuf, uint8_t *pHashBuf, uint32_t byteCnt);


#ifdef __cplusplus
}
#endif


#endif /* __AESHASH_H__ */
