/**
  * @file       edma.h
  * @author     yangjun
  * @version    v1.0.0
  * @date       2025/05/19
  * @brief      Header file for NS800RT7xxx dma module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|yangjun|2025/05/19|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __EDMA_H__
#define __EDMA_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"
#include <string.h>
#if defined (NS800RT7P65X)
    #include "NS800RT7xxx_TI_edma.h"
#endif


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/** @defgroup EDMA_EXPORTED_TYPES EDMA Exported Types
  * @{
  * @brief  Macro definitions are used with all files publicly about 'EDMA' module.
  */

/** @defgroup EDMA_DCHPRI_CONFIG EDMA Channel Priority Configuration
  * @{
  * @brief  Macro definitions about EDMA channel priority configuration.
  *         Recommending byte-level read and write operations
  */
#define EDMA_DCHPRI_INDEX(channel) \
        (((channel) & ~0x03UL) | (0x03UL - ((channel) & 0x03UL)))               /*!< Compute the offset unit from DCHPRI0 */
#define EDMA_DCHPRIn(base, channel) \
        ((volatile uint8_t *) & (base->DCHPRI0))[EDMA_DCHPRI_INDEX(channel)]    /*!< Get the pointer of DCHPRIn */

/**
  * @}
  */

/** @defgroup EDMA_TRANSFERSIZE EDMA Source/Destination Data Transfer Size
  * @{
  * @brief  Macro definitions about EDMA source/destination data transfer size.
  *         Values that can be passed to EDMA_configTransfer() as the \e srcStep/destStep parameter.
  */
typedef enum {
    EDMA_TRANSFERSIZE1BYTES  = 0x0U,    /*!< Source/Destination data transfer size is 1 byte every time */
    EDMA_TRANSFERSIZE2BYTES,            /*!< Source/Destination data transfer size is 2 bytes every time */
    EDMA_TRANSFERSIZE4BYTES,            /*!< Source/Destination data transfer size is 4 bytes every time */
    EDMA_TRANSFERSIZE16BYTES = 0x04U,   /*!< Source/Destination data transfer size is 16 bytes every time */
    EDMA_TRANSFERSIZE32BYTES            /*!< Source/Destination data transfer size is 32 bytes every time */
} EDMA_TransferSize;

/**
  * @}
  */

/** @defgroup EDMA_INTERRUPTENABLEMASK EDMA Interrupt Enable Mask
  * @{
  * @brief  Macro definitions about EDMA interrupt enable mask.
  *         Values that can be passed to EDMA_enableChannelInterrupts() as the \e mask parameter.
  */
typedef enum {
    EDMA_ERRORINTERRUPTENABLE = 0x1U,    /*!< Enable interrupt while channel error occurs */
    EDMA_MAJORINTERRUPTENABLE = 0x2U,    /*!< Enable interrupt while major count exhausted */
    EDMA_HALFINTERRUPTENABLE  = 0x4U     /*!< Enable interrupt while major count to half value */
} EDMA_InterruptEnableMask;

/**
  * @}
  */

/** @defgroup EDMA_MODULOCFG EDMA Modulo Configuration
  * @{
  * @brief  Macro definitions about EDMA modulo configuration.
  *         Values that can be passed to EDMA_configChannel() as the \e config parameter.
  */
typedef enum {
    EDMA_MODULODISABLE = 0x0U,    /*!< Disable modulo */
    EDMA_MODULO2BYTES,            /*!< Circular buffer size is 2 bytes */
    EDMA_MODULO4BYTES,            /*!< Circular buffer size is 4 bytes */
    EDMA_MODULO8BYTES,            /*!< Circular buffer size is 8 bytes  */
    EDMA_MODULO16BYTES,           /*!< Circular buffer size is 16 bytes */
    EDMA_MODULO32BYTES,           /*!< Circular buffer size is 32 bytes */
    EDMA_MODULO64BYTES,           /*!< Circular buffer size is 64 bytes */
    EDMA_MODULO128BYTES,          /*!< Circular buffer size is 128 bytes */
    EDMA_MODULO256BYTES,          /*!< Circular buffer size is 256 bytes */
    EDMA_MODULO512BYTES,          /*!< Circular buffer size is 512 bytes */
    EDMA_MODULO1KBYTES,           /*!< Circular buffer size is 1 K bytes */
    EDMA_MODULO2KBYTES,           /*!< Circular buffer size is 2 K bytes */
    EDMA_MODULO4KBYTES,           /*!< Circular buffer size is 4 K bytes */
    EDMA_MODULO8KBYTES,           /*!< Circular buffer size is 8 K bytes */
    EDMA_MODULO16KBYTES,          /*!< Circular buffer size is 16 K bytes */
    EDMA_MODULO32KBYTES,          /*!< Circular buffer size is 32 K bytes */
    EDMA_MODULO64KBYTES,          /*!< Circular buffer size is 64 K bytes*/
    EDMA_MODULO128KBYTES,         /*!< Circular buffer size is 128 K bytes */
    EDMA_MODULO256KBYTES,         /*!< Circular buffer size is 256 K bytes */
    EDMA_MODULO512KBYTES,         /*!< Circular buffer size is 512 K bytes */
    EDMA_MODULO1MBYTES,           /*!< Circular buffer size is 1 M bytes */
    EDMA_MODULO2MBYTES,           /*!< Circular buffer size is 2 M bytes */
    EDMA_MODULO4MBYTES,           /*!< Circular buffer size is 4 M bytes */
    EDMA_MODULO8MBYTES,           /*!< Circular buffer size is 8 M bytes */
    EDMA_MODULO16MBYTES,          /*!< Circular buffer size is 16 M bytes */
    EDMA_MODULO32MBYTES,          /*!< Circular buffer size is 32 M bytes */
    EDMA_MODULO64MBYTES,          /*!< Circular buffer size is 64 M bytes */
    EDMA_MODULO128MBYTES,         /*!< Circular buffer size is 128 M bytes */
    EDMA_MODULO256MBYTES,         /*!< Circular buffer size is 256 M bytes */
    EDMA_MODULO512MBYTES,         /*!< Circular buffer size is 512 M bytes */
    EDMA_MODULO1GBYTES,           /*!< Circular buffer size is 1 G bytes */
    EDMA_MODULO2GBYTES            /*!< Circular buffer size is 2 G bytes */
} EDMA_ModuloCfg;

/**
  * @}
  */

/** @defgroup EDMA_CHANNELLINKTYPE EDMA Channel Link Type
  * @{
  * @brief  Macro definitions about EDMA channel link type.
  *         Values that can be passed to EDMA_setChannelLink() as the \e type parameter.
  */
typedef enum {
    EDMA_LINKNONE = 0x0U,    /*!< No channel link */
    EDMA_MINORLINK,          /*!< Channel link after each minor loop */
    EDMA_MAJORLINK           /*!< Channel link while major loop count exhausted */
} EDMA_ChannelLinkType;

/**
  * @}
  */

/** @defgroup EDMA_CHANNELSTATUS EDMA Channel Status
  * @{
  * @brief  Macro definitions about EDMA channel status.
  *         Values that can be passed to EDMA_setChannelLink() as the \e type parameter.
  */
typedef enum {
    EDMA_DONEFLAG      = 0x1U,    /*!< DONE flag, set while transfer finished, CITER value exhausted */
    EDMA_ERRORFLAG     = 0x2U,    /*!< EDMA error flag, an error occurred in a transfer */
    EDMA_INTERRUPTFLAG = 0x4U     /*!< EDMA interrupt flag, set while an interrupt occurred of this channel */
} EDMA_ChannelStatus;

/**
  * @}
  */

/** @defgroup EDMA_GRPNUM EDMA Group Number
  * @{
  * @brief  Macro definitions about EDMA group number.
  */
typedef enum {
    EDMA_GRP0 = 0x0U,    /*!< EDMA Group 0 is included Channel 0~15 */
    EDMA_GRP1            /*!< EDMA Group 1 is included Channel 16~31 */
} EDMA_GrpNum;

/**
  * @}
  */

/** @defgroup EDMA_GRPPRI EDMA Group Priority
  * @{
  * @brief  Macro definitions about EDMA group priority.
  */
typedef enum {
    EDMA_GRP_PRI_LOW = 0x0U,    /*!< EDMA group lower priority */
    EDMA_GRP_PRI_HIGH           /*!< EDMA group higher priority */
} EDMA_GrpPri;

/**
  * @}
  */

