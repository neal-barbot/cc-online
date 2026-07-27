/**
 * @file       main.c
 * @author     yangjun, Alex-J
 * @version    v1.0.1
 * @date       2025/03/03
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2024/09/29|create this file.
 * v1.0.0|Alex-J|2025/03/03|Modify this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "qspi_flash.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define QUAD_FAST_READ_MODE       0U
#define QUAD_IO_FAST_READ_MODE    1U

#define QSPI_READ_MODE            QUAD_IO_FAST_READ_MODE

#define TEST_ADDR1         0x00000000U
#define TEST_ADDR2         0x000000C8U
#define TEST_ADDR3         0x00000100U


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint8_t testBuff1[128] = {0};
uint8_t testBuff2[300] = {0};
uint8_t testBuff3[512] = {0};


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief   Main function
 * @return  int  Force return 0
 */
int main(void)
{
    /* Initialize device clock and peripherals */
    Device_init();
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();
    /* Debug information printing */
    printf("QSPI example 3 direct quad communication mode start!\n");

    GD25Q_init();

    uint32_t id = GD25Q_readId();
    printf("Flash id: 0x%08X\n", id);

    uint8_t readBuff[520] = {0};
    uint16_t errCnt = 0;

    memset(testBuff1, 0x00, sizeof(testBuff1));
    memset(testBuff2, 0xAA, sizeof(testBuff2));
    memset(testBuff3, 0x55, sizeof(testBuff3));

#if (QUAD_FAST_READ_MODE == QSPI_READ_MODE)
    GD25Q_readQuadFast(TEST_ADDR3, readBuff, sizeof(testBuff3));
#else
    GD25Q_readQuadIOFast(TEST_ADDR3, readBuff, sizeof(testBuff3));
#endif
    printf("Flash PreRead: \n");
    for (uint16_t i = 0; i < sizeof(testBuff3); i++)
    {
        printf("%02X ", readBuff[i]);
    }
    printf("\r\nOver\r\n");

    GD25Q_writeQuad(TEST_ADDR1, testBuff1, sizeof(testBuff1));
#if (QUAD_FAST_READ_MODE == QSPI_READ_MODE)
    GD25Q_readQuadFast(TEST_ADDR1, readBuff, sizeof(testBuff1));
#else
    GD25Q_readQuadIOFast(TEST_ADDR1, readBuff, sizeof(testBuff1));
#endif
    for (uint16_t i = 0; i < sizeof(testBuff1); i++)
    {
        printf("%02X ", readBuff[i]);
        if(testBuff1[i] != readBuff[i])
        {
            errCnt++;
        }
    }
    printf("\n0_RW Addr: 0x%08X\nRW Size: %d\nError count: %d\r\n", TEST_ADDR1, sizeof(testBuff1), errCnt);
    errCnt = 0;

    GD25Q_writeQuad(TEST_ADDR2, testBuff2, sizeof(testBuff2));
#if (QUAD_FAST_READ_MODE == QSPI_READ_MODE)
    GD25Q_readQuadFast(TEST_ADDR2, readBuff, sizeof(testBuff2));
#else
    GD25Q_readQuadIOFast(TEST_ADDR2, readBuff, sizeof(testBuff2));
#endif
    for (uint16_t i = 0; i < sizeof(testBuff2); i++)
    {
        printf("%02X ", readBuff[i]);
        if(testBuff2[i] != readBuff[i])
        {
            errCnt++;
        }
    }
    printf("\n1_RW Addr: 0x%08X\nRW Size: %d\nError count: %d\r\n", TEST_ADDR2, sizeof(testBuff2), errCnt);
    errCnt = 0;

    GD25Q_writeQuad(TEST_ADDR3, testBuff3, sizeof(testBuff3));
#if (QUAD_FAST_READ_MODE == QSPI_READ_MODE)
    GD25Q_readQuadFast(TEST_ADDR3, readBuff, sizeof(testBuff3));
#else
    GD25Q_readQuadIOFast(TEST_ADDR3, readBuff, sizeof(testBuff3));
#endif
    for (uint16_t i = 0; i < sizeof(testBuff3); i++)
    {
        printf("%02X ", readBuff[i]);
        if(testBuff3[i] != readBuff[i])
        {
            errCnt++;
        }
    }
    printf("\n2_RW Addr: 0x%08X\nRW Size: %d\nError count: %d\r\n", TEST_ADDR3, sizeof(testBuff3), errCnt);
    errCnt = 0;

    /* Loop indefinitely */
    while (1)
    {
        /* Board LED blinking */
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(100);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(100);
    }

}
