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
uint8_t  sram_buf[256]__attribute__ ((section(".ARM.__at_0x20100000"))) = {0} ;
uint32_t sram_variable __attribute__ ((section(".ARM.__at_0x20100400")));

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void SRAM_back2back(void);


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
    printf("\r\nSRAM example 1 Back to Back!\r\n");


    /* SRAM back2back */
    SRAM_back2back();

    return 0;
}

/**
  * @brief   SRAM back2back function
  */
void SRAM_back2back(void)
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

            Delay_us(10);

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
            Delay_us(10000);
        }
    }
}


