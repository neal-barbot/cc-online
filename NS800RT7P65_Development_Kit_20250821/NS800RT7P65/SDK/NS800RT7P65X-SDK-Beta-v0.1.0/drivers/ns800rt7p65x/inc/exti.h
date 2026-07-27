/**
  * @file       exti.h
  * @author     Alex-J
  * @version    v1.0.0
  * @date       2025/05/13
  * @brief      Header file of exti.c
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|Alex-J|2025/03/05|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */

#ifndef __EXTI_H__
#define __EXTI_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/

/** @defgroup EXTI_EXPORTED_TYPES EXTI Exported Types
 * @{
 * @brief  Macro definitions are used with all files publicly about 'EXTI' module.
 */

/** @defgroup EXTI_IMR_REGBIT EXTI IMR register bits
 * @{
 * @brief  Macro definitions about EXTI IMR register bits definition.
 */
#define EXTI_IMR_IMR0_Pos     (0UL)             /*!< IMR0 Bit Position (Bit 0) */
#define EXTI_IMR_IMR0_Msk     (0x1UL)           /*!< Interrupt Mask on line 0 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR1_Pos     (1UL)             /*!< IMR1 Bit Position (Bit 1) */
#define EXTI_IMR_IMR1_Msk     (0x2UL)           /*!< Interrupt Mask on line 1 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR2_Pos     (2UL)             /*!< IMR2 Bit Position (Bit 2) */
#define EXTI_IMR_IMR2_Msk     (0x4UL)           /*!< Interrupt Mask on line 2 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR3_Pos     (3UL)             /*!< IMR3 Bit Position (Bit 3) */
#define EXTI_IMR_IMR3_Msk     (0x8UL)           /*!< Interrupt Mask on line 3 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR4_Pos     (4UL)             /*!< IMR4 Bit Position (Bit 4) */
#define EXTI_IMR_IMR4_Msk     (0x10UL)          /*!< Interrupt Mask on line 4 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR5_Pos     (5UL)             /*!< IMR5 Bit Position (Bit 5) */
#define EXTI_IMR_IMR5_Msk     (0x20UL)          /*!< Interrupt Mask on line 5 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR6_Pos     (6UL)             /*!< IMR6 Bit Position (Bit 6) */
#define EXTI_IMR_IMR6_Msk     (0x40UL)          /*!< Interrupt Mask on line 6 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR7_Pos     (7UL)             /*!< IMR7 Bit Position (Bit 7) */
#define EXTI_IMR_IMR7_Msk     (0x80UL)          /*!< Interrupt Mask on line 7 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR8_Pos     (8UL)             /*!< IMR8 Bit Position (Bit 8) */
#define EXTI_IMR_IMR8_Msk     (0x100UL)         /*!< Interrupt Mask on line 8 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR9_Pos     (9UL)             /*!< IMR9 Bit Position (Bit 9) */
#define EXTI_IMR_IMR9_Msk     (0x200UL)         /*!< Interrupt Mask on line 9 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR10_Pos    (10UL)            /*!< IMR10 Bit Position (Bit 10)*/
#define EXTI_IMR_IMR10_Msk    (0x400UL)         /*!< Interrupt Mask on line 10 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR11_Pos    (11UL)            /*!< IMR11 Bit Position (Bit 11) */
#define EXTI_IMR_IMR11_Msk    (0x800UL)         /*!< Interrupt Mask on line 11 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR12_Pos    (12UL)            /*!< IMR12 Bit Position (Bit 12) */
#define EXTI_IMR_IMR12_Msk    (0x1000UL)        /*!< Interrupt Mask on line 12 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR13_Pos    (13UL)            /*!< IMR13 Bit Position (Bit 13) */
#define EXTI_IMR_IMR13_Msk    (0x2000UL)        /*!< Interrupt Mask on line 13 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR14_Pos    (14UL)            /*!< IMR14 Bit Position (Bit 14) */
#define EXTI_IMR_IMR14_Msk    (0x4000UL)        /*!< Interrupt Mask on line 14 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR15_Pos    (15UL)            /*!< IMR15 Bit Position (Bit 15) */
#define EXTI_IMR_IMR15_Msk    (0x8000UL)        /*!< Interrupt Mask on line 15 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR16_Pos    (16UL)            /*!< IMR16 Bit Position (Bit 16) */
#define EXTI_IMR_IMR16_Msk    (0x10000UL)       /*!< Interrupt Mask on line 16 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR17_Pos    (17UL)            /*!< IMR17 Bit Position (Bit 17) */
#define EXTI_IMR_IMR17_Msk    (0x20000UL)       /*!< Interrupt Mask on line 17 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR18_Pos    (18UL)            /*!< IMR18 Bit Position (Bit 18) */
#define EXTI_IMR_IMR18_Msk    (0x40000UL)       /*!< Interrupt Mask on line 18 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR19_Pos    (19UL)            /*!< IMR19 Bit Position (Bit 19) */
#define EXTI_IMR_IMR19_Msk    (0x80000UL)       /*!< Interrupt Mask on line 19 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR20_Pos    (20UL)            /*!< IMR20 Bit Position (Bit 20) */
#define EXTI_IMR_IMR20_Msk    (0x100000UL)      /*!< Interrupt Mask on line 20 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR21_Pos    (21UL)            /*!< IMR21 Bit Position (Bit 21) */
#define EXTI_IMR_IMR21_Msk    (0x200000UL)      /*!< Interrupt Mask on line 21 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR22_Pos    (22UL)            /*!< IMR22 Bit Position (Bit 22) */
#define EXTI_IMR_IMR22_Msk    (0x400000UL)      /*!< Interrupt Mask on line 22 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR23_Pos    (23UL)            /*!< IMR23 Bit Position (Bit 23) */
#define EXTI_IMR_IMR23_Msk    (0x800000UL)      /*!< Interrupt Mask on line 23 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR24_Pos    (24UL)            /*!< IMR24 Bit Position (Bit 24) */
#define EXTI_IMR_IMR24_Msk    (0x1000000UL)     /*!< Interrupt Mask on line 24 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR25_Pos    (25UL)            /*!< IMR25 Bit Position (Bit 25) */
#define EXTI_IMR_IMR25_Msk    (0x2000000UL)     /*!< Interrupt Mask on line 25 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR26_Pos    (26UL)            /*!< IMR26 Bit Position (Bit 26) */
#define EXTI_IMR_IMR26_Msk    (0x4000000UL)     /*!< Interrupt Mask on line 26 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR27_Pos    (27UL)            /*!< IMR27 Bit Position (Bit 27) */
#define EXTI_IMR_IMR27_Msk    (0x8000000UL)     /*!< Interrupt Mask on line 27 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR28_Pos    (28UL)            /*!< IMR28 Bit Position (Bit 28) */
#define EXTI_IMR_IMR28_Msk    (0x10000000UL)    /*!< Interrupt Mask on line 28 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR29_Pos    (29UL)            /*!< IMR29 `(Bit 29) */
#define EXTI_IMR_IMR29_Msk    (0x20000000UL)    /*!< Interrupt Mask on line 29 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR30_Pos    (30UL)            /*!< IMR30 Bit Position (Bit 30) */
#define EXTI_IMR_IMR30_Msk    (0x40000000UL)    /*!< Interrupt Mask on line 30 (Bitfield-Mask: 0x01) */
#define EXTI_IMR_IMR31_Pos    (31UL)            /*!< IMR31 Bit Position (Bit 31) */
#define EXTI_IMR_IMR31_Msk    (0x80000000UL)    /*!< Interrupt Mask on line 31 (Bitfield-Mask: 0x01) */

#define EXTI_IMR_IMR_S    (0UL)             /*!< EXTI_IMR Bit Position (Bit 0) */
#define EXTI_IMR_IMR_M    (0xffffffffUL)    /*!< EXTI interrupt mask register Bitfield-Mask */

/**
 * @}
 */

/** @defgroup EXTI_EMR_REGBIT EXTI EMR register bits
 * @{
 * @brief  Macro definitions about EXTI EMR register bits definition.
 */