/** @defgroup EDMA_MINOROFFSETCONFIG EDMA Minor Loop Mapping Configuration
  * @{
  * @brief  Macro definitions about EDMA minor loop mapping configuration.
  *         Values that can be passed to EDMA_setMinorOffsetConfig() as the \e config parameter.
  */
typedef struct {
    uint8_t enableSrcMinorOffset;     /*!< Enable(true) or Disable(false) source minor loop offset */
    uint8_t enableDestMinorOffset;    /*!< Enable(true) or Disable(false) destination minor loop offset */
    int32_t minorOffset;              /*!< Offset for a minor loop mapping */
} EDMA_MinorOffsetConfig;

/**
  * @}
  */

/** @defgroup EDMA_CHANNELPREEMPTIONCONFIG EDMA Channel Priority Configuration
  * @{
  * @brief  Macro definitions about EDMA channel priority configuration.
  *         Values that can be passed to EDMA_setChannelPreemptionConfig() as the \e config parameter.
  */
typedef struct {
    uint8_t enableChannelPreemption;    /*!< Channel can be suspended by other channel with higher priority */
    uint8_t enablePreemptAbility;       /*!< Channel can suspend other channel with low priority */
    uint8_t channelPriority;            /*!< Channel priority */
} EDMA_ChannelPreemptionConfig;

/**
  * @}
  */

/** @defgroup EDMA_COMMONCONFIG EDMA Common Configuration
  * @{
  * @brief  Macro definitions about EDMA common configuration.
  *         Values that can be passed to EDMA_configModule() as the \e config parameter.
  */
typedef struct {
    uint8_t enableContinuousLinkMode;          /*!< Enable (true) continuous link mode */
    uint8_t enableHaltOnError;                 /*!< Enable (true) transfer halt on error */
    uint8_t enableRoundRobinChnArbitration;    /*!< Enable (true) round robin channel arbitration method or \
                                                    fixed priority arbitration is used for channel selection */
    uint8_t enableRoundRobinGrpArbitration;    /*!< Enable (true) round robin group arbitration method or \
                                                    fixed priority arbitration is used for group selection */
    uint8_t enableDebugMode;                   /*!< Enable(true) EDMA debug mode */
    uint8_t enableEmlm;                        /*!< Enable Minor Loop Mapping */
} EDMA_CommonConfig;

/**
  * @}
  */

/** @defgroup EDMA_TCD EDMA TCD Register And Offset
  * @{
  * @brief  Macro definitions about EDMA TCD configuration.
  */
typedef struct {
    union {
        __IO uint32_t WORDVAL;
        struct {
            __IO  uint32_t SADDR    : 32; /*!< [31:0] R/W */
        } BIT;
    } SADDR;

    union {
        __IO uint32_t WORDVAL;
        struct {
            __IO  uint32_t SOFF     : 16; /*!< [15:0]  R/W */
            __IO  uint32_t DSIZE    : 3;  /*!< [18:16] R/W */
            __IO  uint32_t DMOD     : 5;  /*!< [23:19] R/W */
            __IO  uint32_t SSIZE    : 3;  /*!< [26:24] R/W */
            __IO  uint32_t SMOD     : 5;  /*!< [31:27] R/W */
        } BIT;
    } TO;

    union {
        __IO uint32_t WORDVAL;
        struct {
            __IO  uint32_t NBYTES    : 32; /*!< [31:0] R/W */
        } BIT;
    } NBYTES;

    union {
        __IO int32_t WORDVAL;
        struct {
            __IO  int32_t SLAST    : 32; /*!< [31:0] R/W */
        } BIT;
    } SLAST;

    union {
        __IO uint32_t WORDVAL;
        struct {
            __IO  uint32_t DADDR    : 32; /*!< [31:0] R/W */
        } BIT;
    } DADDR;

    union {
        __IO uint32_t WORDVAL;
        struct {
            __IO  uint32_t DOFF     : 16; /*!< [15:0]  R/W */
            __IO  uint32_t CITER    : 15; /*!< [30:16] R/W */
            __IO  uint32_t ELINK    : 1;  /*!< [31]    R/W */
        } BIT;
    } CITER;

    union {
        __IO int32_t WORDVAL;
        struct {
            __IO  int32_t DLASTSGA    : 32; /*!< [31:0] R/W */
        } BIT;
    } DLASTSGA;

    union {
        __IO uint32_t WORDVAL;
        struct {
            __IO  uint32_t START          : 1; /*!< [0]     R/W */
            __IO  uint32_t INTMAJOR       : 1; /*!< [1]     R/W */
            __IO  uint32_t INTHALF        : 1; /*!< [2]     R/W */
            __IO  uint32_t DREQ           : 1; /*!< [3]     R/W */
            __IO  uint32_t ESG            : 1; /*!< [4]     R/W */
            __IO  uint32_t MAJORELINK     : 1; /*!< [5]     R/W */
            __IO  uint32_t ACTIVE         : 1; /*!< [6]     R/W */
            __IO  uint32_t DONE           : 1; /*!< [7]     R/W */
            __IO  uint32_t MAJORLINKCH    : 5; /*!< [11:8]  R/W */
            __IO  uint32_t RSVD_13_12     : 1; /*!< [13:12] R/W */
            __IO  uint32_t BWC            : 2; /*!< [15:14] R/W */
            __IO  uint32_t BITER          : 15;/*!< [30:16] R/W */
            __IO  uint32_t ELINK          : 1; /*!< [31]    R/W */
      } BIT;
    } BITER;
} EDMA_Tcd;

/**
  * @}
  */

/** @defgroup EDMA_TRANSFERCONFIG EDMA Transfer Config struct
  * @{
  * @brief  Macro definitions about EDMA transfer configuration.
  *         Values that can be passed to EDMA_configChannel() as the \e config parameter.
  */
typedef struct {
    uint32_t channel;                      /*!< EDMA channel */
    uint32_t srcAddr;                      /*!< Source data address */
    uint32_t destAddr;                     /*!< Destination data address */
    int16_t  srcOffset;                    /*!< Sign-extended offset applied to the current source address to \
                                                form the next-state value as each source read is completed */
    int16_t  destOffset;                   /*!< Sign-extended offset applied to the current destination address \
                                                to form the next-state value as each destination write is completed */
    uint32_t minorLoopBytes;               /*!< Bytes to transfer in a minor loop */
    uint32_t majorLoopCounts;              /*!< Major loop iteration count */
    int32_t  slast;                        /*!< Last Source Address Adjustment */
    int32_t  dlast;                        /*!< Destination last address adjustment */
    uint8_t  enMajorInt;                   /*!< Enable or disable major interrupt */
    uint8_t  enDreq;                       /*!< Enable or disable request by hardware automatically */
    uint8_t  enTrigger;                    /*!< Enable or disable trigger function */
    uint8_t  enErrInt;                     /*!< Enable or disable err interrupt */
    uint8_t  startMode;                    /*!< 0:soft start  1:hardware start */
    uint8_t  resv;                         /*!< Resv bit */
    EDMA_TransferSize srcTransferSize;     /*!< Source data transfer size */
    EDMA_TransferSize destTransferSize;    /*!< Destination data transfer size */
    EDMA_Tcd* nextTcd;                     /*!< SCATTER/GATHER next tcd */
} EDMA_TransferConfig;

/**
  * @}
  */

/** @defgroup EDMA_CR EDMA Control Register Bits
  * @{
  * @brief  Macro definitions about the bit fields in the EDMA control register definition.
  */
#define EDMA_CR_EDBG         (0x2UL)        /*!< Enable debug mode */
#define EDMA_CR_ERCA         (0x4UL)        /*!< Enable Round Robin Channel Arbitration */
#define EDMA_CR_ERGA         (0x8UL)        /*!< Enable Round Robin Group Arbitration */
#define EDMA_CR_HOE          (0x10UL)       /*!< Halt On Error */
#define EDMA_CR_HALT         (0x20UL)       /*!< Halt EDMA Operations */
#define EDMA_CR_CLM          (0x40UL)       /*!< Continuous Link Mode on/off */
#define EDMA_CR_EMLM         (0x80UL)       /*!< Enable Minor Loop Mapping */
#define EDMA_CR_GRP0PRI_S    (8UL)          /*!< Group 0 Priority bit */
#define EDMA_CR_GRP0PRI      (0x100UL)      /*!< Group 0 Priority */
#define EDMA_CR_GRP1PRI_S    (10UL)         /*!< Group 1 Priority bit */
#define EDMA_CR_GRP1PRI      (0x400UL)      /*!< Group 1 Priority */
#define EDMA_CR_ECX          (0x10000UL)    /*!< Error Cancel Transfer */
#define EDMA_CR_CX           (0x20000UL)    /*!< Cancel Transfer */

