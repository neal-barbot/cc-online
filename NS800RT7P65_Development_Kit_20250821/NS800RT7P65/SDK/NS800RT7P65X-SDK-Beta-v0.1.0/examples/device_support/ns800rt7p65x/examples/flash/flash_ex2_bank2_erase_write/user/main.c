/**
 * @file       main.c
 * @author     Xiacj
 * @version    v1.0.1
 * @date       2025/05/23
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Xiacj|2025/05/23|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "stdlib.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)
#define PAGE512ADDR         (FLASH_BANK2_STARTADDR + 1024UL * 0UL)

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
    printf("\n\nBank2 Erase and Write demonstrate!\n");

    /* Loop indefinitely */
    while (1)
    {
        Delay_ms(2000UL);

        /* Print page512 memery befor erase */
        printf("\n\n===============================================\n");
        printf("Page512 in Bank2 before erase:\n");
        PrintBuf((uint8_t*)PAGE512ADDR, 16UL);
        printf("\n");

        /* Erase mainflash page */
        SCB_DisableICache();
        SCB_DisableDCache();
        uint32_t eraseFlag = FLASH_eraseOnePageInBank2(PAGE512ADDR);
        SCB_EnableDCache();
        SCB_EnableICache();
        if (eraseFlag != 0UL)
        {
            printf("Erase page512 in Bank2 success. ");
        }
        else
        {
            printf("Erase page512 in Bank2 fail. ");
        }
        printf("Page512 in Bank2 after erase:\n");
        PrintBuf((uint8_t*)PAGE512ADDR, 16UL);
        printf("\n");

        /* Write mainflash page */
        uint8_t  writeBuf[16];
        for (uint32_t i = 0UL; i < 16UL; i++)
        {
            writeBuf[i] = rand() & 0xFFUL;
        }
        SCB_DisableICache();
        SCB_DisableDCache();
        uint32_t writeFlag = FLASH_writeBytesToBank2(PAGE512ADDR, writeBuf, 16UL);
        SCB_EnableDCache();
        SCB_EnableICache();
        printf("Write datas:\n");
        PrintBuf(writeBuf, 16UL);
        if (writeFlag != 0UL)
        {
            printf("Write datas success.");
        }
        else
        {
            printf("Write datas fail.");
        }
        printf("Page512 in Bank2 after write:\n");
        PrintBuf((uint8_t*)PAGE512ADDR, 16UL);
    }
}

/**
  * @brief   Print Buf
  */
static void PrintBuf (uint8_t *pBuf, uint32_t ByteCnt)
{
    for (uint32_t i = 0UL; i < ByteCnt; i++)
    {
        printf(" %02X", pBuf[i]);
    }
    printf("\n");
}
