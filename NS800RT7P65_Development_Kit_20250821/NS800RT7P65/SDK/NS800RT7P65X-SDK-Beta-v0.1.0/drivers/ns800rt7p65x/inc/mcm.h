/**
  * @file       mcm.h
  * @author     Alex-J, yangjun
  * @version    v1.0.0
  * @date       2025/5/26
  * @brief      Header file for NS800RT7xxx mcm module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther |Date     |Describe
  * -------|-------|---------|-----------------
  * v1.0.0|Alex-J/yangjun|2025/5/26|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __MCM_H__
#define __MCM_H__


#ifdef __cplusplus
extern "C"
{
#endif


#include "NS800RTxxxx.h"


/*******************************************************************************
 * Definitions
 *******************************************************************************/

/** @defgroup MCM_EXPORTED_TYPES MCM Exported Types
  * @{
  * @brief  Macro definitions are used with all files publicly about 'MCM' module.
  */

/** @defgroup MCM_CPUIDREGBIT MCM CPUID register bits
  * @{
  * @brief  Macro definitions about MCM_CPUID register bits definition.
  */
#define MCM_CPUID_CPUID_S    MCM_CPUID_CPUID_Pos    /*!< MCM_CPUID Bit Position (Bit 0) */
#define MCM_CPUID_CPUID_M    MCM_CPUID_CPUID_Msk    /*!< CPUID (Bitfield-Mask: 0x03) */

/**
  * @}
  */

/** @defgroup MCM_CPCRREGBIT MCM CPCR register bits
  * @{
  * @brief  Macro definitions about MCM_CPCR register bits definition.
  */
#define MCM_CPCR_AHBSPRI_S   MCM_CPCR_AHBSPRI_Pos    /*!< CPCR_AHBSPRI Bit Position (Bit 0) */
#define MCM_CPCR_AHBSPRI_M   MCM_CPCR_AHBSPRI_Msk    /*!< AHBSPRI (Bitfield-Mask: 0x01) */

/**
  * @}
  */

/** @defgroup MCM_ISCRREGBIT CPU MCM ISCR register bits
  * @{
  * @brief  Macro definitions about MCM_ISCR register bits definition.
  */