#define EXTI_EMR_EMR0_Pos     (0UL)             /*!< EMR0 Bit Position (Bit 0) */
#define EXTI_EMR_EMR0_Msk     (0x1UL)           /*!< Event Mask on line 0 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR1_Pos     (1UL)             /*!< EMR1 Bit Position (Bit 1) */
#define EXTI_EMR_EMR1_Msk     (0x2UL)           /*!< Event Mask on line 1 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR2_Pos     (2UL)             /*!< EMR2 Bit Position (Bit 2) */
#define EXTI_EMR_EMR2_Msk     (0x4UL)           /*!< Event Mask on line 2 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR3_Pos     (3UL)             /*!< EMR3 Bit Position (Bit 3) */
#define EXTI_EMR_EMR3_Msk     (0x8UL)           /*!< Event Mask on line 3 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR4_Pos     (4UL)             /*!< EMR4 Bit Position (Bit 4) */
#define EXTI_EMR_EMR4_Msk     (0x10UL)          /*!< Event Mask on line 4 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR5_Pos     (5UL)             /*!< EMR5 Bit Position (Bit 5) */
#define EXTI_EMR_EMR5_Msk     (0x20UL)          /*!< Event Mask on line 5 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR6_Pos     (6UL)             /*!< EMR6 Bit Position (Bit 6) */
#define EXTI_EMR_EMR6_Msk     (0x40UL)          /*!< Event Mask on line 6 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR7_Pos     (7UL)             /*!< EMR7 Bit Position (Bit 7) */
#define EXTI_EMR_EMR7_Msk     (0x80UL)          /*!< Event Mask on line 7 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR8_Pos     (8UL)             /*!< EMR8 Bit Position (Bit 8) */
#define EXTI_EMR_EMR8_Msk     (0x100UL)         /*!< Event Mask on line 8 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR9_Pos     (9UL)             /*!< EMR9 Bit Position (Bit 9) */
#define EXTI_EMR_EMR9_Msk     (0x200UL)         /*!< Event Mask on line 9 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR10_Pos    (10UL)            /*!< EMR10 Bit Position (Bit 10)*/
#define EXTI_EMR_EMR10_Msk    (0x400UL)         /*!< Event Mask on line 10 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR11_Pos    (11UL)            /*!< EMR11 Bit Position (Bit 11) */
#define EXTI_EMR_EMR11_Msk    (0x800UL)         /*!< Event Mask on line 11 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR12_Pos    (12UL)            /*!< EMR12 Bit Position (Bit 12) */
#define EXTI_EMR_EMR12_Msk    (0x1000UL)        /*!< Event Mask on line 12 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR13_Pos    (13UL)            /*!< EMR13 Bit Position (Bit 13) */
#define EXTI_EMR_EMR13_Msk    (0x2000UL)        /*!< Event Mask on line 13 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR14_Pos    (14UL)            /*!< EMR14 Bit Position (Bit 14) */
#define EXTI_EMR_EMR14_Msk    (0x4000UL)        /*!< Event Mask on line 14 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR15_Pos    (15UL)            /*!< EMR15 Bit Position (Bit 15) */
#define EXTI_EMR_EMR15_Msk    (0x8000UL)        /*!< Event Mask on line 15 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR16_Pos    (16UL)            /*!< EMR16 Bit Position (Bit 16) */
#define EXTI_EMR_EMR16_Msk    (0x10000UL)       /*!< Event Mask on line 16 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR17_Pos    (17UL)            /*!< EMR17 Bit Position (Bit 17) */
#define EXTI_EMR_EMR17_Msk    (0x20000UL)       /*!< Event Mask on line 17 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR18_Pos    (18UL)            /*!< EMR18 Bit Position (Bit 18) */
#define EXTI_EMR_EMR18_Msk    (0x40000UL)       /*!< Event Mask on line 18 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR19_Pos    (19UL)            /*!< EMR19 Bit Position (Bit 19) */
#define EXTI_EMR_EMR19_Msk    (0x80000UL)       /*!< Event Mask on line 19 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR20_Pos    (20UL)            /*!< EMR20 Bit Position (Bit 20) */
#define EXTI_EMR_EMR20_Msk    (0x100000UL)      /*!< Event Mask on line 20 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR21_Pos    (21UL)            /*!< EMR21 Bit Position (Bit 21) */
#define EXTI_EMR_EMR21_Msk    (0x200000UL)      /*!< Event Mask on line 21 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR22_Pos    (22UL)            /*!< EMR22 Bit Position (Bit 22) */
#define EXTI_EMR_EMR22_Msk    (0x400000UL)      /*!< Event Mask on line 22 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR23_Pos    (23UL)            /*!< EMR23 Bit Position (Bit 23) */
#define EXTI_EMR_EMR23_Msk    (0x800000UL)      /*!< Event Mask on line 23 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR24_Pos    (24UL)            /*!< EMR24 Bit Position (Bit 24) */
#define EXTI_EMR_EMR24_Msk    (0x1000000UL)     /*!< Event Mask on line 24 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR25_Pos    (25UL)            /*!< EMR25 Bit Position (Bit 25) */
#define EXTI_EMR_EMR25_Msk    (0x2000000UL)     /*!< Event Mask on line 25 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR26_Pos    (26UL)            /*!< EMR26 Bit Position (Bit 26) */
#define EXTI_EMR_EMR26_Msk    (0x4000000UL)     /*!< Event Mask on line 26 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR27_Pos    (27UL)            /*!< EMR27 Bit Position (Bit 27) */
#define EXTI_EMR_EMR27_Msk    (0x8000000UL)     /*!< Event Mask on line 27 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR28_Pos    (28UL)            /*!< EMR28 Bit Position (Bit 28) */
#define EXTI_EMR_EMR28_Msk    (0x10000000UL)    /*!< Event Mask on line 28 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR29_Pos    (29UL)            /*!< EMR29 Bit Position (Bit 29) */
#define EXTI_EMR_EMR29_Msk    (0x20000000UL)    /*!< Event Mask on line 29 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR30_Pos    (30UL)            /*!< EMR30 Bit Position (Bit 30) */
#define EXTI_EMR_EMR30_Msk    (0x40000000UL)    /*!< Event Mask on line 30 (Bitfield-Mask: 0x01) */
#define EXTI_EMR_EMR31_Pos    (31UL)            /*!< EMR31 Bit Position (Bit 31) */
#define EXTI_EMR_EMR31_Msk    (0x80000000UL)    /*!< Event Mask on line 31 (Bitfield-Mask: 0x01) */

#define EXTI_EMR_EMR_S    (0UL)             /*!< EXTI_EMR Bit Position (Bit 0) */
#define EXTI_EMR_EMR_M    (0xffffffffUL)    /*!< EXTI event mask register Bitfield-Mask */

/**
 * @}
 */

/** @defgroup EXTI_RTSR_REGBIT EXTI RTSR register bits
 * @{
 * @brief  Macro definitions about EXTI RTSR register bits definition.
 */
