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
#include "lin_config.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define BUFFER_LEN         16U


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint8_t recvBuffer[BUFFER_LEN] = { 0 };
volatile uint8_t g_dmaTransFinish = 0;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void EDMA2_CH0_handler (void);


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
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration.  */
    Interrupt_register(EDMA2_CH0_IRQn, &EDMA2_CH0_handler);
    /* Enable the LIN1 interrupt signals. Enable global interrupts.*/
    Interrupt_enable(EDMA2_CH0_IRQn);
    /* LIN Pin Intialization */
    LIN_initPin();

    LIN_initUartRecvDma();

    DMA_init();

    DMA_config(recvBuffer, BUFFER_LEN);

    DMA_startTransfer();
    /* Debug information printing */
    printf("LIN example 14 uart mode receive dma start!\n");

    /* Loop indefinitely */
    while (1)
    {
        if (g_dmaTransFinish == 1)
        {
            printf("Uart recv: ");
            for(uint8_t n=0; n<BUFFER_LEN; n++)
            {
                printf("%02x ", recvBuffer[n]);
            }
            printf("\r\n");

            g_dmaTransFinish = 0;
        }
    }
}

void EDMA2_CH0_handler (void)
{
    SCB_InvalidateDCache_by_Addr(recvBuffer, BUFFER_LEN);

    EDMA_clearChannelStatusIntFlags(EDMA2, 0);
    EDMA_clearChannelStatusDoneFlags(EDMA2, 0);

    DMA_startTransfer();

    g_dmaTransFinish = 1;
}