#define MCM_ISCR_ICDET_S    MCM_ISCR_ICDET_Pos    /*!< ISCR_ICDET Bit Position (Bit 2) */
#define MCM_ISCR_ICDET_M    MCM_ISCR_ICDET_Msk    /*!< ICDET (Bitfield-Mask: 0x01) */
#define MCM_ISCR_DCDET_S    MCM_ISCR_DCDET_Pos    /*!< ISCR_DCDET Bit Position (Bit 3) */
#define MCM_ISCR_DCDET_M    MCM_ISCR_DCDET_Msk    /*!< DCDET (Bitfield-Mask: 0x01) */
#define MCM_ISCR_WABS_S     MCM_ISCR_WABS_Pos     /*!< ISCR_WABS Bit Position (Bit 5) */
#define MCM_ISCR_WABS_M     MCM_ISCR_WABS_Msk     /*!< WABS (Bitfield-Mask: 0x01) */
#define MCM_ISCR_WABSO_S    MCM_ISCR_WABSO_Pos    /*!< ISCR_WABSO Bit Position (Bit 6) */
#define MCM_ISCR_WABSO_M    MCM_ISCR_WABSO_Msk    /*!< WABSO (Bitfield-Mask: 0x01) */
#define MCM_ISCR_FIOC_S     MCM_ISCR_FIOC_Pos     /*!< ISCR_FIOC Bit Position (Bit 8) */
#define MCM_ISCR_FIOC_M     MCM_ISCR_FIOC_Msk     /*!< FIOC (Bitfield-Mask: 0x01) */
#define MCM_ISCR_FDZC_S     MCM_ISCR_FDZC_Pos     /*!< ISCR_FDZC Bit Position (Bit 9) */
#define MCM_ISCR_FDZC_M     MCM_ISCR_FDZC_Msk     /*!< FDZC (Bitfield-Mask: 0x01) */
#define MCM_ISCR_FOFC_S     MCM_ISCR_FOFC_Pos     /*!< ISCR_FOFC Bit Position (Bit 10) */
#define MCM_ISCR_FOFC_M     MCM_ISCR_FOFC_Msk     /*!< FOFC (Bitfield-Mask: 0x01) */
#define MCM_ISCR_FUFC_S     MCM_ISCR_FUFC_Pos     /*!< ISCR_FUFC Bit Position (Bit 11) */
#define MCM_ISCR_FUFC_M     MCM_ISCR_FUFC_Msk     /*!< FUFC (Bitfield-Mask: 0x01) */
#define MCM_ISCR_FIXC_S     MCM_ISCR_FIXC_Pos     /*!< ISCR_FIXC Bit Position (Bit 12) */
#define MCM_ISCR_FIXC_M     MCM_ISCR_FIXC_Msk     /*!< FIXC (Bitfield-Mask: 0x01) */
#define MCM_ISCR_FIDC_S     MCM_ISCR_FIDC_Pos     /*!< ISCR_FIDC Bit Position (Bit 15) */
#define MCM_ISCR_FIDC_M     MCM_ISCR_FIDC_Msk     /*!< FIDC (Bitfield-Mask: 0x01) */
#define MCM_ISCR_WABE_S     MCM_ISCR_WABE_Pos     /*!< ISCR_WABE Bit Position (Bit 21) */
#define MCM_ISCR_WABE_M     MCM_ISCR_WABE_Msk     /*!< WABE (Bitfield-Mask: 0x01) */
#define MCM_ISCR_FIOCE_S    MCM_ISCR_FIOCE_Pos    /*!< ISCR_FIOCE Bit Position (Bit 24) */
#define MCM_ISCR_FIOCE_M    MCM_ISCR_FIOCE_Msk    /*!< FIOCE (Bitfield-Mask: 0x01) */
#define MCM_ISCR_FDZCE_S    MCM_ISCR_FDZCE_Pos    /*!< ISCR_FDZCE Bit Position (Bit 25) */
#define MCM_ISCR_FDZCE_M    MCM_ISCR_FDZCE_Msk    /*!< FDZCE (Bitfield-Mask: 0x01) */
#define MCM_ISCR_FOFCE_S    MCM_ISCR_FOFCE_Pos    /*!< ISCR_FOFCE Bit Position (Bit 26) */
#define MCM_ISCR_FOFCE_M    MCM_ISCR_FOFCE_Msk    /*!< FOFCE (Bitfield-Mask: 0x01) */
#define MCM_ISCR_FUFCE_S    MCM_ISCR_FUFCE_Pos    /*!< ISCR_FUFCE Bit Position (Bit 27) */
#define MCM_ISCR_FUFCE_M    MCM_ISCR_FUFCE_Msk    /*!< FUFCE (Bitfield-Mask: 0x01) */
#define MCM_ISCR_FIXCE_S    MCM_ISCR_FIXCE_Pos    /*!< ISCR_FIXCE Bit Position (Bit 28) */
#define MCM_ISCR_FIXCE_M    MCM_ISCR_FIXCE_Msk    /*!< FIXCE (Bitfield-Mask: 0x01) */
#define MCM_ISCR_FIDCE_S    MCM_ISCR_FIDCE_Pos    /*!< ISCR_FIDCE Bit Position (Bit 31) */
#define MCM_ISCR_FIDCE_M    MCM_ISCR_FIDCE_Msk    /*!< FIDCE (Bitfield-Mask: 0x01) */

/**
  * @}
  */

/** @defgroup MCM_CSTCREGBIT CPU MCM CSTC register bits
  * @{
  * @brief  Macro definitions about MCM_CSTC register bits definition.
  */
#define MCM_CSTC_STCALIB_S    MCM_CSTC_STCALIB_Pos    /*!< CSTC_STCALI Bit Position (Bit 0) */
#define MCM_CSTC_STCALIB_M    MCM_CSTC_STCALIB_Msk    /*!< STCALIB (Bitfield-Mask: 0x3FFFFFF) */

/**
  * @}
  */