/**
  * @}
  */

/** @defgroup EDMA_IRQCR EDMA Interrupt Request Control Register Bits
  * @{
  * @brief  Macro definitions about the bit fields in the EDMA interrupt request control register definition.
  */
#define EDMA_IR_CEEI_S    (0UL)             /*!< Clear the error interrupt enable bit for the corresponding channel */
#define EDMA_IR_CEEI_M    (0x1FUL)          /*!< CEEI MASK */
#define EDMA_IR_CAEE      (0x40UL)          /*!< Clear All Enable Error Interrupts  */
#define EDMA_IR_NOP0      (0x80UL)          /*!< No Op Enable 0 */
#define EDMA_IR_SEEI_S    (8UL)             /*!< Set the error interrupt enable bit for the corresponding channel */
#define EDMA_IR_SEEI_M    (0x1F00UL)        /*!< SEEI MASK */
#define EDMA_IR_SAEE      (0x4000UL)        /*!< Set All Enable Error Interrupts */
#define EDMA_IR_NOP1      (0x8000UL)        /*!< No Op Enable 1 */
#define EDMA_IR_CERQ_S    (16UL)            /*!< Clear the enable request bit for the corresponding channel */
#define EDMA_IR_CERQ_M    (0x1F0000UL)      /*!< CERQ MASK */
#define EDMA_IR_CAER      (0x400000UL)      /*!< Clear all enable request bits */
#define EDMA_IR_NOP2      (0x800000UL)      /*!< No Op Enable 2 */
#define EDMA_IR_SERQ_S    (24UL)            /*!< Set the enable request bit for the corresponding channel */
#define EDMA_IR_SERQ_M    (0x1F000000UL)    /*!< SERQ MASK */
#define EDMA_IR_SAER      (0x40000000UL)    /*!< Set All Enable Requests */
#define EDMA_IR_NOP3      (0x80000000UL)    /*!< No Op Enable 3 */

/**
  * @}
  */

/** @defgroup EDMA_SC EDMA Start Clear Register Bits
  * @{
  * @brief  Macro definitions about the bit fields in the EDMA start clear register definition.
  */
#define EDMA_SC_CDNE_S    (0UL)             /*!< Clear the DONE bit for the corresponding channel */
#define EDMA_SC_CDNE_M    (0x1FUL)          /*!< CDNE MASK */
#define EDMA_SC_CADN      (0x40UL)          /*!< Clears All DONE fields */
#define EDMA_SC_NOP4      (0x80UL)          /*!< No Op Enable 4 */
#define EDMA_SC_SSRT_S    (8UL)             /*!< Set the START bit of the corresponding channel */
#define EDMA_SC_SSRT_M    (0x1F00UL)        /*!< SSRT MASK */
#define EDMA_SC_SAST      (0x4000UL)        /*!< Set All START fields (activates all channels) */
#define EDMA_SC_NOP5      (0x8000UL)        /*!< No Op Enable 5 */
#define EDMA_SC_CERR_S    (16UL)            /*!< Clear the error indicator bit for the corresponding channel */
#define EDMA_SC_CERR_M    (0x1F0000UL)      /*!< CERR MASK */
#define EDMA_SC_CAEI      (0x400000UL)      /*!< Clear All Error Indicators */
#define EDMA_SC_NOP6      (0x800000UL)      /*!< No Op Enable 6 */
#define EDMA_SC_CINT_S    (24UL)            /*!< Clear the interrupt request bit of the corresponding channel */
#define EDMA_SC_CINT_M    (0x1F000000UL)    /*!< CINT MASK */
#define EDMA_SC_CAIR      (0x40000000UL)    /*!< Clear All Interrupt Requests */
#define EDMA_SC_NOP7      (0x80000000UL)    /*!< No Op Enable 7 */

/**
  * @}
  */

/** @defgroup EDMA_DCHPRI EDMA Channel Priority Register Bits
  * @{
  * @brief  Macro definitions about the bit fields in the EDMA channel priority register definition.
  */
#define EDMA_CHPR_BYTE_DPA         (0x40UL)    /*!< Enable Channel Preemption */
#define EDMA_CHPR_BYTE_DPA_S       (6UL)       /*!< DPA Bit */
#define EDMA_CHPR_BYTE_ECP         (0x80UL)    /*!< Disable Preempt Ability */
#define EDMA_CHPR_BYTE_ECP_S       (7UL)       /*!< ECP Bit */
#define EDMA_CHPR_BYTE_GRPPRI      (0x30UL)    /*!< Group Priority Status */
#define EDMA_CHPR_BYTE_GRPPRI_S    (4UL)       /*!< GRPPRI Bit */

/**
  * @}
  */

/** @defgroup EDMA_TCD_TO EDMA TCD Transfer Offset Register Bits
  * @{
  * @brief  Macro definitions about the bit fields in the EDMA TCD transfer offset register definition.
  */
#define EDMA_TCD_TO_SOFF_S     (0UL)             /*!< Source address signed offset */
#define EDMA_TCD_TO_SOFF_M     (0xFFFFUL)        /*!< SOFF MASK */
#define EDMA_TCD_TO_DSIZE_S    (16UL)            /*!< Destination data transfer size */
#define EDMA_TCD_TO_DSIZE_M    (0x70000UL)       /*!< DSIZE MASK */
#define EDMA_TCD_TO_DMOD_S     (19UL)            /*!< Destination Address Modulo */
#define EDMA_TCD_TO_DMOD_M     (0xF80000UL)      /*!< DMOD Mask */
#define EDMA_TCD_TO_SSIZE_S    (24UL)            /*!< Source data transfer size */
#define EDMA_TCD_TO_SSIZE_M    (0x7000000UL)     /*!< SSIZE Mask */
#define EDMA_TCD_TO_SMOD_S     (27UL)            /*!< Source Address Modulo */
#define EDMA_TCD_TO_SMOD_M     (0xF8000000UL)    /*!< SMOD Mask */

/**
  * @}
  */

/** @defgroup EDMA_TCD_NBYTES(TCD_NBYTES_MLNO) EDMA TCD Minor Loop Offset (TCD_NBYTES_MLNO) Register Bits
  * @{
  * @brief  Macro definitions about the bit fields in the EDMA TCD minor loop offset register definition.
  */
#define EDMA_TCD_NBYTES_MLNO_NBYTES_S    (0UL)             /*!< Minor Byte Transfer Count */
#define EDMA_TCD_NBYTES_MLNO_NBYTES_M    (0xFFFFFFFFUL)    /*!< NBYTES Mask */

/**
  * @}
  */

/** @defgroup EDMA_TCD_NBYTES(TCD_NBYTES_MLOFFNO) EDMA TCD Minor Loop Offset (TCD_NBYTES_MLOFFNO) Register Bits
  * @{
  * @brief  Macro definitions about the bit fields in the EDMA TCD minor loop offset register definition.
  */
#define EDMA_TCD_NBYTES_MLOFFNO_NBYTES_S    (0UL)             /*!< Minor Byte Transfer Count */
#define EDMA_TCD_NBYTES_MLOFFNO_NBYTES_M    (0x3FFFFFFFUL)    /*!< NBYTES Mask */
#define EDMA_TCD_NBYTES_MLOFFNO_DMLOE       (0x40000000UL)    /*!< Destination Minor Loop Offset Enable */
#define EDMA_TCD_NBYTES_MLOFFNO_SMLOE       (0x80000000UL)    /*!< Source Minor Loop Offset Enable */

/**
  * @}
  */

/** @defgroup EDMA_TCD_NBYTES(TCD_NBYTES_MLOFFYES) EDMA TCD Minor Loop Offset (TCD_NBYTES_MLOFFYES) Register Bits
  * @{
  * @brief  Macro definitions about the bit fields in the EDMA TCD minor loop offset register definition.
  */
#define EDMA_TCD_NBYTES_MLOFFYES_NBYTES_S    (0UL)              /*!< Minor Byte Transfer Count */
#define EDMA_TCD_NBYTES_MLOFFYES_NBYTES_M    (0x000003FFUL)     /*!< NBYTES Mask */
#define EDMA_TCD_NBYTES_MLOFFYES_MLOFF_S     (10UL)             /*!< A sign-extended offset applied to the source \
                                                                    or destination address */
