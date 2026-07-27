/**
 * @file       main.c
 * @author     yangjun
 * @version    v1.0.0
 * @date       2025/05/28
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2025/05/28|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "stdlib.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint8_t keyBuf[] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F};
uint8_t ivBuf[]  = {0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F};
uint8_t plainBuf[32];
uint8_t encedBuf[32];
uint8_t decedBuf[32];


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
    printf("AES256 demonstrate!\n");

    /* Loop indefinitely */
    while (1)
    {
        Delay_ms(2000);

        /* Prepare data tobe calced */
        for (uint32_t i = 0; i < 32; i++)
        {
            plainBuf[i] = rand() & 0xFF;
        }

        /* AES Encrypt 256bit ECB Mode */
        AES_ini(AES_CRYPTMODE_ENC, AES_KEYSIZE_256, AES_BLOCKMODE_ECB, keyBuf, ivBuf);
        AES_processBlockByPolling(plainBuf, encedBuf, 32);
        AES_ini(AES_CRYPTMODE_DEC, AES_KEYSIZE_256, AES_BLOCKMODE_ECB, keyBuf, ivBuf);
        AES_processBlockByPolling(encedBuf, decedBuf, 32);
        printf("\n\n\n==============================================================");
        printf("\nAES Encrypt & Decrypt : 256bit, ECB Mode");
        printf("\n     Key = ");
        PrintBuf(keyBuf, 32);
        printf("\n   Plain = ");
        PrintBuf(plainBuf, 32);
        printf("\nEncedBuf = ");
        PrintBuf(encedBuf, 32);
        printf("\nDecedBuf = ");
        PrintBuf(decedBuf, 32);

        /* AES Encrypt 256bit CBC Mode */
        AES_ini(AES_CRYPTMODE_ENC, AES_KEYSIZE_256, AES_BLOCKMODE_CBC, keyBuf, ivBuf);
        AES_processBlockByPolling(plainBuf, encedBuf, 32);
        AES_ini(AES_CRYPTMODE_DEC, AES_KEYSIZE_256, AES_BLOCKMODE_CBC, keyBuf, ivBuf);
        AES_processBlockByPolling(encedBuf, decedBuf, 32);
        printf("\n\nAES Encrypt & Decrypt : 256bit, CBC Mode");
        printf("\n     Key = ");
        PrintBuf(keyBuf, 32);
        printf("\n      IV = ");
        PrintBuf(ivBuf, 16);
        printf("\n   Plain = ");
        PrintBuf(plainBuf, 32);
        printf("\nEncedBuf = ");
        PrintBuf(encedBuf, 32);
        printf("\nDecedBuf = ");
        PrintBuf(decedBuf, 32);

        /* AES Encrypt 256bit CTR Mode */
        AES_ini(AES_CRYPTMODE_ENC, AES_KEYSIZE_256, AES_BLOCKMODE_CTR, keyBuf, ivBuf);
        AES_processBlockByPolling(plainBuf, encedBuf, 32);
        AES_ini(AES_CRYPTMODE_DEC, AES_KEYSIZE_256, AES_BLOCKMODE_CTR, keyBuf, ivBuf);
        AES_processBlockByPolling(encedBuf, decedBuf, 32);
        printf("\n\nAES Encrypt & Decrypt : 256bit, CTR Mode");
        printf("\n     Key = ");
        PrintBuf(keyBuf, 32);
        printf("\n      IV = ");
        PrintBuf(ivBuf, 16);
        printf("\n   Plain = ");
        PrintBuf(plainBuf, 32);
        printf("\nEncedBuf = ");
        PrintBuf(encedBuf, 32);
        printf("\nDecedBuf = ");
        PrintBuf(decedBuf, 32);
    }
}

/**
  * @brief   Print Buf
  */
static void PrintBuf (uint8_t *pBuf, uint32_t ByteCnt)
{
    for(uint32_t i = 0; i < ByteCnt; i++)
    {
        printf("%02X", pBuf[i]);
    }
}
