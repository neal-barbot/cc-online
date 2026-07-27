/**
 * @file       qspi_flash.c
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/03/29
 * @brief      Function file for NS800RTxxx QSPI Flash configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/03/29|Modify this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#include "qspi_flash.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Functions
 ******************************************************************************/

void QSPI_initPin (void)
{
    /* Configure GPIO pins for QSPI */
    GPIO_setPinConfig(GPIO_15_QSPI_CS);
    GPIO_setAnalogMode(GPIO_15, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_15, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_15, GPIO_QUAL_ASYNC);

    GPIO_setPinConfig(GPIO_16_QSPI_D0);
    GPIO_setAnalogMode(GPIO_16, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_16, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_16, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_16, GPIO_DIR_MODE_IN);

    GPIO_setPinConfig(GPIO_17_QSPI_D1);
    GPIO_setAnalogMode(GPIO_17, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_17, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_17, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_17, GPIO_DIR_MODE_IN);

    GPIO_setPinConfig(GPIO_18_QSPI_D2);
    GPIO_setAnalogMode(GPIO_18, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_18, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_18, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_18, GPIO_DIR_MODE_IN);

    GPIO_setPinConfig(GPIO_20_QSPI_D3);
    GPIO_setAnalogMode(GPIO_20, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_20, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_20, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_20, GPIO_DIR_MODE_IN);

    GPIO_setPinConfig(GPIO_21_QSPI_SCLK);
    GPIO_setAnalogMode(GPIO_21, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_21, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_21, GPIO_QUAL_ASYNC);
}

void QSPI_writeFlash (uint8_t *const destAddr, uint8_t *wData, uint32_t dataLen)
{
    uint32_t chip_addr = (uint32_t)destAddr - (uint32_t)QSPI_DEVICE_START_ADDR + QSPI->SFMCNT1.WORDVAL;

    /* Enter direct communication mode */
    QSPI_setDirectCommMode(QSPI);
    /* Send command to enable writing */
    QSPI_setCommPort(QSPI, FLASH_WRITE_ENABLE_CMD);
    /* Close the QSPI bus cycle. */
    QSPI_setDirectCommMode(QSPI);
    /* Send command to write data */
    QSPI_setCommPort(QSPI, FLASH_PAGE_PROG_CMD);

    if ((QSPI_AddrWidth)QSPI_getAddressBytes(QSPI) == ADDRESS_4_BYTES)
    {
        /* Send the most significant byte of the address */
        QSPI_setCommPort(QSPI, (uint8_t)(chip_addr >> 24));
    }
    /* Send the remaining bytes of the address */
    QSPI_setCommPort(QSPI, (uint8_t)(chip_addr >> 16));
    QSPI_setCommPort(QSPI, (uint8_t)(chip_addr >> 8));
    QSPI_setCommPort(QSPI, (uint8_t)(chip_addr));
    /* Write the data. */
    for (uint32_t idx = 0; idx < dataLen; idx++)
    {
        QSPI_setCommPort(QSPI, wData[idx]);
    }
    /* Close the QSPI bus cycle. */
    QSPI_setDirectCommMode(QSPI);
    /* Return to ROM access mode */
    QSPI_setRomAccessMode(QSPI);
}

void QSPI_writeQuadFlash (uint8_t *const destAddr, uint8_t *wData, uint32_t dataLen)
{
    uint32_t chip_addr = (uint32_t)destAddr - (uint32_t)QSPI_DEVICE_START_ADDR + QSPI->SFMCNT1.WORDVAL;

    QSPI_selectSpiProtocol(QSPI, QUAD_SPI_PROTOCOL);
    /* Enter direct communication mode */
    QSPI_setDirectCommMode(QSPI);
    /* Send command to enable writing */
    QSPI_writeQuadModeD0Byte(FLASH_WRITE_ENABLE_CMD);
    /* Close the QSPI bus cycle. */
    QSPI_setDirectCommMode(QSPI);
    /* Send command to write data */
    QSPI_writeQuadModeD0Byte(FLASH_QUAD_PAGE_PROG_CMD);

    if ((QSPI_AddrWidth)QSPI_getAddressBytes(QSPI) == ADDRESS_4_BYTES)
    {
        /* Send the most significant byte of the address */
        QSPI_writeQuadModeD0Byte((uint8_t)(chip_addr >> 24));
    }
    /* Send the remaining bytes of the address */
    QSPI_writeQuadModeD0Byte((uint8_t)(chip_addr >> 16));
    QSPI_writeQuadModeD0Byte((uint8_t)(chip_addr >> 8));
    QSPI_writeQuadModeD0Byte((uint8_t)(chip_addr));
    /* Write the data. */
    for (uint32_t idx = 0; idx < dataLen; idx++)
    {
        QSPI_setCommPort(QSPI, wData[idx]);
    }
    /* Close the QSPI bus cycle. */
    QSPI_setDirectCommMode(QSPI);

    QSPI_selectSpiProtocol(QSPI, EXTENDED_SPI_PROTOCOL);
    /* Return to ROM access mode */
    QSPI_setRomAccessMode(QSPI);
}