/** @defgroup MCM_CECRREGBIT CPU MCM CECR register bits
  * @{
  * @brief  Macro definitions about MCM_CECR register bits definition.
  */
#define MCM_CECR_ICDETCE_S    MCM_CECR_ICDETCE_Pos    /*!< CECR_ICDETCE Bit Position (Bit 0) */
#define MCM_CECR_ICDETCE_M    MCM_CECR_ICDETCE_Msk    /*!< ICDETCE (Bitfield-Mask: 0xF) */
#define MCM_CECR_DCDETCE_S    MCM_CECR_DCDETCE_Pos    /*!< CECR_DCDETCE Bit Position (Bit 4) */
#define MCM_CECR_DCDETCE_M    MCM_CECR_DCDETCE_Msk    /*!< DCDETCE (Bitfield-Mask: 0xF) */

/**
  * @}
  */

/** @defgroup CPU_COREINDEX CPU Module's Core Index
  * @{
  * @brief  Values is used to represent the index of number of the CPU core.
  */
typedef enum {
    DEFAULT_NO_CORE = 0U,    /*!< Reset initial value */
    CPU_CORE_1,              /*!< CPU Core 1 */
    CPU_CORE_2               /*!< CPU Core 2 */
} CPU_CoreIndex;

/**
  * @}
  */

/** @defgroup CPU_CACHEERRINTSEL CPU MCM cache error interrupt selection
  * @{
  * @brief  Macro definitions about CPU MCM cache error interrupt selection.
  */
typedef enum {
    CPU_CACHE_TAG_RAM_CORRECT_INT = 0U,    /*!< Cache tag RAM correctable error interrupt */
    CPU_CACHE_TAG_RAM_UNCORRECT_INT,       /*!< Cache tag RAM uncorrectable error interrupt */
    CPU_CACHE_DATA_RAM_CORRECT_INT,        /*!< Cache data RAM correctable error interrupt */
    CPU_CACHE_DATA_RAM_UNCORRECT_INT       /*!< Cache data RAM uncorrectable error interrupt */
} CPU_CacheErrIntSel;

/**
  * @}
  */

/**
  * @}
  */

/** @defgroup CPU_ITCM_VRTLADDR CPU ITCM Virtual Address
  * @{
  * @brief  Macro definitions about CPU itcm virtual address.
  */
#define CPU_ITCM_VRTLADDR_START    (0x00000000UL)    /*!< CPU ITCM Virtual Start Address */
#define CPU_ITCM_VRTLADDR_END      (0x0001FFFFUL)    /*!< CPU ITCM Virtual End Address */

/**
  * @}
  */

/** @defgroup CPUx_DTCM_VRTLADDR CPU DTCM Virtual Address (x = 1 or 2)
  * @{
  * @brief  Macro definitions about CPU dtcm virtual address.
  */
#define CPU_DTCM_VRTLADDR_START    (0x20000000UL)    /*!< CPU DTCM Virtual Start Address */
#define CPU_DTCM_VRTLADDR_END      (0x2001FFFFUL)    /*!< CPU DTCM Virtual End Address */

/**
  * @}
  */

/** @defgroup CPUx_TCM_ABSADDROFFSET CPU Core x ITCM or DTCM
  *            Absolute Address Offset Value (x = 1 or 2)
  * @{
  * @brief  Macro definitions about CPUx itcm or dtcm absolute address offset.
  */
#define CPU1_ITCM_DTCM_ABSADDR_OFFSET    (0x01000000UL)    /*!< CPU1 ITCM or DTCM Absolute Address Offset */
#define CPU2_ITCM_DTCM_ABSADDR_OFFSET    (0x01020000UL)    /*!< CPU2 ITCM or DTCM Absolute Address Offset */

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
 * \brief  Gets the CPU ID.
 * \note   This function returns the CPU index num from the MCM_CPUID Register.
 *
 * \param  mcm  mcm pointer to a MCM_TypeDef structure
 *               - MCM: MCM base address index
 * \return Returns the value of CPU core index. Enum from \e CPU_CoreIndex
 */
