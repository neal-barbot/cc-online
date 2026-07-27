/**
 * @file       main.c
 * @author     bilang.xiong
 * @version    v1.0
 * @date       2025/05/20
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|bilang.xiong|2025/05/20|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "stdlib.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)


/*******************************************************************************
 * Variables
 ******************************************************************************/



/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void PrintBuf (uint8_t *pBuf, uint32_t ByteCnt);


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

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();

    /* Debug information printing */
    printf("CRC8 demonstrate!\n");

    /* Loop indefinitely */
    while (1)
    {
        Delay_ms(1000);
        printf("\n\n=========================================\n");

        /* Prepare data tobe calced */
        uint8_t  RawBuf[16];
        uint32_t ByteCnt = (rand() % 16) + 1;
        for (uint32_t i = 0; i < ByteCnt; i++)
        {
            RawBuf[i] = rand() & 0xFF;
        }

        /* calc crc8 with CRC1 */
        uint8_t Result = BGCRC_calcCrc8(BGCRC1, RawBuf, ByteCnt);
        printf("    CRC8(");
        PrintBuf(RawBuf, ByteCnt);
        printf(") = 0x%02X\n", Result);

        /* calc crc8Itu with CRC2 */
        Result = BGCRC_calcCrc8Itu(BGCRC2, RawBuf, ByteCnt);
        printf(" CRC8Itu(");
        PrintBuf(RawBuf, ByteCnt);
        printf(") = 0x%02X\n", Result);

        /* calc Crc8Rohc with CRC1 */
        Result = BGCRC_calcCrc8Rohc(BGCRC1, RawBuf, ByteCnt);
        printf("Crc8Rohc(");
        PrintBuf(RawBuf, ByteCnt);
        printf(") = 0x%02X\n", Result);
    }
}

/**
  * @brief   Print Buf
  */
static void PrintBuf (uint8_t *pBuf, uint32_t ByteCnt)
{
    for (uint32_t i = 0; i < ByteCnt; i++)
    {
        printf(" %02X", pBuf[i]);
    }
}