#define EXTI_RTSR_RTSR0_Pos     (0UL)           /*!< RTSR0 Bit Position (Bit 0) */
#define EXTI_RTSR_RTSR0_Msk     (0x1UL)         /*!< Rising trigger event configuration bit of line 0 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR1_Pos     (1UL)           /*!< RTSR1 Bit Position (Bit 1) */
#define EXTI_RTSR_RTSR1_Msk     (0x2UL)         /*!< Rising trigger event configuration bit of line 1 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR2_Pos     (2UL)           /*!< RTSR2 Bit Position (Bit 2) */
#define EXTI_RTSR_RTSR2_Msk     (0x4UL)         /*!< Rising trigger event configuration bit of line 2 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR3_Pos     (3UL)           /*!< RTSR3 Bit Position (Bit 3) */
#define EXTI_RTSR_RTSR3_Msk     (0x8UL)         /*!< Rising trigger event configuration bit of line 3 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR4_Pos     (4UL)           /*!< RTSR4 Bit Position (Bit 4) */
#define EXTI_RTSR_RTSR4_Msk     (0x10UL)        /*!< Rising trigger event configuration bit of line 4 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR5_Pos     (5UL)           /*!< RTSR5 Bit Position (Bit 5) */
#define EXTI_RTSR_RTSR5_Msk     (0x20UL)        /*!< Rising trigger event configuration bit of line 5 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR6_Pos     (6UL)           /*!< RTSR6 Bit Position (Bit 6) */
#define EXTI_RTSR_RTSR6_Msk     (0x40UL)        /*!< Rising trigger event configuration bit of line 6 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR7_Pos     (7UL)           /*!< RTSR7 Bit Position (Bit 7) */
#define EXTI_RTSR_RTSR7_Msk     (0x80UL)        /*!< Rising trigger event configuration bit of line 7 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR8_Pos     (8UL)           /*!< RTSR8 Bit Position (Bit 8) */
#define EXTI_RTSR_RTSR8_Msk     (0x100UL)       /*!< Rising trigger event configuration bit of line 8 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR9_Pos     (9UL)           /*!< RTSR9 Bit Position (Bit 9) */
#define EXTI_RTSR_RTSR9_Msk     (0x200UL)       /*!< Rising trigger event configuration bit of line 9 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR10_Pos    (10UL)          /*!< RTSR10 Bit Position (Bit 10) */
#define EXTI_RTSR_RTSR10_Msk    (0x400UL)       /*!< Rising trigger event configuration bit of line 10 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR11_Pos    (11UL)          /*!< RTSR11 Bit Position (Bit 11) */
#define EXTI_RTSR_RTSR11_Msk    (0x800UL)       /*!< Rising trigger event configuration bit of line 11 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR12_Pos    (12UL)          /*!< RTSR12 Bit Position (Bit 12) */
#define EXTI_RTSR_RTSR12_Msk    (0x1000UL)      /*!< Rising trigger event configuration bit of line 12 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR13_Pos    (13UL)          /*!< RTSR13 Bit Position (Bit 13) */
#define EXTI_RTSR_RTSR13_Msk    (0x2000UL)      /*!< Rising trigger event configuration bit of line 13 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR14_Pos    (14UL)          /*!< RTSR14 Bit Position (Bit 14) */
#define EXTI_RTSR_RTSR14_Msk    (0x4000UL)      /*!< Rising trigger event configuration bit of line 14 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR15_Pos    (15UL)          /*!< RTSR15 Bit Position (Bit 15) */
#define EXTI_RTSR_RTSR15_Msk    (0x8000UL)      /*!< Rising trigger event configuration bit of line 15 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR16_Pos    (16UL)          /*!< RTSR16 Bit Position (Bit 16) */
#define EXTI_RTSR_RTSR16_Msk    (0x10000UL)     /*!< Rising trigger event configuration bit of line16 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR17_Pos    (17UL)          /*!< RTSR17 Bit Position (Bit 17) */
#define EXTI_RTSR_RTSR17_Msk    (0x20000UL)     /*!< Rising trigger event configuration bit of line17 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR18_Pos    (18UL)          /*!< RTSR18 Bit Position (Bit 18) */
#define EXTI_RTSR_RTSR18_Msk    (0x40000UL)     /*!< Rising trigger event configuration bit of line18 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR19_Pos    (19UL)          /*!< RTSR19 Bit Position (Bit 19) */
#define EXTI_RTSR_RTSR19_Msk    (0x80000UL)     /*!< Rising trigger event configuration bit of line19 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR20_Pos    (20UL)          /*!< RTSR20 Bit Position (Bit 20) */
#define EXTI_RTSR_RTSR20_Msk    (0x100000UL)    /*!< Rising trigger event configuration bit of line20 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR21_Pos    (21UL)          /*!< RTSR21 Bit Position (Bit 21) */
#define EXTI_RTSR_RTSR21_Msk    (0x200000UL)    /*!< Rising trigger event configuration bit of line21 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR22_Pos    (22UL)          /*!< RTSR22 Bit Position (Bit 22) */
#define EXTI_RTSR_RTSR22_Msk    (0x400000UL)    /*!< Rising trigger event configuration bit of line22 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR_RTSR23_Pos    (23UL)          /*!< RTSR23 Bit Position (Bit 23) */
#define EXTI_RTSR_RTSR23_Msk    (0x800000UL)    /*!< Rising trigger event configuration bit of line23 (Bitfield-Mask: 0x01) */

#define EXTI_RTSR_RTSR_S    (0UL)           /*!< EXTI_PTSR Bit Position (Bit 0) */
#define EXTI_RTSR_RTSR_M    (0xffffffUL)    /*!< EXTI rising edge trigger selection register Bitfield-Mask */

/**
 * @}
 */

/** @defgroup EXTI_FTSR_REGBIT EXTI FTSR register bits
 * @{
 * @brief  Macro definitions about EXTI FTSR register bits definition.
 */
#define EXTI_FTSR_FTSR0_Pos     (0UL)           /*!< FTSR0 Bit Position (Bit 0) */
#define EXTI_FTSR_FTSR0_Msk     (0x1UL)         /*!< Falling trigger event configuration bit of line 0 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR1_Pos     (1UL)           /*!< FTSR1 Bit Position (Bit 1) */
#define EXTI_FTSR_FTSR1_Msk     (0x2UL)         /*!< Falling trigger event configuration bit of line 1 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR2_Pos     (2UL)           /*!< FTSR2 Bit Position (Bit 2) */
#define EXTI_FTSR_FTSR2_Msk     (0x4UL)         /*!< Falling trigger event configuration bit of line 2 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR3_Pos     (3UL)           /*!< FTSR3 Bit Position (Bit 3) */
#define EXTI_FTSR_FTSR3_Msk     (0x8UL)         /*!< Falling trigger event configuration bit of line 3 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR4_Pos     (4UL)           /*!< FTSR4 Bit Position (Bit 4) */
#define EXTI_FTSR_FTSR4_Msk     (0x10UL)        /*!< Falling trigger event configuration bit of line 4 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR5_Pos     (5UL)           /*!< FTSR5 Bit Position (Bit 5) */
#define EXTI_FTSR_FTSR5_Msk     (0x20UL)        /*!< Falling trigger event configuration bit of line 5 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR6_Pos     (6UL)           /*!< FTSR6 Bit Position (Bit 6) */
#define EXTI_FTSR_FTSR6_Msk     (0x40UL)        /*!< Falling trigger event configuration bit of line 6 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR7_Pos     (7UL)           /*!< FTSR7 Bit Position (Bit 7) */
#define EXTI_FTSR_FTSR7_Msk     (0x80UL)        /*!< Falling trigger event configuration bit of line 7 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR8_Pos     (8UL)           /*!< FTSR8 Bit Position (Bit 8) */
#define EXTI_FTSR_FTSR8_Msk     (0x100UL)       /*!< Falling trigger event configuration bit of line 8 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR9_Pos     (9UL)           /*!< FTSR9 Bit Position (Bit 9) */
#define EXTI_FTSR_FTSR9_Msk     (0x200UL)       /*!< Falling trigger event configuration bit of line 9 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR10_Pos    (10UL)          /*!< FTSR10 Bit Position (Bit 10) */
#define EXTI_FTSR_FTSR10_Msk    (0x400UL)       /*!< Falling trigger event configuration bit of line 10 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR11_Pos    (11UL)          /*!< FTSR11 Bit Position (Bit 11) */
#define EXTI_FTSR_FTSR11_Msk    (0x800UL)       /*!< Falling trigger event configuration bit of line 11 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR12_Pos    (12UL)          /*!< FTSR12 Bit Position (Bit 12) */
#define EXTI_FTSR_FTSR12_Msk    (0x1000UL)      /*!< Falling trigger event configuration bit of line 12 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR13_Pos    (13UL)          /*!< FTSR13 Bit Position (Bit 13) */
#define EXTI_FTSR_FTSR13_Msk    (0x2000UL)      /*!< Falling trigger event configuration bit of line 13 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR14_Pos    (14UL)          /*!< FTSR14 Bit Position (Bit 14) */
#define EXTI_FTSR_FTSR14_Msk    (0x4000UL)      /*!< Falling trigger event configuration bit of line 14 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR15_Pos    (15UL)          /*!< FTSR15 Bit Position (Bit 15) */
#define EXTI_FTSR_FTSR15_Msk    (0x8000UL)      /*!< Falling trigger event configuration bit of line 15 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR16_Pos    (16UL)          /*!< FTSR16 Bit Position (Bit 16) */
#define EXTI_FTSR_FTSR16_Msk    (0x10000UL)     /*!< Falling trigger event configuration bit of line16 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR17_Pos    (17UL)          /*!< FTSR17 Bit Position (Bit 17) */
#define EXTI_FTSR_FTSR17_Msk    (0x20000UL)     /*!< Falling trigger event configuration bit of line17 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR18_Pos    (18UL)          /*!< FTSR18 Bit Position (Bit 18) */
#define EXTI_FTSR_FTSR18_Msk    (0x40000UL)     /*!< Falling trigger event configuration bit of line18 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR19_Pos    (19UL)          /*!< FTSR19 Bit Position (Bit 19) */
#define EXTI_FTSR_FTSR19_Msk    (0x80000UL)     /*!< Falling trigger event configuration bit of line19 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR20_Pos    (20UL)          /*!< FTSR20 Bit Position (Bit 20) */
#define EXTI_FTSR_FTSR20_Msk    (0x100000UL)    /*!< Falling trigger event configuration bit of line20 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR21_Pos    (21UL)          /*!< FTSR21 Bit Position (Bit 21) */
#define EXTI_FTSR_FTSR21_Msk    (0x200000UL)    /*!< Falling trigger event configuration bit of line21 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR22_Pos    (22UL)          /*!< FTSR22 Bit Position (Bit 22) */
#define EXTI_FTSR_FTSR22_Msk    (0x400000UL)    /*!< Falling trigger event configuration bit of line22 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR_FTSR23_Pos    (23UL)          /*!< FTSR23 Bit Position (Bit 23) */
#define EXTI_FTSR_FTSR23_Msk    (0x800000UL)    /*!< Falling trigger event configuration bit of line23 (Bitfield-Mask: 0x01) */