static inline CPU_CoreIndex MCM_getCoreIndex (MCM_TypeDef *mcm)
{
    return (CPU_CoreIndex)READ_BIT((mcm->CPUID.WORDVAL >> MCM_CPUID_CPUID_S), MCM_CPUID_CPUID_M);
}

/**
 * \brief  Sets the CPU software higher priority in AHB bus.
 *
 * \param  mcm  mcm pointer to a MCM_TypeDef structure
 *               - MCM: MCM base address index
 */
static inline void MCM_setCoreAhbHighPriIsSW (MCM_TypeDef *mcm)
{
    CLEAR_BIT(mcm->CPCR.WORDVAL, (MCM_CPCR_AHBSPRI_M << MCM_CPCR_AHBSPRI_S));
}

/**
 * \brief  Sets the CPU interface higher priority in AHB bus.
 *
 * \param  mcm  mcm pointer to a MCM_TypeDef structure
 *               - MCM: MCM base address index
 */
static inline void MCM_setCoreAhbHighPriIsIF (MCM_TypeDef *mcm)
{
    SET_BIT(mcm->CPCR.WORDVAL, (MCM_CPCR_AHBSPRI_M << MCM_CPCR_AHBSPRI_S));
}

/**
 * \brief  Gets the CPU AHB bus priority.
 *
 * \param  mcm  mcm pointer to a MCM_TypeDef structure
 *               - MCM: MCM base address index
 * \return Returns the CPU AHB bus priority.
 *               - 0: software high priority
 *               - 1: interface high priority
 */
static inline uint32_t MCM_getCoreAhbPriCfg (MCM_TypeDef *mcm)
{
    return READ_BIT((mcm->CPCR.WORDVAL >> MCM_CPCR_AHBSPRI_S), MCM_CPCR_AHBSPRI_M);
}

/**
 * \brief  CPU MCM get status.
 *
 * \param  mcm     mcm pointer to a MCM_TypeDef structure
 *                  - MCM: MCM base address index
 * \return Returns the CPU MCM status.
 */
static inline uint16_t MCM_getStatus (MCM_TypeDef *mcm)
{
    uint16_t status_msk = (MCM_ISCR_ICDET_M | MCM_ISCR_DCDET_M | MCM_ISCR_WABS_M | MCM_ISCR_WABSO_M | 
                          MCM_ISCR_FIOC_M | MCM_ISCR_FDZC_M | MCM_ISCR_FOFC_M | MCM_ISCR_FUFC_M | 
                          MCM_ISCR_FIXC_M | MCM_ISCR_FIDC_M );

    return (uint16_t)(READ_BIT(mcm->ISCR.WORDVAL, status_msk));
}

/**
 * \brief  Clear the CPU MCM error status.
 *
 * \param  mcm    mcm pointer to a MCM_TypeDef structure
 *                 - MCM: MCM base address index
 * \param  clear  the value is used to clear MCM error status
 *                  This parameter can be one of the following \b @ref MCM_ISCRREGBIT:
 *                        MCM_ISCR_ICDET_M
 *                        MCM_ISCR_DCDET_M
 *                        MCM_ISCR_WABS_M
 */
static inline void MCM_clearErrorStatus (MCM_TypeDef *mcm, uint8_t clear)
{
    uint8_t status_msk = (MCM_ISCR_ICDET_M | MCM_ISCR_DCDET_M | MCM_ISCR_WABS_M);

    SET_BIT(mcm->ISCR.WORDVAL, (uint32_t)(clear & status_msk));
}

/**
 * \brief  Enable the CPU MCM interrupt.
 *
 * \param  mcm     mcm pointer to a MCM_TypeDef structure
 *                  - MCM: MCM base address index
 * \param  enable  the value is used to enable MCM interrupt
 *                  his parameter can be one of the following \b @ref MCM_ISCRREGBIT:
 *                        MCM_ISCR_WABE_M
 *                        MCM_ISCR_FIOCE_M
 *                        MCM_ISCR_FDZCE_M
 *                        MCM_ISCR_FOFCE_M
 *                        MCM_ISCR_FUFCE_M
 *                        MCM_ISCR_FIXCE_M
 *                        MCM_ISCR_FIDCE_M
 */
