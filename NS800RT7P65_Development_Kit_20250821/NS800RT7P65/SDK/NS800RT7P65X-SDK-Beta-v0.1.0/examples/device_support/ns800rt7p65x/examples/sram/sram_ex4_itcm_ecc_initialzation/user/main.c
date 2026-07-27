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
 * v1.0|bilang.xiong|2025/05/20|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"



/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint8_t  sram_buf[256]__attribute__ ((section(".ARM.__at_0x00000000"))) = {0} ;
uint32_t sram_variable __attribute__ ((section(".ARM.__at_0x00000400")));

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void SRAM_back2back(void);
static void ITCM_ECC1BITERR_Handler(void);

/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief   Main function
 * @return  int  Force return 0
 */
int main(void)
{
    uint32_t value = 0;
    /* Initialize device clock and peripherals */
    Device_init();
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    /* Debug information printing */
    printf("\r\nSRAM example 4 itcm ecc initialization !\r\n");

    /*0xe000ef90 updata*/
    value = *(uint32_t*)0xe000ef90;
    *(uint32_t*)0xe000ef90 = value|2;

    /* Enable Sram2 ecc check */
    SRAM_enableRegionEccCtrl (SRAM, ECC_CORE1_ITCM_MEM);

    /* Initialization Itcm */
    for(int i = 0;i<0x10000;i=i+8)
    {
        *(uint64_t*)(0x00000000+i) = (uint64_t)0x00UL;
    }

    /*Config SRAM2ECC1OAD error to Interrupt*/
    SRAM_configChkCr(SRAM,ECC1_CORE1_ITCM_OAD,ECC1_INT);



    /* Clear SRAM2 ECCST1 ECCST2 */
    SRAM_clearStatusFlag(SRAM, SRAM_CORE1_ITCMST1);
    SRAM_clearStatusFlag(SRAM, SRAM_CORE1_ITCMST2);

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(RAM_ECCERR_IRQn, &ITCM_ECC1BITERR_Handler);
    /* Enable the AWK interrupt signals. Enable global interrupts.*/
    Interrupt_enable(RAM_ECCERR_IRQn);

    /* SRAM back2back */
    SRAM_back2back();

    return 0;
}

/**
  * @brief   SRAM back2back function
  */
static void SRAM_back2back(void)
{
    uint64_t* counter = (uint64_t*)&sram_buf[0];
    uint16_t* unalign_val_16 = (uint16_t*)&sram_buf[0x15];
    uint32_t* unalign_val_32 = (uint32_t*)&sram_buf[0x19];
    uint16_t* normal_val_16 = (uint16_t*)&sram_buf[0x20];
    uint32_t* normal_val_32 = (uint32_t*)&sram_buf[0x24];

    uint32_t addr = (uint32_t)&sram_buf;
    if((addr%4) == 0)
    {
        while(1)
        {
            (*counter)++;
            (*unalign_val_16)++;
            (*unalign_val_32)++;
            (*normal_val_16)++;
            (*normal_val_32)++;

            //Delay_us(10);

            if((*unalign_val_16) != (*normal_val_16))
            {
                printf("16 bit-width read error happen!! \r\n");
            }

            if((*unalign_val_32) != (*normal_val_32))
            {
                printf("32 bit-width read error happen! \r\n");
            }

            if(((*counter)%100) == 0)
            {
                printf("running... cnt = %d \r\n", (uint32_t)(*counter));
            }
          //  Delay_us(100);
        }
    }
}

/**
  * @brief   SRAM back2back function
  */
static void ITCM_ECC1BITERR_Handler(void)
{
    SRAM_clearStatusFlag(SRAM, SRAM_CORE1_ITCMST1);
    SRAM_clearStatusFlag(SRAM, SRAM_CORE1_ITCMST2);
    printf("\r\nSRAM example 6 itcm ecc interrupt !\r\n");
    while(1);
}