#define EXTI_FTSR_FTSR_S    (0UL)           /*!< EXTI_FTSR Bit Position (Bit 0) */
#define EXTI_FTSR_FTSR_M    (0xffffffUL)    /*!< EXTI falling edge trigger selection register Bitfield-Mask */

/**
 * @}
 */

/** @defgroup EXTI_SWIER_REGBIT EXTI SWIER register bits
 * @{
 * @brief  Macro definitions about EXTI SWIER register bits definition.
 */
#define EXTI_SWIER_SWIER0_Pos     (0UL)             /*!< SWIER0 Bit Position (Bit 0) */
#define EXTI_SWIER_SWIER0_Msk     (0x1UL)           /*!< Software Interrupt on line 0 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER1_Pos     (1UL)             /*!< SWIER1 Bit Position (Bit 1) */
#define EXTI_SWIER_SWIER1_Msk     (0x2UL)           /*!< Software Interrupt on line 1 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER2_Pos     (2UL)             /*!< SWIER2 Bit Position (Bit 2) */
#define EXTI_SWIER_SWIER2_Msk     (0x4UL)           /*!< Software Interrupt on line 2 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER3_Pos     (3UL)             /*!< SWIER3 Bit Position (Bit 3) */
#define EXTI_SWIER_SWIER3_Msk     (0x8UL)           /*!< Software Interrupt on line 3 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER4_Pos     (4UL)             /*!< SWIER4 Bit Position (Bit 4) */
#define EXTI_SWIER_SWIER4_Msk     (0x10UL)          /*!< Software Interrupt on line 4 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER5_Pos     (5UL)             /*!< SWIER5 Bit Position (Bit 5) */
#define EXTI_SWIER_SWIER5_Msk     (0x20UL)          /*!< Software Interrupt on line 5 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER6_Pos     (6UL)             /*!< SWIER6 Bit Position (Bit 6) */
#define EXTI_SWIER_SWIER6_Msk     (0x40UL)          /*!< Software Interrupt on line 6 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER7_Pos     (7UL)             /*!< SWIER7 Bit Position (Bit 7) */
#define EXTI_SWIER_SWIER7_Msk     (0x80UL)          /*!< Software Interrupt on line 7 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER8_Pos     (8UL)             /*!< SWIER8 Bit Position (Bit 8) */
#define EXTI_SWIER_SWIER8_Msk     (0x100UL)         /*!< Software Interrupt on line 8 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER9_Pos     (9UL)             /*!< SWIER9 Bit Position (Bit 9) */
#define EXTI_SWIER_SWIER9_Msk     (0x200UL)         /*!< Software Interrupt on line 9 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER10_Pos    (10UL)            /*!< SWIER10 Bit Position (Bit 10)*/
#define EXTI_SWIER_SWIER10_Msk    (0x400UL)         /*!< Software Interrupt on line 10 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER11_Pos    (11UL)            /*!< SWIER11 Bit Position (Bit 11) */
#define EXTI_SWIER_SWIER11_Msk    (0x800UL)         /*!< Software Interrupt on line 11 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER12_Pos    (12UL)            /*!< SWIER12 Bit Position (Bit 12) */
#define EXTI_SWIER_SWIER12_Msk    (0x1000UL)        /*!< Software Interrupt on line 12 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER13_Pos    (13UL)            /*!< SWIER13 Bit Position (Bit 13) */
#define EXTI_SWIER_SWIER13_Msk    (0x2000UL)        /*!< Software Interrupt on line 13 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER14_Pos    (14UL)            /*!< SWIER14 Bit Position (Bit 14) */
#define EXTI_SWIER_SWIER14_Msk    (0x4000UL)        /*!< Software Interrupt on line 14 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER15_Pos    (15UL)            /*!< SWIER15 Bit Position (Bit 15) */
#define EXTI_SWIER_SWIER15_Msk    (0x8000UL)        /*!< Software Interrupt on line 15 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER16_Pos    (16UL)            /*!< SWIER16 Bit Position (Bit 16) */
#define EXTI_SWIER_SWIER16_Msk    (0x10000UL)       /*!< Software Interrupt on line 16 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER17_Pos    (17UL)            /*!< SWIER17 Bit Position (Bit 17) */
#define EXTI_SWIER_SWIER17_Msk    (0x20000UL)       /*!< Software Interrupt on line 17 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER18_Pos    (18UL)            /*!< SWIER18 Bit Position (Bit 18) */
#define EXTI_SWIER_SWIER18_Msk    (0x40000UL)       /*!< Software Interrupt on line 18 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER19_Pos    (19UL)            /*!< SWIER19 Bit Position (Bit 19) */
#define EXTI_SWIER_SWIER19_Msk    (0x80000UL)       /*!< Software Interrupt on line 19 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER20_Pos    (20UL)            /*!< SWIER20 Bit Position (Bit 20) */
#define EXTI_SWIER_SWIER20_Msk    (0x100000UL)      /*!< Software Interrupt on line 20 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER21_Pos    (21UL)            /*!< SWIER21 Bit Position (Bit 21) */
#define EXTI_SWIER_SWIER21_Msk    (0x200000UL)      /*!< Software Interrupt on line 21 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER22_Pos    (22UL)            /*!< SWIER22 Bit Position (Bit 22) */
#define EXTI_SWIER_SWIER22_Msk    (0x400000UL)      /*!< Software Interrupt on line 22 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER_SWIER23_Pos    (23UL)            /*!< SWIER23 Bit Position (Bit 23) */
#define EXTI_SWIER_SWIER23_Msk    (0x800000UL)      /*!< Software Interrupt on line 23 (Bitfield-Mask: 0x01) */

#define EXTI_SWIER_SWIER_S    (0UL)           /*!< EXTI_SWIER Bit Position (Bit 0) */
#define EXTI_SWIER_SWIER_M    (0xffffffUL)    /*!< EXTI software interrupt event register Bitfield-Mask */

/**
 * @}
 */

/** @defgroup EXTI_PR_REGBIT EXTI PR register bits
 * @{
 * @brief  Macro definitions about EXTI PR register bits definition.
 */
