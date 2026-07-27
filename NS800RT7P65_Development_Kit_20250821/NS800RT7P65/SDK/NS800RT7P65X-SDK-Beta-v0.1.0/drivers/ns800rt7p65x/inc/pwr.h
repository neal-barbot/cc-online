/**
  * @file       pwr.h
  * @author     Alex-J
  * @version    v1.0.0
  * @date       2025/05/09
  * @brief      Header file for NS800RTxxx PWR module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|Alex-J|2025/05/09|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __PWR_H__
#define __PWR_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>


/*******************************************************************************
 * Definitions
 ******************************************************************************/

/** @defgroup PWR_EXPORTED_TYPES PWR Exported Types
  * @{
  * @brief  Macro definitions are used with all files publicly about 'PWR' module.
  */

/** @defgroup PWR_CR1_REGBIT PWR CR1 register bits
  * @{
  * @brief  Macro definitions about PWR_CR1 register bits definition.
  */
#define PWR_CR1_SYSLPEN_S     (0UL)         /*!< SYSLPEN Bit Position (Bit 0) */
#define PWR_CR1_SYSLPEN_M     (0x1UL)       /*!< SYSLPEN (Bitfield-Mask: 0x01) */
#define PWR_CR1_MRLVOS_S      (4UL)         /*!< MRLVOS Bit Position (Bit 4) */
#define PWR_CR1_MRLVOS_M      (0x10UL)      /*!< Main Regulator of LDO Voltage Selection Bitfield-Mask */
#define PWR_CR1_ACTVOS_S      (5UL)         /*!< ACTVOS Bit Position (Bit 5)  */
#define PWR_CR1_ACTVOS_M      (0x20UL)      /*!< ACTVOS (Bitfield-Mask: 0x01) */
#define PWR_CR1_FDPDE_S       (7UL)         /*!< FDPDE Bit Position (Bit 7) */
#define PWR_CR1_FDPDE_M       (0x80UL)      /*!< Flash don't power down mode enable Bitfield-Mask */
#define PWR_CR1_VDDRDYIE_S    (12UL)        /*!< VDDRDYIE Bit Position (Bit 12) */
#define PWR_CR1_VDDRDYIE_M    (0x1000UL)    /*!< VDD ready interrupt enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_CR2_REGBIT PWR CR2 register bits
  * @{
  * @brief  Macro definitions about PWR_CR2 register bits definition.
  */
#define PWR_CR2_LVDDNFE_S    (0UL)         /*!< LVDDNFE Bit Position (Bit 0) */
#define PWR_CR2_LVDDNFE_M    (0x1UL)       /*!< LVD Digital Noise Filter Enable Bit Mask */
#define PWR_CR2_LVDDNFS_S    (1UL)         /*!< LVDDNFS Bit Position (Bit 1) */
#define PWR_CR2_LVDDNFS_M    (0x6UL)       /*!< LVD Digital Noise Filter Sampling Clock Selection Bitfield-Mask */
#define PWR_CR2_LVDIRQS_S    (3UL)         /*!< LVDIRQS Bit Position (Bit 3) */
#define PWR_CR2_LVDIRQS_M    (0x8UL)       /*!< LVD Interrupt Request Selection Bitfield-Mask */
#define PWR_CR2_LVDEN_S      (4UL)         /*!< LVDEN Bit Position (Bit 4) */
#define PWR_CR2_LVDEN_M      (0x10UL)      /*!< LVD Voltage Detection Enable Bitfield-Mask */
#define PWR_CR2_LVDLS_S      (5UL)         /*!< LVDLS Bit Position (Bit 5) */
#define PWR_CR2_LVDLS_M      (0xe0UL)      /*!< LVD Detection Voltage Level Selection Bitfield-Mask */
#define PWR_CR2_LVDEGS_S     (8UL)         /*!< LVDEGS Bit Position (Bit 8) */
#define PWR_CR2_LVDEGS_M     (0x300UL)     /*!< LVD Edge Selection Bitfield-Mask */
#define PWR_CR2_LVDIRS_S     (10UL)        /*!< LVDIRS Bit Position (Bit 10) */
#define PWR_CR2_LVDIRS_M     (0x400UL)     /*!< LVD Interrupt and Reset Selection Bitfield-Mask */
#define PWR_CR2_LVDIRE_S     (11UL)        /*!< LVDIRE Bit Position (Bit 11) */
#define PWR_CR2_LVDIRE_M     (0x800UL)     /*!< LVD Interrupt and Reset Function Enable Bitfield-Mask */
#define PWR_CR2_BKREN_S      (13UL)        /*!< BKREN Bit Position (Bit 13) */
#define PWR_CR2_BKREN_M      (0x2000UL)    /*!< Backup LDO Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_CR3_REGBIT PWR CR3 register bits
  * @{
  * @brief  Macro definitions about PWR_CR3 register bits definition.
  */
#define PWR_CR3_WKUPE1_S      (0UL)         /*!< WKUPE1 Bit Position (Bit 0) */
#define PWR_CR3_WKUPE1_M      (0x1UL)       /*!< WKUP1 Wakeup Pin Enable Control Bit Mask */
#define PWR_CR3_WKUPE2_S      (1UL)         /*!< WKUPE2 Bit Position (Bit 1) */
#define PWR_CR3_WKUPE2_M      (0x2UL)       /*!< WKUP2 Wakeup Pin Enable Control Bit Mask */
#define PWR_CR3_WKUPE3_S      (2UL)         /*!< WKUPE3 Bit Position (Bit 2) */
#define PWR_CR3_WKUPE3_M      (0x4UL)       /*!< WKUP3 Wakeup Pin Enable Control Bit Mask */
#define PWR_CR3_WKUPE4_S      (3UL)         /*!< WKUPE4 Bit Position (Bit 3) */
#define PWR_CR3_WKUPE4_M      (0x8UL)       /*!< WKUP4 Wakeup Pin Enable Control Bit Mask */
#define PWR_CR3_LVDWKE_S      (8UL)         /*!< LVDWKE Bit Position (Bit 8) */
#define PWR_CR3_LVDWKE_M      (0x100UL)     /*!< LVD Wakeup Enable Bit Mask */
#define PWR_CR3_IWDG2WKE_S    (9UL)         /*!< IWDG2WKE Bit Position (Bit 9) */
#define PWR_CR3_IWDG2WKE_M    (0x200UL)     /*!< IWDG2 Wakeup Enable Bit Mask */
#define PWR_CR3_AWKWKE_S      (10UL)        /*!< AWKWKE Bit Position (Bit 10) */
#define PWR_CR3_AWKWKE_M      (0x400UL)     /*!< AWK Wakeup Enabl Bit Mask */
#define PWR_CR3_APC_S         (12UL)        /*!< APC Bit Position (Bit 12) */
#define PWR_CR3_APC_M         (0x1000UL)    /*!< All Pull Path Configuration Bit Mask */
#define PWR_CR3_AWKRST_S      (13UL)        /*!< AWKRST Bit Position (Bit 13) */
#define PWR_CR3_AWKRST_M      (0x2000UL)    /*!< AWK Software Reset Bit Mask */

/**
  * @}
  */

/** @defgroup PWR_CR4_REGBIT PWR CR4 register bits
  * @{
  * @brief  Macro definitions about PWR_CR4 register bits definition.
  */
#define PWR_CR4_WKP1_S       (0UL)         /*!< WKP1 Bit Position (Bit 0) */
#define PWR_CR4_WKP1_M       (0x1UL)       /*!< WKUP1 Wakeup Pin Polarity Bit Mask*/
#define PWR_CR4_WKP2_S       (1UL)         /*!< WKP2 Bit Position (Bit 1) */
#define PWR_CR4_WKP2_M       (0x2UL)       /*!< WKUP2 Wakeup Pin Polarity Bit Mask */
#define PWR_CR4_WKP3_S       (2UL)         /*!< WKP3 Bit Position (Bit 2) */
#define PWR_CR4_WKP3_M       (0x4UL)       /*!< WKUP3 Wakeup Pin Polarity Bit Mask */
#define PWR_CR4_WKP4_S       (3UL)         /*!< WKP4 Bit Position (Bit 3) */
#define PWR_CR4_WKP4_M       (0x8UL)       /*!< WKUP4 Wakeup Pin Polarity Bit Mask */
#define PWR_CR4_SDBYMXE_S    (15UL)        /*!< SDBYMXE Bit Position (Bit 15) */
#define PWR_CR4_SDBYMXE_M    (0x8000UL)    /*!< Standby Wakeup Reset Pull-Low XRSn Enable Bit Mask */

/**
  * @}
  */

/** @defgroup PWR_SR1_REGBIT PWR SR1 register bits
  * @{
  * @brief  Macro definitions about PWR_SR1 register bits definition.
  */
#define PWR_SR1_WKUPF1_S      (0UL)         /*!< WKUPF1 Bit Position (Bit 0) */
#define PWR_SR1_WKUPF1_M      (0x1UL)       /*!< WKUP1 Wakeup Flag Bit Mask */
#define PWR_SR1_WKUPF2_S      (1UL)         /*!< WKUPF2 Bit Position (Bit 1) */
#define PWR_SR1_WKUPF2_M      (0x2UL)       /*!< WKUP2 Wakeup Flag Bit Mask */
#define PWR_SR1_WKUPF3_S      (2UL)         /*!< WKUPF3 Bit Position (Bit 2) */
#define PWR_SR1_WKUPF3_M      (0x4UL)       /*!< WKUP3 Wakeup Flag Bit Mask */
#define PWR_SR1_WKUPF4_S      (3UL)         /*!< WKUPF4 Bit Position (Bit 3) */
#define PWR_SR1_WKUPF4_M      (0x8UL)       /*!< WKUP4 Wakeup Flag Bit Mask */
#define PWR_SR1_LVDWKF_S      (8UL)         /*!< LVDWKF Bit Position (Bit 8) */
#define PWR_SR1_LVDWKF_M      (0x100UL)     /*!< LVD Wakeup Flag Bit Mask */
#define PWR_SR1_IWDG2WKF_S    (9UL)         /*!< IWDG2WKF Bit Position (Bit 9) */
#define PWR_SR1_IWDG2WKF_M    (0x200UL)     /*!< IWDG2 Wakeup Flag Bit Mask */
#define PWR_SR1_AWKWKF_S      (10UL)        /*!< AWKWKF Bit Position (Bit 10) */
#define PWR_SR1_AWKWKF_M      (0x400UL)     /*!< AWK Wakeup Flag Bit Mask */
#define PWR_SR1_VDDRDYIF_S    (12UL)        /*!< VDDRDYIF Bit Position (Bit 12) */
#define PWR_SR1_VDDRDYIF_M    (0x1000UL)    /*!< VDDRDYIF (Bitfield-Mask: 0x01) */
#define PWR_SR1_LVDIF_S       (13UL)        /*!< LVDIF Bit Position (Bit 13) */
#define PWR_SR1_LVDIF_M       (0x2000UL)    /*!< LVD Interrupt Flag Bit Mask */
#define PWR_SR1_WKUPF_S       (14UL)        /*!< WKUPF Bit Position (Bit 14) */
#define PWR_SR1_WKUPF_M       (0x4000UL)    /*!< Combination of all wakeup flags Bit Mask */
#define PWR_SR1_SDBYF_S       (15UL)        /*!< SDBYF Bit Position (Bit 15) */
#define PWR_SR1_SDBYF_M       (0x8000UL)    /*!< Standby Flag Bit Mask */

/**
  * @}
  */

/** @defgroup PWR_SR2_REGBIT PWR SR2 register bits
  * @{
  * @brief  Macro definitions about PWR_SR2 register bits definition.
  */
#define PWR_SR2_VDDREADY_S    (1UL)         /*!< VDDREADY Bit Position (Bit 1) */
#define PWR_SR2_VDDREADY_M    (0x2UL)       /*!< VDD Voltage Stability Flag Bit Mask */
#define PWR_SR2_LVDO_S        (4UL)         /*!< LVDO Bit Position (Bit 4) */
#define PWR_SR2_LVDO_M        (0x10UL)      /*!< LVD Output Value Bit Mask */
#define PWR_SR2_BKLDORDY_S    (8UL)         /*!< BKLDORDY Bit Position (Bit 8) */
#define PWR_SR2_BKLDORDY_M    (0x100UL)     /*!< BKLDO Stability Flag Bit Mask */
#define PWR_SR2_OVTPFLAG_S    (15UL)        /*!< OVTPFLAG Bit Position (Bit 15) */
#define PWR_SR2_OVTPFLAG_M    (0x8000UL)    /*!< Over-Temperature Protection Flag Bit Mask */

/**
  * @}
  */

/** @defgroup PWR_SCR_REGBIT PWR SCR register bits
  * @{
  * @brief  Macro definitions about PWR_SCR register bits definition.
  */
#define PWR_SCR_CWKUPF1_S      (0UL)         /*!< CWKUPF1 Bit Position (Bit 0) */
#define PWR_SCR_CWKUPF1_M      (0x1UL)       /*!< WKUP1 Pin Wakeup Flag Clear Control Bit Mask */
#define PWR_SCR_CWKUPF2_S      (1UL)         /*!< CWKUPF2 Bit Position (Bit 1) */
#define PWR_SCR_CWKUPF2_M      (0x2UL)       /*!< WKUP2 Pin Wakeup Flag Clear Control Bit Mask */
#define PWR_SCR_CWKUPF3_S      (2UL)         /*!< CWKUPF3 Bit Position (Bit 2) */
#define PWR_SCR_CWKUPF3_M      (0x4UL)       /*!< WKUP3 Pin Wakeup Flag Clear Control Bit Mask */
#define PWR_SCR_CWKUPF4_S      (3UL)         /*!< CWKUPF4 Bit Position (Bit 3) */
#define PWR_SCR_CWKUPF4_M      (0x8UL)       /*!< WKUP4 Pin Wakeup Flag Clear Control Bit Mask */
#define PWR_SCR_CLVDWKF_S      (8UL)         /*!< CLVDWKF Bit Position (Bit 8) */
#define PWR_SCR_CLVDWKF_M      (0x100UL)     /*!< LVD Wakeup Flag Clear Bit Mask */
#define PWR_SCR_CIWDGWKF_S     (9UL)         /*!< CIWDGWKF Bit Position (Bit 9) */
#define PWR_SCR_CIWDGWKF_M     (0x200UL)     /*!< IWDG2 Wakeup Flag Clear Bit Mask */
#define PWR_SCR_CAWKWKF_S      (10UL)        /*!< CAWKWKF Bit Position (Bit 10) */
#define PWR_SCR_CAWKWKF_M      (0x400UL)     /*!< AWK Wakeup Flag Clear Bit Mask */
#define PWR_SCR_CVDDRDYIF_S    (12UL)        /*!< CVDDRDYIF Bit Position (Bit 12) */
#define PWR_SCR_CVDDRDYIF_M    (0x1000UL)    /*!< CVDDRDYIF (Bitfield-Mask: 0x01) */
#define PWR_SCR_CLVDF_S        (13UL)        /*!< CLVDF Bit Position (Bit 13) */
#define PWR_SCR_CLVDF_M        (0x2000UL)    /*!< LVD Detection Flag Clear Bit Mask */
#define PWR_SCR_CSDYF_S        (15UL)        /*!< CSDYF Bit Position (Bit 15) */
#define PWR_SCR_CSDYF_M        (0x8000UL)    /*!< Standby Flag Clear Control Bit Mask */

/**
  * @}
  */

/** @defgroup PWR_PAPECR1_REGBIT PWR PAPECR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PAPECR1 register bits definition.
  */
#define PWR_PAPECR1_PE_S    (0UL)         /*!< PE Bit Position (Bit 0) */
#define PWR_PAPECR1_PE_M    (0xffffUL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PAPECR2_REGBIT PWR PAPECR2 register bits
  * @{
  * @brief  Macro definitions about PWR_PAPECR2 register bits definition.
  */
#define PWR_PAPECR2_PE_S    (0UL)         /*!< PE Bit Position (Bit 0) */
#define PWR_PAPECR2_PE_M    (0xffffUL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PAPSCR1_REGBIT PWR PAPSCR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PAPSCR1 register bits definition.
  */
#define PWR_PAPSCR1_PS_S    (0UL)         /*!< PS Bit Position (Bit 0) */
#define PWR_PAPSCR1_PS_M    (0xffffUL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PAPSCR2_REGBIT PWR PAPSCR2 register bits
  * @{
  * @brief  Macro definitions about PWR_PAPSCR2 register bits definition.
  */
#define PWR_PAPSCR2_PS_S    (0UL)         /*!< PS Bit Position (Bit 0) */
#define PWR_PAPSCR2_PS_M    (0xffffUL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PBPECR1_REGBIT PWR PBPECR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PBPECR1 register bits definition.
  */
#define PWR_PBPECR1_PE_S    (0UL)         /*!< PE Bit Position (Bit 0) */
#define PWR_PBPECR1_PE_M    (0xffffUL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PBPECR2_REGBIT PWR PBPECR2 register bits
  * @{
  * @brief  Macro definitions about PWR_PBPECR2 register bits definition.
  */
#define PWR_PBPECR2_PE_S    (0UL)         /*!< PE Bit Position (Bit 0) */
#define PWR_PBPECR2_PE_M    (0xffffUL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PBPSCR1_REGBIT PWR PBPSCR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PBPSCR1 register bits definition.
  */
#define PWR_PBPSCR1_PS_S    (0UL)         /*!< PS Bit Position (Bit 0) */
#define PWR_PBPSCR1_PS_M    (0xffffUL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PBPSCR2_REGBIT PWR PBPSCR2 register bits
  * @{
  * @brief  Macro definitions about PWR_PBPSCR2 register bits definition.
  */
#define PWR_PBPSCR2_PS_S    (0UL)         /*!< PS Bit Position (Bit 0) */
#define PWR_PBPSCR2_PS_M    (0xffffUL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PCPECR1_REGBIT PWR PCPECR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PCPECR1 register bits definition.
  */
#define PWR_PCPECR1_PE_S    (0UL)         /*!< PE Bit Position (Bit 0) */
#define PWR_PCPECR1_PE_M    (0xffffUL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PCPECR2_REGBIT PWR PCPECR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PCPECR2 register bits definition.
  */
#define PWR_PCPECR2_PE_S    (0UL)         /*!< PE Bit Position (Bit 0) */
#define PWR_PCPECR2_PE_M    (0xffffUL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PCPSCR1_REGBIT PWR PCPSCR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PCPSCR1 register bits definition.
  */
#define PWR_PCPSCR1_PS_S    (0UL)         /*!< PS Bit Position (Bit 0) */
#define PWR_PCPSCR1_PS_M    (0xffffUL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PCPSCR2_REGBIT PWR PCPSCR2 register bits
  * @{
  * @brief  Macro definitions about PWR_PCPSCR2 register bits definition.
  */
#define PWR_PCPSCR2_PS_S    (0UL)         /*!< PS Bit Position (Bit 0) */
#define PWR_PCPSCR2_PS_M    (0xffffUL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PDPECR1_REGBIT PWR PDPECR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PDPECR1 register bits definition.
  */
#define PWR_PDPECR1_PE_S    (0UL)        /*!< PE Bit Position (Bit 0) */
#define PWR_PDPECR1_PE_M    (0x7f8UL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PDPSCR1_REGBIT PWR PDPSCR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PDPSCR1 register bits definition.
  */
#define PWR_PDPSCR1_PS_S    (0UL)        /*!< PS Bit Position (Bit 0) */
#define PWR_PDPSCR1_PS_M    (0x7f8UL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PEPECR1_REGBIT PWR PEPECR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PEPECR1 register bits definition.
  */
#define PWR_PEPECR1_PE_S    (0UL)       /*!< PE Bit Position (Bit 0) */
#define PWR_PEPECR1_PE_M    (0x20UL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PEPSCR1_REGBIT PWR PEPSCR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PEPSCR1 register bits definition.
  */
#define PWR_PEPSCR1_PS_S    (0UL)       /*!< PS Bit Position (Bit 0) */
#define PWR_PEPSCR1_PS_M    (0x20UL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PFPECR1_REGBIT PWR PFPECR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PFPECR1 register bits definition.
  */
#define PWR_PFPECR1_PE_S    (0UL)         /*!< PE Bit Position (Bit 0) */
#define PWR_PFPECR1_PE_M    (0xf000UL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PFPECR2_REGBIT PWR PFPECR2 register bits
  * @{
  * @brief  Macro definitions about PWR_PFPECR2 register bits definition.
  */
#define PWR_PFPECR2_PE_S    (0UL)        /*!< PE Bit Position (Bit 0) */
#define PWR_PFPECR2_PE_M    (0x1ffUL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PFPSCR1_REGBIT PWR PFPSCR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PFPSCR1 register bits definition.
  */
#define PWR_PFPSCR1_PS_S    (0UL)         /*!< PS Bit Position (Bit 0) */
#define PWR_PFPSCR1_PS_M    (0xf000UL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PFPSCR2_REGBIT PWR PFPSCR2 register bits
  * @{
  * @brief  Macro definitions about PWR_PFPSCR2 register bits definition.
  */
#define PWR_PFPSCR2_PS_S    (0UL)        /*!< PS Bit Position (Bit 0) */
#define PWR_PFPSCR2_PS_M    (0x1ffUL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PGPECR1_REGBIT PWR PGPECR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PGPECR1 register bits definition.
  */
#define PWR_PGPECR1_PE_S    (0UL)         /*!< PE Bit Position (Bit 0) */
#define PWR_PGPECR1_PE_M    (0xffffUL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PGPECR2_REGBIT PWR PGPECR2 register bits
  * @{
  * @brief  Macro definitions about PWR_PGPECR2 register bits definition.
  */
#define PWR_PGPECR2_PE_S    (0UL)         /*!< PE Bit Position (Bit 0) */
#define PWR_PGPECR2_PE_M    (0xffffUL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PGPSCR1_REGBIT PWR PGPSCR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PGPSCR1 register bits definition.
  */
#define PWR_PGPSCR1_PS_S    (0UL)         /*!< PS Bit Position (Bit 0) */
#define PWR_PGPSCR1_PS_M    (0xffffUL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PGPSCR2_REGBIT PWR PGPSCR2 register bits
  * @{
  * @brief  Macro definitions about PWR_PGPSCR2 register bits definition.
  */
#define PWR_PGPSCR2_PS_S    (0UL)         /*!< PS Bit Position (Bit 0) */
#define PWR_PGPSCR2_PS_M    (0xffffUL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PHPECR1_REGBIT PWR PHPECR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PHPECR1 register bits definition.
  */
#define PWR_PHPECR1_PE_S    (0UL)         /*!< PE Bit Position (Bit 0) */
#define PWR_PHPECR1_PE_M    (0xffffUL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PHPECR2_REGBIT PWR PHPECR2 register bits
  * @{
  * @brief  Macro definitions about PWR_PHPECR2 register bits definition.
  */
#define PWR_PHPECR2_PE_S    (0UL)      /*!< PE Bit Position (Bit 0) */
#define PWR_PHPECR2_PE_M    (0x1UL)    /*!< Pull Enable Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_PHPSCR1_REGBIT PWR PHPSCR1 register bits
  * @{
  * @brief  Macro definitions about PWR_PHPSCR1 register bits definition.
  */
#define PWR_PHPSCR1_PS_S    (0UL)      /*!< PS Bit Position (Bit 0) */
#define PWR_PHPSCR1_PS_M    (0x1UL)    /*!< Pull Selection Bitfield-Mask */

/**
  * @}
  */

/** @defgroup PWR_CPU1CR_REGBIT PWR CPU1CR register bits
  * @{
  * @brief  Macro definitions about PWR_CPU1CR register bits definition.
  */
#define PWR_CPU1CR_CPDDS_S    (0UL)        /*!< CPDDS Bit Position (Bit 0) */
#define PWR_CPU1CR_CPDDS_M    (0x1UL)      /*!< CPDDS (Bitfield-Mask: 0x01) */
#define PWR_CPU1CR_CLPMS_S    (4UL)        /*!< CLPMS Bit Position (Bit 4) */
#define PWR_CPU1CR_CLPMS_M    (0x30UL)     /*!< CLPMS (Bitfield-Mask: 0x03) */
#define PWR_CPU1CR_STOPF_S    (7UL)        /*!< STOPF Bit Position (Bit 7) */
#define PWR_CPU1CR_STOPF_M    (0x80UL)     /*!< STOPF (Bitfield-Mask: 0x01) */
#define PWR_CPU1CR_CSSF_S     (8UL)        /*!< CSSF Bit Position (Bit 8) */
#define PWR_CPU1CR_CSSF_M     (0x100UL)    /*!< CSSF (Bitfield-Mask: 0x01) */

/**
  * @}
  */

/** @defgroup PWR_CPU2CR_REGBIT PWR CPU2CR register bits
  * @{
  * @brief  Macro definitions about PWR_CPU2CR register bits definition.
  */
#define PWR_CPU2CR_CPDDS_S    (0UL)        /*!< CPDDS Bit Position (Bit 0) */
#define PWR_CPU2CR_CPDDS_M    (0x1UL)      /*!< CPDDS (Bitfield-Mask: 0x01) */
#define PWR_CPU2CR_CLPMS_S    (4UL)        /*!< CLPMS Bit Position (Bit 4) */
#define PWR_CPU2CR_CLPMS_M    (0x30UL)     /*!< CLPMS (Bitfield-Mask: 0x03) */
#define PWR_CPU2CR_STOPF_S    (7UL)        /*!< STOPF Bit Position (Bit 7) */
#define PWR_CPU2CR_STOPF_M    (0x80UL)     /*!< STOPF (Bitfield-Mask: 0x01) */
#define PWR_CPU2CR_CSSF_S     (8UL)        /*!< CSSF Bit Position (Bit 8) */
#define PWR_CPU2CR_CSSF_M     (0x100UL)    /*!< CSSF (Bitfield-Mask: 0x01) */

/**
  * @}
  */

/** @defgroup PWR_RAMLPCR_REGBIT PWR RAMLPCR register bits
  * @{
  * @brief  Macro definitions about PWR_RAMLPCR register bits definition.
  */
#define PWR_RAMLPCR_SRAM1LP_S     (0UL)      /*!< SRAM1LP Bit Position (Bit 0) */
#define PWR_RAMLPCR_SRAM1LP_M     (0x1UL)    /*!< SRAM1 Low-Power Control Bit Mask */
#define PWR_RAMLPCR_SRAM2LP_S     (1UL)      /*!< SRAM2LP Bit Position (Bit 1) */
#define PWR_RAMLPCR_SRAM2LP_M     (0x2UL)    /*!< SRAM2 Low-Power Control Bit Mask */
#define PWR_RAMLPCR_C1SRAMLP_S    (2UL)      /*!< C1SRAMLP Bit Position (Bit 2) */
#define PWR_RAMLPCR_C1SRAMLP_M    (0x4UL)    /*!< CPU1 TCM Low-Power Control Bit Mask */
#define PWR_RAMLPCR_C2SRAMLP_S    (2UL)      /*!< C2SRAMLP Bit Position (Bit 2) */
#define PWR_RAMLPCR_C2SRAMLP_M    (0x4UL)    /*!< CPU2 TCM Low-Power Control Bit Mask */

/**
  * @}
  */

/** @defgroup PWR_BORSR_REGBIT PWR BORSR register bits
  * @{
  * @brief  Macro definitions about PWR_BORSR register bits definition.
  */
#define PWR_BORSR_IWDG2SW_S        (0UL)         /*!< IWDG2SW Bit Position (Bit 0) */
#define PWR_BORSR_IWDG2SW_M        (0x1UL)       /*!< WDG2 Start Method Selection Bit Mask */
#define PWR_BORSR_IWDG2STOP_S      (1UL)         /*!< IWDG2STOP Bit Position (Bit 1) */
#define PWR_BORSR_IWDG2STOP_M      (0x2UL)       /*!< IWDG2 Stop Mode Stop Control Bit Mask */
#define PWR_BORSR_IWDG2STDBY_S     (2UL)         /*!< IWDG2STDBY Bit Position (Bit 2) */
#define PWR_BORSR_IWDG2STDBY_M     (0x4UL)       /*!< WDG2 Standby Mode Stop Control Bit Mask */
#define PWR_BORSR_IWDG2RSTINT_S    (3UL)         /*!< IWDG2STDBY Bit Position (Bit 2) */
#define PWR_BORSR_IWDG2RSTINT_M    (0x8UL)       /*!< WDG2 Reset and Interrupt Mode Selection Bit Mask */
#define PWR_BORSR_BOREN_S          (15UL)        /*!< BOREN Bit Position (Bit 15) */
#define PWR_BORSR_BOREN_M          (0x8000UL)    /*!< BOR Voltage Detection Enable Bit Mask */

/**
  * @}
  */

/** @defgroup PWR_MRLDOVOLT PWR Module's Main regulator of LDO Voltage
  * @{
  * @brief  Values are used to control the ldo voltage of the PWR.
  */
typedef enum {
    PWR_STOP_LDO_1_1V = 0U,    /*!< LDO output 1.1v in stop mode */
    PWR_STOP_LDO_0_9V          /*!< LDO output 0.9v in stop mode */
} PWR_MrLdoVolt;

/**
  * @}
  */

/** @defgroup PWR_ACTLDOVOLT PWR Module's Active Mode of LDO Voltage
  * @{
  * @brief  Values are used to control the ldo voltage of the PWR.
  */
typedef enum {
    PWR_ACTIVE_LDO_1_1V = 0U,    /*!< LDO output 1.1v in active mode */
    PWR_ACTIVE_LDO_1_15V         /*!< LDO output 1.15v in active mode */
} PWR_ActLdoVolt;

/**
  * @}
  */

/** @defgroup PWR_FLASHPWRDOWN PWR Module's Flash enters Power Down
  * @{
  * @brief  Values are used to control the ldo voltage of the PWR.
  */
typedef enum {
    PWR_STOP_FLASH_NO_PWR_DOWN = 0U,    /*!< Flash doesn't enter power down in stop mode */
    PWR_STOP_FLASH_PWR_DOWN             /*!< Flash enters power down in stop mode */
} PWR_FlashPwrDown;

/**
  * @}
  */

/** @defgroup PWR_LVDDNFSELCT PWR Module's Digital Noise Filter
  *            Sampling Clock Selection
  * @{
  * @brief  Values are used to control the LVD digital noise filter 
  *         sampling clock selection of the PWR.
  */
typedef enum {
    PWR_LVD_DNF_4_FILT_CLK_CYCLES = 0U,    /*!< 4 filter clock (LIRC) cycles */
    PWR_LVD_DNF_16_FILT_CLK_CYCLES,        /*!< 16 filter clock (LIRC) cycles */
    PWR_LVD_DNF_64_FILT_CLK_CYCLES,        /*!< 64 filter clock (LIRC) cycles */
    PWR_LVD_DNF_128_FILT_CLK_CYCLES        /*!< 128 filter clock (LIRC) cycles */
} PWR_LVDDNFSelct;

/**
  * @}
  */

/** @defgroup PWR_LVDIRSELCT PWR Module's LVD Interrupt and Reset
  *            Selection
  * @{
  * @brief  Values are used to control the LVD interrupt and reset 
  *         selection of the PWR.
  */
typedef enum {
    PWR_LVD_INTERRUPT_MODE = 0U,    /*!< LVD Interrupt */
    PWR_LVD_RESET_MODE              /*!< LVD Reset  */
} PWR_LVDIRSelct;

/**
  * @}
  */

/** @defgroup PWR_WKUPPINPARITY PWR Module's Wakeup Pin Parity
  * @{
  * @brief  Values are used to control the wakeup pin parity 
  *         of the PWR.
  */
typedef enum {
    PWR_WKUP_DETC_HIGH = 0U,    /*!< Detect at high level (rising edge)  */
    PWR_WKUP_DETC_LOW           /*!< Detect at low level (falling edge)  */
} PWR_WkupPinParity;

/**
  * @}
  */

/** @defgroup PWR_DEEPSLEEPMODE PWR Module's Deep Sleep Mode
  * @{
  * @brief  Values are used to select the deep sleep mode
  *         of the PWR.
  */
typedef enum {
    PWR_CPUn_DSLP_KEEP_STOP_MODE = 0U,    /*!< CPUn keep stop mode in deep sleep mode */
    PWR_CPUn_DSLP_INTO_STANDBY_MODE       /*!< CPUn into standby mode in deep sleep mode */
} PWR_DeepSleepMode;

/**
  * @}
  */

/** @defgroup PWR_LOWPOWERSTATUS PWR Module's Low Power Status
  * @{
  * @brief  Values are used to show the low power status
  *         of the PWR.
  */
typedef enum {
    PWR_CPUn_KEEP_RUN_STATUS = 0U,    /*!< CPUn keep run status in low power mode */
    PWR_CPUn_INTO_SLEEP_STATUS,       /*!< CPUn into sleep status in low power mode */
    PWR_CPUn_INTO_STOP_STATUS         /*!< CPUn into slop status in low power mode */
} PWR_LowPowerStatus;

/**
  * @}
  */


/** @defgroup PWR_WAITMODE PWR Module's Wait Mode
  * @{
  * @brief  Values are used to control the wait mode of the PWR.
  */
typedef enum {
    PWR_WAIT_MODE_WFI = 0U,    /*!< Wait mode using WFI */
    PWR_WAIT_MODE_WFE          /*!< Wait mode using WFE */
} PWR_WaitMode;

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
 * \brief  Sets the PWR Control Register 1 
 * \note   This function sets the control register 1 of the PWR
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \param  config  a value of control register 1 configuration.
 */
static inline void PWR_setCtrlReg1 (PWR_TypeDef *pwr, uint16_t config)
{
    SET_BIT(pwr->CR1.WORDVAL, (uint32_t)config);
}

/**
 * \brief  Clears the PWR Control Register 1 
 * \note   This function clears the control register 1 of the PWR
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \param  config  a value of control register 1 configuration.
 */
static inline void PWR_clearCtrlReg1 (PWR_TypeDef *pwr, uint16_t config)
{
    CLEAR_BIT (pwr->CR1.WORDVAL, (uint32_t)config);
}

/**
 * \brief  Gets the PWR Control Register 1 .
 * \note   This function returns the value for the PWR Control Register 1.
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \return Returns the value of Control Register 1.
 */
static inline uint16_t PWR_getCtrlReg1 (PWR_TypeDef *pwr)
{
    return (uint16_t)(pwr->CR1.WORDVAL);
}

/**
 * \brief  Enables the system to enter low power in PWR Control Register 1 .
 * \note   This function enables the system to enter low power in Control Register 1 
 *         of the PWR.
 *
 * \param  pwr   pwr pointer to a PWR_TypeDef structure
 *                 - PWR: PWR base address index
 */
static inline void PWR_enableSystemLowPower (PWR_TypeDef *pwr)
{
    MODIFY_REG(pwr->CR1.WORDVAL, PWR_CR1_SYSLPEN_M, (uint32_t)ENABLE);
}

/**
 * \brief  Disables the system to enter low power in PWR Control Register 1 .
 * \note   This function disables the system to enter low power in Control Register 1 
 *         of the PWR.
 *
 * \param  pwr   pwr pointer to a PWR_TypeDef structure
 *                 - PWR: PWR base address index
 */
static inline void PWR_disableSystemLowPower (PWR_TypeDef *pwr)
{
    MODIFY_REG(pwr->CR1.WORDVAL, PWR_CR1_SYSLPEN_M, (uint32_t)DISABLE);
}

/**
 * \brief  Selects the Main Regulator of LDO Voltage Selection in Stop Mode.
 * \note   This function selects the main regulator of stop mode LDO voltage
 *         in Control Register 1 of the PWR.
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ldo  the value is used to select the ldo voltage in stop mode
 */
static inline void PWR_selectStopLdoVolt (PWR_TypeDef *pwr, PWR_MrLdoVolt ldo)
{
    MODIFY_REG(pwr->CR1.WORDVAL, PWR_CR1_MRLVOS_M, ((uint32_t)ldo << PWR_CR1_MRLVOS_S));
}

/**
 * \brief  Selects the Main Regulator of LDO Voltage Selection in Active Mode.
 * \note   This function selects the main regulator of active mode LDO voltage
 *         in Control Register 1 of the PWR.
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ldo  the value is used to select the ldo voltage in active mode
 */
static inline void PWR_selectActiveLdoVolt (PWR_TypeDef *pwr, PWR_ActLdoVolt ldo)
{
    MODIFY_REG(pwr->CR1.WORDVAL, PWR_CR1_ACTVOS_M, ((uint32_t)ldo << PWR_CR1_ACTVOS_S));
}


/**
 * \brief  Selects the Flash to enter power down .
 * \note   This function selects the flash to enter power down
 *         in Control Register 1 of the PWR.
 *
 * \param  pwr       pwr pointer to a PWR_TypeDef structure
 *                     - PWR: PWR base address index
 * \param  flashPwr  the value is used to control the flash power
 */
static inline void PWR_selectFlashPwr (PWR_TypeDef *pwr, PWR_FlashPwrDown flashPwr)
{
    MODIFY_REG(pwr->CR1.WORDVAL, PWR_CR1_FDPDE_M, ((uint32_t)flashPwr << PWR_CR1_FDPDE_S));
}

/**
 * \brief  Sets the PWR Control Register 2 
 * \note   This function sets the control register 2 of the PWR
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \param  config  a value of control register 2 configuration.
 */
static inline void PWR_setCtrlReg2 (PWR_TypeDef *pwr, uint16_t config)
{
    SET_BIT(pwr->CR2.WORDVAL, (uint32_t)config);
}

/**
 * \brief  Clears the PWR Control Register 2 
 * \note   This function clears the control register 2 of the PWR
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \param  config  a value of control register 2 configuration.
 */
static inline void PWR_clearCtrlReg2 (PWR_TypeDef *pwr, uint16_t config)
{
    CLEAR_BIT(pwr->CR2.WORDVAL, (uint32_t)config);
}

/**
 * \brief  Gets the PWR Control Register 2 .
 * \note   This function returns the value for the PWR Control Register 2.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \return Returns the value of Control Register 2.
 */
static inline uint16_t PWR_getCtrlReg2 (PWR_TypeDef *pwr)
{
    return (uint16_t)(pwr->CR2.WORDVAL);
}

// /**
//  * \brief  Enables Over-Temperature Protection in PWR Control Register 2.
//  * \note   This function enables the Over-Temperature protection in 
//  *         Control Register 2 of the PWR.
//  *
//  * \param  pwr     pwr pointer to a PWR_TypeDef structure
//  *                   - PWR: PWR base address index
//  * \param  enable  the value is used to enable Over-Temperature protection
//  *                 0: disable; 1: enable
//  */
// static inline void PWR_enableOverTempProtect (PWR_TypeDef *pwr, uint8_t enable)
// {
//     MODIFY_REG(pwr->CR2.WORDVAL, PWR_CR2_OVTPE_M, (uint32_t)enable << PWR_CR2_OVTPE_S);
// }

/**
 * \brief  Enables Backup LDO in PWR Control Register 2.
 * \note   This function enables the backup LDO in Control Register 2 
 *         of the PWR.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \param  enable  the value is used to enable the backup LDO
 *                 0: disable; 1: enable
 */
static inline void PWR_enableBackLdo (PWR_TypeDef *pwr, uint8_t enable)
{
    MODIFY_REG(pwr->CR2.WORDVAL, PWR_CR2_BKREN_M, (uint32_t)enable << PWR_CR2_BKREN_S);
}

/**
 * \brief  Enables LVD Interrupt and Reset Function in PWR Control Register 2.
 * \note   This function enables the LVD interrupt and reset function 
 *         in Control Register 2 of the PWR.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \param  enable  the value is used to enable the LVD interrupt and reset function 
 *                 0: disable; 1: enable
 */
static inline void PWR_enableLvdIrFunction (PWR_TypeDef *pwr, uint8_t enable)
{
    MODIFY_REG(pwr->CR2.WORDVAL, PWR_CR2_LVDIRE_M, (uint32_t)enable << PWR_CR2_LVDIRE_S);
}

/**
 * \brief  Selects LVD Interrupt and Reset in PWR Control Register 2.
 * \note   This function selects the LVD interrupt and reset
 *         in Control Register 2 of the PWR.
 *
 * \param  pwr   pwr pointer to a PWR_TypeDef structure
 *                 - PWR: PWR base address index
 * \param  selc  the value is used to select the LVD interrupt and reset
 */
static inline void PWR_setLvdIrSelection (PWR_TypeDef *pwr, PWR_LVDIRSelct selc)
{
    MODIFY_REG(pwr->CR2.WORDVAL, PWR_CR2_LVDIRS_M, (uint32_t)selc << PWR_CR2_LVDIRS_S);
}

/**
 * \brief  Enables LVD Voltage Detection in PWR Control Register 2.
 * \note   This function enables the LVD voltage detection in Control Register 2 
 *         of the PWR.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \param  enable  the value is used to enable the LVD voltage detection
 *                 0: disable; 1: enable
 */
static inline void PWR_enableLvd (PWR_TypeDef *pwr, uint8_t enable)
{
    MODIFY_REG(pwr->CR2.WORDVAL, PWR_CR2_LVDEN_M, (uint32_t)enable << PWR_CR2_LVDEN_S);
}

/**
 * \brief  Selects LVD Digital Noise Filter Sampling Clock
 *         in PWR Control Register 2.
 * \note   This function selects the LVD digital noise filter sampling clock
 *         in Control Register 2 of the PWR.
 *
 * \param  pwr   pwr pointer to a PWR_TypeDef structure
 *                 - PWR: PWR base address index
 * \param  selc  the value is used to select the LVD digital noise filter 
 *  `            sampling clock
 */
static inline void PWR_setLvdDnfSelection (PWR_TypeDef *pwr, PWR_LVDDNFSelct selc)
{
    MODIFY_REG(pwr->CR2.WORDVAL, PWR_CR2_LVDDNFS_M, (uint32_t)selc << PWR_CR2_LVDDNFS_S);
}

/**
 * \brief  Enables LVD Digital Noise Filter in PWR Control Register 2.
 * \note   This function enables the LVD digital noise filter 
 *         in Control Register 2 of the PWR.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \param  enable  the value is used to enable the LVD digital noise filter 
 *                 0: disable; 1: enable
 */
static inline void PWR_enableLvdDnf (PWR_TypeDef *pwr, uint8_t enable)
{
    MODIFY_REG(pwr->CR2.WORDVAL, PWR_CR2_LVDDNFE_M, (uint32_t)enable << PWR_CR2_LVDDNFE_S);
}

/**
 * \brief  Sets the PWR Control Register 3 
 * \note   This function sets the control register 3 of the PWR
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \param  config  a value of control register 3 configuration.
 */
static inline void PWR_setCtrlReg3 (PWR_TypeDef *pwr, uint16_t config)
{
    SET_BIT(pwr->CR3.WORDVAL, (uint32_t)config);
}

/**
 * \brief  Clears the PWR Control Register 3 
 * \note   This function clears the control register 3 of the PWR
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \param  config  a value of control register 3 configuration.
 */
static inline void PWR_clearCtrlReg3 (PWR_TypeDef *pwr, uint16_t config)
{
    CLEAR_BIT(pwr->CR3.WORDVAL, (uint32_t)config);
}

/**
 * \brief  Gets the PWR Control Register 3 .
 * \note   This function returns the value for the PWR Control Register 3.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \return Returns the value of Control Register 3.
 */
static inline uint16_t PWR_getCtrlReg3 (PWR_TypeDef *pwr)
{
    return (uint16_t)(pwr->CR3.WORDVAL);
}

/**
 * \brief  Enables Wakeup Pins in PWR Control Register 3.
 * \note   This function enables the wakeup pins in Control Register 3 
 *         of the PWR.
 *
 * \param  pwr      pwr pointer to a PWR_TypeDef structure
 *                    - PWR: PWR base address index
 * \param  wkupNum  the value is used to enable the wakeup pins 
 *                  Range \e 0~3 corresponds to \e WKUPE1~4
 */
static inline void PWR_enableWakeupPin (PWR_TypeDef *pwr, uint8_t wkupNum)
{
    if (wkupNum > 3)
    {
        return;
    }

    SET_BIT(pwr->CR3.WORDVAL, (uint32_t)1 << wkupNum);
}

/**
 * \brief  Disables Wakeup Pins in PWR Control Register 3.
 * \note   This function disables the wakeup pins in Control Register 3 
 *         of the PWR.
 *
 * \param  pwr      pwr pointer to a PWR_TypeDef structure
 *                    - PWR: PWR base address index
 * \param  wkupNum  the value is used to disable the wakeup pins 
 *                  Range \e 0~3 corresponds to \e WKUPE1~4
 */
static inline void PWR_disableWakeupPin (PWR_TypeDef *pwr, uint8_t wkupNum)
{
    if (wkupNum > 3)
    {
        return;
    }

    CLEAR_BIT(pwr->CR3.WORDVAL, (uint32_t)1 << wkupNum);
}

/**
 * \brief  Sets the PWR Control Register 4 
 * \note   This function sets the control register 4 of the PWR
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \param  config  a value of control register 4 configuration.
 */
static inline void PWR_setCtrlReg4 (PWR_TypeDef *pwr, uint16_t config)
{
    SET_BIT(pwr->CR4.WORDVAL, (uint32_t)config);
}

/**
 * \brief  Clears the PWR Control Register 4 
 * \note   This function clears the control register 4 of the PWR
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \param  config  a value of control register 4 configuration.
 */
static inline void PWR_clearCtrlReg4 (PWR_TypeDef *pwr, uint16_t config)
{
    CLEAR_BIT(pwr->CR4.WORDVAL, (uint32_t)config);
}

/**
 * \brief  Gets the PWR Control Register 4 .
 * \note   This function returns the value for the PWR Control Register 4.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \return Returns the value of Control Register 4.
 */
static inline uint16_t PWR_getCtrlReg4 (PWR_TypeDef *pwr)
{
    return (uint16_t)(pwr->CR4.WORDVAL);
}

/**
 * \brief  Sets Wakeup Pin Parity in PWR Control Register 4.
 * \note   This function sets the wakeup pin parity in Control Register 4 
 *         of the PWR.
 *
 * \param  pwr      pwr pointer to a PWR_TypeDef structure
 *                    - PWR: PWR base address index
 * \param  wkupNum  the value is used to set the wakeup pin parity 
 *                  Range \e 0~3 corresponds to \e WKUPE1~4
 * \param  parity   the value is used to select the parity
 */
static inline void PWR_setWakeupPinParity (PWR_TypeDef *pwr, uint8_t wkupNum, PWR_WkupPinParity parity)
{
    if (wkupNum > 3)
    {
        return;
    }

    MODIFY_REG(pwr->CR4.WORDVAL, ((uint32_t)1 << wkupNum), ((uint32_t)parity << wkupNum));
}

/**
 * \brief  Gets the PWR Status Register 1.
 * \note   This function returns the value for the PWR Status Register 1.
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \return Returns the value of Status Register 1.
 */
static inline uint16_t PWR_getStatusReg1 (PWR_TypeDef *pwr)
{
    return (uint16_t)(pwr->SR1.WORDVAL);
}

/**
 * \brief  Gets the PWR Status Register 2.
 * \note   This function returns the value for the PWR Status Register 2.
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \return Returns the value of Status Register 2.
 */
static inline uint16_t PWR_getStatusReg2 (PWR_TypeDef *pwr)
{
    return (uint16_t)(pwr->SR2.WORDVAL);
}

/**
 * \brief  Sets the PWR Status Clear flag Register 
 * \note   This function sets the status clear flag register of the PWR
 *
 * \param  pwr      pwr pointer to a PWR_TypeDef structure
 *                    - PWR: PWR base address index
 * \param  clrFlag  a value used to clear the status clear flag register.
 */
static inline void PWR_setStatusClr (PWR_TypeDef *pwr, uint16_t clrFlag)
{
    SET_BIT(pwr->SCR.WORDVAL, (uint32_t)clrFlag);
}

/**
 * \brief  Sets the PWR PORT A PULL Enable Control Register 1 
 * \note   This function sets the port A pull enable control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortAPullEnCtrl1 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PAPECR1.WORDVAL, (uint32_t)pe);
}

/**
 * \brief  Sets the PWR PORT A PULL Enable Control Register 2 
 * \note   This function sets the port A pull enable control register 2 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortAPullEnCtrl2 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PAPECR2.WORDVAL, (uint32_t)pe);
}

/**
 * \brief  Sets the PWR PORT A PULL Selection Control Register 1 
 * \note   This function sets the port A pull selection control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortAPullSelCtrl1 (PWR_TypeDef *pwr, uint16_t ps)
{
    SET_BIT(pwr->PAPSCR1.WORDVAL, (uint32_t)ps);
}

/**
 * \brief  Sets the PWR PORT A PULL Selection Control Register 2 
 * \note   This function sets the port A pull selection control register 2 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortAPullSelCtrl2 (PWR_TypeDef *pwr, uint16_t ps)
{
    SET_BIT(pwr->PAPSCR2.WORDVAL, (uint32_t)ps);
}

/**
 * \brief  Sets the PWR PORT B PULL Enable Control Register 1 
 * \note   This function sets the port B pull enable control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortBPullEnCtrl1 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PBPECR1.WORDVAL, (uint32_t)pe);
}

/**
 * \brief  Sets the PWR PORT B PULL Enable Control Register 2 
 * \note   This function sets the port B pull enable control register 2 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortBPullEnCtrl2 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PBPECR2.WORDVAL, (uint32_t)(pe & PWR_PBPECR2_PE_M));
}

/**
 * \brief  Sets the PWR PORT B PULL Selection Control Register 1 
 * \note   This function sets the port B pull selection control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortBPullSelCtrl1 (PWR_TypeDef *pwr, uint16_t ps)
{
    SET_BIT(pwr->PBPSCR1.WORDVAL, (uint32_t)ps);
}

/**
 * \brief  Sets the PWR PORT B PULL Selection Control Register 2 
 * \note   This function sets the port B pull selection control register 2 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortBPullSelCtrl2 (PWR_TypeDef *pwr, uint16_t ps)
{
    SET_BIT(pwr->PBPSCR2.WORDVAL, (uint32_t)(ps & PWR_PBPSCR2_PS_M));
}

/**
 * \brief  Sets the PWR PORT C PULL Enable Control Register 1 
 * \note   This function sets the port C pull enable control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortCPullEnCtrl1 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PCPECR1.WORDVAL, (uint32_t)(pe & PWR_PCPECR1_PE_M));
}

/**
 * \brief  Sets the PWR PORT C PULL Enable Control Register 2 
 * \note   This function sets the port C pull enable control register 2 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortCPullEnCtrl2 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PCPECR2.WORDVAL, (uint32_t)(pe & PWR_PCPECR2_PE_M));
}

/**
 * \brief  Sets the PWR PORT C PULL Selection Control Register 1 
 * \note   This function sets the port C pull selection control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortCPullSelCtrl1 (PWR_TypeDef *pwr, uint16_t ps)
{
    SET_BIT(pwr->PCPSCR1.WORDVAL, (uint32_t)(ps & PWR_PCPSCR1_PS_M));
}

/**
 * \brief  Sets the PWR PORT C PULL Selection Control Register 2 
 * \note   This function sets the port C pull selection control register 2 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortCPullSelCtrl2 (PWR_TypeDef *pwr, uint16_t ps)
{
    SET_BIT(pwr->PCPSCR2.WORDVAL, (uint32_t)(ps & PWR_PCPSCR2_PS_M));
}

/**
 * \brief  Sets the PWR PORT D PULL Enable Control Register 1 
 * \note   This function sets the port D pull enable control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortDPullEnCtrl1 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PDPECR1.WORDVAL, (uint32_t)(pe & PWR_PDPECR1_PE_M));
}

/**
 * \brief  Sets the PWR PORT D PULL Selection Control Register 1 
 * \note   This function sets the port D pull selection control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortDPullSelCtrl1 (PWR_TypeDef *pwr, uint16_t ps)
{
    SET_BIT(pwr->PDPSCR1.WORDVAL, (uint32_t)(ps & PWR_PDPSCR1_PS_M));
}

/**
 * \brief  Sets the PWR PORT E PULL Enable Control Register 1 
 * \note   This function sets the port E pull enable control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortEPullEnCtrl1 (PWR_TypeDef *pwr, uint8_t pe)
{
    SET_BIT(pwr->PEPECR1.WORDVAL, (uint32_t)(pe & PWR_PEPECR1_PE_M));
}

/**
 * \brief  Sets the PWR PORT E PULL Selection Control Register 1 
 * \note   This function sets the port E pull selection control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortEPullSelCtrl1 (PWR_TypeDef *pwr, uint8_t ps)
{
    SET_BIT(pwr->PEPSCR1.WORDVAL, (uint32_t)(ps & PWR_PEPSCR1_PS_M));
}

/**
 * \brief  Sets the PWR PORT F PULL Enable Control Register 1 
 * \note   This function sets the port F pull enable control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortFPullEnCtrl1 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PFPECR1.WORDVAL, (uint32_t)(pe & PWR_PFPECR1_PE_M));
}

/**
 * \brief  Sets the PWR PORT F PULL Enable Control Register 2 
 * \note   This function sets the port F pull enable control register 2 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortFPullEnCtrl2 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PFPECR2.WORDVAL, (uint32_t)(pe & PWR_PFPECR2_PE_M));
}

/**
 * \brief  Sets the PWR PORT F PULL Selection Control Register 1 
 * \note   This function sets the port F pull selection control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortFPullSelCtrl1 (PWR_TypeDef *pwr, uint16_t ps)
{
    SET_BIT(pwr->PFPSCR1.WORDVAL, (uint32_t)(ps & PWR_PFPSCR1_PS_M));
}

/**
 * \brief  Sets the PWR PORT F PULL Selection Control Register 2 
 * \note   This function sets the port F pull selection control register 2 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortFPullSelCtrl2 (PWR_TypeDef *pwr, uint16_t ps)
{
    SET_BIT(pwr->PFPSCR2.WORDVAL, (uint32_t)(ps & PWR_PFPSCR2_PS_M));
}

/**
 * \brief  Sets the PWR PORT G PULL Enable Control Register 1 
 * \note   This function sets the port G pull enable control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortGPullEnCtrl1 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PGPECR1.WORDVAL, (uint32_t)(pe & PWR_PGPECR1_PE_M));
}

/**
 * \brief  Sets the PWR PORT G PULL Enable Control Register 2 
 * \note   This function sets the port G pull enable control register 2 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortGPullEnCtrl2 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PGPECR2.WORDVAL, (uint32_t)(pe & PWR_PGPECR2_PE_M));
}

/**
 * \brief  Sets the PWR PORT G PULL Selection Control Register 1 
 * \note   This function sets the port G pull selection control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortGPullSelCtrl1 (PWR_TypeDef *pwr, uint16_t ps)
{
    SET_BIT(pwr->PGPSCR1.WORDVAL, (uint32_t)(ps & PWR_PGPSCR1_PS_M));
}

/**
 * \brief  Sets the PWR PORT G PULL Selection Control Register 2 
 * \note   This function sets the port G pull selection control register 2 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortGPullSelCtrl2 (PWR_TypeDef *pwr, uint16_t ps)
{
    SET_BIT(pwr->PGPSCR2.WORDVAL, (uint32_t)(ps & PWR_PGPSCR2_PS_M));
}

/**
 * \brief  Sets the PWR PORT H PULL Enable Control Register 1 
 * \note   This function sets the port H pull enable control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortHPullEnCtrl1 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PHPECR1.WORDVAL, (uint32_t)(pe & PWR_PHPECR1_PE_M));
}

/**
 * \brief  Sets the PWR PORT H PULL Enable Control Register 2 
 * \note   This function sets the port H pull enable control register 2 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  pe   a value used to set the pull enable.
 */
static inline void PWR_setPortHPullEnCtrl2 (PWR_TypeDef *pwr, uint16_t pe)
{
    SET_BIT(pwr->PHPECR2.WORDVAL, (uint32_t)(pe & PWR_PHPECR2_PE_M));
}

/**
 * \brief  Sets the PWR PORT H PULL Selection Control Register 1 
 * \note   This function sets the port H pull selection control register 1 
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \param  ps   a value used to set the pull selection.
 */
static inline void PWR_setPortHPullSelCtrl1 (PWR_TypeDef *pwr, uint8_t ps)
{
    SET_BIT(pwr->PHPSCR1.WORDVAL, (uint32_t)(ps & PWR_PHPSCR1_PS_M));
}

/**
 * \brief  Selects the power-down mode of CPU1 in Deep Sleep Mode。
 *
 * \note   This function selects he power-down mode of CPU1 in deep sleep mode
 *         through CPU1 control register of the PWR.
 *
 * \param  pwr   pwr pointer to a PWR_TypeDef structure
 *                 - PWR: PWR base address index
 * \param  mode  the value is used to select the the power-down mode 
 *  
 */
static inline void PWR_setCPU1DeepSleepMode (PWR_TypeDef *pwr, PWR_DeepSleepMode mode)
{
    MODIFY_REG(pwr->CPU1CR.WORDVAL, PWR_CPU1CR_CPDDS_M, (uint32_t)mode << PWR_CPU1CR_CPDDS_S);
}

/**
 * \brief  Gets the CPU1 Low Power Mode Startus .
 * \note   This function returns the value of the CPU1 low power status.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \return Returns the value of the CPU1 low power status.
 */
static inline uint8_t PWR_getCPU1LowPowerStatus (PWR_TypeDef *pwr)
{
    return (uint8_t)(pwr->CPU1CR.BIT.CLPMS);
}

/**
 * \brief  Gets the CPU1 Stop Mode Flag .
 * \note   This function returns the value of the CPU1 stop mode flag.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \return Returns the value of the CPU1 stop mode flag.
 */
static inline uint8_t PWR_getCPU1StopFlag (PWR_TypeDef *pwr)
{
    return (uint8_t)(pwr->CPU1CR.BIT.STOPF);
}

/**
 * \brief  Clears the CPU1 Stop Mode Flag
 * \note   This function clears the CPU1 stop mode flag.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 */
static inline void PWR_clearCPU1StopFlag (PWR_TypeDef *pwr)
{
    SET_BIT(pwr->CPU1CR.WORDVAL, PWR_CPU1CR_CSSF_M);
}

/**
 * \brief  Selects the power-down mode of CPU2 in Deep Sleep Mode。
 *
 * \note   This function selects he power-down mode of CPU2 in deep sleep mode
 *         through CPU2 control register of the PWR.
 *
 * \param  pwr   pwr pointer to a PWR_TypeDef structure
 *                 - PWR: PWR base address index
 * \param  mode  the value is used to select the the power-down mode 
 *  
 */
static inline void PWR_setCPU2DeepSleepMode (PWR_TypeDef *pwr, PWR_DeepSleepMode mode)
{
    MODIFY_REG(pwr->CPU2CR.WORDVAL, PWR_CPU2CR_CPDDS_M, (uint32_t)mode << PWR_CPU2CR_CPDDS_S);
}

/**
 * \brief  Gets the CPU2 Low Power Mode Startus .
 * \note   This function returns the value of the CPU2 low power status.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \return Returns the value of the CPU2 low power status.
 */
static inline uint8_t PWR_getCPU2LowPowerStatus (PWR_TypeDef *pwr)
{
    return (uint8_t)(pwr->CPU2CR.BIT.CLPMS);
}

/**
 * \brief  Gets the CPU2 Stop Mode Flag .
 * \note   This function returns the value of the CPU2 stop mode flag.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 * \return Returns the value of the CPU2 stop mode flag.
 */
static inline uint8_t PWR_getCPU2StopFlag (PWR_TypeDef *pwr)
{
    return (uint8_t)(pwr->CPU2CR.BIT.STOPF);
}

/**
 * \brief  Clears the CPU2 Stop Mode Flag
 * \note   This function clears the CPU2 stop mode flag.
 *
 * \param  pwr     pwr pointer to a PWR_TypeDef structure
 *                   - PWR: PWR base address index
 */
static inline void PWR_clearCPU2StopFlag (PWR_TypeDef *pwr)
{
    SET_BIT(pwr->CPU2CR.WORDVAL, PWR_CPU2CR_CSSF_M);
}

/**
 * \brief  Sets the RAM Low-Power Control Register 
 * \note   This function sets the ram low-power control register
 *         of the PWR
 *
 * \param  pwr    pwr pointer to a PWR_TypeDef structure
 *                  - PWR: PWR base address index
 * \param  sram1  a value used to control sram1 low-power.
 * \param  sram2  a value used to control sram2 low-power.
 * \param  c1Tcm  a value used to control CPU1 tcm low-power.
 * \param  c2Tcm  a value used to control CPU2 tcm low-power.
 */
static inline void PWR_setRamLpCtrl (PWR_TypeDef *pwr, uint8_t sram1, uint8_t sram2, uint8_t c1Tcm, uint8_t c2Tcm)
{
    WRITE_REG(pwr->RAMLPCR.WORDVAL, (uint32_t)(((sram1 << PWR_RAMLPCR_SRAM1LP_S) & PWR_RAMLPCR_SRAM1LP_M) |
                                               ((sram2 << PWR_RAMLPCR_SRAM2LP_S) & PWR_RAMLPCR_SRAM2LP_M) |
                                               ((c1Tcm << PWR_RAMLPCR_C1SRAMLP_S) & PWR_RAMLPCR_C1SRAMLP_M) |
                                               ((c2Tcm << PWR_RAMLPCR_C2SRAMLP_S) & PWR_RAMLPCR_C2SRAMLP_M)));
}

/**
 * \brief  Sets the PWR BOR Power status Register
 * \note   This function sets the bor power status register
 *         of the PWR
 *
 * \param  pwr  pwr pointer to a PWR_TypeDef structure
 *                - PWR: PWR base address index
 * \return Returns the value of BOR Status Register.
 */
static inline uint16_t PWR_getBorPwrStatus (PWR_TypeDef *pwr)
{
    return (uint16_t)(pwr->BORSR.WORDVAL);
}

/**
 * \brief  Enters the PWR module Sleep Mode
 * \note   This function operates the PWR module to enter sleep mode.
 *
 * \param  mode  the value is used to select the mode of WFI or WFE
 */
extern void PWR_enterSleepMode (PWR_WaitMode mode);

/**
 * \brief  Enters the PWR module Sleep On Exit Mode
 * \note   This function operates the PWR module to enter sleep 
 *         on exit mode.
 *
 * \param  mode  the value is used to select the mode of WFI or WFE
 */
extern void PWR_enterSleepOnExitMode (PWR_WaitMode mode);

/**
 * \brief  Enters the PWR module Stop Mode
 * \note   This function operates the PWR module to enter stop mode.
 *
 * \param  mode  the value is used to select the mode of WFI or WFE
 */
extern void PWR_enterStopMode (PWR_WaitMode mode);

/**
 * \brief  Enters the PWR module Stop On Exit Mode
 * \note   This function operates the PWR module to enter stop 
 *         on exit mode.
 *
 * \param  mode  the value is used to select the mode of WFI or WFE
 */
extern void PWR_enterStopOnExitMode (PWR_WaitMode mode);

/**
 * \brief  Enters the PWR module Standby Mode
 * \note   This function operates the PWR module to enter standby mode.
 *
 * \param  mode  the value is used to select the mode of WFI or WFE
 */
extern void PWR_enterStandbyMode (PWR_WaitMode mode);

/**
 * \brief  Enters the PWR module Standby On Exit Mode
 * \note   This function operates the PWR module to enter standby 
 *         on exit mode.
 *
 * \param  mode  the value is used to select the mode of WFI or WFE
 */
extern void PWR_enterStandbyOnExitMode (PWR_WaitMode mode);


#ifdef __cplusplus
}
#endif


#endif /* __PWR_H__ */
