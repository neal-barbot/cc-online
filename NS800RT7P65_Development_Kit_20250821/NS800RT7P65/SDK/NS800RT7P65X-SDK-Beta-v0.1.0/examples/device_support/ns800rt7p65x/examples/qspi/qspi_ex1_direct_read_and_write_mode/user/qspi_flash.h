/**
 * @file       qspi_flash.h
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/03/29
 * @brief      Header file of qspi_flash.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.1|Alex-J|2025/03/29|Modify this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#ifndef __QSPI_FLASH_H__
#define __QSPI_FLASH_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/*----------------------- GD25QXXX Flash Command Macro -----------------------------*/
#define FLASH_READ_STATUS_CMD          0x05
#define FLASH_READ_STATUS_CMD2         0x35
#define FLASH_READ_STATUS_CMD3         0x15
#define FLASH_WRITE_STATUS_CMD         0x01
#define FLASH_WRITE_STATUS_CMD2        0x31
#define FLASH_WRITE_STATUS_CMD3        0x11
#define FLASH_FAST_READ_CMD            0x0B
#define FLASH_READ_ID_CMD              0x9F
#define FLASH_WRITE_ENABLE_CMD         0x06
#define FLASH_PAGE_PROG_CMD            0x02
#define FLASH_QUAD_PAGE_PROG_CMD       0x32
#define FLASH_READ_CMD                 0x03
#define FLASH_FAST_READ_CMD            0x0B
#define FLASH_DUAL_FAST_READ_CMD       0x3B
#define FLASH_QUAD_FAST_READ_CMD       0x6B
#define FLASH_DUAL_IO_FAST_READ_CMD    0xBB
#define FLASH_QUAD_IO_FAST_READ_CMD    0xEB
#define FLASH_CHIP_ERASE_CMD           0xC7
#define FLASH_SECTOR_ERASE_CMD         0x20
/*--------------------- GD25QXXX Flash Command Macro End ---------------------------*/

#define FLASH_STATUS2_QE_BIT           0x02
#define DUMMY_BYTE                     0xFF

#define FLASH_SECTOR_SIZE             4096U
#define FLASH_PAGE_SIZE               256U


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

extern void QSPI_writeFlash (uint8_t *const destAddr, uint8_t *wData, uint32_t dataLen);

extern void QSPI_readFlash (uint8_t *const destAddr, uint8_t *rData, uint32_t dataLen);

extern void GD25Q_init (void);

extern void GD25Q_write (uint32_t wrAddr, uint8_t *data, uint32_t dataLen);

extern void GD25Q_read (uint32_t rdAddr, uint8_t *data, uint32_t dataLen);

extern void GD25Q_readFast (uint32_t rdAddr, uint8_t *data, uint32_t dataLen);

extern void QSPI_eraseFlashSector (uint8_t * const destAddr);

extern uint32_t GD25Q_readId(void);


#ifdef __cplusplus
}
#endif


#endif /* __QSPI_FLASH_H__ */
