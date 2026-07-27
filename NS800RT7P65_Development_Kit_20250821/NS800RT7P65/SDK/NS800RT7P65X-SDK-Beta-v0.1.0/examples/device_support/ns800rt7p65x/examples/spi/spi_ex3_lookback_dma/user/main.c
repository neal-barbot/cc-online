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
__IO uint8_t sData[256] = {0};    // Send data buffer
__IO uint8_t rData[256] = {0};    // Receive data buffer


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void SPI1_init(void);
static void DMA_SramtoSPITransfer(void);
static void DMA_SPItoSramTransfer(void);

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

    /* SPI init */
    SPI1_init();

    /* Debug information printing */
    printf("SPI example 3 loopback dma!\n");

    /* DMA initialize. */
    EDMA_initialize(EDMA2);

    for (int i = 0;i<256;i++)
    {
        sData[i] = i;
    }

    /* DMAMUX2 init */
    DMAMUX_resetAllChannel(DMAMUX2);

    /* DMA2 copy data from sram to spi tx*/
    DMA_SramtoSPITransfer();

    /* DMA2 copy data from spi rx to sram*/
    DMA_SPItoSramTransfer();

    /* Start DMA2 work*/
    SPI_startDMASendAndReceive(SPI1,SPI_DMA_MODE_DUPLEX);

    while(1)
    {
       ;
    }

}

/**
 * @brief  Board SPI1 Initialization.
 * @note   Call this function in the application to initialize the Switch
 *         on the board.
 */
static void SPI1_init(void)
{
    SPI_enableModule(SPI1, ENABLE);
    SPI_setConfig(SPI1, 200000000, SPI_PROT_POL0PHA0, SPI_MASTER_MODE, SPI_FULL_DUPLEX_COMM_MODE,9600, 31);
    SPI_setSpclkSignalPolarity(SPI1, SPI_PTE_ACTIVE_LOW);
    SPI_setFifoTxtrg(SPI1,0);
    SPI_setFifoRxtrg(SPI1,0);
    SPI_enableLoopback(SPI1);
    SPI_enableModule(SPI1, ENABLE);
}

/**
 * @brief  Board dma sram to spi tx config
 * @note   Call this function in the application to initialize the Switch
 *         on the board.
 */
static void DMA_SramtoSPITransfer(void)
{
    uint8_t channel = 1;
    uint8_t  dma2alwaysonsource = DMAMUX2_SPI1TX_REQ;
    EDMA_CommonConfig edma_config = {.enableContinuousLinkMode = false,
                                    .enableHaltOnError = true,
                                    .enableRoundRobinChnArbitration = false,
                                    .enableRoundRobinGrpArbitration = false,
                                    .enableDebugMode = false,
                                    .enableEmlm = false
                                    };

    EDMA_TransferConfig edma_trans_config = {.channel = channel,
                                            .srcAddr = EDMA_getAbsAddrForMultiCore ((uint32_t ) sData),
                                            .destAddr = (uint32_t )&(SPI1->SPDR),
                                            .srcTransferSize  = EDMA_TRANSFERSIZE1BYTES,
                                            .destTransferSize = EDMA_TRANSFERSIZE1BYTES,
                                            .srcOffset = 1,
                                            .destOffset = 0,
                                            .minorLoopBytes = 1,
                                            .majorLoopCounts = 256/1,
                                            .slast = 0,
                                            .dlast = 0,
                                            .enMajorInt = false,//true,
                                            .enDreq = true,
                                            .enTrigger = false,//true,
                                            .enErrInt = true,
                                            .startMode = true,
                                           };


    DMAMUX_setSource(DMAMUX2, channel, dma2alwaysonsource);
    DMAMUX_enableChannel(DMAMUX2, channel);

    EDMA_configModule(EDMA2, &edma_config);
    EDMA_configChannel(EDMA2, &edma_trans_config);
    EDMA_startTransfer(EDMA2,channel);
}

/**
 * @brief  Board dma SPI to SRAM Rx config
 * @note   Call this function in the application to initialize the Switch
 *         on the board.
 */
static void DMA_SPItoSramTransfer(void)
{
    uint8_t channel = 2;
    uint8_t  dma2_alwayson_source = DMAMUX2_SPI1RX_REQ;
    EDMA_CommonConfig edma_config = {.enableContinuousLinkMode = false,
                                    .enableHaltOnError = true,
                                    .enableRoundRobinChnArbitration = false,
                                    .enableRoundRobinGrpArbitration = false,
                                    .enableDebugMode = false,
                                    .enableEmlm = false
                                };

    EDMA_TransferConfig edma_trans_config = {.channel = channel,
                                            .srcAddr = (uint32_t )&(SPI1->SPDR),
                                            .destAddr = (uint32_t )EDMA_getAbsAddrForMultiCore ((uint32_t ) rData),
                                            .srcTransferSize  = EDMA_TRANSFERSIZE1BYTES,
                                            .destTransferSize = EDMA_TRANSFERSIZE1BYTES,
                                            .srcOffset = 0,
                                            .destOffset = 1,
                                            .minorLoopBytes = 1,
                                            .majorLoopCounts = 256/1,
                                            .slast = 0,
                                            .dlast = 0,
                                            .enMajorInt = false,//true,
                                            .enDreq = true,
                                            .enTrigger = false,//true,
                                            .enErrInt = true,
                                            .startMode = true,
                                             };

    DMAMUX_setSource(DMAMUX2, channel, dma2_alwayson_source);
    DMAMUX_enableChannel(DMAMUX2, channel);

    EDMA_configModule(EDMA2, &edma_config);
    EDMA_configChannel(EDMA2, &edma_trans_config);
    EDMA_startTransfer(EDMA2,channel);
}