#define EXTI_PR_PR0_Pos     (0UL)             /*!< PR0 Bit Position (Bit 0) */
#define EXTI_PR_PR0_Msk     (0x1UL)           /*!< Pending bit for line 0 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR1_Pos     (1UL)             /*!< PR1 Bit Position (Bit 1) */
#define EXTI_PR_PR1_Msk     (0x2UL)           /*!< Pending bit for line 1 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR2_Pos     (2UL)             /*!< PR2 Bit Position (Bit 2) */
#define EXTI_PR_PR2_Msk     (0x4UL)           /*!< Pending bit for line 2 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR3_Pos     (3UL)             /*!< PR3 Bit Position (Bit 3) */
#define EXTI_PR_PR3_Msk     (0x8UL)           /*!< Pending bit for line 3 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR4_Pos     (4UL)             /*!< PR4 Bit Position (Bit 4) */
#define EXTI_PR_PR4_Msk     (0x10UL)          /*!< Pending bit for line 4 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR5_Pos     (5UL)             /*!< PR5 Bit Position (Bit 5) */
#define EXTI_PR_PR5_Msk     (0x20UL)          /*!< Pending bit for line 5 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR6_Pos     (6UL)             /*!< PR6 Bit Position (Bit 6) */
#define EXTI_PR_PR6_Msk     (0x40UL)          /*!< Pending bit for line 6 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR7_Pos     (7UL)             /*!< PR7 Bit Position (Bit 7) */
#define EXTI_PR_PR7_Msk     (0x80UL)          /*!< Pending bit for line 7 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR8_Pos     (8UL)             /*!< PR8 Bit Position (Bit 8) */
#define EXTI_PR_PR8_Msk     (0x100UL)         /*!< Pending bit for line 8 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR9_Pos     (9UL)             /*!< PR9 Bit Position (Bit 9) */
#define EXTI_PR_PR9_Msk     (0x200UL)         /*!< Pending bit for line 9 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR10_Pos    (10UL)            /*!< PR10 Bit Position (Bit 10)*/
#define EXTI_PR_PR10_Msk    (0x400UL)         /*!< Pending bit for line 10 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR11_Pos    (11UL)            /*!< PR11 Bit Position (Bit 11) */
#define EXTI_PR_PR11_Msk    (0x800UL)         /*!< Pending bit for line 11 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR12_Pos    (12UL)            /*!< PR12 Bit Position (Bit 12) */
#define EXTI_PR_PR12_Msk    (0x1000UL)        /*!< Pending bit for line 12 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR13_Pos    (13UL)            /*!< PR13 Bit Position (Bit 13) */
#define EXTI_PR_PR13_Msk    (0x2000UL)        /*!< Pending bit for line 13 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR14_Pos    (14UL)            /*!< PR14 Bit Position (Bit 14) */
#define EXTI_PR_PR14_Msk    (0x4000UL)        /*!< Pending bit for line 14 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR15_Pos    (15UL)            /*!< PR15 Bit Position (Bit 15) */
#define EXTI_PR_PR15_Msk    (0x8000UL)        /*!< Pending bit for line 15 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR16_Pos    (16UL)            /*!< PR16 Bit Position (Bit 16) */
#define EXTI_PR_PR16_Msk    (0x10000UL)       /*!< Pending bit for line 16 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR17_Pos    (17UL)            /*!< PR17 Bit Position (Bit 17) */
#define EXTI_PR_PR17_Msk    (0x20000UL)       /*!< Pending bit for line 17 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR18_Pos    (18UL)            /*!< PR18 Bit Position (Bit 18) */
#define EXTI_PR_PR18_Msk    (0x40000UL)       /*!< Pending bit for line 18 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR19_Pos    (19UL)            /*!< PR19 Bit Position (Bit 19) */
#define EXTI_PR_PR19_Msk    (0x80000UL)       /*!< Pending bit for line 19 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR20_Pos    (20UL)            /*!< PR20 Bit Position (Bit 20) */
#define EXTI_PR_PR20_Msk    (0x100000UL)      /*!< Pending bit for line 20 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR21_Pos    (21UL)            /*!< PR21 Bit Position (Bit 21) */
#define EXTI_PR_PR21_Msk    (0x200000UL)      /*!< Pending bit for line 21 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR22_Pos    (22UL)            /*!< PR22 Bit Position (Bit 22) */
#define EXTI_PR_PR22_Msk    (0x400000UL)      /*!< Pending bit for line 22 (Bitfield-Mask: 0x01) */
#define EXTI_PR_PR23_Pos    (23UL)            /*!< PR23 Bit Position (Bit 23) */
#define EXTI_PR_PR23_Msk    (0x800000UL)      /*!< Pending bit for line 23 (Bitfield-Mask: 0x01) */

#define EXTI_PR_PR_S    (0UL)           /*!< EXTI_PR Bit Position (Bit 0) */
#define EXTI_PR_PR_M    (0xffffffUL)    /*!< EXTI pending register Bitfield-Mask */

/**
 * @}
 */

/** @defgroup EXTI_IMR2_REGBIT EXTI IMR2 register bits
 * @{
 * @brief  Macro definitions about EXTI IMR2 register bits definition.
 */
#define EXTI_IMR2_IMR32_Pos    (0UL)       /*!< IMR32 Bit Position (Bit 0) */
#define EXTI_IMR2_IMR32_Msk    (0x1UL)     /*!< Interrupt Mask on line 32 (Bitfield-Mask: 0x01) */
#define EXTI_IMR2_IMR33_Pos    (1UL)       /*!< IMR33 Bit Position (Bit 1) */
#define EXTI_IMR2_IMR33_Msk    (0x2UL)     /*!< Interrupt Mask on line 33 (Bitfield-Mask: 0x01) */
#define EXTI_IMR2_IMR34_Pos    (2UL)       /*!< IMR34 Bit Position (Bit 2) */
#define EXTI_IMR2_IMR34_Msk    (0x4UL)     /*!< Interrupt Mask on line 34 (Bitfield-Mask: 0x01) */
#define EXTI_IMR2_IMR35_Pos    (3UL)       /*!< IMR35 Bit Position (Bit 3) */
#define EXTI_IMR2_IMR35_Msk    (0x8UL)     /*!< Interrupt Mask on line 35 (Bitfield-Mask: 0x01) */
#define EXTI_IMR2_IMR36_Pos    (4UL)       /*!< IMR36 Bit Position (Bit 4) */
#define EXTI_IMR2_IMR36_Msk    (0x10UL)    /*!< Interrupt Mask on line 36 (Bitfield-Mask: 0x01) */
#define EXTI_IMR2_IMR37_Pos    (5UL)       /*!< IMR37 Bit Position (Bit 5) */
#define EXTI_IMR2_IMR37_Msk    (0x20UL)    /*!< Interrupt Mask on line 37 (Bitfield-Mask: 0x01) */
#define EXTI_IMR2_IMR38_Pos    (6UL)       /*!< IMR38 Bit Position (Bit 6) */
#define EXTI_IMR2_IMR38_Msk    (0x40UL)    /*!< Interrupt Mask on line 38 (Bitfield-Mask: 0x01) */