#define EDMA_TCD_NBYTES_MLOFFYES_MLOFF_M     (0x3FFFFC00UL)     /*!< MLOFF Mask */
#define EDMA_TCD_NBYTES_MLOFFYES_DMLOE       (0x40000000UL)     /*!< Destination Minor Loop Offset Enable */
#define EDMA_TCD_NBYTES_MLOFFYES_SMLOE       (0x80000000UL)     /*!< Source Minor Loop Offset Enable */

/**
  * @}
  */

/** @defgroup EDMA_TCD_CITER(ELINKNO) EDMA TCD Current Minor Loop Link (ELINKNO) Register Bits
  * @{
  * @brief  Macro definitions about the bit fields in the EDMA TCD current minor loop link (ELINKNO) register definition.
  */
#define EDMA_TCD_CITER_ELINKNO_DOFF_S     (0UL)             /*!< Destination Address Signed Offset */
#define EDMA_TCD_CITER_ELINKNO_DOFF_M     (0xFFFFUL)        /*!< DOFF Mask */
#define EDMA_TCD_CITER_ELINKNO_CITER_S    (16UL)            /*!< Current Major Iteration Count */
#define EDMA_TCD_CITER_ELINKNO_CITER_M    (0x7FFF0000UL)    /*!< CITER Mask */
#define EDMA_TCD_CITER_ELINKNO_ELINK      (0x80000000UL)    /*!< Enable channel-to-channel linking on minor-loop complete */

/**
  * @}
  */

/** @defgroup EDMA_TCD_CITER(ELINKYES) EDMA TCD Current Minor Loop Link (ELINKYES) Register Bits
  * @{
  * @brief  Macro definitions about the bit fields in the EDMA TCD current minor loop link (ELINKYES) register definition.
  */
#define EDMA_TCD_CITER_ELINKYES_DOFF_S      (0UL)             /*!< Destination Address Signed Offset */
#define EDMA_TCD_CITER_ELINKYES_DOFF_M      (0xFFFFUL)        /*!< DOFF Mask */
#define EDMA_TCD_CITER_ELINKYES_CITER_S     (16UL)            /*!< Current Major Iteration Count */
#define EDMA_TCD_CITER_ELINKYES_CITER_M     (0x01FF0000UL)    /*!< CITER Mask */
#define EDMA_TCD_CITER_ELINKYES_LINKCH_S    (25UL)            /*!< Minor Loop Link Channel Number */
#define EDMA_TCD_CITER_ELINKYES_LINKCH_M    (0x3E000000UL)    /*!< LINKCH Mask */
#define EDMA_TCD_CITER_ELINKYES_ELINK       (0x80000000UL)    /*!< Enable channel-to-channel linking on minor-loop complete */

/**
  * @}
  */

/** @defgroup EDMA_TCD_BITER(ELINKNO) EDMA TCD Begining Minor Loop Link (ELINKNO) Register Bits
  * @{
  * @brief  Macro definitions about the bit fields in the EDMA TCD begining minor loop link register definition.
  */
#define EDMA_TCD_BITER_ELINKNO_START            (0x1UL)           /*!< Channel Start */
#define EDMA_TCD_BITER_ELINKNO_INTMAJOR         (0x2UL)           /*!< Enable an interrupt when major iteration count completes */
#define EDMA_TCD_BITER_ELINKNO_INTMAJOR_S       (1UL)             /*!< INTMAJOR Bit */
#define EDMA_TCD_BITER_ELINKNO_INTHALF          (0x4UL)           /*!< Enable an interrupt when major counter is half complete */
#define EDMA_TCD_BITER_ELINKNO_INTHALF_S        (2UL)             /*!< INTHALF Bit */
#define EDMA_TCD_BITER_ELINKNO_DREQ             (0x8UL)           /*!< Disable Request */
#define EDMA_TCD_BITER_ELINKNO_DREQ_S           (3UL)             /*!< DREQ Bit */
#define EDMA_TCD_BITER_ELINKNO_ESG              (0x10UL)          /*!< Enable Scatter/Gather Processing */
#define EDMA_TCD_BITER_ELINKNO_ESG_S            (4UL)             /*!< ESG Bit */
#define EDMA_TCD_BITER_ELINKNO_MAJORELINK       (0x20UL)          /*!< Enable channel-to-channel linking on major loop complete */
#define EDMA_TCD_BITER_ELINKNO_MAJORELINK_S     (5UL)             /*!< MAJORELINK Mask */
#define EDMA_TCD_BITER_ELINKNO_ACTIVE           (0x40UL)          /*!< Channel Active Flag */
#define EDMA_TCD_BITER_ELINKNO_DONE             (0x80UL)          /*!< Channel Done Flag */
#define EDMA_TCD_BITER_ELINKNO_DONE_S           (7UL)             /*!< DONE Bit */
#define EDMA_TCD_BITER_ELINKNO_MAJORLINKCH_S    (8UL)             /*!< Major Loop Link Channel Number */
#define EDMA_TCD_BITER_ELINKNO_MAJORLINKCH_M    (0xF00UL)         /*!< MAJORLINKCH Mask */
#define EDMA_TCD_BITER_ELINKNO_BWC_S            (14UL)            /*!< Bandwidth Control */
#define EDMA_TCD_BITER_ELINKNO_BWC_M            (0xC000UL)        /*!< BWC Mask */
#define EDMA_TCD_BITER_ELINKNO_BITER_S          (16UL)            /*!< Starting major iteration count */
#define EDMA_TCD_BITER_ELINKNO_BITER_M          (0x7FFF0000UL)    /*!< BITER Mask */
#define EDMA_TCD_BITER_ELINKNO_ELINK            (0x80000000UL)    /*!< Enables channel-to-channel linking on minor loop complete */
#define EDMA_TCD_BITER_ELINKNO_ELINK_S          (31UL)            /*!< ELINK Bit */

/**
  * @}
  */

/** @defgroup EDMA_TCD_BITER(ELINKYES) EDMA TCD Begining Minor Loop Link (ELINKYES) Register Bits
  * @{
  * @brief  Macro definitions about the bit fields in the EDMA TCD begining minor loop link register definition.
  */
#define EDMA_TCD_BITER_ELINKYES_START            (0x1UL)           /*!< Channel Start */
#define EDMA_TCD_BITER_ELINKYES_INTMAJOR         (0x2UL)           /*!< Enable an interrupt when major iteration count completes */
#define EDMA_TCD_BITER_ELINKYES_INTMAJOR_S       (1UL)             /*!< INTMAJOR Bit */
#define EDMA_TCD_BITER_ELINKYES_INTHALF          (0x4UL)           /*!< Enable an interrupt when major counter is half complete */
#define EDMA_TCD_BITER_ELINKYES_INTHALF_S        (2UL)             /*!< INTHALF Bit */
#define EDMA_TCD_BITER_ELINKYES_DREQ             (0x8UL)           /*!< Disable Request */
#define EDMA_TCD_BITER_ELINKYES_DREQ_S           (3UL)             /*!< DREQ Bit */
#define EDMA_TCD_BITER_ELINKYES_ESG              (0x10UL)          /*!< Enable Scatter/Gather Processing */
#define EDMA_TCD_BITER_ELINKYES_ESG_S            (4UL)             /*!< ESG Bit */
#define EDMA_TCD_BITER_ELINKYES_MAJORELINK       (0x20UL)          /*!< Enable channel-to-channel linking on major loop complete */
#define EDMA_TCD_BITER_ELINKYES_MAJORELINK_S     (5UL)             /*!< MAJORELINK Mask */
#define EDMA_TCD_BITER_ELINKYES_ACTIVE           (0x40UL)          /*!< Channel Active Flag */
#define EDMA_TCD_BITER_ELINKYES_DONE             (0x80UL)          /*!< Channel Done Flag */
#define EDMA_TCD_BITER_ELINKYES_DONE_S           (7UL)             /*!< DONE Bit */
#define EDMA_TCD_BITER_ELINKYES_MAJORLINKCH_S    (8UL)             /*!< Major Loop Link Channel Number */
#define EDMA_TCD_BITER_ELINKYES_MAJORLINKCH_M    (0xF00UL)         /*!< MAJORLINKCH Mask */
#define EDMA_TCD_BITER_ELINKYES_BWC_S            (14UL)            /*!< Bandwidth Control */
#define EDMA_TCD_BITER_ELINKYES_BWC_M            (0xC000UL)        /*!< BWC Mask */
#define EDMA_TCD_BITER_ELINKYES_BITER_S          (16UL)            /*!< Starting major iteration count */
#define EDMA_TCD_BITER_ELINKYES_BITER_M          (0x01FF0000UL)    /*!< BITER Mask */
#define EDMA_TCD_BITER_ELINKYES_LINKCH_S         (25UL)            /*!< Link Channel Number */
#define EDMA_TCD_BITER_ELINKYES_LINKCH_M         (0x3E000000UL)    /*!< LINKCH Mask */
#define EDMA_TCD_BITER_ELINKYES_ELINK            (0x80000000UL)    /*!< Enables channel-to-channel linking on minor loop complete */
#define EDMA_TCD_BITER_ELINKYES_ELINK_S          (31UL)            /*!< ELINK Bit */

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
  * \brief  EDMA cancel transfer.
  * \param  edma   The base address of the EDMA module.
  *                 - EDMA1: EDMA1 base address index
  *                 - EDMA2: EDMA2 base address index
  */
