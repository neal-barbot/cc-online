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
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#include "main.h"
#include "flexcan_config.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/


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
    printf("----------------------------------------------\r\n");
    printf("\r\nFlexcan ex4 can rx legacy fifo!\r\n");

    /*-------------------------------------------------------------*/
    /* FLEXCAN init config */
    /*-------------------------------------------------------------*/
    printf("----------------------------------------------\r\n");
    printf("\r\nFlexcan init config\r\n");

    FLEXCAN_initGpio();
    FLEXCAN_initConfig();

    printf("----------------------------------------------\r\n");
    printf("\r\nFlexcan receive start\r\n");
    printf("----------------------------------------------\r\n");

    /* Loop indefinitely */
    while(1)
    {
        GPIO_togglePin(BOARD_LED1_PIN);
        GPIO_togglePin(BOARD_LED2_PIN);
        Delay_ms(100);

        /* judge whether the rx message is tranmsitted via dma */
        while (EDMA2->TCD[0].BITER_ELINKNO.BIT.DONE != 0)
        {
            /* NOTE: Due to the default enabling of DCACHE,
               User must pay attention to the DCACHE coherency when using DMA,
               Manual DCACHE flushing is required. */
            SCB_InvalidateDCache_by_Addr(dmaDataBuf, sizeof(dmaDataBuf));

            /* clear DMA done flag for the next trigger */
            CLEAR_BIT(EDMA2->TCD[0].BITER_ELINKNO.WORDVAL, EDMA_TCD_BITER_ELINKNO_DONE);
            for(uint8_t i = 0; i < 4; i++)
            {
                printf("data[%d] = %x\r\n", i, dmaDataBuf[i]);
            }
            printf("----------------------------------------------\r\n");
            memset((uint32_t *)dmaDataBuf, 0, sizeof(dmaDataBuf));
        }
    }
}