void QSPI_eraseFlashSector (uint8_t * const destAddr)
{
    uint32_t chip_addr = (uint32_t)destAddr - (uint32_t)QSPI_DEVICE_START_ADDR + QSPI->SFMCNT1.WORDVAL;

    /* Enter direct communication mode */
    QSPI_setDirectCommMode(QSPI);
    /* Send command to enable writing */
    QSPI_setCommPort(QSPI, FLASH_WRITE_ENABLE_CMD);
    /* Close the QSPI bus cycle. */
    QSPI_setDirectCommMode(QSPI);
    /* Send erase command */
    QSPI_setCommPort(QSPI, FLASH_SECTOR_ERASE_CMD);

    if ((QSPI_AddrWidth)QSPI_getAddressBytes(QSPI) == ADDRESS_4_BYTES)
    {
        /* Send the most significant byte of the address */
        QSPI_setCommPort(QSPI, ((uint8_t)chip_addr >> 24));
    }
    /* Send the remaining bytes of the address */
    QSPI_setCommPort(QSPI, ((uint8_t)chip_addr >> 16));
    QSPI_setCommPort(QSPI, ((uint8_t)chip_addr >> 8));
    QSPI_setCommPort(QSPI, ((uint8_t)chip_addr));
    /* Close the QSPI bus cycle. */
    QSPI_setDirectCommMode(QSPI);
    /* Return to ROM access mode */
    QSPI_setRomAccessMode(QSPI);
}

uint8_t QSPI_getFlashStatus (void)
{
    /* Enter direct communication mode */
    QSPI_setDirectCommMode(QSPI);

    QSPI_setCommPort(QSPI, FLASH_READ_STATUS_CMD);
    uint8_t status = QSPI_getCommPort(QSPI) & 0x1;
    /* Close the QSPI bus cycle. */
    QSPI_setDirectCommMode(QSPI);
    /* Return to ROM access mode */
    QSPI_setRomAccessMode(QSPI);

    return status;
}

uint8_t QSPI_getFlashStatus2 (void)
{
    /* Enter direct communication mode */
    QSPI_setDirectCommMode(QSPI);

    QSPI_setCommPort(QSPI, FLASH_READ_STATUS_CMD2);
    uint8_t status = QSPI_getCommPort(QSPI) & FLASH_STATUS2_QE_BIT;
    /* Close the QSPI bus cycle. */
    QSPI_setDirectCommMode(QSPI);
    /* Return to ROM access mode */
    QSPI_setRomAccessMode(QSPI);

    return status;
}

/*----------------------------- GD25QXXX Flash Operation Function ----------------------------------*/

static void GD25Q_waitStatus (void)
{
    uint8_t status = ENABLE;

    while (status == ENABLE)
    {
        status = QSPI_getFlashStatus();
    }
}

void GD25Q_enableQuad (void)
{
    uint8_t cmd[2] = {0};

    cmd[0] = FLASH_WRITE_STATUS_CMD2;
    cmd[1] = FLASH_STATUS2_QE_BIT;

    while (QSPI_getFlashStatus2() == 0)
    {
        /* Enter direct communication mode */
        QSPI_setDirectCommMode(QSPI);
        /* Send command to enable writing */
        QSPI_setCommPort(QSPI, FLASH_WRITE_ENABLE_CMD);

        QSPI_writeDirect(cmd, sizeof(cmd), DISABLE);

        GD25Q_waitStatus();
    }
}

void GD25Q_init (void)
{
    QSPI_initPin();
    QSPI_open(EXTENDED_SPI_PROTOCOL, HLCK_DIV_48, ADDRESS_3_BYTES, DEFAULT_DUMMY_CYCLE, HIGH_LVL_4_QSCK,
              FAST_READ);
}

uint32_t GD25Q_readId(void)
{
    uint8_t cmd = FLASH_READ_ID_CMD;
    uint8_t id[3] = {0};
    uint32_t ret = 0;

    QSPI_writeDirect(&cmd, 1, ENABLE);
    QSPI_readDirect(id, sizeof(id));
    ret = (id[0]<<16) | (id[1]<<8) | (id[2]);

    return ret;
}