static inline void EDMA_setTransferCx (EDMA_TypeDef *edma)
{
    SET_BIT(edma->CR.WORDVAL, EDMA_CR_CX);
}

/**
  * \brief  EDMA error cancel transfer.
  * \param  edma   The base address of the EDMA module.
  *                 - EDMA1: EDMA1 base address index
  *                 - EDMA2: EDMA2 base address index
  */
static inline void EDMA_setTransferEcx (EDMA_TypeDef *edma)
{
    SET_BIT(edma->CR.WORDVAL, EDMA_CR_ECX);
}

/**
  * \brief  EDMA group priority setting.
  * \param  edma      The base address of the EDMA module.
  *                    - EDMA1: EDMA1 base address index
  *                    - EDMA2: EDMA2 base address index
  * \param  group     The EDMA group number.
  *                    This parameter can be any value of @ref EDMA_GRPNUM
  * \param  priority  The EDMA group prority.
  *                    This parameter can be any value of @ref EDMA_GRPPRI
  */
static inline void EDMA_setGroupPriority (EDMA_TypeDef *edma, EDMA_GrpNum group, EDMA_GrpPri priority)
{
    uint32_t shift = (EDMA_CR_GRP0PRI_S + (EDMA_CR_GRP1PRI_S - EDMA_CR_GRP0PRI_S) * (uint32_t)group);

    MODIFY_REG(edma->CR.WORDVAL, (0x1UL << shift), ((uint32_t)priority << shift));
}

/**
  * \brief  Minor Loop Mapping setting.
  * \param  edma      The base address of the EDMA module.
  *                    - EDMA1: EDMA1 base address index
  *                    - EDMA2: EDMA2 base address index
  * \param  enable    Enable Minor Loop Mapping.
  *                    - 0: Dsiable
  *                    - 1: Enable
  */
static inline void EDMA_enableEmlm (EDMA_TypeDef *edma, bool enable)
{
    if (enable)
    {
        SET_BIT(edma->CR.WORDVAL, EDMA_CR_EMLM);
    }
    else
    {
        CLEAR_BIT(edma->CR.WORDVAL, EDMA_CR_EMLM);
    }
}

/**
  * \brief  Continuous link mode setting.
  * \param  edma   The base address of the EDMA module.
  *                 - EDMA1: EDMA1 base address index
  *                 - EDMA2: EDMA2 base address index
  * \param  on     Continuous link mode is off/on.
  *                 - 0: Off
  *                 - 1: On
  */
static inline void EDMA_enableClm (EDMA_TypeDef *edma, bool on)
{
    if (on)
    {
        SET_BIT(edma->CR.WORDVAL, EDMA_CR_CLM);
    }
    else
    {
        CLEAR_BIT(edma->CR.WORDVAL, EDMA_CR_CLM);
    }
}

/**
  * \brief  Halt DMA Operations.
  * \param  edma    The base address of the EDMA module.
  *                  - EDMA1: EDMA1 base address index
  *                  - EDMA2: EDMA2 base address index
  * \param  halt    Halt DMA Operations.
  *                  - 0: Normal operation
  *                  - 1: DMA operations halted
  */
static inline void EDMA_haltTransfer (EDMA_TypeDef *edma, bool halt)
{
    if (halt)
    {
        SET_BIT(edma->CR.WORDVAL, EDMA_CR_HALT);
    }
    else
    {
        CLEAR_BIT(edma->CR.WORDVAL, EDMA_CR_HALT);
    }
}

/**
  * \brief  Enable Round Robin Group Arbitration.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  control    Round Robin Group Arbitration selection.
  *                     - 0: Fixed priority arbitration
  *                     - 1: Round robin arbitratio
  */
static inline void EDMA_enableErga (EDMA_TypeDef *edma, bool control)
{
    if (control)
    {
        SET_BIT(edma->CR.WORDVAL, EDMA_CR_ERGA);
    }
    else
    {
        CLEAR_BIT(edma->CR.WORDVAL, EDMA_CR_ERGA);
    }
}

/**
  * \brief  Enable Round Robin Channel Arbitration.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  control    Enable Round Robin Channel Arbitration.
  *                     - 0: Fixed priority arbitration within each group
  *                     - 1: Round robin arbitration within each group
  */
static inline void EDMA_enableErca (EDMA_TypeDef *edma, bool control)
{
    if (control)
    {
        SET_BIT(edma->CR.WORDVAL, EDMA_CR_ERCA);
    }
    else
    {
        CLEAR_BIT(edma->CR.WORDVAL, EDMA_CR_ERCA);
    }
}

/**
  * \brief  Enable debugging and determine the EDMA operation when in debug mode.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  control    Enable Debug mode.
  *                     - 0: When the chip is in Debug mode, the EDMA continues to operate.
  *                     - 1: When the chip is in Debug mode, the EDMA stalls the start of a new channel.
  *                          but executing channels are allowed to complete.
  */
static inline void EDMA_enableEdbg (EDMA_TypeDef *edma, bool control)
{
    if (control)
    {
        SET_BIT(edma->CR.WORDVAL, EDMA_CR_EDBG);
    }
    else
    {
        CLEAR_BIT(edma->CR.WORDVAL, EDMA_CR_EDBG);
    }
}

/**
  * \brief  Gets the EDMA channel error status flags.
  * \param  edma   The base address of the EDMA module.
  *                 - EDMA1: EDMA1 base address index
  *                 - EDMA2: EDMA2 base address index
  * \return Returns the status of error status.
  *                 - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
static inline uint32_t DMA_getErrorStatusFlags (EDMA_TypeDef *edma)
{
    return READ_REG(edma->ES.WORDVAL);
}

/**
  * \brief  Enables the multiple DMA hardware channel request.
  * \param  edma    The base address of the EDMA module.
  *                  - EDMA1: EDMA1 base address index
  *                  - EDMA2: EDMA2 base address index
  * \param  data    Enable Multi DMA Request.
  *                  - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
static inline void EDMA_enableMultiChannelRequest (EDMA_TypeDef *edma, uint32_t data)
{
    WRITE_REG(edma->ERQ.WORDVAL, data);
}

/**
  * \brief  Enables the EDMA hardware channel request.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  */
static inline void EDMA_enableChannelRequest (EDMA_TypeDef *edma, uint8_t channel)
{
    WRITE_REG(edma->SERQ, channel);
}

/**
  * \brief  Disable the EDMA hardware channel request.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  */
static inline void EDMA_disableChannelRequest (EDMA_TypeDef *edma, uint8_t channel)
{
    WRITE_REG(edma->CERQ, channel);
}

/**
  * \brief  Enable the interrupt source for the EDMA transfer.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  * \param  mask       Interrupt mask.
  *                     This parameter can be any value of @ref EDMA_INTERRUPTENABLEMASK
  */
static inline void EDMA_enableChannelInterrupts (EDMA_TypeDef *edma, \
                                                 uint8_t channel, \
                                                 EDMA_InterruptEnableMask mask)
{
    /* Enable error interrupt */
    if (mask & EDMA_ERRORINTERRUPTENABLE)
    {
        SET_BIT(edma->EEI.WORDVAL, (0x1U << channel));
    }

    /* Enable Major interrupt */
    if (mask & EDMA_MAJORINTERRUPTENABLE)
    {
        SET_BIT(edma->TCD[channel].BITER, EDMA_TCD_BITER_ELINKNO_INTMAJOR);
    }

    /* Enable Half major interrupt */
    if (mask & EDMA_HALFINTERRUPTENABLE)
    {
        SET_BIT(edma->TCD[channel].BITER, EDMA_TCD_BITER_ELINKNO_INTHALF);
    }
}