static inline void MCM_enableCoreMCMInterrupt (MCM_TypeDef *mcm, uint32_t enable)
{
    uint32_t en_msk = (MCM_ISCR_WABE_M | MCM_ISCR_FIOCE_M | MCM_ISCR_FDZCE_M | MCM_ISCR_FOFCE_M | MCM_ISCR_FUFCE_M |
                       MCM_ISCR_FIXCE_M | MCM_ISCR_FIDCE_M);

    WRITE_REG(mcm->ISCR.WORDVAL, (enable & en_msk));
}

/**
 * \brief  Disable the CPU MCM interrupt.
 *
 * \param  mcm     mcm pointer to a MCM_TypeDef structure
 *                  - MCM: MCM base address index
 * \param  enable  the value is used to disable MCM interrupt
 *                  his parameter can be one of the following \b @ref MCM_ISCRREGBIT:
 *                        MCM_ISCR_WABE_M
 *                        MCM_ISCR_FIOCE_M
 *                        MCM_ISCR_FDZCE_M
 *                        MCM_ISCR_FOFCE_M
 *                        MCM_ISCR_FUFCE_M
 *                        MCM_ISCR_FIXCE_M
 *                        MCM_ISCR_FIDCE_M
 */
static inline void MCM_disableCoreMCMInterrupt (MCM_TypeDef *mcm, uint32_t disable)
{
    uint32_t dis_msk = (MCM_ISCR_WABE_M | MCM_ISCR_FIOCE_M | MCM_ISCR_FDZCE_M | MCM_ISCR_FOFCE_M | MCM_ISCR_FUFCE_M |
                        MCM_ISCR_FIXCE_M | MCM_ISCR_FIDCE_M);

    CLEAR_BIT(mcm->ISCR.WORDVAL, ((disable & dis_msk) | MCM_ISCR_ICDET_M | MCM_ISCR_DCDET_M | MCM_ISCR_WABS_M));
}

/**
 * \brief  Set MCM tick calibration
 *
 * \param  mcm    mcm pointer to a MCM_TypeDef structure
 *                 - MCM: MCM base address index
 * \param  calib  the value is used to set tick calibration.
 */
static inline void MCM_setTickCalibration (MCM_TypeDef *mcm, uint32_t calib)
{
    WRITE_REG(mcm->CSTC.WORDVAL, (calib & MCM_CSTC_STCALIB_M));
}

/**
 * \brief  Get MCM tick calibration
 *
 * \param  mcm    mcm pointer to a MCM_TypeDef structure
 *                 - MCM: MCM base address index
 * \return the value of the tick calibration.
 */
static inline uint32_t MCM_getTickCalibration (MCM_TypeDef *mcm)
{
    return READ_BIT(mcm->CSTC.WORDVAL, MCM_CSTC_STCALIB_M);
}

/**
 * \brief  Set I-Cache error interrupt enable
 *
 * \param  mcm  mcm pointer to a MCM_TypeDef structure
 *               - MCM: MCM base address index
 * \param  sel  the value is used to select cache error interrupt enable.
 */
static inline void MCM_setICacheErrorInterrupt (MCM_TypeDef *mcm, CPU_CacheErrIntSel sel)
{
    MODIFY_REG(mcm->CECR.WORDVAL, MCM_CECR_ICDETCE_M, (uint32_t)sel);
}

/**
 * \brief  Set D-Cache error interrupt enable
 *
 * \param  mcm  mcm pointer to a MCM_TypeDef structure
 *               - MCM: MCM base address index
 * \param  sel  the value is used to select cache error interrupt enable.
 */
static inline void MCM_setDCacheErrorInterrupt (MCM_TypeDef *mcm, CPU_CacheErrIntSel sel)
{
    MODIFY_REG(mcm->CECR.WORDVAL, MCM_CECR_DCDETCE_M, (uint32_t)sel << MCM_CECR_DCDETCE_S);
}


#ifdef __cplusplus
}
#endif


#endif /* __MCM_H__ */