void GD25Q_write (uint32_t wrAddr, uint8_t *data, uint32_t dataLen)
{
    uint32_t tmpAddr = 0;
    uint32_t offsetAddr = 0;
    uint32_t startAddr = (wrAddr/FLASH_SECTOR_SIZE)*FLASH_SECTOR_SIZE;
    uint16_t sectorAddr = (dataLen + wrAddr%FLASH_SECTOR_SIZE)/FLASH_SECTOR_SIZE + 1;

    while (sectorAddr--)
    {
        tmpAddr = startAddr + offsetAddr;
        QSPI_eraseFlashSector((uint8_t *)(QSPI_DEVICE_START_ADDR + tmpAddr));
        GD25Q_waitStatus();
        offsetAddr += FLASH_SECTOR_SIZE;
    }

    uint32_t pageCount = (dataLen + wrAddr%FLASH_PAGE_SIZE)/FLASH_PAGE_SIZE + 1;

    if (pageCount == 1)
    {
        QSPI_writeFlash((uint8_t *)(QSPI_DEVICE_START_ADDR + wrAddr), data, dataLen);
        GD25Q_waitStatus();
    }
    else
    {
        tmpAddr = wrAddr;
        uint32_t firstBytes = FLASH_PAGE_SIZE - wrAddr%FLASH_PAGE_SIZE;
        uint32_t remainBytes = dataLen - firstBytes;

        QSPI_writeFlash((uint8_t *)(QSPI_DEVICE_START_ADDR + tmpAddr), data, firstBytes);
        GD25Q_waitStatus();

        tmpAddr += firstBytes;
        data += firstBytes;
        while (remainBytes != 0)
        {
            uint32_t nBytes = 0;
            if (remainBytes <= FLASH_PAGE_SIZE)
            {
                nBytes = remainBytes;
            }
            else
            {
                nBytes = FLASH_PAGE_SIZE;
            }

            QSPI_writeFlash((uint8_t *)(QSPI_DEVICE_START_ADDR + tmpAddr), data, nBytes);
            GD25Q_waitStatus();

            tmpAddr += nBytes;
            data += nBytes;
            remainBytes -= nBytes;
        }
    }
}

void GD25Q_writeQuad (uint32_t wrAddr, uint8_t *data, uint32_t dataLen)
{
    uint32_t tmpAddr = 0;
    uint32_t offsetAddr = 0;
    uint32_t startAddr = (wrAddr/FLASH_SECTOR_SIZE)*FLASH_SECTOR_SIZE;
    uint16_t sectorAddr = (dataLen + wrAddr%FLASH_SECTOR_SIZE)/FLASH_SECTOR_SIZE + 1;

    while (sectorAddr--)
    {
        tmpAddr = startAddr + offsetAddr;
        QSPI_eraseFlashSector((uint8_t *)(QSPI_DEVICE_START_ADDR + tmpAddr));
        GD25Q_waitStatus();
        offsetAddr += FLASH_SECTOR_SIZE;
    }

    uint32_t pageCount = (dataLen + wrAddr%FLASH_PAGE_SIZE)/FLASH_PAGE_SIZE + 1;

    if (pageCount == 1)
    {
        QSPI_writeQuadFlash((uint8_t *)(QSPI_DEVICE_START_ADDR + wrAddr), data, dataLen);
        GD25Q_waitStatus();
    }
    else
    {
        tmpAddr = wrAddr;
        uint32_t firstBytes = FLASH_PAGE_SIZE - wrAddr%FLASH_PAGE_SIZE;
        uint32_t remainBytes = dataLen - firstBytes;

        QSPI_writeQuadFlash((uint8_t *)(QSPI_DEVICE_START_ADDR + tmpAddr), data, firstBytes);
        GD25Q_waitStatus();

        tmpAddr += firstBytes;
        data += firstBytes;
        while (remainBytes != 0)
        {
            uint32_t nBytes = 0;
            if (remainBytes <= FLASH_PAGE_SIZE)
            {
                nBytes = remainBytes;
            }
            else
            {
                nBytes = FLASH_PAGE_SIZE;
            }

            QSPI_writeQuadFlash((uint8_t *)(QSPI_DEVICE_START_ADDR + tmpAddr), data, nBytes);
            GD25Q_waitStatus();

            tmpAddr += nBytes;
            data += nBytes;
            remainBytes -= nBytes;
        }
    }
}

void GD25Q_readRomAccess (uint32_t rdAddr, uint8_t *data, uint32_t dataLen)
{
    /* If DCache is enabled, the following code must be used. */
    SCB_InvalidateDCache_by_Addr((uint8_t *)(QSPI_DEVICE_START_ADDR + rdAddr), dataLen);

    for (uint32_t i = 0; i < dataLen; i++)
    {
        data[i] = *(uint8_t *)(QSPI_DEVICE_START_ADDR + rdAddr + i);
    }
}

/*--------------------------------------------------------------------------------------------------*/