/**
  * \brief  Gets the EDMA channel done flags.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  * \return Returns the current channel done flag
  *                     - bool: 0/1
  */
static inline bool DMA_getChannelDoneFlags(EDMA_TypeDef *edma, uint8_t channel)
{
    EDMA_Tcd *tcdRegs;
    bool done;

    tcdRegs = (EDMA_Tcd *)&(edma->TCD[channel]);
    done = READ_BIT(tcdRegs->BITER.WORDVAL, EDMA_TCD_BITER_ELINKNO_DONE) >> EDMA_TCD_BITER_ELINKNO_DONE_S;

    return done;
}

/**
  * \brief  Disable the interrupt source for the EDMA transfer.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  * \param  mask       Interrupt mask.
  *                     This parameter can be any value of @ref EDMA_INTERRUPTENABLEMASK
  */
static inline void EDMA_disableChannelInterrupts (EDMA_TypeDef *edma, uint8_t channel, \
                                                  EDMA_InterruptEnableMask mask)
{
    /* Disable error interrupt */
    if (mask & EDMA_ERRORINTERRUPTENABLE)
    {
        CLEAR_BIT(edma->EEI.WORDVAL, (0x1U << channel));
    }

    /* Disable Major interrupt */
    if (mask & EDMA_MAJORINTERRUPTENABLE)
    {
        CLEAR_BIT(edma->TCD[channel].BITER, EDMA_TCD_BITER_ELINKNO_INTMAJOR);
    }

    /* Disable Half major interrupt */
    if (mask & EDMA_HALFINTERRUPTENABLE)
    {
        CLEAR_BIT(edma->TCD[channel].BITER, EDMA_TCD_BITER_ELINKNO_INTHALF);
    }
}

/**
  * \brief  Clears the EDMA channel status done flags.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  */
static inline void EDMA_clearChannelStatusDoneFlags (EDMA_TypeDef *edma, uint32_t channel)
{
    /* Clear DONE bit flag */
    MODIFY_REG(edma->CDNE, (uint8_t)0x1FUL, channel);
}

/**
  * \brief  Clears the EDMA channel status error flags.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  */
static inline void EDMA_clearChannelStatusErrorFlags (EDMA_TypeDef *edma, uint32_t channel)
{
    /* Clear ERROR bit flag */
    MODIFY_REG(edma->CERR, (uint8_t)0x1FUL, channel);
}

/**
  * \brief  Gets the EDMA all channel error flags.
  * \param  edma   The base address of the EDMA module.
  *                 - EDMA1: EDMA1 base address index
  *                 - EDMA2: EDMA2 base address index
  * \return Returns the channel error flag.
  *                 - uint32_t: 0x00UL - 0xFFFFFFFFUL
  *                 - bit x: EDMA channel x error flag.
  */
static inline uint32_t DMA_getAllChannelErrorFlags (EDMA_TypeDef *edma)
{
    return READ_REG(edma->ERR.WORDVAL);
}

/**
  * \brief  Clear the EDMA all channel error flags .
  * \param  edma   The base address of the EDMA module.
  *                 - EDMA1: EDMA1 base address index
  *                 - EDMA2: EDMA2 base address index
  */
static inline void DMA_clearAllChannelErrorFlags (EDMA_TypeDef *edma)
{
    WRITE_REG(edma->ERR.WORDVAL, 0xFFFFFFFFUL);
}

/**
  * \brief  Gets the EDMA all channel hardware request status.
  * \param  edma   The base address of the EDMA module.
  *                 - EDMA1: EDMA1 base address index
  *                 - EDMA2: EDMA2 base address index
  * \return Returns the channel hardware request status.
  *                 - uint32_t: 0x00UL - 0xFFFFFFFFUL
  *                 - bit x: EDMA channel x hardware request status.
  */
static inline uint32_t DMA_getAllChannelHardwareRequestStatus (EDMA_TypeDef *edma)
{
    return READ_REG(edma->HRS.WORDVAL);
}

/**
  * \brief  Clears the EDMA channel status int flags.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  */
static inline void EDMA_clearChannelStatusIntFlags (EDMA_TypeDef *edma, uint32_t channel)
{
    /* Clear INT bit flag */
    MODIFY_REG(edma->CINT, (uint8_t)0x1FUL, channel);
}

/**
  * \brief  Start the EDMA transfer.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  */
static inline void EDMA_startTransfer (EDMA_TypeDef *edma, uint8_t channel)
{
    EDMA_enableChannelRequest(edma, channel);
}

/**
  * \brief  Soft start the EDMA transfer.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  */
static inline void EDMA_startTransfersoft (EDMA_TypeDef *edma, uint8_t channel)
{
    WRITE_REG(edma->SSRT, channel);
}

/**
  * \brief  Gets the EDMA channel interrupt status flags.
  * \param  edma   The base address of the EDMA module.
  *                 - EDMA1: EDMA1 base address index
  *                 - EDMA2: EDMA2 base address index
  * \return Returns the EDMA channel interrupt status flags.
  *                 - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
static inline uint32_t DMA_getChannelIntStatus (EDMA_TypeDef *edma)
{
    return READ_REG(edma->INT.WORDVAL);
}

/**
  * \brief  Reset the EDMA TCD.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  */
static inline void EDMA_resetTcd (EDMA_TypeDef *edma, uint8_t channel)
{
    EDMA_Tcd *tcdRegs;

    tcdRegs = (EDMA_Tcd *)&(edma->TCD[channel]);

    memset(tcdRegs, 0UL, sizeof(EDMA_Tcd));
}

/**
  * \brief  Push content of TCD structure into hardware TCD register.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  * \param  tcd        Tcd Point to TCD structure.
  *                     - This parameter can be any value of @ref EDMA_TCD
  */
static inline void EDMA_installTCD (EDMA_TypeDef *edma, uint32_t channel, EDMA_Tcd *tcd)
{
    /* Push tcd into hardware TCD register */
    edma->TCD[channel].SADDR.WORDVAL     = tcd->SADDR.WORDVAL;
    edma->TCD[channel].DADDR.WORDVAL     = tcd->DADDR.WORDVAL;
    edma->TCD[channel].TO.WORDVAL        = tcd->TO.WORDVAL;
    edma->TCD[channel].NBYTES            = tcd->NBYTES.WORDVAL;
    edma->TCD[channel].SLAST.WORDVAL     = tcd->SLAST.WORDVAL;
    edma->TCD[channel].DLASTSGA.WORDVAL  = tcd->DLASTSGA.WORDVAL;
    edma->TCD[channel].CITER             = tcd->CITER.WORDVAL;
    edma->TCD[channel].BITER             = 0UL;
    edma->TCD[channel].BITER             = tcd->BITER.WORDVAL;
}

/**
  * \brief  Sets the minor offset for the EDMA TCD.
  * \note   This function must call after the EDMA_configChannel, otherwise the value written will be overwritten.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  * \param  config     config A pointer to the minor offset configuration structure.
  *                     - This parameter can be any value of @ref EDMA_MINOROFFSETCONFIG
  */
static inline void EDMA_setMinorOffsetConfig (EDMA_TypeDef *edma, \
                                              uint8_t channel, \
                                              EDMA_MinorOffsetConfig *config)
{
    uint32_t data = 0UL;
    bool flag = 0;

    data = READ_REG(edma->TCD[channel].NBYTES) & (uint32_t)(EDMA_TCD_NBYTES_MLOFFYES_DMLOE | \
                                                            EDMA_TCD_NBYTES_MLOFFYES_SMLOE | \
                                                            EDMA_TCD_NBYTES_MLOFFYES_NBYTES_M);
    if (config->enableSrcMinorOffset)
    {
        SET_BIT(data, EDMA_TCD_NBYTES_MLOFFYES_SMLOE);
        flag = 1;
    }
    if (config->enableDestMinorOffset)
    {
        SET_BIT(data, EDMA_TCD_NBYTES_MLOFFYES_DMLOE);
        flag = 1;
    }
    if (flag)
    {
        data |= (((uint32_t)config->minorOffset) << EDMA_TCD_NBYTES_MLOFFYES_MLOFF_S) & EDMA_TCD_NBYTES_MLOFFYES_MLOFF_M;
        WRITE_REG(edma->TCD[channel].NBYTES, data);
    }
}

