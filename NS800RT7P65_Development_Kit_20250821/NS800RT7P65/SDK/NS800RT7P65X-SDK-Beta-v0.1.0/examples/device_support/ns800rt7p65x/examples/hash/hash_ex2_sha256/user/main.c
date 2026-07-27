/**
 * @file       main.c
 * @author     Xiacj
 * @version    v1.0.1
 * @date       2025/03/26
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Xiacj|2025/03/26|Modify this file.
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
    printf("HASH SHA256 demonstrate!\n");

    /* Loop indefinitely */
    while (1)
    {
        Delay_ms(2000);

        /* Prepare data tobe calced */
        uint8_t msgBuf[128];
        uint8_t hashBuf[32];
        uint32_t byteCnt = (rand() % 128) + 1;
        for (uint32_t i = 0; i < byteCnt; i++)
        {
            msgBuf[i] = rand() & 0xFF;
        }

        /* calc SHA1 */
        HASH_ini(AESHASH_OPERATIONMODE_SHA256);
        HASH_processMessageByPolling(msgBuf, hashBuf, byteCnt);
        printf("\n\n   Msg = ");
        PrintBuf(msgBuf, byteCnt);
        printf("\nSHA256 = ");
        PrintBuf(hashBuf, 32);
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