#define EXTI_IMR2_IMR_S    (0UL)       /*!< EXTI_IMR2 Bit Position (Bit 0) */
#define EXTI_IMR2_IMR_M    (0x7fUL)    /*!< EXTI interrupt mask register 2 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup EXTI_EMR2_REGBIT EXTI EMR2 register bits
 * @{
 * @brief  Macro definitions about EXTI EMR2 register bits definition.
 */
#define EXTI_EMR2_EMR32_Pos    (0UL)       /*!< EMR32 Bit Position (Bit 0) */
#define EXTI_EMR2_EMR32_Msk    (0x1UL)     /*!< Event Mask on line 32 (Bitfield-Mask: 0x01) */
#define EXTI_EMR2_EMR33_Pos    (1UL)       /*!< EMR33 Bit Position (Bit 1) */
#define EXTI_EMR2_EMR33_Msk    (0x2UL)     /*!< Event Mask on line 33 (Bitfield-Mask: 0x01) */
#define EXTI_EMR2_EMR34_Pos    (2UL)       /*!< EMR34 Bit Position (Bit 2) */
#define EXTI_EMR2_EMR34_Msk    (0x4UL)     /*!< Event Mask on line 34 (Bitfield-Mask: 0x01) */
#define EXTI_EMR2_EMR35_Pos    (3UL)       /*!< EMR35 Bit Position (Bit 3) */
#define EXTI_EMR2_EMR35_Msk    (0x8UL)     /*!< Event Mask on line 35 (Bitfield-Mask: 0x01) */
#define EXTI_EMR2_EMR36_Pos    (4UL)       /*!< EMR36 Bit Position (Bit 4) */
#define EXTI_EMR2_EMR36_Msk    (0x10UL)    /*!< Event Mask on line 36 (Bitfield-Mask: 0x01) */
#define EXTI_EMR2_EMR37_Pos    (5UL)       /*!< EMR37 Bit Position (Bit 5) */
#define EXTI_EMR2_EMR37_Msk    (0x20UL)    /*!< Event Mask on line 37 (Bitfield-Mask: 0x01) */
#define EXTI_EMR2_EMR38_Pos    (6UL)       /*!< EMR38 Bit Position (Bit 6) */
#define EXTI_EMR2_EMR38_Msk    (0x40UL)    /*!< Event Mask on line 38 (Bitfield-Mask: 0x01) */

#define EXTI_EMR2_EMR_S    (0UL)       /*!< EXTI_EMR2 Bit Position (Bit 0) */
#define EXTI_EMR2_EMR_M    (0x7fUL)    /*!< EXTI event mask register 2 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup EXTI_PTSR2_REGBIT EXTI PTSR2 register bits
 * @{
 * @brief  Macro definitions about EXTI PTSR2 register bits definition.
 */
#define EXTI_RTSR2_RTSR32_Pos    (0UL)      /*!< RTSR32 Bit Position (Bit 0) */
#define EXTI_RTSR2_RTSR32_Msk    (0x1UL)    /*!< Rising trigger event configuration bit of line 32 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR2_RTSR33_Pos    (1UL)      /*!< RTSR33 Bit Position (Bit 1) */
#define EXTI_RTSR2_RTSR33_Msk    (0x2UL)    /*!< Rising trigger event configuration bit of line 33 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR2_RTSR34_Pos    (2UL)      /*!< RTSR34 Bit Position (Bit 2) */
#define EXTI_RTSR2_RTSR34_Msk    (0x4UL)    /*!< Rising trigger event configuration bit of line 34 (Bitfield-Mask: 0x01) */
#define EXTI_RTSR2_RTSR35_Pos    (3UL)      /*!< RTSR35 Bit Position (Bit 3) */
#define EXTI_RTSR2_RTSR35_Msk    (0x8UL)    /*!< Rising trigger event configuration bit of line 35 (Bitfield-Mask: 0x01) */

#define EXTI_RTSR2_RTSR_S    (0UL)      /*!< EXTI_PTSR2 Bit Position (Bit 0) */
#define EXTI_RTSR2_RTSR_M    (0xfUL)    /*!< EXTI rising edge trigger selection register 2 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup EXTI_FTSR2_REGBIT EXTI FTSR2 register bits
 * @{
 * @brief  Macro definitions about EXTI FTSR2 register bits definition.
 */
#define EXTI_FTSR2_FTSR32_Pos    (0UL)      /*!< FTSR32 Bit Position (Bit 0) */
#define EXTI_FTSR2_FTSR32_Msk    (0x1UL)    /*!< Falling trigger event configuration bit of line 32 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR2_FTSR33_Pos    (1UL)      /*!< FTSR33 Bit Position (Bit 1) */
#define EXTI_FTSR2_FTSR33_Msk    (0x2UL)    /*!< Falling trigger event configuration bit of line 33 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR2_FTSR34_Pos    (2UL)      /*!< FTSR34 Bit Position (Bit 2) */
#define EXTI_FTSR2_FTSR34_Msk    (0x4UL)    /*!< Falling trigger event configuration bit of line 34 (Bitfield-Mask: 0x01) */
#define EXTI_FTSR2_FTSR35_Pos    (3UL)      /*!< FTSR35 Bit Position (Bit 3) */
#define EXTI_FTSR2_FTSR35_Msk    (0x8UL)    /*!< Falling trigger event configuration bit of line 35 (Bitfield-Mask: 0x01) */

#define EXTI_FTSR2_FTSR_S    (0UL)      /*!< EXTI_FTSR2 Bit Position (Bit 0) */
#define EXTI_FTSR2_FTSR_M    (0xfUL)    /*!< EXTI falling edge trigger selection register 2 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup EXTI_SWIER2_REGBIT EXTI SWIER2 register bits
 * @{
 * @brief  Macro definitions about EXTI SWIER2 register bits definition.
 */
#define EXTI_SWIER2_SWIER32_Pos    (0UL)      /*!< SWIER32 Bit Position (Bit 0) */
#define EXTI_SWIER2_SWIER32_Msk    (0x1UL)    /*!< Software Interrupt on line 32 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER2_SWIER33_Pos    (1UL)      /*!< SWIER33 Bit Position (Bit 1) */
#define EXTI_SWIER2_SWIER33_Msk    (0x2UL)    /*!< Software Interrupt on line 33 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER2_SWIER34_Pos    (2UL)      /*!< SWIER34 Bit Position (Bit 2) */
#define EXTI_SWIER2_SWIER34_Msk    (0x4UL)    /*!< Software Interrupt on line 34 (Bitfield-Mask: 0x01) */
#define EXTI_SWIER2_SWIER35_Pos    (3UL)      /*!< SWIER35 Bit Position (Bit 3) */
#define EXTI_SWIER2_SWIER35_Msk    (0x8UL)    /*!< Software Interrupt on line 35 (Bitfield-Mask: 0x01) */

#define EXTI_SWIER2_SWIER_S    (0UL)      /*!< EXTI_SWIER Bit Position (Bit 0) */
#define EXTI_SWIER2_SWIER_M    (0xfUL)    /*!< EXTI software interrupt event register 2 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup EXTI_PR2_REGBIT EXTI PR2 register bits
 * @{
 * @brief  Macro definitions about EXTI PR2 register bits definition.
 */
#define EXTI_PR2_PR32_Pos    (0UL)      /*!< PR32 Bit Position (Bit 0) */
#define EXTI_PR2_PR32_Msk    (0x1UL)    /*!< Pending bit for line 32 (Bitfield-Mask: 0x01) */
#define EXTI_PR2_PR33_Pos    (1UL)      /*!< PR33 Bit Position (Bit 1) */
#define EXTI_PR2_PR33_Msk    (0x2UL)    /*!< Pending bit for line 33 (Bitfield-Mask: 0x01) */
#define EXTI_PR2_PR34_Pos    (2UL)      /*!< PR34 Bit Position (Bit 2) */
#define EXTI_PR2_PR34_Msk    (0x4UL)    /*!< Pending bit for line 34 (Bitfield-Mask: 0x01) */
#define EXTI_PR2_PR35_Pos    (3UL)      /*!< PR35 Bit Position (Bit 3) */
#define EXTI_PR2_PR35_Msk    (0x8UL)    /*!< Pending bit for line 35 (Bitfield-Mask: 0x01) */

#define EXTI_PR2_PR_S    (0UL)      /*!< EXTI_PR Bit Position (Bit 0) */
#define EXTI_PR2_PR_M    (0xfUL)    /*!< EXTI pending register 2 Bitfield-Mask */

/**
 * @}
 */

/** @defgroup EXTI_PR_REGBIT EXTI PR register bits
 * @{
 * @brief  Macro definitions about EXTI PR register bits definition.
 */
typedef enum {
    EXTI_CONFIG_GPIO_LINE0     = 0x00000001,    /*!< EXTI config GPIO line 0 */
    EXTI_CONFIG_GPIO_LINE1     = 0x00000002,    /*!< EXTI config GPIO line 1 */
    EXTI_CONFIG_GPIO_LINE2     = 0x00000004,    /*!< EXTI config GPIO line 2 */
    EXTI_CONFIG_GPIO_LINE3     = 0x00000008,    /*!< EXTI config GPIO line 3 */
    EXTI_CONFIG_GPIO_LINE4     = 0x00000010,    /*!< EXTI config GPIO line 4 */
    EXTI_CONFIG_GPIO_LINE5     = 0x00000020,    /*!< EXTI config GPIO line 5 */
    EXTI_CONFIG_GPIO_LINE6     = 0x00000040,    /*!< EXTI config GPIO line 6 */
    EXTI_CONFIG_GPIO_LINE7     = 0x00000080,    /*!< EXTI config GPIO line 7 */
    EXTI_CONFIG_GPIO_LINE8     = 0x00000100,    /*!< EXTI config GPIO line 8 */
    EXTI_CONFIG_GPIO_LINE9     = 0x00000200,    /*!< EXTI config GPIO line 9 */
    EXTI_CONFIG_GPIO_LINE10    = 0x00000400,    /*!< EXTI config GPIO line 10 */
    EXTI_CONFIG_GPIO_LINE11    = 0x00000800,    /*!< EXTI config GPIO line 11 */
    EXTI_CONFIG_GPIO_LINE12    = 0x00001000,    /*!< EXTI config GPIO line 12 */
    EXTI_CONFIG_GPIO_LINE13    = 0x00002000,    /*!< EXTI config GPIO line 13 */
    EXTI_CONFIG_GPIO_LINE14    = 0x00004000,    /*!< EXTI config GPIO line 14 */
    EXTI_CONFIG_GPIO_LINE15    = 0x00008000,    /*!< EXTI config GPIO line 15 */
    EXTI_CONFIG_CMPSS1_LINE16  = 0x00010000,    /*!< EXTI config CMPSS1 line 16 */
    EXTI_CONFIG_CMPSS2_LINE17  = 0x00020000,    /*!< EXTI config CMPSS2 line 17 */
    EXTI_CONFIG_CMPSS3_LINE18  = 0x00040000,    /*!< EXTI config CMPSS3 line 18 */
    EXTI_CONFIG_CMPSS4_LINE19  = 0x00080000,    /*!< EXTI config CMPSS4 line 19 */
    EXTI_CONFIG_CMPSS5_LINE20  = 0x00100000,    /*!< EXTI config CMPSS5 line 20 */
    EXTI_CONFIG_CMPSS6_LINE21  = 0x00200000,    /*!< EXTI config CMPSS6 line 21 */
    EXTI_CONFIG_CMPSS7_LINE22  = 0x00400000,    /*!< EXTI config CMPSS7 line 22 */
    EXTI_CONFIG_CMPSS8_LINE23  = 0x00800000,    /*!< EXTI config CMPSS7 line 23 */
    EXTI_DIRECT_AWK_LINE24     = 0x01000000,    /*!< EXTI direct AWK line 24 */
    EXTI_DIRECT_LPTIMER_LINE25 = 0x02000000,    /*!< EXTI direct LPTIMER line 25 */
    EXTI_DIRECT_LVD_LINE26     = 0x04000000,    /*!< EXTI direct LVD line 26 */
    EXTI_DIRECT_IWDG1_LINE27   = 0x08000000,    /*!< EXTI direct IWDG1 line 27 */
    EXTI_DIRECT_IWDG2_LINE28   = 0x10000000,    /*!< EXTI direct IWDG2 line 28 */
    EXTI_DIRECT_CAN1_LINE29    = 0x20000000,    /*!< EXTI direct CAN1 line 29 */
    EXTI_DIRECT_CANFD1_LINE30  = 0x40000000,    /*!< EXTI direct CANFD1 line 30 */
    EXTI_DIRECT_I2C1_LINE31    = 0x80000000     /*!< EXTI direct I2C1 line 31 */
} EXTI_InputMapIdx;

/**
 * @}
 */

/** @defgroup EXTI_PR2_REGBIT EXTI PR2 register bits
 * @{
 * @brief  Macro definitions about EXTI PR2 register bits definition.
 */
typedef enum {
    EXTI_CONFIG_CMPSS9_LINE32       = 0x00000001,    /*!< EXTI config CMPSS9 line 32 */
    EXTI_CONFIG_CMPSS10_LINE33      = 0x00000002,    /*!< EXTI config CMPSS10 line 33 */
    EXTI_CONFIG_CMPSS11_LINE34      = 0x00000004,    /*!< EXTI config CMPSS11 line 34 */
    EXTI_CONFIG_CPUx_TXEV_LINE35    = 0x00000008,    /*!< EXTI config CPU1/2 TXEV line 35 */
    EXTI_DIRECT_CANFD2_LINE36       = 0x00000010,    /*!< EXTI direct CANFD2 line 36 */
    EXTI_CONFIG_CPUx_MU_LINE37      = 0x00000020,    /*!< EXTI direct CPU1/2 MU line 37 */
    EXTI_DIRECT_CLKFAIL_WKUP_LINE38 = 0x00000040     /*!< EXTI direct CLKFAIL_WKUP line 38 */
} EXTI_InputMap2Idx;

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
 * \brief  Sets the EXTI Interrupt Mask Register.
 * \note   This function sets the interrupt mask register of the EXTI
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \param  mask  a value of the interrupt mask register configuration.
 */
static inline void EXTI_setIntrMaskReg (EXTI_TypeDef *exti, uint32_t mask)
{
    SET_BIT(exti->IMR.WORDVAL, mask);
}

/**
 * \brief  Clears the EXTI Interrupt Mask Register.
 * \note   This function clears the interrupt mask register of the EXTI
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \param  mask  a value of the interrupt mask register configuration.
 */
static inline void EXTI_clearIntrMaskReg (EXTI_TypeDef *exti, uint32_t mask)
{
    CLEAR_BIT(exti->IMR.WORDVAL, mask);
}

/**
 * \brief  Gets the EXTI Interrupt Mask Register.
 * \note   This function returns the value for the EXTI interrupt mask register.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \return Returns the value of the interrupt mask register.
 */
static inline uint32_t EXTI_getIntrMskReg (EXTI_TypeDef *exti)
{
    return (uint32_t)(exti->IMR.WORDVAL);
}

/**
 * \brief  Sets the EXTI Event Mask Register.
 * \note   This function sets the event mask register of the EXTI
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \param  mask  a value of the event mask register configuration.
 */
static inline void EXTI_setEvtMaskReg (EXTI_TypeDef *exti, uint32_t mask)
{
    SET_BIT(exti->EMR.WORDVAL, mask);
}

/**
 * \brief  Clears the EXTI Event Mask Register.
 * \note   This function clears the event mask register of the EXTI
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \param  mask  a value of the event mask register configuration.
 */
static inline void EXTI_clearEvtMaskReg (EXTI_TypeDef *exti, uint32_t mask)
{
    CLEAR_BIT(exti->EMR.WORDVAL, mask);
}

/**
 * \brief  Gets the EXTI Event Mask Register.
 * \note   This function returns the value for the EXTI event mask register.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \return Returns the value of the event mask register.
 */
static inline uint32_t EXTI_getEvtMaskReg (EXTI_TypeDef *exti)
{
    return (uint32_t)(exti->EMR.WORDVAL);
}

/**
 * \brief  Sets the EXTI Event Rising Edge Trigger Selection Register.
 * \note   This function sets the rising edge trigger selection register of the EXTI.
 *
 * \param  exti    exti pointer to a EXTI_TypeDef structure
 *                   - EXTI: EXTI base address index
 * \param  select  a value of the rising edge trigger selection register configuration.
 */
static inline void EXTI_setRiseEdgeTrigSelReg (EXTI_TypeDef *exti, uint32_t select)
{
    MODIFY_REG(exti->RTSR.WORDVAL, EXTI_RTSR_RTSR_M, (select & EXTI_RTSR_RTSR_M));
}

/**
 * \brief  Gets the EXTI Event Rising Edge Trigger Selection Register.
 * \note   This function returns the value for the EXTI rising edge trigger selection register.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \return Returns the value of the rising edge trigger selection register.
 */
static inline uint32_t EXTI_getRiseEdgeTrigSelReg (EXTI_TypeDef *exti)
{
    return (uint32_t)(exti->RTSR.WORDVAL);
}

/**
 * \brief  Sets the EXTI Event Falling Edge Trigger Selection Register.
 * \note   This function sets the falling edge trigger selection register of the EXTI.
 *
 * \param  exti    exti pointer to a EXTI_TypeDef structure
 *                   - EXTI: EXTI base address index
 * \param  select  a value of the falling edge trigger selection register configuration.
 */
static inline void EXTI_setFallEdgeTrigSelReg (EXTI_TypeDef *exti, uint32_t select)
{
    MODIFY_REG(exti->FTSR.WORDVAL, EXTI_RTSR_RTSR_M, (select & EXTI_RTSR_RTSR_M));
}

/**
 * \brief  Gets the EXTI Event Falling Edge Trigger Selection Register.
 * \note   This function returns the value for the EXTI falling edge trigger selection register.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \return Returns the value of the falling edge trigger selection register.
 */
static inline uint32_t EXTI_getFallEdgeTrigSelReg (EXTI_TypeDef *exti)
{
    return (uint32_t)(exti->FTSR.WORDVAL);
}

/**
 * \brief  Sets the EXTI Event Software Interrupt Event Register.
 * \note   This function sets the software interrupt event register of the EXTI.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \param  set   a value of the software interrupt event register configuration.
 */
static inline void EXTI_setSoftIntrEvtReg (EXTI_TypeDef *exti, uint32_t set)
{
    MODIFY_REG(exti->SWIER.WORDVAL, EXTI_SWIER_SWIER_M, (set & EXTI_SWIER_SWIER_M));
}

/**
 * \brief  Gets the EXTI Pending Register.
 * \note   This function returns the value for the EXTI pending register.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \return Returns the value of the pending register.
 */
static inline uint32_t EXTI_getPendReg (EXTI_TypeDef *exti)
{
    return (uint32_t)(exti->PR.WORDVAL);
}

/**
 * \brief  Clears the EXTI Event Pending Register.
 * \note   This function clears the pending register of the EXTI.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \param  clr   a value used to clear the pending register.
 */
static inline void EXTI_clearPendReg (EXTI_TypeDef *exti, uint32_t clr)
{
    SET_BIT(exti->PR.WORDVAL, clr);
}

/**
 * \brief  Sets the EXTI Interrupt Mask Register 2.
 * \note   This function sets the interrupt mask register 2 of the EXTI
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \param  mask  a value of the interrupt mask register 2 configuration.
 */
static inline void EXTI_setIntrMaskReg2 (EXTI_TypeDef *exti, uint8_t mask)
{
    SET_BIT(exti->IMR2.WORDVAL, ((uint32_t)mask & EXTI_IMR2_IMR_M));
}

/**
 * \brief  Clears the EXTI Interrupt Mask Register 2.
 * \note   This function clears the interrupt mask register 2 of the EXTI
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \param  mask  a value of the interrupt mask register 2 configuration.
 */
static inline void EXTI_clearIntrMaskReg2 (EXTI_TypeDef *exti, uint8_t mask)
{
    CLEAR_BIT(exti->IMR2.WORDVAL, ((uint32_t)mask & EXTI_IMR2_IMR_M));
}

/**
 * \brief  Gets the EXTI Interrupt Mask Register 2.
 * \note   This function returns the value for the EXTI interrupt mask register 2.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \return Returns the value of the interrupt mask register 2.
 */
static inline uint8_t EXTI_getIntrMskReg2 (EXTI_TypeDef *exti)
{
    return (uint8_t)(exti->IMR2.WORDVAL);
}

/**
 * \brief  Sets the EXTI Event Mask Register 2.
 * \note   This function sets the event mask register 2 of the EXTI
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \param  mask  a value of the event mask register 2 configuration.
 */
static inline void EXTI_setEvtMaskReg2 (EXTI_TypeDef *exti, uint16_t mask)
{
    SET_BIT(exti->EMR2.WORDVAL, ((uint32_t)mask & EXTI_EMR2_EMR_M));
}

/**
 * \brief  Clears the EXTI Event Mask Register 2.
 * \note   This function clears the event mask register 2 of the EXTI
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \param  mask  a value of the event mask register 2 configuration.
 */
static inline void EXTI_clearEvtMaskReg2 (EXTI_TypeDef *exti, uint16_t mask)
{
    CLEAR_BIT(exti->EMR2.WORDVAL, ((uint32_t)mask & EXTI_EMR2_EMR_M));
}

/**
 * \brief  Gets the EXTI Event Mask Register 2.
 * \note   This function returns the value for the EXTI event mask register 2.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \return Returns the value of the event mask register 2.
 */
static inline uint16_t EXTI_getEvtMaskReg2 (EXTI_TypeDef *exti)
{
    return (uint16_t)(exti->EMR2.WORDVAL);
}

/**
 * \brief  Sets the EXTI Event Rising Edge Trigger Selection Register 2.
 * \note   This function sets the rising edge trigger selection register 2 of the EXTI.
 *
 * \param  exti    exti pointer to a EXTI_TypeDef structure
 *                   - EXTI: EXTI base address index
 * \param  select  a value of the rising edge trigger selection register 2 configuration.
 */
static inline void EXTI_setRiseEdgeTrigSelReg2 (EXTI_TypeDef *exti, uint8_t select)
{
    MODIFY_REG(exti->RTSR2.WORDVAL, EXTI_RTSR2_RTSR_M, ((uint32_t)select & EXTI_RTSR2_RTSR_M));
}

/**
 * \brief  Gets the EXTI Event Rising Edge Trigger Selection Register 2.
 * \note   This function returns the value for the EXTI rising edge trigger selection register 2.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \return Returns the value of the rising edge trigger selection register 2.
 */
static inline uint8_t EXTI_getRiseEdgeTrigSelReg2 (EXTI_TypeDef *exti)
{
    return (uint8_t)(exti->RTSR2.WORDVAL);
}

/**
 * \brief  Sets the EXTI Event Falling Edge Trigger Selection Register 2.
 * \note   This function sets the falling edge trigger selection register 2 of the EXTI.
 *
 * \param  exti    exti pointer to a EXTI_TypeDef structure
 *                   - EXTI: EXTI base address index
 * \param  select  a value of the falling edge trigger selection register 2 configuration.
 */
static inline void EXTI_setFallEdgeTrigSelReg2 (EXTI_TypeDef *exti, uint8_t select)
{
    MODIFY_REG(exti->FTSR2.WORDVAL, EXTI_FTSR2_FTSR_M, ((uint32_t)select & EXTI_FTSR2_FTSR_M));
}

/**
 * \brief  Gets the EXTI Event Falling Edge Trigger Selection Register 2.
 * \note   This function returns the value for the EXTI falling edge trigger selection register 2.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \return Returns the value of the falling edge trigger selection register 2.
 */
static inline uint8_t EXTI_getFallEdgeTrigSelReg2 (EXTI_TypeDef *exti)
{
    return (uint8_t)(exti->FTSR2.WORDVAL);
}

/**
 * \brief  Sets the EXTI Event Software Interrupt Event Register 2.
 * \note   This function sets the software interrupt event register 2 of the EXTI.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \param  set   a value of the software interrupt event register 2 configuration.
 */
static inline void EXTI_setSoftIntrEvtReg2 (EXTI_TypeDef *exti, uint8_t set)
{
    MODIFY_REG(exti->SWIER2.WORDVAL, EXTI_SWIER2_SWIER_M, ((uint32_t)set & EXTI_SWIER2_SWIER_M));
}

/**
 * \brief  Gets the EXTI Pending Register 2.
 * \note   This function returns the value for the EXTI pending register 2.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \return Returns the value of the pending register 2.
 */
static inline uint8_t EXTI_getPendReg2 (EXTI_TypeDef *exti)
{
    return (uint8_t)(exti->PR2.WORDVAL);
}

/**
 * \brief  Clears the EXTI Event Pending Register 2.
 * \note   This function clears the pending register 2 of the EXTI.
 *
 * \param  exti  exti pointer to a EXTI_TypeDef structure
 *                 - EXTI: EXTI base address index
 * \param  clr   a value used to clear the pending register 2.
 */
static inline void EXTI_clearPendReg2 (EXTI_TypeDef *exti, uint8_t clr)
{
    SET_BIT(exti->PR2.WORDVAL, (uint32_t)clr);
}


#ifdef __cplusplus
}
#endif


#endif /* __EXTI_H__ */