/**
  * \brief  Sets the source modulo and the destination modulo for the EDMA TCD.
  * \param  edma          The base address of the EDMA module.
  *                        - EDMA1: EDMA1 base address index
  *                        - EDMA2: EDMA2 base address index
  * \param  channel       Channel num.
  *                        - uint8_t: 0x00 - 0x1F
  * \param  srcModulo     srcModulo A source modulo value
  *                        This parameter can be any value of @ref EDMA_MODULOCFG
  * \param  destModulo    destModulo A destination modulo value
  *                        This parameter can be any value of @ref EDMA_MODULOCFG
  */
static inline void EDMA_setModulo (EDMA_TypeDef *edma, uint32_t channel, \
                                   EDMA_ModuloCfg srcModulo, EDMA_ModuloCfg destModulo)
{
    MODIFY_REG(edma->TCD[channel].TO.WORDVAL, (uint32_t)(EDMA_TCD_TO_SMOD_M | EDMA_TCD_TO_DMOD_M), \
               (uint32_t)(srcModulo << EDMA_TCD_TO_SMOD_S) | (uint32_t)(destModulo << EDMA_TCD_TO_DMOD_S));
}

/**
  * \brief  Enable/Disable auto stop requeset.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  * \param  enable     Enable or Disable auto stop request
  *                     - 0: The channel's ERQ field is not affected
  *                     - 1: The channel's ERQ field value changes to 0 when the major loop is complete
  */
static inline void EDMA_enableAutoStopRequest (EDMA_TypeDef *edma, uint8_t channel, bool enable)
{
    if (enable)
    {
        SET_BIT(edma->TCD[channel].BITER, EDMA_TCD_BITER_ELINKNO_DREQ);
    }
    else
    {
        CLEAR_BIT(edma->TCD[channel].BITER, EDMA_TCD_BITER_ELINKNO_DREQ);
    }
}

/**
  * \brief  Configures the EDMA tcd structure and link the next tcd.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  config     Tcd config param.
  *                     This parameter can be any value of @ref EDMA_TRANSFERCONFIG
  * \param  nextTcd    next tcd
  *                     This parameter can be any value of @ref EDMA_TCD
  */
static inline void EDMA_configTcdTransfer (EDMA_Tcd *tcd, const EDMA_TransferConfig *config, \
                                           EDMA_Tcd *nextTcd)
{
    uint16_t mask;

    /* Source address */
    WRITE_REG(tcd->SADDR.WORDVAL, config->srcAddr);

    /* Destination address */
    WRITE_REG(tcd->DADDR.WORDVAL, config->destAddr);

    /* Modify ssize and dsize */
    MODIFY_REG(tcd->TO.WORDVAL, (uint32_t)(EDMA_TCD_TO_SSIZE_M | EDMA_TCD_TO_DSIZE_M), \
               (config->srcTransferSize << EDMA_TCD_TO_SSIZE_S) | \
               (config->destTransferSize << EDMA_TCD_TO_DSIZE_S));

    /* Source address signed offset */
    mask = (uint16_t)(config->srcOffset & (uint16_t)EDMA_TCD_TO_SOFF_M);
    MODIFY_REG(tcd->TO.WORDVAL, EDMA_TCD_TO_SOFF_M, (uint32_t)mask);

    /* SDestination address signed offset */
    mask = (uint16_t)(config->destOffset & (uint16_t)EDMA_TCD_CITER_ELINKNO_DOFF_M);
    MODIFY_REG(tcd->CITER.WORDVAL, EDMA_TCD_CITER_ELINKNO_DOFF_M, (uint32_t)mask);

    /* Minor byte transfer count */
    WRITE_REG(tcd->NBYTES.WORDVAL, config->minorLoopBytes);

    /* Current major iteration count */
    MODIFY_REG(tcd->CITER.WORDVAL, EDMA_TCD_CITER_ELINKNO_CITER_M, \
               (uint32_t)(config->majorLoopCounts << EDMA_TCD_CITER_ELINKNO_CITER_S));

    /* Starting major iteration count */
    MODIFY_REG(tcd->BITER.WORDVAL, EDMA_TCD_BITER_ELINKNO_BITER_M, \
               (uint32_t)(config->majorLoopCounts << EDMA_TCD_BITER_ELINKNO_BITER_S));

    WRITE_REG(tcd->SLAST.WORDVAL, (uint32_t)config->slast);
    WRITE_REG(tcd->DLASTSGA.WORDVAL, (uint32_t)config->dlast);

    /* Enable scatter/gather processing */
    if (nextTcd)
    {
        WRITE_REG(tcd->DLASTSGA.WORDVAL, (uint32_t)nextTcd);

        /* Enable Scatter/Gather Processing */
        SET_BIT(tcd->BITER.WORDVAL, EDMA_TCD_BITER_ELINKNO_ESG);

        /* Clear DREQ */
        CLEAR_BIT(tcd->BITER.WORDVAL, EDMA_TCD_BITER_ELINKNO_DREQ);
    }
}

/**
  * \brief  Sets the channel link for the EDMA transfer.
  * \param  edma             The base address of the EDMA module.
  *                           - EDMA1: EDMA1 base address index
  *                           - EDMA2: EDMA2 base address index
  * \param  channel          Channel num.
  *                           - uint8_t: 0x00 - 0x1F
  * \param  type             Channel Link type.
  *                           This parameter can be any value of @ref EDMA_CHANNELLINKTYPE
  * \param  linkedChannel    Linked Channel num.
  *                           - uint8_t: 0x00 - 0x1F
  */
static inline void EDMA_setChannelLink (EDMA_TypeDef *edma, uint32_t channel, \
                                        EDMA_ChannelLinkType type, uint32_t linkedChannel)
{
    EDMA_Tcd *tcdRegs;

    tcdRegs = (EDMA_Tcd *)(&edma->TCD[channel]);
    if (type == EDMA_MINORLINK)
    {
        /* Enable minor link */
        SET_BIT(tcdRegs->BITER.WORDVAL, EDMA_TCD_BITER_ELINKYES_ELINK);
        SET_BIT(tcdRegs->CITER.WORDVAL, EDMA_TCD_CITER_ELINKYES_ELINK);

        /* Set linked channel */
        MODIFY_REG(tcdRegs->CITER.WORDVAL, EDMA_TCD_CITER_ELINKYES_LINKCH_M, \
                   (uint32_t)(linkedChannel << EDMA_TCD_CITER_ELINKYES_LINKCH_S));
        MODIFY_REG(tcdRegs->BITER.WORDVAL, EDMA_TCD_BITER_ELINKYES_LINKCH_M, \
                   (uint32_t)(linkedChannel << EDMA_TCD_BITER_ELINKYES_LINKCH_S));
    }
    else if (type == EDMA_MAJORLINK)
    {
        /* Enable major link */
        SET_BIT(tcdRegs->BITER.WORDVAL, EDMA_TCD_BITER_ELINKYES_MAJORELINK);

        /* Set major linked channel */
        MODIFY_REG(tcdRegs->BITER.WORDVAL, EDMA_TCD_BITER_ELINKYES_MAJORLINKCH_M, \
                   (uint32_t)(linkedChannel << EDMA_TCD_BITER_ELINKYES_MAJORLINKCH_S));
    }
    else
    {
        /* Disable minor link */
        CLEAR_BIT(tcdRegs->BITER.WORDVAL, EDMA_TCD_BITER_ELINKYES_ELINK);
        CLEAR_BIT(tcdRegs->CITER.WORDVAL, EDMA_TCD_CITER_ELINKYES_ELINK);

        /* Disable major link */
        CLEAR_BIT(tcdRegs->BITER.WORDVAL, EDMA_TCD_BITER_ELINKYES_MAJORELINK);
    }
}

/**
  * \brief  Configures the EDMA channel preemption feature.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  * \param  type       DMA channel priority configuration.
  *                     This parameter can be any value of @ref EDMA_CHANNELPREEMPTIONCONFIG
  */
