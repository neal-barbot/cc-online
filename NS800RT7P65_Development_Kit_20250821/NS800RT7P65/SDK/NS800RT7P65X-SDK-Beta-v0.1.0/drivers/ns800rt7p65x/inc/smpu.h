/**
  * @file       smpu.h
  * @author     Alex-J
  * @version    v1.0.0
  * @date       2025/05/22
  * \brief      Header file for NS800RT7xxx SMPU module
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|Alex-J|2025/05/22|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __SMPU_H__
#define __SMPU_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/

/** @defgroup SMPU_EXPORTED_TYPES SMPU Exported Types
 * @{
 * @brief  Macro definitions are used with all files publicly about 'SMPU' module.
 */

/** @defgroup SMPU_SEDMA1n_REGBIT SMPU SEDMA1n register bits
 * @{
 * @brief  Macro definitions about SMPU_SEDMA1n register bits definition.
 */
#define SMPU_SEDMA1n_SEDMA1_S    (0UL)             /*!< SEDMA1n Bit Position (Bit 0) */
#define SMPU_SEDMA1n_SEDMA1_M    (0xffffffe0UL)    /*!< Start Address of EDMA1 Region n=0~7 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup SMPU_SEDMA2n_REGBIT SMPU SEDMA2n register bits
 * @{
 * @brief  Macro definitions about SMPU_SEDMA2n register bits definition.
 */
#define SMPU_SEDMA2n_SEDMA2_S    (0UL)             /*!< SEDMA2n Bit Position (Bit 0) */
#define SMPU_SEDMA2n_SEDMA2_M    (0xffffffe0UL)    /*!< Start Address of EDMA2 Region n=0~7 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EEDMA1n_REGBIT SMPU EEDMA1n register bits
 * @{
 * @brief  Macro definitions about SMPU_EEDMA1n register bits definition.
 */
#define SMPU_EEDMA1n_EEDMA1_S    (0UL)             /*!< EEDMA1n Bit Position (Bit 0) */
#define SMPU_EEDMA1n_EEDMA1_M    (0xffffffe0UL)    /*!< End Address of EDMA1 Region n=0~7 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EEDMA2n_REGBIT SMPU EEDMA2n register bits
 * @{
 * @brief  Macro definitions about SMPU_EEDMA2n register bits definition.
 */
#define SMPU_EEDMA2n_EEDMA2_S    (0UL)             /*!< EEDMA2n Bit Position (Bit 0) */
#define SMPU_EEDMA2n_EEDMA2_M    (0xffffffe0UL)    /*!< End Address of EDMA2 Region n=0~7 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup SMPU_SAESn_REGBIT SMPU SAESn register bits
 * @{
 * @brief  Macro definitions about SMPU_SAESn register bits definition.
 */
#define SMPU_SAESn_SAES_S    (0UL)             /*!< SAES Bit Position (Bit 0) */
#define SMPU_SAESn_SAES_M    (0xffffffe0UL)    /*!< Start Address of AES Region n=0~3 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup SMPU_SEMATHn_REGBIT SMPU SEMATHn register bits
 * @{
 * @brief  Macro definitions about SMPU_SEMATHn register bits definition.
 */
#define SMPU_SEMATHn_SEMATH_S    (0UL)             /*!< SEMATH Bit Position (Bit 0) */
#define SMPU_SEMATHn_SEMATH_M    (0xffffffe0UL)    /*!< Start Address of EMATH Region n=0~3 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EAESn_REGBIT SMPU EAESn register bits
 * @{
 * @brief  Macro definitions about EMPU_EAESn register bits definition.
 */
#define SMPU_EAESn_EAES_S    (0UL)             /*!< EAES Bit Position (Bit 0) */
#define SMPU_EAESn_EAES_M    (0xffffffe0UL)    /*!< End Address of AES Region n=0~3 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EEMATHn_REGBIT SMPU EEMATHn register bits
 * @{
 * @brief  Macro definitions about SMPU_EEMATHn register bits definition.
 */
#define SMPU_EEMATHn_EEMATH_S    (0UL)             /*!< EEMATH Bit Position (Bit 0) */
#define SMPU_EEMATHn_EEMATH_M    (0xffffffe0UL)    /*!< End Address of EMATH Region n=0~3 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EDMA1AC_REGBIT SMPU EDMA1AC register bits
 * @{
 * @brief  Macro definitions about SMPU_EDMA1AC register bits definition.
 */
#define SMPU_EDMA1AC_RG0EN_S    (0UL)             /*!< RG0EN Bit Position (Bit 0) */
#define SMPU_EDMA1AC_RG0EN_M    (0x1UL)           /*!< EDMA1 Region 0 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA1AC_RG0RP_S    (1UL)             /*!< RG0RP Bit Position (Bit 1) */
#define SMPU_EDMA1AC_RG0RP_M    (0x2UL)           /*!< EDMA1 Region 0 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA1AC_RG0WP_S    (2UL)             /*!< RG0WP Bit Position (Bit 2) */
#define SMPU_EDMA1AC_RG0WP_M    (0x4UL)           /*!< EDMA1 Region 0 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA1AC_RG1EN_S    (4UL)             /*!< RG1EN Bit Position (Bit 4) */
#define SMPU_EDMA1AC_RG1EN_M    (0x10UL)          /*!< EDMA1 Region 1 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA1AC_RG1RP_S    (5UL)             /*!< RG1RP Bit Position (Bit 5) */
#define SMPU_EDMA1AC_RG1RP_M    (0x20UL)          /*!< EDMA1 Region 1 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA1AC_RG1WP_S    (6UL)             /*!< RG1WP Bit Position (Bit 6) */
#define SMPU_EDMA1AC_RG1WP_M    (0x40UL)          /*!< EDMA1 Region 1 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA1AC_RG2EN_S    (8UL)             /*!< RG2EN Bit Position (Bit 8) */
#define SMPU_EDMA1AC_RG2EN_M    (0x100UL)         /*!< EDMA1 Region 2 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA1AC_RG2RP_S    (9UL)             /*!< RG2RP Bit Position (Bit 9) */
#define SMPU_EDMA1AC_RG2RP_M    (0x200UL)         /*!< EDMA1 Region 2 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA1AC_RG2WP_S    (10UL)            /*!< RG2WP Bit Position (Bit 10) */
#define SMPU_EDMA1AC_RG2WP_M    (0x400UL)         /*!< EDMA1 Region 2 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA1AC_RG3EN_S    (12UL)            /*!< RG3EN Bit Position (Bit 12) */
#define SMPU_EDMA1AC_RG3EN_M    (0x1000UL)        /*!< EDMA1 Region 3 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA1AC_RG3RP_S    (13UL)            /*!< RG3RP Bit Position (Bit 13) */
#define SMPU_EDMA1AC_RG3RP_M    (0x2000UL)        /*!< EDMA1 Region 3 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA1AC_RG3WP_S    (14UL)            /*!< RG3WP Bit Position (Bit 14) */
#define SMPU_EDMA1AC_RG3WP_M    (0x4000UL)        /*!< EDMA1 Region 3 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA1AC_RG4EN_S    (16UL)            /*!< RG4EN Bit Position (Bit 16) */
#define SMPU_EDMA1AC_RG4EN_M    (0x10000UL)       /*!< EDMA1 Region 4 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA1AC_RG4RP_S    (17UL)            /*!< RG4RP Bit Position (Bit 17) */
#define SMPU_EDMA1AC_RG4RP_M    (0x20000UL)       /*!< EDMA1 Region 4 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA1AC_RG4WP_S    (18UL)            /*!< RG4WP Bit Position (Bit 18) */
#define SMPU_EDMA1AC_RG4WP_M    (0x40000UL)       /*!< EDMA1 Region 4 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA1AC_RG5EN_S    (20UL)            /*!< RG5EN Bit Position (Bit 20) */
#define SMPU_EDMA1AC_RG5EN_M    (0x100000UL)      /*!< EDMA1 Region 5 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA1AC_RG5RP_S    (21UL)            /*!< RG5RP Bit Position (Bit 21) */
#define SMPU_EDMA1AC_RG5RP_M    (0x200000UL)      /*!< EDMA1 Region 5 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA1AC_RG5WP_S    (22UL)            /*!< RG5WP Bit Position (Bit 22) */
#define SMPU_EDMA1AC_RG5WP_M    (0x400000UL)      /*!< EDMA1 Region 5 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA1AC_RG6EN_S    (24UL)            /*!< RG6EN Bit Position (Bit 24) */
#define SMPU_EDMA1AC_RG6EN_M    (0x1000000UL)     /*!< EDMA1 Region 6 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA1AC_RG6RP_S    (25UL)            /*!< RG6RP Bit Position (Bit 25) */
#define SMPU_EDMA1AC_RG6RP_M    (0x2000000UL)     /*!< EDMA1 Region 6 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA1AC_RG6WP_S    (26UL)            /*!< RG6WP Bit Position (Bit 26) */
#define SMPU_EDMA1AC_RG6WP_M    (0x4000000UL)     /*!< EDMA1 Region 6 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA1AC_RG7EN_S    (28UL)            /*!< RG7EN Bit Position (Bit 28) */
#define SMPU_EDMA1AC_RG7EN_M    (0x10000000UL)    /*!< EDMA1 Region 7 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA1AC_RG7RP_S    (29UL)            /*!< RG7RP Bit Position (Bit 29) */
#define SMPU_EDMA1AC_RG7RP_M    (0x20000000UL)    /*!< EDMA1 Region 7 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA1AC_RG7WP_S    (30UL)            /*!< RG7WP Bit Position (Bit 30) */
#define SMPU_EDMA1AC_RG7WP_M    (0x40000000UL)    /*!< EDMA1 Region 7 SMPU Write Protection Bit-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EDMA2AC_REGBIT SMPU EDMA2AC register bits
 * @{
 * @brief  Macro definitions about SMPU_EDMA2AC register bits definition.
 */
#define SMPU_EDMA2AC_RG0EN_S    (0UL)             /*!< RG0EN Bit Position (Bit 0) */
#define SMPU_EDMA2AC_RG0EN_M    (0x1UL)           /*!< EDMA2 Region 0 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA2AC_RG0RP_S    (1UL)             /*!< RG0RP Bit Position (Bit 1) */
#define SMPU_EDMA2AC_RG0RP_M    (0x2UL)           /*!< EDMA2 Region 0 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA2AC_RG0WP_S    (2UL)             /*!< RG0WP Bit Position (Bit 2) */
#define SMPU_EDMA2AC_RG0WP_M    (0x4UL)           /*!< EDMA2 Region 0 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA2AC_RG1EN_S    (4UL)             /*!< RG1EN Bit Position (Bit 4) */
#define SMPU_EDMA2AC_RG1EN_M    (0x10UL)          /*!< EDMA2 Region 1 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA2AC_RG1RP_S    (5UL)             /*!< RG1RP Bit Position (Bit 5) */
#define SMPU_EDMA2AC_RG1RP_M    (0x20UL)          /*!< EDMA2 Region 1 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA2AC_RG1WP_S    (6UL)             /*!< RG1WP Bit Position (Bit 6) */
#define SMPU_EDMA2AC_RG1WP_M    (0x40UL)          /*!< EDMA2 Region 1 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA2AC_RG2EN_S    (8UL)             /*!< RG2EN Bit Position (Bit 8) */
#define SMPU_EDMA2AC_RG2EN_M    (0x100UL)         /*!< EDMA2 Region 2 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA2AC_RG2RP_S    (9UL)             /*!< RG2RP Bit Position (Bit 9) */
#define SMPU_EDMA2AC_RG2RP_M    (0x200UL)         /*!< EDMA2 Region 2 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA2AC_RG2WP_S    (10UL)            /*!< RG2WP Bit Position (Bit 10) */
#define SMPU_EDMA2AC_RG2WP_M    (0x400UL)         /*!< EDMA2 Region 2 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA2AC_RG3EN_S    (12UL)            /*!< RG3EN Bit Position (Bit 12) */
#define SMPU_EDMA2AC_RG3EN_M    (0x1000UL)        /*!< EDMA2 Region 3 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA2AC_RG3RP_S    (13UL)            /*!< RG3RP Bit Position (Bit 13) */
#define SMPU_EDMA2AC_RG3RP_M    (0x2000UL)        /*!< EDMA2 Region 3 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA2AC_RG3WP_S    (14UL)            /*!< RG3WP Bit Position (Bit 14) */
#define SMPU_EDMA2AC_RG3WP_M    (0x4000UL)        /*!< EDMA2 Region 3 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA2AC_RG4EN_S    (16UL)            /*!< RG4EN Bit Position (Bit 16) */
#define SMPU_EDMA2AC_RG4EN_M    (0x10000UL)       /*!< EDMA2 Region 4 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA2AC_RG4RP_S    (17UL)            /*!< RG4RP Bit Position (Bit 17) */
#define SMPU_EDMA2AC_RG4RP_M    (0x20000UL)       /*!< EDMA2 Region 4 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA2AC_RG4WP_S    (18UL)            /*!< RG4WP Bit Position (Bit 18) */
#define SMPU_EDMA2AC_RG4WP_M    (0x40000UL)       /*!< EDMA2 Region 4 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA2AC_RG5EN_S    (20UL)            /*!< RG5EN Bit Position (Bit 20) */
#define SMPU_EDMA2AC_RG5EN_M    (0x100000UL)      /*!< EDMA2 Region 5 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA2AC_RG5RP_S    (21UL)            /*!< RG5RP Bit Position (Bit 21) */
#define SMPU_EDMA2AC_RG5RP_M    (0x200000UL)      /*!< EDMA2 Region 5 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA2AC_RG5WP_S    (22UL)            /*!< RG5WP Bit Position (Bit 22) */
#define SMPU_EDMA2AC_RG5WP_M    (0x400000UL)      /*!< EDMA2 Region 5 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA2AC_RG6EN_S    (24UL)            /*!< RG6EN Bit Position (Bit 24) */
#define SMPU_EDMA2AC_RG6EN_M    (0x1000000UL)     /*!< EDMA2 Region 6 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA2AC_RG6RP_S    (25UL)            /*!< RG6RP Bit Position (Bit 25) */
#define SMPU_EDMA2AC_RG6RP_M    (0x2000000UL)     /*!< EDMA2 Region 6 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA2AC_RG6WP_S    (26UL)            /*!< RG6WP Bit Position (Bit 26) */
#define SMPU_EDMA2AC_RG6WP_M    (0x4000000UL)     /*!< EDMA2 Region 6 SMPU Write Protection Bit-Mask */
#define SMPU_EDMA2AC_RG7EN_S    (28UL)            /*!< RG7EN Bit Position (Bit 28) */
#define SMPU_EDMA2AC_RG7EN_M    (0x10000000UL)    /*!< EDMA2 Region 7 SMPU Protection is enabled Bit-Mask */
#define SMPU_EDMA2AC_RG7RP_S    (29UL)            /*!< RG7RP Bit Position (Bit 29) */
#define SMPU_EDMA2AC_RG7RP_M    (0x20000000UL)    /*!< EDMA2 Region 7 SMPU Read Protection Bit-Mask */
#define SMPU_EDMA2AC_RG7WP_S    (30UL)            /*!< RG7WP Bit Position (Bit 30) */
#define SMPU_EDMA2AC_RG7WP_M    (0x40000000UL)    /*!< EDMA2 Region 7 SMPU Write Protection Bit-Mask */

/**
 * @}
 */

/** @defgroup SMPU_AESAC_REGBIT SMPU AESAC register bits
 * @{
 * @brief  Macro definitions about SMPU_AESAC register bits definition.
 */
#define SMPU_AESAC_RG0EN_S    (0UL)         /*!< RG0EN Bit Position (Bit 0) */
#define SMPU_AESAC_RG0EN_M    (0x1UL)       /*!< AES Region 0 SMPU Protection is enabled Bit-Mask */
#define SMPU_AESAC_RG0RP_S    (1UL)         /*!< RG0RP Bit Position (Bit 1) */
#define SMPU_AESAC_RG0RP_M    (0x2UL)       /*!< AES Region 0 SMPU Read Protection Bit-Mask */
#define SMPU_AESAC_RG0WP_S    (2UL)         /*!< RG0WP Bit Position (Bit 2) */
#define SMPU_AESAC_RG0WP_M    (0x4UL)       /*!< AES Region 0 SMPU Write Protection Bit-Mask */
#define SMPU_AESAC_RG1EN_S    (4UL)         /*!< RG1EN Bit Position (Bit 4) */
#define SMPU_AESAC_RG1EN_M    (0x10UL)      /*!< AES Region 1 SMPU Protection is enabled Bit-Mask */
#define SMPU_AESAC_RG1RP_S    (5UL)         /*!< RG1RP Bit Position (Bit 5) */
#define SMPU_AESAC_RG1RP_M    (0x20UL)      /*!< AES Region 1 SMPU Read Protection Bit-Mask */
#define SMPU_AESAC_RG1WP_S    (6UL)         /*!< RG1WP Bit Position (Bit 6) */
#define SMPU_AESAC_RG1WP_M    (0x40UL)      /*!< AES Region 1 SMPU Write Protection Bit-Mask */
#define SMPU_AESAC_RG2EN_S    (8UL)         /*!< RG2EN Bit Position (Bit 8) */
#define SMPU_AESAC_RG2EN_M    (0x100UL)     /*!< AES Region 2 SMPU Protection is enabled Bit-Mask */
#define SMPU_AESAC_RG2RP_S    (9UL)         /*!< RG2RP Bit Position (Bit 9) */
#define SMPU_AESAC_RG2RP_M    (0x200UL)     /*!< AES Region 2 SMPU Read Protection Bit-Mask */
#define SMPU_AESAC_RG2WP_S    (10UL)        /*!< RG2WP Bit Position (Bit 10) */
#define SMPU_AESAC_RG2WP_M    (0x400UL)     /*!< AES Region 2 SMPU Write Protection Bit-Mask */
#define SMPU_AESAC_RG3EN_S    (12UL)        /*!< RG3EN Bit Position (Bit 12) */
#define SMPU_AESAC_RG3EN_M    (0x1000UL)    /*!< AES Region 3 SMPU Protection is enabled Bit-Mask */
#define SMPU_AESAC_RG3RP_S    (13UL)        /*!< RG3RP Bit Position (Bit 13) */
#define SMPU_AESAC_RG3RP_M    (0x2000UL)    /*!< AES Region 3 SMPU Read Protection Bit-Mask */
#define SMPU_AESAC_RG3WP_S    (14UL)        /*!< RG3WP Bit Position (Bit 14) */
#define SMPU_AESAC_RG3WP_M    (0x4000UL)    /*!< AES Region 3 SMPU Write Protection Bit-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EMATHAC_REGBIT SMPU EMATHAC register bits
 * @{
 * @brief  Macro definitions about SMPU_EMTHAC register bits definition.
 */
#define SMPU_EMATHAC_RG0EN_S    (0UL)         /*!< RG0EN Bit Position (Bit 0) */
#define SMPU_EMATHAC_RG0EN_M    (0x1UL)       /*!< EMATH Region 0 SMPU Protection is enabled Bit-Mask */
#define SMPU_EMATHAC_RG0RP_S    (1UL)         /*!< RG0RP Bit Position (Bit 1) */
#define SMPU_EMATHAC_RG0RP_M    (0x2UL)       /*!< EMATH Region 0 SMPU Read Protection Bit-Mask */
#define SMPU_EMATHAC_RG0WP_S    (2UL)         /*!< RG0WP Bit Position (Bit 2) */
#define SMPU_EMATHAC_RG0WP_M    (0x4UL)       /*!< EMATH Region 0 SMPU Write Protection Bit-Mask */
#define SMPU_EMATHAC_RG1EN_S    (4UL)         /*!< RG1EN Bit Position (Bit 4) */
#define SMPU_EMATHAC_RG1EN_M    (0x10UL)      /*!< EMATH Region 1 SMPU Protection is enabled Bit-Mask */
#define SMPU_EMATHAC_RG1RP_S    (5UL)         /*!< RG1RP Bit Position (Bit 5) */
#define SMPU_EMATHAC_RG1RP_M    (0x20UL)      /*!< EMATH Region 1 SMPU Read Protection Bit-Mask */
#define SMPU_EMATHAC_RG1WP_S    (6UL)         /*!< RG1WP Bit Position (Bit 6) */
#define SMPU_EMATHAC_RG1WP_M    (0x40UL)      /*!< EMATH Region 1 SMPU Write Protection Bit-Mask */
#define SMPU_EMATHAC_RG2EN_S    (8UL)         /*!< RG2EN Bit Position (Bit 8) */
#define SMPU_EMATHAC_RG2EN_M    (0x100UL)     /*!< EMATH Region 2 SMPU Protection is enabled Bit-Mask */
#define SMPU_EMATHAC_RG2RP_S    (9UL)         /*!< RG2RP Bit Position (Bit 9) */
#define SMPU_EMATHAC_RG2RP_M    (0x200UL)     /*!< EMATH Region 2 SMPU Read Protection Bit-Mask */
#define SMPU_EMATHAC_RG2WP_S    (10UL)        /*!< RG2WP Bit Position (Bit 10) */
#define SMPU_EMATHAC_RG2WP_M    (0x400UL)     /*!< EMATH Region 2 SMPU Write Protection Bit-Mask */
#define SMPU_EMATHAC_RG3EN_S    (12UL)        /*!< RG3EN Bit Position (Bit 12) */
#define SMPU_EMATHAC_RG3EN_M    (0x1000UL)    /*!< EMATH Region 3 SMPU Protection is enabled Bit-Mask */
#define SMPU_EMATHAC_RG3RP_S    (13UL)        /*!< RG3RP Bit Position (Bit 13) */
#define SMPU_EMATHAC_RG3RP_M    (0x2000UL)    /*!< EMATH Region 3 SMPU Read Protection Bit-Mask */
#define SMPU_EMATHAC_RG3WP_S    (14UL)        /*!< RG3WP Bit Position (Bit 14) */
#define SMPU_EMATHAC_RG3WP_M    (0x4000UL)    /*!< AES Region 3 SMPU Write Protection Bit-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EDMA1ESR_REGBIT SMPU EDMA1ESR register bits
 * @{
 * @brief  Macro definitions about SMPU_EDMA1ESR register bits definition.
 */
#define SMPU_EDMA1ESR_RG0ER_S    (0UL)       /*!< RG0ER Bit Position (Bit 0) */
#define SMPU_EDMA1ESR_RG0ER_M    (0x1UL)     /*!< EDMA1 Region 0 SMPU Error Status Bit-Mask */
#define SMPU_EDMA1ESR_RG1ER_S    (1UL)       /*!< RG1ER Bit Position (Bit 1) */
#define SMPU_EDMA1ESR_RG1ER_M    (0x2UL)     /*!< EDMA1 Region 1 SMPU Error Status Bit-Mask */
#define SMPU_EDMA1ESR_RG2ER_S    (2UL)       /*!< RG2ER Bit Position (Bit 2) */
#define SMPU_EDMA1ESR_RG2ER_M    (0x4UL)     /*!< EDMA1 Region 2 SMPU Error Status Bit-Mask */
#define SMPU_EDMA1ESR_RG3ER_S    (3UL)       /*!< RG3ER Bit Position (Bit 3) */
#define SMPU_EDMA1ESR_RG3ER_M    (0x8UL)     /*!< EDMA1 Region 3 SMPU Error Status Bit-Mask */
#define SMPU_EDMA1ESR_RG4ER_S    (4UL)       /*!< RG4ER Bit Position (Bit 4) */
#define SMPU_EDMA1ESR_RG4ER_M    (0x10UL)    /*!< EDMA1 Region 4 SMPU Error Status Bit-Mask */
#define SMPU_EDMA1ESR_RG5ER_S    (5UL)       /*!< RG5ER Bit Position (Bit 5) */
#define SMPU_EDMA1ESR_RG5ER_M    (0x20UL)    /*!< EDMA1 Region 5 SMPU Error Status Bit-Mask */
#define SMPU_EDMA1ESR_RG6ER_S    (6UL)       /*!< RG6ER Bit Position (Bit 6) */
#define SMPU_EDMA1ESR_RG6ER_M    (0x40UL)    /*!< EDMA1 Region 6 SMPU Error Status Bit-Mask */
#define SMPU_EDMA1ESR_RG7ER_S    (7UL)       /*!< RG7ER Bit Position (Bit 7) */
#define SMPU_EDMA1ESR_RG7ER_M    (0x80UL)    /*!< EDMA1 Region 7 SMPU Error Status Bit-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EDMA2ESR_REGBIT SMPU EDMA2ESR register bits
 * @{
 * @brief  Macro definitions about SMPU_EDMA2ESR register bits definition.
 */
#define SMPU_EDMA2ESR_RG0ER_S    (0UL)       /*!< RG0ER Bit Position (Bit 0) */
#define SMPU_EDMA2ESR_RG0ER_M    (0x1UL)     /*!< EDMA2 Region 0 SMPU Error Status Bit-Mask */
#define SMPU_EDMA2ESR_RG1ER_S    (1UL)       /*!< RG1ER Bit Position (Bit 1) */
#define SMPU_EDMA2ESR_RG1ER_M    (0x2UL)     /*!< EDMA2 Region 1 SMPU Error Status Bit-Mask */
#define SMPU_EDMA2ESR_RG2ER_S    (2UL)       /*!< RG2ER Bit Position (Bit 2) */
#define SMPU_EDMA2ESR_RG2ER_M    (0x4UL)     /*!< EDMA2 Region 2 SMPU Error Status Bit-Mask */
#define SMPU_EDMA2ESR_RG3ER_S    (3UL)       /*!< RG3ER Bit Position (Bit 3) */
#define SMPU_EDMA2ESR_RG3ER_M    (0x8UL)     /*!< EDMA2 Region 3 SMPU Error Status Bit-Mask */
#define SMPU_EDMA2ESR_RG4ER_S    (4UL)       /*!< RG4ER Bit Position (Bit 4) */
#define SMPU_EDMA2ESR_RG4ER_M    (0x10UL)    /*!< EDMA2 Region 4 SMPU Error Status Bit-Mask */
#define SMPU_EDMA2ESR_RG5ER_S    (5UL)       /*!< RG5ER Bit Position (Bit 5) */
#define SMPU_EDMA2ESR_RG5ER_M    (0x20UL)    /*!< EDMA2 Region 5 SMPU Error Status Bit-Mask */
#define SMPU_EDMA2ESR_RG6ER_S    (6UL)       /*!< RG6ER Bit Position (Bit 6) */
#define SMPU_EDMA2ESR_RG6ER_M    (0x40UL)    /*!< EDMA2 Region 6 SMPU Error Status Bit-Mask */
#define SMPU_EDMA2ESR_RG7ER_S    (7UL)       /*!< RG7ER Bit Position (Bit 7) */
#define SMPU_EDMA2ESR_RG7ER_M    (0x80UL)    /*!< EDMA2 Region 7 SMPU Error Status Bit-Mask */

/**
 * @}
 */

/** @defgroup SMPU_AESESR_REGBIT SMPU AESESR register bits
 * @{
 * @brief  Macro definitions about SMPU_AESESR register bits definition.
 */
#define SMPU_AESESR_RG0ER_S    (0UL)      /*!< RG0ER Bit Position (Bit 0) */
#define SMPU_AESESR_RG0ER_M    (0x1UL)    /*!< AES Region 0 SMPU Error Status Bit-Mask */
#define SMPU_AESESR_RG1ER_S    (1UL)      /*!< RG1ER Bit Position (Bit 1) */
#define SMPU_AESESR_RG1ER_M    (0x2UL)    /*!< AES Region 1 SMPU Error Status Bit-Mask */
#define SMPU_AESESR_RG2ER_S    (2UL)      /*!< RG2ER Bit Position (Bit 2) */
#define SMPU_AESESR_RG2ER_M    (0x4UL)    /*!< AES Region 2 SMPU Error Status Bit-Mask */
#define SMPU_AESESR_RG3ER_S    (3UL)      /*!< RG3ER Bit Position (Bit 3) */
#define SMPU_AESESR_RG3ER_M    (0x8UL)    /*!< EDMA2 Region 3 SMPU Error Status Bit-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EMATHESR_REGBIT SMPU EMATHESR register bits
 * @{
 * @brief  Macro definitions about SMPU_EMATHESR register bits definition.
 */
#define SMPU_EMATHESR_RG0ER_S    (0UL)      /*!< RG0ER Bit Position (Bit 0) */
#define SMPU_EMATHESR_RG0ER_M    (0x1UL)    /*!< EMATH Region 0 SMPU Error Status Bit-Mask */
#define SMPU_EMATHESR_RG1ER_S    (1UL)      /*!< RG1ER Bit Position (Bit 1) */
#define SMPU_EMATHESR_RG1ER_M    (0x2UL)    /*!< EMATH Region 1 SMPU Error Status Bit-Mask */
#define SMPU_EMATHESR_RG2ER_S    (2UL)      /*!< RG2ER Bit Position (Bit 2) */
#define SMPU_EMATHESR_RG2ER_M    (0x4UL)    /*!< EMATH Region 2 SMPU Error Status Bit-Mask */
#define SMPU_EMATHESR_RG3ER_S    (3UL)      /*!< RG3ER Bit Position (Bit 3) */
#define SMPU_EMATHESR_RG3ER_M    (0x8UL)    /*!< EDMA2 Region 3 SMPU Error Status Bit-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EDMA1CLR_REGBIT SMPU EDMA1CLR register bits
 * @{
 * @brief  Macro definitions about SMPU_EDMA1CLR register bits definition.
 */
#define SMPU_EDMA1CLR_RG0ECLR_S    (0UL)       /*!< RG0ECLR Bit Position (Bit 0) */
#define SMPU_EDMA1CLR_RG0ECLR_M    (0x1UL)     /*!< EDMA1 Region 0 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA1CLR_RG1ECLR_S    (1UL)       /*!< RG1ECLR Bit Position (Bit 1) */
#define SMPU_EDMA1CLR_RG1ECLR_M    (0x2UL)     /*!< EDMA1 Region 1 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA1CLR_RG2ECLR_S    (2UL)       /*!< RG2ECLR Bit Position (Bit 2) */
#define SMPU_EDMA1CLR_RG2ECLR_M    (0x4UL)     /*!< EDMA1 Region 2 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA1CLR_RG3ECLR_S    (3UL)       /*!< RG3ECLR Bit Position (Bit 3) */
#define SMPU_EDMA1CLR_RG3ECLR_M    (0x8UL)     /*!< EDMA1 Region 3 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA1CLR_RG4ECLR_S    (4UL)       /*!< RG4ECLR Bit Position (Bit 4) */
#define SMPU_EDMA1CLR_RG4ECLR_M    (0x10UL)    /*!< EDMA1 Region 4 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA1CLR_RG5ECLR_S    (5UL)       /*!< RG5ECLR Bit Position (Bit 5) */
#define SMPU_EDMA1CLR_RG5ECLR_M    (0x20UL)    /*!< EDMA1 Region 5 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA1CLR_RG6ECLR_S    (6UL)       /*!< RG6ECLR Bit Position (Bit 6) */
#define SMPU_EDMA1CLR_RG6ECLR_M    (0x40UL)    /*!< EDMA1 Region 6 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA1CLR_RG7ECLR_S    (7UL)       /*!< RG7ECLR Bit Position (Bit 7) */
#define SMPU_EDMA1CLR_RG7ECLR_M    (0x80UL)    /*!< EDMA1 Region 7 SMPU Error Status Clear Bit-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EDMA2CLR_REGBIT SMPU EDMA2CLR register bits
 * @{
 * @brief  Macro definitions about SMPU_EDMA2CLR register bits definition.
 */
#define SMPU_EDMA2CLR_RG0ECLR_S    (0UL)       /*!< RG0ECLR Bit Position (Bit 0) */
#define SMPU_EDMA2CLR_RG0ECLR_M    (0x1UL)     /*!< EDMA2 Region 0 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA2CLR_RG1ECLR_S    (1UL)       /*!< RG1ECLR Bit Position (Bit 1) */
#define SMPU_EDMA2CLR_RG1ECLR_M    (0x2UL)     /*!< EDMA2 Region 1 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA2CLR_RG2ECLR_S    (2UL)       /*!< RG2ECLR Bit Position (Bit 2) */
#define SMPU_EDMA2CLR_RG2ECLR_M    (0x4UL)     /*!< EDMA2 Region 2 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA2CLR_RG3ECLR_S    (3UL)       /*!< RG3ECLR Bit Position (Bit 3) */
#define SMPU_EDMA2CLR_RG3ECLR_M    (0x8UL)     /*!< EDMA2 Region 3 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA2CLR_RG4ECLR_S    (4UL)       /*!< RG4ECLR Bit Position (Bit 4) */
#define SMPU_EDMA2CLR_RG4ECLR_M    (0x10UL)    /*!< EDMA2 Region 4 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA2CLR_RG5ECLR_S    (5UL)       /*!< RG5ECLR Bit Position (Bit 5) */
#define SMPU_EDMA2CLR_RG5ECLR_M    (0x20UL)    /*!< EDMA2 Region 5 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA2CLR_RG6ECLR_S    (6UL)       /*!< RG6ECLR Bit Position (Bit 6) */
#define SMPU_EDMA2CLR_RG6ECLR_M    (0x40UL)    /*!< EDMA2 Region 6 SMPU Error Status Clear Bit-Mask */
#define SMPU_EDMA2CLR_RG7ECLR_S    (7UL)       /*!< RG7ECLR Bit Position (Bit 7) */
#define SMPU_EDMA2CLR_RG7ECLR_M    (0x80UL)    /*!< EDMA2 Region 7 SMPU Error Status Clear Bit-Mask */

/**
 * @}
 */

/** @defgroup SMPU_AESCLR_REGBIT SMPU AESCLR register bits
 * @{
 * @brief  Macro definitions about SMPU_AESCLR register bits definition.
 */
#define SMPU_AESCLR_RG0ECLR_S    (0UL)       /*!< RG0ECLR Bit Position (Bit 0) */
#define SMPU_AESCLR_RG0ECLR_M    (0x1UL)     /*!< AES Region 0 SMPU Error Status Clear Bit-Mask */
#define SMPU_AESCLR_RG1ECLR_S    (1UL)       /*!< RG1ECLR Bit Position (Bit 1) */
#define SMPU_AESCLR_RG1ECLR_M    (0x2UL)     /*!< AES Region 1 SMPU Error Status Clear Bit-Mask */
#define SMPU_AESCLR_RG2ECLR_S    (2UL)       /*!< RG2ECLR Bit Position (Bit 2) */
#define SMPU_AESCLR_RG2ECLR_M    (0x4UL)     /*!< AES Region 2 SMPU Error Status Clear Bit-Mask */
#define SMPU_AESCLR_RG3ECLR_S    (3UL)       /*!< RG3ECLR Bit Position (Bit 3) */
#define SMPU_AESCLR_RG3ECLR_M    (0x8UL)     /*!< AES Region 3 SMPU Error Status Clear Bit-Mask */

/**
 * @}
 */

/** @defgroup SMPU_EMATHCLR_REGBIT SMPU EMATHCLR register bits
 * @{
 * @brief  Macro definitions about SMPU_EMATHCLR register bits definition.
 */
#define SMPU_EMATHCLR_RG0ECLR_S    (0UL)       /*!< RG0ECLR Bit Position (Bit 0) */
#define SMPU_EMATHCLR_RG0ECLR_M    (0x1UL)     /*!< EMATH Region 0 SMPU Error Status Clear Bit-Mask */
#define SMPU_EMATHCLR_RG1ECLR_S    (1UL)       /*!< RG1ECLR Bit Position (Bit 1) */
#define SMPU_EMATHCLR_RG1ECLR_M    (0x2UL)     /*!< EMATH Region 1 SMPU Error Status Clear Bit-Mask */
#define SMPU_EMATHCLR_RG2ECLR_S    (2UL)       /*!< RG2ECLR Bit Position (Bit 2) */
#define SMPU_EMATHCLR_RG2ECLR_M    (0x4UL)     /*!< EMATH Region 2 SMPU Error Status Clear Bit-Mask */
#define SMPU_EMATHCLR_RG3ECLR_S    (3UL)       /*!< RG3ECLR Bit Position (Bit 3) */
#define SMPU_EMATHCLR_RG3ECLR_M    (0x8UL)     /*!< EMATH Region 3 SMPU Error Status Clear Bit-Mask */

/**
 * @}
 */

/** @defgroup SMPU_CONTRL_REGBIT SMPU CONTRL register bits
 * @{
 * @brief  Macro definitions about SMPU_CONTRL register bits definition.
 */
#define SMPU_CONTRL_EDMA1OAD_S    (0UL)             /*!< EDMA1OAD Bit Position (Bit 0)  */
#define SMPU_CONTRL_EDMA1OAD_M    (0x3UL)           /*!< MPU on EDMA1 violates the action mode after the detection Bitfield-Mask */
#define SMPU_CONTRL_EDMA2OAD_S    (2UL)             /*!< EDMA2OAD Bit Position (Bit 2) */
#define SMPU_CONTRL_EDMA2OAD_M    (0xcUL)           /*!< MPU on EDMA2 violates the action mode after the detection Bitfield-Mask */
#define SMPU_CONTRL_AESOAD_S      (4UL)             /*!< AESOAD Bit Position (Bit 4) */
#define SMPU_CONTRL_AESOAD_M      (0x30UL)          /*!< MPU on AES violates the action mode after the detection Bitfield-Mask */
#define SMPU_CONTRL_EMATHOAD_S    (6UL)             /*!< EMATHOAD Bit Position (Bit 6) */
#define SMPU_CONTRL_EMATHOAD_M    (0xc0UL)          /*!< MPU on EMATH violates the action mode after the detection Bitfield-Mask */
#define SMPU_CONTRL_EDMA1EN_S     (8UL)             /*!< EDMA1EN Bit Position (Bit 8) */
#define SMPU_CONTRL_EDMA1EN_M     (0x100UL)         /*!< EDMA1 SMPU Monitoring Enable Bit-Mask */
#define SMPU_CONTRL_EDMA2EN_S     (9UL)             /*!< EDMA2EN Bit Position (Bit 9) */
#define SMPU_CONTRL_EDMA2EN_M     (0x200UL)         /*!< EDMA2 SMPU Monitoring Enable Bit-Mask */
#define SMPU_CONTRL_AESEN_S       (10UL)            /*!< AESEN Bit Position (Bit 10) */
#define SMPU_CONTRL_AESEN_M       (0x400UL)         /*!< AES SMPU Monitoring Enable Bit-Mask */
#define SMPU_CONTRL_EMATHEN_S     (11UL)            /*!< EMATHEN Bit Position (Bit 11) */
#define SMPU_CONTRL_EMATHEN_M     (0x800UL)         /*!< EMATH SMPU Monitoring Enable Bit-Mask */
#define SMPU_CONTRL_KEY_S         (16UL)            /*!< KEY Bit Position (Bit 16) */
#define SMPU_CONTRL_KEY_M         (0xffff0000UL)    /*!< KEY Code Bitfield-Mask */

#define SMPU_CONTRL_KEY_VAL       (0x5a690000UL)    /*!< KEY Code Value */

/**
 * @}
 */

/** @defgroup SMPU_VIOLATIONACTION SMPU Module's Violation Action
 * @{
 * @brief  Values are used to control the violation action of the SMPU.
 */
typedef enum {
    DISABLE_WRITE_READ_0 = 0U,    /*!< Write ignorance, read to 0x00 */
    TRIGGER_NMI_INTERRUPT,        /*!< Non-Maskable Interrupt */
    SYSTEM_RESET,                 /*!< System Reset */
    RES_SET_DISABLE               /*!< Reserved(Set Disable) */
} SMPU_ViolationAction;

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
 * \brief  Sets the EDMA1 Memory Protection Region 0 Start Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 0 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg0StartAddr  a value of EDMA1 protection region 0 start address.
 */
static inline void SMPU_setEdma1Rgn0StartAddr (SMPU_TypeDef *smpu, uint32_t rg0StartAddr)
{
    WRITE_REG (smpu->SEDMA10.WORDVAL, (rg0StartAddr & SMPU_SEDMA1n_SEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 1 Start Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 1 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg1StartAddr  a value of EDMA1 protection region 1 start address.
 */
static inline void SMPU_setEdma1Rgn1StartAddr (SMPU_TypeDef *smpu, uint32_t rg1StartAddr)
{
    WRITE_REG (smpu->SEDMA11.WORDVAL, (rg1StartAddr & SMPU_SEDMA1n_SEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 2 Start Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 2 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg2StartAddr  a value of EDMA1 protection region 2 start address.
 */
static inline void SMPU_setEdma1Rgn2StartAddr (SMPU_TypeDef *smpu, uint32_t rg2StartAddr)
{
    WRITE_REG (smpu->SEDMA12.WORDVAL, (rg2StartAddr & SMPU_SEDMA1n_SEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 3 Start Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 3 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg3StartAddr  a value of EDMA1 protection region 3 start address.
 */
static inline void SMPU_setEdma1Rgn3StartAddr (SMPU_TypeDef *smpu, uint32_t rg3StartAddr)
{
    WRITE_REG (smpu->SEDMA13.WORDVAL, (rg3StartAddr & SMPU_SEDMA1n_SEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 4 Start Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 4 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg4StartAddr  a value of EDMA1 protection region 4 start address.
 */
static inline void SMPU_setEdma1Rgn4StartAddr (SMPU_TypeDef *smpu, uint32_t rg4StartAddr)
{
    WRITE_REG (smpu->SEDMA14.WORDVAL, (rg4StartAddr & SMPU_SEDMA1n_SEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 5 Start Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 5 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg5StartAddr  a value of EDMA1 protection region 5 start address.
 */
static inline void SMPU_setEdma1Rgn5StartAddr (SMPU_TypeDef *smpu, uint32_t rg5StartAddr)
{
    WRITE_REG (smpu->SEDMA15.WORDVAL, (rg5StartAddr & SMPU_SEDMA1n_SEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 6 Start Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 6 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg6StartAddr  a value of EDMA1 protection region 6 start address.
 */
static inline void SMPU_setEdma1Rgn6StartAddr (SMPU_TypeDef *smpu, uint32_t rg6StartAddr)
{
    WRITE_REG (smpu->SEDMA16.WORDVAL, (rg6StartAddr & SMPU_SEDMA1n_SEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 7 Start Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 7 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg7StartAddr  a value of EDMA1 protection region 7 start address.
 */
static inline void SMPU_setEdma1Rgn7StartAddr (SMPU_TypeDef *smpu, uint32_t rg7StartAddr)
{
    WRITE_REG (smpu->SEDMA17.WORDVAL, (rg7StartAddr & SMPU_SEDMA1n_SEDMA1_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 0 Start Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 0 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg0StartAddr  a value of EDMA2 protection region 0 start address.
 */
static inline void SMPU_setEdma2Rgn0StartAddr (SMPU_TypeDef *smpu, uint32_t rg0StartAddr)
{
    WRITE_REG (smpu->SEDMA20.WORDVAL, (rg0StartAddr & SMPU_SEDMA2n_SEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 1 Start Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 1 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg1StartAddr  a value of EDMA2 protection region 1 start address.
 */
static inline void SMPU_setEdma2Rgn1StartAddr (SMPU_TypeDef *smpu, uint32_t rg1StartAddr)
{
    WRITE_REG (smpu->SEDMA21.WORDVAL, (rg1StartAddr & SMPU_SEDMA2n_SEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 2 Start Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 2 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg2StartAddr  a value of EDMA2 protection region 2 start address.
 */
static inline void SMPU_setEdma2Rgn2StartAddr (SMPU_TypeDef *smpu, uint32_t rg2StartAddr)
{
    WRITE_REG (smpu->SEDMA22.WORDVAL, (rg2StartAddr & SMPU_SEDMA2n_SEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 3 Start Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 3 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg3StartAddr  a value of EDMA2 protection region 3 start address.
 */
static inline void SMPU_setEdma2Rgn3StartAddr (SMPU_TypeDef *smpu, uint32_t rg3StartAddr)
{
    WRITE_REG (smpu->SEDMA23.WORDVAL, (rg3StartAddr & SMPU_SEDMA2n_SEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 4 Start Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 4 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg4StartAddr  a value of EDMA2 protection region 4 start address.
 */
static inline void SMPU_setEdma2Rgn4StartAddr (SMPU_TypeDef *smpu, uint32_t rg4StartAddr)
{
    WRITE_REG (smpu->SEDMA24.WORDVAL, (rg4StartAddr & SMPU_SEDMA2n_SEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 5 Start Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 5 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg5StartAddr  a value of EDMA2 protection region 5 start address.
 */
static inline void SMPU_setEdma2Rgn5StartAddr (SMPU_TypeDef *smpu, uint32_t rg5StartAddr)
{
    WRITE_REG (smpu->SEDMA25.WORDVAL, (rg5StartAddr & SMPU_SEDMA2n_SEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 6 Start Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 6 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg6StartAddr  a value of EDMA2 protection region 6 start address.
 */
static inline void SMPU_setEdma2Rgn6StartAddr (SMPU_TypeDef *smpu, uint32_t rg6StartAddr)
{
    WRITE_REG (smpu->SEDMA26.WORDVAL, (rg6StartAddr & SMPU_SEDMA2n_SEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 7 Start Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 7 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg7StartAddr  a value of EDMA2 protection region 7 start address.
 */
static inline void SMPU_setEdma2Rgn7StartAddr (SMPU_TypeDef *smpu, uint32_t rg7StartAddr)
{
    WRITE_REG (smpu->SEDMA27.WORDVAL, (rg7StartAddr & SMPU_SEDMA2n_SEDMA2_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 0 End Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 0 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg0EndAddr  a value of EDMA1 protection region 0 end address.
 */
static inline void SMPU_setEdma1Rgn0EndAddr (SMPU_TypeDef *smpu, uint32_t rg0EndAddr)
{
    WRITE_REG (smpu->SEDMA10.WORDVAL, (rg0EndAddr & SMPU_EEDMA1n_EEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 1 End Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 1 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg1EndAddr  a value of EDMA1 protection region 1 stendart address.
 */
static inline void SMPU_setEdma1Rgn1EndAddr (SMPU_TypeDef *smpu, uint32_t rg1EndAddr)
{
    WRITE_REG (smpu->SEDMA11.WORDVAL, (rg1EndAddr & SMPU_EEDMA1n_EEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 2 End Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 2 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg2EndAddr  a value of EDMA1 protection region 2 end address.
 */
static inline void SMPU_setEdma1Rgn2EndAddr (SMPU_TypeDef *smpu, uint32_t rg2EndAddr)
{
    WRITE_REG (smpu->SEDMA12.WORDVAL, (rg2EndAddr & SMPU_EEDMA1n_EEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 3 End Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 3 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg3EndAddr  a value of EDMA1 protection region 3 end address.
 */
static inline void SMPU_setEdma1Rgn3EndAddr (SMPU_TypeDef *smpu, uint32_t rg3EndAddr)
{
    WRITE_REG (smpu->SEDMA13.WORDVAL, (rg3EndAddr & SMPU_EEDMA1n_EEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 4 End Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 4 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg4EndAddr  a value of EDMA1 protection region 4 end address.
 */
static inline void SMPU_setEdma1Rgn4EndAddr (SMPU_TypeDef *smpu, uint32_t rg4EndAddr)
{
    WRITE_REG (smpu->SEDMA14.WORDVAL, (rg4EndAddr & SMPU_EEDMA1n_EEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 5 End Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 5 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg5EndAddr  a value of EDMA1 protection region 5 end address.
 */
static inline void SMPU_setEdma1Rgn5EndAddr (SMPU_TypeDef *smpu, uint32_t rg5EndAddr)
{
    WRITE_REG (smpu->SEDMA15.WORDVAL, (rg5EndAddr & SMPU_EEDMA1n_EEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 6 End Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 6 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg6EndAddr  a value of EDMA1 protection region 6 end address.
 */
static inline void SMPU_setEdma1Rgn6EndAddr (SMPU_TypeDef *smpu, uint32_t rg6EndAddr)
{
    WRITE_REG (smpu->SEDMA16.WORDVAL, (rg6EndAddr & SMPU_EEDMA1n_EEDMA1_M));
}

/**
 * \brief  Sets the EDMA1 Memory Protection Region 7 End Address in the SMPU
 * \note   This function sets the EDMA1 memory protection region 7 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg7EndAddr  a value of EDMA1 protection region 7 end address.
 */
static inline void SMPU_setEdma1Rgn7EndAddr (SMPU_TypeDef *smpu, uint32_t rg7EndAddr)
{
    WRITE_REG (smpu->SEDMA17.WORDVAL, (rg7EndAddr & SMPU_EEDMA1n_EEDMA1_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 0 End Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 0 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg0EndAddr  a value of EDMA2 protection region 0 end address.
 */
static inline void SMPU_setEdma2Rgn0EndAddr (SMPU_TypeDef *smpu, uint32_t rg0EndAddr)
{
    WRITE_REG (smpu->SEDMA20.WORDVAL, (rg0EndAddr & SMPU_EEDMA1n_EEDMA1_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 1 End Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 1 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg1EndAddr  a value of EDMA2 protection region 1 stendart address.
 */
static inline void SMPU_setEdma2Rgn1EndAddr (SMPU_TypeDef *smpu, uint32_t rg1EndAddr)
{
    WRITE_REG (smpu->SEDMA21.WORDVAL, (rg1EndAddr & SMPU_EEDMA2n_EEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 2 End Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 2 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg2EndAddr  a value of EDMA2 protection region 2 end address.
 */
static inline void SMPU_setEdma2Rgn2EndAddr (SMPU_TypeDef *smpu, uint32_t rg2EndAddr)
{
    WRITE_REG (smpu->SEDMA22.WORDVAL, (rg2EndAddr & SMPU_EEDMA2n_EEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 3 End Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 3 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg3EndAddr  a value of EDMA2 protection region 3 end address.
 */
static inline void SMPU_setEdma2Rgn3EndAddr (SMPU_TypeDef *smpu, uint32_t rg3EndAddr)
{
    WRITE_REG (smpu->SEDMA23.WORDVAL, (rg3EndAddr & SMPU_EEDMA2n_EEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 4 End Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 4 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg4EndAddr  a value of EDMA2 protection region 4 end address.
 */
static inline void SMPU_setEdma2Rgn4EndAddr (SMPU_TypeDef *smpu, uint32_t rg4EndAddr)
{
    WRITE_REG (smpu->SEDMA24.WORDVAL, (rg4EndAddr & SMPU_EEDMA2n_EEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 5 End Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 5 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg5EndAddr  a value of EDMA2 protection region 5 end address.
 */
static inline void SMPU_setEdma2Rgn5EndAddr (SMPU_TypeDef *smpu, uint32_t rg5EndAddr)
{
    WRITE_REG (smpu->SEDMA25.WORDVAL, (rg5EndAddr & SMPU_EEDMA2n_EEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 6 End Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 6 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg6EndAddr  a value of EDMA2 protection region 6 end address.
 */
static inline void SMPU_setEdma2Rgn6EndAddr (SMPU_TypeDef *smpu, uint32_t rg6EndAddr)
{
    WRITE_REG (smpu->SEDMA26.WORDVAL, (rg6EndAddr & SMPU_EEDMA2n_EEDMA2_M));
}

/**
 * \brief  Sets the EDMA2 Memory Protection Region 7 End Address in the SMPU
 * \note   This function sets the EDMA2 memory protection region 7 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg7EndAddr  a value of EDMA2 protection region 7 end address.
 */
static inline void SMPU_setEdma2Rgn7EndAddr (SMPU_TypeDef *smpu, uint32_t rg7EndAddr)
{
    WRITE_REG (smpu->SEDMA27.WORDVAL, (rg7EndAddr & SMPU_EEDMA2n_EEDMA2_M));
}

/**
 * \brief  Sets the AES Memory Protection Region 0 Start Address in the SMPU
 * \note   This function sets the AES memory protection region 0 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg0StartAddr  a value of AES protection region 0 start address.
 */
static inline void SMPU_setAesRgn0StartAddr (SMPU_TypeDef *smpu, uint32_t rg0StartAddr)
{
    WRITE_REG (smpu->SAES0.WORDVAL, (rg0StartAddr & SMPU_SAESn_SAES_S));
}

/**
 * \brief  Sets the AES Memory Protection Region 1 Start Address in the SMPU
 * \note   This function sets the AES memory protection region 1 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg1StartAddr  a value of AES protection region 1 start address.
 */
static inline void SMPU_setAesRgn1StartAddr (SMPU_TypeDef *smpu, uint32_t rg1StartAddr)
{
    WRITE_REG (smpu->SAES1.WORDVAL, (rg1StartAddr & SMPU_SAESn_SAES_S));
}

/**
 * \brief  Sets the AES Memory Protection Region 2 Start Address in the SMPU
 * \note   This function sets the AES memory protection region 2 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg2StartAddr  a value of AES protection region 2 start address.
 */
static inline void SMPU_setAesRgn2StartAddr (SMPU_TypeDef *smpu, uint32_t rg2StartAddr)
{
    WRITE_REG (smpu->SAES2.WORDVAL, (rg2StartAddr & SMPU_SAESn_SAES_S));
}

/**
 * \brief  Sets the AES Memory Protection Region 3 Start Address in the SMPU
 * \note   This function sets the AES memory protection region 3 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg3StartAddr  a value of AES protection region 3 start address.
 */
static inline void SMPU_setAesRgn3StartAddr (SMPU_TypeDef *smpu, uint32_t rg3StartAddr)
{
    WRITE_REG (smpu->SAES3.WORDVAL, (rg3StartAddr & SMPU_SAESn_SAES_S));
}

/**
 * \brief  Sets the AES Memory Protection Region 0 End Address in the SMPU
 * \note   This function sets the AES memory protection region 0 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg0EndAddr  a value of AES protection region 0 end address.
 */
static inline void SMPU_setAesRgn0EndAddr (SMPU_TypeDef *smpu, uint32_t rg0EndAddr)
{
    WRITE_REG (smpu->EAES0.WORDVAL, (rg0EndAddr & SMPU_EAESn_EAES_M));
}

/**
 * \brief  Sets the AES Memory Protection Region 1 End Address in the SMPU
 * \note   This function sets the AES memory protection region 1 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg1EndAddr  a value of AES protection region 1 stendart address.
 */
static inline void SMPU_setAesRgn1EndAddr (SMPU_TypeDef *smpu, uint32_t rg1EndAddr)
{
    WRITE_REG (smpu->EAES1.WORDVAL, (rg1EndAddr & SMPU_EAESn_EAES_M));
}

/**
 * \brief  Sets the AES Memory Protection Region 2 End Address in the SMPU
 * \note   This function sets the AES memory protection region 2 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg2EndAddr  a value of AES protection region 2 end address.
 */
static inline void SMPU_setAesRgn2EndAddr (SMPU_TypeDef *smpu, uint32_t rg2EndAddr)
{
    WRITE_REG (smpu->EAES2.WORDVAL, (rg2EndAddr & SMPU_EAESn_EAES_M));
}

/**
 * \brief  Sets the AES Memory Protection Region 3 End Address in the SMPU
 * \note   This function sets the AES memory protection region 3 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg3EndAddr  a value of AES protection region 3 end address.
 */
static inline void SMPU_setAesRgn3EndAddr (SMPU_TypeDef *smpu, uint32_t rg3EndAddr)
{
    WRITE_REG (smpu->EAES3.WORDVAL, (rg3EndAddr & SMPU_EAESn_EAES_M));
}

/**
 * \brief  Sets the EMATH Memory Protection Region 0 Start Address in the SMPU
 * \note   This function sets the EMATH memory protection region 0 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg0StartAddr  a value of EMATH protection region 0 start address.
 */
static inline void SMPU_setEmathRgn0StartAddr (SMPU_TypeDef *smpu, uint32_t rg0StartAddr)
{
    WRITE_REG (smpu->SEMATH0.WORDVAL, (rg0StartAddr & SMPU_SEMATHn_SEMATH_M));
}

/**
 * \brief  Sets the EMATH Memory Protection Region 1 Start Address in the SMPU
 * \note   This function sets the EMATH memory protection region 1 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg1StartAddr  a value of EMATH protection region 1 start address.
 */
static inline void SMPU_setEmathRgn1StartAddr (SMPU_TypeDef *smpu, uint32_t rg1StartAddr)
{
    WRITE_REG (smpu->SEMATH1.WORDVAL, (rg1StartAddr & SMPU_SEMATHn_SEMATH_M));
}

/**
 * \brief  Sets the EMATH Memory Protection Region 2 Start Address in the SMPU
 * \note   This function sets the EMATH memory protection region 2 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg2StartAddr  a value of EMATH protection region 2 start address.
 */
static inline void SMPU_setEmathRgn2StartAddr (SMPU_TypeDef *smpu, uint32_t rg2StartAddr)
{
    WRITE_REG (smpu->SEMATH2.WORDVAL, (rg2StartAddr & SMPU_SEMATHn_SEMATH_M));
}

/**
 * \brief  Sets the EMATH Memory Protection Region 3 Start Address in the SMPU
 * \note   This function sets the EMATH memory protection region 3 start address 
 *         of the SMPU.
 *
 * \param  smpu          smpu pointer to a SMPU_TypeDef structure
 *                         - SMPU: SMPU base address index
 * \param  rg3StartAddr  a value of EMATH protection region 3 start address.
 */
static inline void SMPU_setEmathRgn3StartAddr (SMPU_TypeDef *smpu, uint32_t rg3StartAddr)
{
    WRITE_REG (smpu->SEMATH3.WORDVAL, (rg3StartAddr & SMPU_SEMATHn_SEMATH_M));
}

/**
 * \brief  Sets the EMATH Memory Protection Region 0 End Address in the SMPU
 * \note   This function sets the EMATH memory protection region 0 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg0EndAddr  a value of EMATH protection region 0 end address.
 */
static inline void SMPU_setEmathRgn0EndAddr (SMPU_TypeDef *smpu, uint32_t rg0EndAddr)
{
    WRITE_REG (smpu->EEMATH0.WORDVAL, (rg0EndAddr & SMPU_EEMATHn_EEMATH_M));
}

/**
 * \brief  Sets the EMATH Memory Protection Region 1 End Address in the SMPU
 * \note   This function sets the EMATH memory protection region 1 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg1EndAddr  a value of EMATH protection region 1 stendart address.
 */
static inline void SMPU_setEmathRgn1EndAddr (SMPU_TypeDef *smpu, uint32_t rg1EndAddr)
{
    WRITE_REG (smpu->EEMATH1.WORDVAL, (rg1EndAddr & SMPU_EEMATHn_EEMATH_M));
}

/**
 * \brief  Sets the EMATH Memory Protection Region 2 End Address in the SMPU
 * \note   This function sets the EMATH memory protection region 2 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg2EndAddr  a value of EMATH protection region 2 end address.
 */
static inline void SMPU_setEmathRgn2EndAddr (SMPU_TypeDef *smpu, uint32_t rg2EndAddr)
{
    WRITE_REG (smpu->EEMATH2.WORDVAL, (rg2EndAddr & SMPU_EEMATHn_EEMATH_M));
}

/**
 * \brief  Sets the EMATH Memory Protection Region 3 End Address in the SMPU
 * \note   This function sets the EMATH memory protection region 3 end address 
 *         of the SMPU.
 *
 * \param  smpu        smpu pointer to a SMPU_TypeDef structure
 *                       - SMPU: SMPU base address index
 * \param  rg3EndAddr  a value of EMATH protection region 3 end address.
 */
static inline void SMPU_setEmathRgn3EndAddr (SMPU_TypeDef *smpu, uint32_t rg3EndAddr)
{
    WRITE_REG (smpu->EEMATH3.WORDVAL, (rg3EndAddr & SMPU_EEMATHn_EEMATH_M));
}

/**
 * \brief  Sets the EDMA1 Access Control Register in the SMPU
 * \note   This function sets the EDMA1 access control register 
 *         of the SMPU.
 *
 * \param  smpu    smpu pointer to a SMPU_TypeDef structure
 *                   - SMPU: SMPU base address index
 * \param  config  a value of EDMA1 access control configuration.
 *                 Configuration parameters see \e SMPU_EDMA1AC_REGBIT
 */
static inline void SMPU_setEma1AccessCtrl (SMPU_TypeDef *smpu, uint32_t config)
{
    SET_BIT (smpu->EDMA1AC.WORDVAL, config);
}

/**
 * \brief  Clears the EDMA1 Access Control Register in the SMPU
 * \note   This function clears the EDMA1 access control register 
 *         of the SMPU.
 *
 * \param  smpu    smpu pointer to a SMPU_TypeDef structure
 *                   - SMPU: SMPU base address index
 * \param  config  a value of EDMA1 access control configuration.
 *                 Configuration parameters see \e SMPU_EDMA1AC_REGBIT
 */
static inline void SMPU_clearEma1AccessCtrl (SMPU_TypeDef *smpu, uint32_t config)
{
    CLEAR_BIT (smpu->EDMA1AC.WORDVAL, config);
}

/**
 * \brief  Gets the EDMA1 Access Control Register Value in the SMPU
 * \note   This function gets the EDMA1 access control register value
 *         of the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \return Returns the configuration value of EDMA1 access control.
 */
static inline uint32_t SMPU_getEma1AccessCtrl (SMPU_TypeDef *smpu)
{
    return (smpu->EDMA1AC.WORDVAL);
}

/**
 * \brief  Sets the EDMA2 Access Control Register in the SMPU
 * \note   This function sets the EDMA2 access control register 
 *         of the SMPU.
 *
 * \param  smpu    smpu pointer to a SMPU_TypeDef structure
 *                   - SMPU: SMPU base address index
 * \param  config  a value of EDMA2 access control configuration.
 *                 Configuration parameters see \e SMPU_EDMA2AC_REGBIT
 */
static inline void SMPU_setEma2AccessCtrl (SMPU_TypeDef *smpu, uint32_t config)
{
    SET_BIT (smpu->EDMA2AC.WORDVAL, config);
}

/**
 * \brief  Clears the EDMA2 Access Control Register in the SMPU
 * \note   This function clears the EDMA2 access control register 
 *         of the SMPU.
 *
 * \param  smpu    smpu pointer to a SMPU_TypeDef structure
 *                   - SMPU: SMPU base address index
 * \param  config  a value of EDMA2 access control configuration.
 *                 Configuration parameters see \e SMPU_EDMA2AC_REGBIT
 */
static inline void SMPU_clearEma2AccessCtrl (SMPU_TypeDef *smpu, uint32_t config)
{
    CLEAR_BIT (smpu->EDMA2AC.WORDVAL, config);
}

/**
 * \brief  Gets the EDMA2 Access Control Register Value in the SMPU
 * \note   This function gets the EDMA2 access control register value
 *         of the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \return Returns the configuration value of EDMA2 access control.
 */
static inline uint32_t SMPU_getEma2AccessCtrl (SMPU_TypeDef *smpu)
{
    return (smpu->EDMA2AC.WORDVAL);
}

/**
 * \brief  Sets the AES Access Control Register in the SMPU
 * \note   This function sets the AES access control register 
 *         of the SMPU.
 *
 * \param  smpu    smpu pointer to a SMPU_TypeDef structure
 *                   - SMPU: SMPU base address index
 * \param  config  a value of AES access control configuration.
 */
static inline void SMPU_setAesAccessCtrl (SMPU_TypeDef *smpu, uint32_t config)
{
    SET_BIT (smpu->AESAC.WORDVAL, config);
}

/**
 * \brief  Clears the AES Access Control Register in the SMPU
 * \note   This function clears the AES access control register 
 *         of the SMPU.
 *
 * \param  smpu    smpu pointer to a SMPU_TypeDef structure
 *                   - SMPU: SMPU base address index
 * \param  config  a value of AES access control configuration.
 */
static inline void SMPU_clearAesAccessCtrl (SMPU_TypeDef *smpu, uint32_t config)
{
    CLEAR_BIT (smpu->AESAC.WORDVAL, config);
}

/**
 * \brief  Gets the AES Access Control Register Value in the SMPU
 * \note   This function gets the AES access control register value
 *         of the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \return Returns the configuration value of AES access control.
 */
static inline uint32_t SMPU_getAesAccessCtrl (SMPU_TypeDef *smpu)
{
    return (smpu->AESAC.WORDVAL);
}

/**
 * \brief  Sets the EMATH Access Control Register in the SMPU
 * \note   This function sets the EMATH access control register 
 *         of the SMPU.
 *
 * \param  smpu    smpu pointer to a SMPU_TypeDef structure
 *                   - SMPU: SMPU base address index
 * \param  config  a value of EMATH access control configuration.
 */
static inline void SMPU_setEmathAccessCtrl (SMPU_TypeDef *smpu, uint32_t config)
{
    SET_BIT (smpu->EMATHAC.WORDVAL, config);
}

/**
 * \brief  Clears the EMATH Access Control Register in the SMPU
 * \note   This function clears the EMATH access control register 
 *         of the SMPU.
 *
 * \param  smpu    smpu pointer to a SMPU_TypeDef structure
 *                   - SMPU: SMPU base address index
 * \param  config  a value of EMATH access control configuration.
 */
static inline void SMPU_clearEmathAccessCtrl (SMPU_TypeDef *smpu, uint32_t config)
{
    CLEAR_BIT (smpu->EMATHAC.WORDVAL, config);
}

/**
 * \brief  Gets the EMATH Access Control Register Value in the SMPU
 * \note   This function gets the EMATH access control register value
 *         of the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \return Returns the configuration value of EMATH access control.
 */
static inline uint32_t SMPU_getEmathAccessCtrl (SMPU_TypeDef *smpu)
{
    return (smpu->EMATHAC.WORDVAL);
}

/**
 * \brief  Gets the EDMA1 Error Status Register Value in the SMPU
 * \note   This function gets the EDMA1 error status register value
 *         of the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \return Returns the value of EDMA1 error status.
 */
static inline uint8_t SMPU_getEdma1ErrStatus (SMPU_TypeDef *smpu)
{
    return (uint8_t)(smpu->EDMA1ESR.WORDVAL);
}

/**
 * \brief  Gets the EDMA2 Error Status Register Value in the SMPU
 * \note   This function gets the EDMA2 error status register value
 *         of the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \return Returns the value of EDMA2 error status.
 */
static inline uint8_t SMPU_getEdma2ErrStatus (SMPU_TypeDef *smpu)
{
    return (uint8_t)(smpu->EDMA2ESR.WORDVAL);
}

/**
 * \brief  Gets the AES Error Status Register Value in the SMPU
 * \note   This function gets the AES error status register value
 *         of the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \return Returns the value of AES error status.
 */
static inline uint8_t SMPU_getAesErrStatus (SMPU_TypeDef *smpu)
{
    return (uint8_t)(smpu->AESESR.WORDVAL);
}

/**
 * \brief  Gets the EMATH Error Status Register Value in the SMPU
 * \note   This function gets the EMATH error status register value
 *         of the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \return Returns the value of EMATH error status.
 */
static inline uint8_t SMPU_getEmathErrStatus (SMPU_TypeDef *smpu)
{
    return (uint8_t)(smpu->EMATHESR.WORDVAL);
}

/**
 * \brief  Clears the EDMA1 Error Status Register in the SMPU
 * \note   This function clears the EDMA1 Error Status register 
 *         of the SMPU.
 *
 * \param  smpu   smpu pointer to a SMPU_TypeDef structure
 *                  - SMPU: SMPU base address index
 * \param  clear  A value used to clear the EDMA1 error status.
 */
static inline void SMPU_clearEdma1ErrStatus (SMPU_TypeDef *smpu, uint8_t clear)
{
    SET_BIT (smpu->EDMA1ECLR.WORDVAL, (uint32_t)clear);
}

/**
 * \brief  Clears the EDMA2 Error Status Register in the SMPU
 * \note   This function clears the EDMA2 Error Status register 
 *         of the SMPU.
 *
 * \param  smpu   smpu pointer to a SMPU_TypeDef structure
 *                  - SMPU: SMPU base address index
 * \param  clear  A value used to clear the EDMA2 error status.
 */
static inline void SMPU_clearEdma2ErrStatus (SMPU_TypeDef *smpu, uint8_t clear)
{
    SET_BIT (smpu->EDMA2ECLR.WORDVAL, (uint32_t)clear);
}

/**
 * \brief  Clears the AES Error Status Register in the SMPU
 * \note   This function clears the AES Error Status register 
 *         of the SMPU.
 *
 * \param  smpu   smpu pointer to a SMPU_TypeDef structure
 *                  - SMPU: SMPU base address index
 * \param  clear  A value used to clear the AES error status.
 */
static inline void SMPU_clearAesErrStatus (SMPU_TypeDef *smpu, uint8_t clear)
{
    SET_BIT (smpu->AESECLR.WORDVAL, (uint32_t)(clear & 0xfUL));
}

/**
 * \brief  Clears the EMATH Error Status Register in the SMPU
 * \note   This function clears the EMATH Error Status register 
 *         of the SMPU.
 *
 * \param  smpu   smpu pointer to a SMPU_TypeDef structure
 *                  - SMPU: SMPU base address index
 * \param  clear  A value used to clear the EMATH error status.
 */
static inline void SMPU_clearEmathErrStatus (SMPU_TypeDef *smpu, uint8_t clear)
{
    SET_BIT (smpu->EMATHECLR.WORDVAL, (uint32_t)(clear & 0xfUL));
}

/**
 * \brief  Sets the Control Register of the SMPU
 * \note   This function sets the control register of the SMPU.
 *
 * \param  smpu     smpu pointer to a SMPU_TypeDef structure
 *                    - SMPU: SMPU base address index
 * \param  control  a value of SMPU control configuration.
 */
static inline void SMPU_setCtrlRegister (SMPU_TypeDef *smpu, uint16_t control)
{
    SET_BIT (smpu->CONTRL.WORDVAL, ((uint32_t)control | 0x5a690000));
}

/**
 * \brief  Clears the Control Register of the SMPU
 * \note   This function clears the control register of the SMPU.
 *
 * \param  smpu     smpu pointer to a SMPU_TypeDef structure
 *                    - SMPU: SMPU base address index
 * \param  control  a value of SMPU control configuration.
 */
static inline void SMPU_clearCtrlRegister (SMPU_TypeDef *smpu, uint16_t control)
{
    CLEAR_BIT (smpu->CONTRL.WORDVAL, ((uint32_t)control | 0x5a690000));
}

/**
 * \brief  Gets the Control Register Value of the SMPU
 * \note   This function gets the control register value of the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \return Returns the value of SMPU control register.
 */
static inline uint16_t SMPU_getCtrlRegister (SMPU_TypeDef *smpu)
{
    return (uint16_t)(smpu->CONTRL.WORDVAL);
}

/**
 * \brief  Selects the EDMA1_OAD mode of the control register in the SMPU
 * \note   This function selects the EDMA1_OAD mode of the control register 
 *         in the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \param  mode  the value is used to select the mode to be executed 
 *               after the violation
 */
static inline void SMPU_selectEdma1ActionMode (SMPU_TypeDef *smpu, SMPU_ViolationAction mode)
{
    if (mode != RES_SET_DISABLE)
    {
        MODIFY_REG(smpu->CONTRL.WORDVAL, SMPU_CONTRL_EDMA1OAD_M,
                   (((uint32_t)mode << SMPU_CONTRL_EDMA1OAD_S) | 0x5a690000));
    }
}

/**
 * \brief  Selects the EDMA2_OAD mode of the control register in the SMPU
 * \note   This function selects the EDMA2_OAD mode of the control register 
 *         in the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \param  mode  the value is used to select the mode to be executed 
 *               after the violation
 */
static inline void SMPU_selectEdma2ActionMode (SMPU_TypeDef *smpu, SMPU_ViolationAction mode)
{
    if (mode != RES_SET_DISABLE)
    {
        MODIFY_REG(smpu->CONTRL.WORDVAL, SMPU_CONTRL_EDMA2OAD_M,
                   (((uint32_t)mode << SMPU_CONTRL_EDMA2OAD_S) | 0x5a690000));
    }
}

/**
 * \brief  Selects the AES_OAD mode of the control register in the SMPU
 * \note   This function selects the AES_OAD mode of the control register 
 *         in the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \param  mode  the value is used to select the mode to be executed 
 *               after the violation
 */
static inline void SMPU_selectAesActionMode (SMPU_TypeDef *smpu, SMPU_ViolationAction mode)
{
    if (mode != RES_SET_DISABLE)
    {
        MODIFY_REG(smpu->CONTRL.WORDVAL, SMPU_CONTRL_AESOAD_M, 
                   (((uint32_t)mode << SMPU_CONTRL_AESOAD_S) | 0x5a690000));
    }
}

/**
 * \brief  Selects the EMATH_OAD mode of the control register in the SMPU
 * \note   This function selects the EMATH_OAD mode of the control register 
 *         in the SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 * \param  mode  the value is used to select the mode to be executed 
 *               after the violation
 */
static inline void SMPU_selectEmathActionMode (SMPU_TypeDef *smpu, SMPU_ViolationAction mode)
{
    if (mode != RES_SET_DISABLE)
    {
        MODIFY_REG(smpu->CONTRL.WORDVAL, SMPU_CONTRL_EMATHOAD_M,
                   (((uint32_t)mode << SMPU_CONTRL_EMATHOAD_S) | 0x5a690000));
    }
}

/**
 * \brief  Enable the MPU monitoring function of EDMA1 of SMPU
 * \note   This function enables the MPU monitoring function of EDMA1 of SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 */
static inline void SMPU_enableEdma1MpuMonitor (SMPU_TypeDef *smpu)
{
    SET_BIT(smpu->CONTRL.WORDVAL, (SMPU_CONTRL_EDMA1EN_M | 0x5a690000));
}

/**
 * \brief  Disable the MPU monitoring function of EDMA1 of SMPU
 * \note   This function disables the MPU monitoring function of EDMA1 of SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 */
static inline void SMPU_disableEdma1MpuMonitor (SMPU_TypeDef *smpu)
{
    CLEAR_BIT(smpu->CONTRL.WORDVAL, (SMPU_CONTRL_EDMA1EN_M | 0x5a690000));
}

/**
 * \brief  Enable the MPU monitoring function of EDMA2 of SMPU
 * \note   This function enables the MPU monitoring function of EDMA2 of SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 */
static inline void SMPU_enableEdma2MpuMonitor (SMPU_TypeDef *smpu)
{
    SET_BIT(smpu->CONTRL.WORDVAL, (SMPU_CONTRL_EDMA2EN_M | 0x5a690000));
}

/**
 * \brief  Disable the MPU monitoring function of EDMA2 of SMPU
 * \note   This function disables the MPU monitoring function of EDMA2 of SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 */
static inline void SMPU_disableEdma2MpuMonitor (SMPU_TypeDef *smpu)
{
    CLEAR_BIT(smpu->CONTRL.WORDVAL, (SMPU_CONTRL_EDMA2EN_M | 0x5a690000));
}

/**
 * \brief  Enable the MPU monitoring function of AES of SMPU
 * \note   This function enables the MPU monitoring function of AES of SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 */
static inline void SMPU_enableAesMpuMonitor (SMPU_TypeDef *smpu)
{
    SET_BIT(smpu->CONTRL.WORDVAL, (SMPU_CONTRL_AESEN_M | 0x5a690000));
}

/**
 * \brief  Disable the MPU monitoring function of AES of SMPU
 * \note   This function disables the MPU monitoring function of AES of SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 */
static inline void SMPU_disableAesMpuMonitor (SMPU_TypeDef *smpu)
{
    CLEAR_BIT(smpu->CONTRL.WORDVAL, (SMPU_CONTRL_AESEN_M | 0x5a690000));
}

/**
 * \brief  Enable the MPU monitoring function of EMATH of SMPU
 * \note   This function enables the MPU monitoring function of EMATH of SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 */
static inline void SMPU_enableEmathMpuMonitor (SMPU_TypeDef *smpu)
{
    SET_BIT(smpu->CONTRL.WORDVAL, (SMPU_CONTRL_EMATHEN_M | 0x5a690000));
}

/**
 * \brief  Disable the MPU monitoring function of EMATH of SMPU
 * \note   This function disables the MPU monitoring function of EMATH of SMPU.
 *
 * \param  smpu  smpu pointer to a SMPU_TypeDef structure
 *                 - SMPU: SMPU base address index
 */
static inline void SMPU_disableEmathMpuMonitor (SMPU_TypeDef *smpu)
{
    CLEAR_BIT(smpu->CONTRL.WORDVAL, (SMPU_CONTRL_EMATHEN_M | 0x5a690000));
}


#ifdef __cplusplus
}
#endif


#endif /* __SMPU_H__ */
