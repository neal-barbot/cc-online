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
#define DELAY_1S            (1000UL)
#define OPTION_APP1SIGNADDR (FLASH_OPTIONBYTES1_STARTADDR + 0x90UL)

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

    /* Maintain OptionBytes */
    FLASH_maintainOptionBytes();

    /* Debug information printing */
    printf("\n\nOptionFlash Erase and Write demonstrate!\n");

    /* Loop indefinitely */
    while (1)
    {
        Delay_ms(2000UL);

        /* Print Option_APP1_Sign memery befor erase */
        printf("\n\n===============================================\n");
        printf("Option_APP1_Sign before modify:\n");
        PrintBuf((uint8_t*)OPTION_APP1SIGNADDR, 16UL);
        printf("\n");

        /* Modify optionflash */
        uint8_t  writeBuf[16UL];
        for (uint32_t i = 0UL; i < 16UL; i++)
        {
            writeBuf[i] = rand() & 0xFFUL;
        }
        SCB_DisableICache();
        SCB_DisableDCache();
        uint32_t writeFlag = FLASH_modifyOptionBytes(OPTION_APP1SIGNADDR, writeBuf, 16UL);
        SCB_EnableDCache();
        SCB_EnableICache();
        printf("Modify optionbytes to :\n");
        PrintBuf(writeBuf, 16UL);
        if (writeFlag != 0UL)
        {
            printf("Modify optionbytes success.");
        }
        else
        {
            printf("Modify optionbytes fail.");
        }
        printf("Option_APP1_Sign after modify:\n");
        PrintBuf((uint8_t*)OPTION_APP1SIGNADDR, 16UL);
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
