/**
 * @file       main.c
 * @author     wangyi
 * @version    v1.0.0
 * @date       2025/04/09
 * @brief      This example sets up ADCA channel to convert. The results
 *             will be transferred by the DMA into a buffer in RAM.
 *
 *             External   Connections
 *              - A9 pin should be connected to signal to convert
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|wangyi|2025/04/09|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DMA1_channel_0     0

/*******************************************************************************
 * Variables
 ******************************************************************************/
volatile uint16_t adcBuffer[8] __attribute__((aligned(4)));
volatile uint16_t adcResultMean;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void adcA_ISR(void);
void DMA_adcToBuffer(void);
void DMA1_ISR(void);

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
    /* Board Initialization */
    Board_init();
    /* Peripheral Initialization */
    peripheral_init();
    /* DMA1 Initialization */
    EDMA_initialize(EDMA1);
    DMA_adcToBuffer();
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(ADCA_CONV_IRQn, &adcA_ISR);
    /* Enable the ADCA interrupt signals. Enable global interrupts.*/
    Interrupt_enable(ADCA_CONV_IRQn);
    /* Interrupt handler function registration. */
    Interrupt_register(EDMA1_CH0_IRQn, &DMA1_ISR);
    /* Enable the EDMA1_INT_0_IRQn interrupt signals. Enable global interrupts.*/
    Interrupt_enable(EDMA1_CH0_IRQn);
    /* Loop indefinitely */
    while(1)
    {
    }
}

/**
 * @brief   adcA ISR
 */
void adcA_ISR(void)
{
    /* Clear the interrupt flag */
    ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    /* Check if overflow has occurred */
    if(true == ADC_getInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1))
    {
        ADC_clearInterruptOverflowStatus(myADC0_BASE, ADC_INT_NUMBER1);
        ADC_clearInterruptStatus(myADC0_BASE, ADC_INT_NUMBER1);
    }
}

/**
 * @brief   DMA1 channel 0 ISR
 */
void DMA1_ISR(void)
{
    uint16_t adcResultSum = 0;
    uint16_t index = 0;
    /*Invalidate the cache of the memory area where the array is located. */
    SCB_InvalidateDCache_by_Addr(adcBuffer, 8);
    for(index = 0;index < 8; index++)
    {
        adcResultSum += adcBuffer[index];
    }
    adcResultMean = adcResultSum/8;
//    DMA_clearChannelStatusIntFlags(DMA1, 0);
//    DMA_clearChannelStatusDoneFlags(DMA1, 0);
}

/**
 * @brief   DMA1 channel 0 configurations
 */
void DMA_adcToBuffer(void)
{
    EDMA_CommonConfig edma_config = {.enableContinuousLinkMode = 0,
                                    .enableHaltOnError = 1,
                                    .enableRoundRobinChnArbitration = 0,
                                    .enableDebugMode = 0,
                                    .enableEmlm = 0
                                };

    EDMA_TransferConfig edma_trans_config = {.channel = DMA1_channel_0,
                                            .srcAddr = (uint32_t)ADCARESULT_BASE,
                                            .destAddr = (uint32_t)(void *)adcBuffer,
                                            .srcTransferSize  = EDMA_TRANSFERSIZE2BYTES,
                                            .destTransferSize = EDMA_TRANSFERSIZE2BYTES,
                                            .srcOffset = 0,
                                            .destOffset = 2,
                                            .minorLoopBytes = 2,
                                            .majorLoopCounts = 8,
                                            .slast = 0,
                                            .dlast = -16,
                                            .enMajorInt = 1,
                                            .enDreq = 0,
                                            .enTrigger = 0,
                                            .enErrInt = 0,
                                            .startMode = 1
                                        };

    for(uint16_t i=0;i<8;i++)
    {
        adcBuffer[i] = 0x0000;
    }
    DMAMUX_configModule(DMAMUX1);
    DMAMUX_setSource(DMAMUX1, DMA1_channel_0, DMAMUX1_ADCA1_REQ);
    DMAMUX_enableChannel(DMAMUX1, DMA1_channel_0);

   EDMA_configModule(EDMA1, &edma_config);
    EDMA_configChannel(EDMA1, &edma_trans_config);
    EDMA_startTransfer(EDMA1, DMA1_channel_0);
}