static inline void EDMA_setChannelPreemption (EDMA_TypeDef *edma, uint32_t channel, \
                                              const EDMA_ChannelPreemptionConfig *config)
{
    uint8_t cfg = 0;

    cfg = EDMA_DCHPRIn(edma, channel);

    if (config->enablePreemptAbility)
    {
        cfg &= (uint8_t)(~EDMA_CHPR_BYTE_DPA);
    }
    else
    {
        cfg |= (uint8_t)(EDMA_CHPR_BYTE_DPA);
    }
    if (config->enableChannelPreemption)
    {
        cfg |= (uint8_t)(EDMA_CHPR_BYTE_ECP);
    }
    else
    {
        cfg &= (uint8_t)(~EDMA_CHPR_BYTE_ECP);
    }

    EDMA_DCHPRIn(edma, channel) = cfg;
}

/**
  * \brief  Configures the EDMA channel preemption feature.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  * \param  type       DMA channel priority configuration.
  *                     This parameter can be any value of @ref EDMA_CHANNELPREEMPTIONCONFIG
  */
static inline void EDMA_setChannelPreemptionConfig (EDMA_TypeDef *edma, uint32_t channel, \
                                                    const EDMA_ChannelPreemptionConfig *config)
{
    uint8_t cfg = 0;

    if (config->enablePreemptAbility)
    {
        cfg &= (uint8_t)(~EDMA_CHPR_BYTE_DPA);
    }
    else
    {
        cfg |= (uint8_t)(EDMA_CHPR_BYTE_DPA);
    }
    if (config->enableChannelPreemption)
    {
        cfg |= (uint8_t)(EDMA_CHPR_BYTE_ECP);
    }
    else
    {
        cfg &= (uint8_t)(~EDMA_CHPR_BYTE_ECP);
    }
    cfg |= config->channelPriority;

    EDMA_DCHPRIn(edma, channel) = cfg;
}

/**
  * \brief  Get the group priority about EDMA channel.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  */
static inline uint8_t EDMA_getChannelGroupPriority (EDMA_TypeDef *edma, uint32_t channel)
{
    return (uint8_t)((EDMA_DCHPRIn(edma, channel) & EDMA_CHPR_BYTE_GRPPRI) >> EDMA_CHPR_BYTE_GRPPRI_S);
}

/**
  * \brief  Configures the EDMA TCD Source Address Register and Destination Address Register.
  * \param  edma        The base address of the EDMA module.
  *                      - EDMA1: EDMA1 base address index
  *                      - EDMA2: EDMA2 base address index
  * \param  channel     Channel num.
  *                      - uint8_t: 0x00 - 0x1F
  * \param  destAddr    Destnationadddress.
  *                      - uint32_t: 0x00UL - 0xFFFFFFFFUL
  * \param  srcAddr     Source address.
  *                      - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
extern void EDMA_configAddresses (EDMA_TypeDef *edma, uint8_t channel, uint32_t destAddr, uint32_t srcAddr);

/**
  * \brief  Configures the EDMA TCD Source Address Register.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  *                     - uint8_t: 0x00 - 0x1F
  * \param  srcAddr    Source address.
  *                     - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
extern void EDMA_configTcdSrcAddresses (EDMA_TypeDef *edma, uint8_t channel, uint32_t srcAddr);

/**
  * \brief  Configures the EDMA TCD Destination Address Register.
  * \param  edma        The base address of the EDMA module.
  *                      - EDMA1: EDMA1 base address index
  *                      - EDMA2: EDMA2 base address index
  * \param  channel     Channel num.
  *                      - uint8_t: 0x00 - 0x1F
  * \param  destAddr    Destnation adddress.
  *                      - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
extern void EDMA_configTcdDestAddresses (EDMA_TypeDef *edma, uint8_t channel, uint32_t destAddr);

/**
  * @brief  Configures the EDMA mode.
  * @param  dma              The base address of the EDMA module.
  *                           - EDMA1: EDMA1 base address index
  *                           - EDMA2: EDMA2 base address index
  * @param  channel          Channel num.
  *                           - uint8_t: 0x00 - 0x1F
  * @param  enableTrigger    Enable trigger.
  *                           - bool: 0 or 1
  * @param  enableDreq       Disable request.
  *                           - bool: 0 or 1
  */
extern void EDMA_configMode (EDMA_TypeDef *edma, uint8_t channel, bool enableTrigger, bool enableDreq);

/**
  * \brief  Configures the EDMA transfer structure configurations.
  * \param  edma          The base address of the EDMA module.
  *                        - EDMA1: EDMA1 base address index
  *                        - EDMA2: EDMA2 base address index
  * \param  channel       Channel num.
  *                        - uint8_t: 0x00 - 0x1F
  * \param  srcStep       Source data transfer size.
  *                        - This parameter can be any value of @ref EDMA_TransferSize
  * \param  destStep      Destination data transfer size.
  *                        - This parameter can be any value of @ref EDMA_TransferSize
  * \param  srcOffset     Source address signed offset.
  *                        - int16_t: -2^15 - 2^15-1
  * \param  destOffset    Destination address signed offset.
  *                        - int16_t: -2^15 - 2^15-1
  */
extern void EDMA_configTransfer (EDMA_TypeDef *edma, uint8_t channel, EDMA_TransferSize srcStep, \
                                 EDMA_TransferSize destStep, int16_t srcOffset, int16_t destOffset);

/**
  * \brief  Configures the EDMA TCD Minor Byte Count.
  * \param  edma           The base address of the EDMA module.
  *                         - EDMA1: EDMA1 base address index
  *                         - EDMA2: EDMA2 base address index
  * \param  channel        Channel num.
  *                         - uint8_t: 0x00 - 0x1F
  * \param  minor_bytes    Minor Byte Transfer Count.
  *                         - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
extern void EDMA_configMinorloop (EDMA_TypeDef *edma, uint8_t channel, uint32_t minor_bytes);

/**
  * \brief  Configures the EDMA TCD Major Loop Count.
  * \param  edma           The base address of the EDMA module.
  *                         - EDMA1: EDMA1 base address index
  *                         - EDMA2: EDMA2 base address index
  * \param  channel        Channel num.
  *                         - uint8_t: 0x00 - 0x1F
  * \param  minor_bytes    Minor Byte Transfer Count.
  *                         - uint32_t: 0x00UL - 0xFFFFFFFFUL
  */
extern void EDMA_configMajorloop (EDMA_TypeDef *edma, uint8_t channel, uint32_t majorLoopCounts);

/**
  * \brief  Configures the EDMA TCD Last Source Address and Last Destination Address.
  * \param  edma       The base address of the EDMA module.
  *                     - EDMA1: EDMA1 base address index
  *                     - EDMA2: EDMA2 base address index
  * \param  channel    Channel num.
  * \param  slast      set the SLAST value.
  *                     - int32_t: -2^31 - 2^31-1
  * \param  dlast      set the DLAST value.
  *                     - int32_t: -2^31 - 2^31-1
  */
extern void EDMA_adjustAddr (EDMA_TypeDef *edma, uint8_t channel, int32_t slast, int32_t dlast);

/**
  * \brief  Configure the corresponding DMA channel.
  * \param  edma      The base address of the EDMA module.
  *                    - EDMA1: EDMA1 base address index
  *                    - EDMA2: EDMA2 base address index
  * \param  config    DMA transfer config.
  *                    This parameter can be any value of @ref EDMA_TRANSFERCONFIG
  */
extern void EDMA_configChannel (EDMA_TypeDef *edma, EDMA_TransferConfig *config);

/**
  * \brief  Initialize the basic configuration of the EDMA peripheral.
  * \param  edma      The base address of the EDMA module.
  *                    - EDMA1: EDMA1 base address index
  *                    - EDMA2: EDMA2 base address index
  * \param  config    DMA common config.
  *                    This parameter can be any value of @ref EDMA_COMMONCONFIG
  */
extern void EDMA_configModule (EDMA_TypeDef *edma, const EDMA_CommonConfig *config);

/**
  * \brief  Initializes the EDMA peripheral.
  * \param  edma   The base address of the EDMA module.
  *                 - EDMA1: EDMA1 base address index
  *                 - EDMA2: EDMA2 base address index
  */
extern void EDMA_initialize (EDMA_TypeDef *edma);

/**
  * \brief  Get the Absolute Address for EDMA.
  * \param  edma         The base address of the EDMA module.
  *                       - EDMA1: EDMA1 base address index
  *                       - EDMA2: EDMA2 base address index
  * \param  virtualAddr  a value is the virtual address to be pass in.
  */
extern uint32_t EDMA_getAbsAddrForMultiCore (uint32_t virtualAddr);


#ifdef __cplusplus
}
#endif


#endif /* __EDMA_H__ */
