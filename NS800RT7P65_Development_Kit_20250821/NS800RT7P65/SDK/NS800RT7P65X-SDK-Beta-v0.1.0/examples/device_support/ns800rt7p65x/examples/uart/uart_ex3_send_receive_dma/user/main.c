/**
 * @file       main.c
 * @author     zhenght
 * @version    v1.0.0
 * @date       2025/05/23
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|zhenght|2025/05/23|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define UART_DATA_LENGTH    (10)
#define ENABLE_PARITY       (0U)
#define CHN_UART_RECV       (0U)
#define CHN_UART_SEND       (1U)
#define ENABLE_CACHE_WT_WB  (1U)    /* Set macro to 1 if wt/wb caching is enabled */

/*******************************************************************************
 * Variables
 ******************************************************************************/
UART_TypeDef *uart = UART2;

uint8_t txBuff[UART_DATA_LENGTH];
uint8_t rxBuff[UART_DATA_LENGTH];


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void uart_init(UART_TypeDef *uart);
static void DMA_uarttosram(uint8_t channel);
static void DMA_sramtouart(uint8_t channel);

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
    /* UART Initialization */
    uart_init(uart);
    /* Enable DMA request for receiver */
    UART_setRxDmaCmd(UART2, true);
    /* Sets DMA request for transmitter */
    UART_setTxDmaCmd(UART2, true);
    /* DMA initialize */
    EDMA_initialize(EDMA2);
    /* DMAMUX Initialize */
    DMAMUX_configModule(DMAMUX2);
    /* DMA uart to sram transfer */
    DMA_uarttosram(CHN_UART_RECV);
    /* DMA sram to uart transfer */
    DMA_sramtouart(CHN_UART_SEND);
    /* Debug information printing */
    printf("UART ex3 send and receive data by dma mode!\n");

    /* Loop indefinitely */
    while (1)
    {
        /* DMA channel enable */
        EDMA_startTransfer(EDMA2, CHN_UART_RECV);
        /* Wait for DMA transfer to complete */
        while(!DMA_getChannelDoneFlags(EDMA2, CHN_UART_RECV)){;}
        EDMA_clearChannelStatusDoneFlags(EDMA2, CHN_UART_RECV);
        #if ENABLE_CACHE_WT_WB
            /* To ensure data consistency */
            SCB_InvalidateDCache_by_Addr((void *)rxBuff, UART_DATA_LENGTH);
        #endif
        printf("UART receive data :\n");
        for (uint32_t i = 0U; i < UART_DATA_LENGTH; i++)
        {
            printf("0x%02X, ", rxBuff[i]);
        }
        printf("\n");

        printf("UART will transmit data :\n");
        for (uint32_t i = 0U; i < UART_DATA_LENGTH; i++)
        {
            txBuff[i] = (uint8_t)rand();
            printf("0x%02X, ", txBuff[i]);
        }
        printf("\n");
        #if ENABLE_CACHE_WT_WB
            /* To ensure data consistency */
            SCB_CleanDCache_by_Addr((void *)txBuff, UART_DATA_LENGTH);
        #endif
        /* DMA channel enable */
        EDMA_startTransfer(EDMA2, CHN_UART_SEND);
        /* Wait for DMA transfer to complete */
        while(!DMA_getChannelDoneFlags(EDMA2, CHN_UART_SEND)){;}
        EDMA_clearChannelStatusDoneFlags(EDMA2, CHN_UART_SEND);
        /* Wait for UART transmission to complete */
        while(!UART_getStatusFlag(UART2, UART_TX_COMPLETE)){;}
    }
}

/**
 * @brief   Initialize uart function
 */
static void uart_init(UART_TypeDef *uart)
{
    /* UART2 RX pinmux control */
    GPIO_setPinConfig(GPIO_39_SCIB_RX);
    GPIO_setAnalogMode(GPIO_39, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_39, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_39, GPIO_QUAL_SYNC);
    GPIO_setDirectionMode(GPIO_39, GPIO_DIR_MODE_IN);

    /* UART2 TX pinmux control */
    GPIO_setPinConfig(GPIO_38_SCIB_TX);
    GPIO_setAnalogMode(GPIO_38, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_38, GPIO_PIN_TYPE_STD);
    GPIO_setDriveLevel(GPIO_38, GPIO_DRV_MAX);
    GPIO_setDirectionMode(GPIO_38, GPIO_DIR_MODE_OUT);

    /* Reset uart before configure it */
    UART_resetModule(uart);

    /* Set baudrate */
    UART_setBaud(uart, 230400);

#if ENABLE_PARITY
    /* Set the number of bits per char in UART controller */
    UART_setBitCountPerChar(uart, UART_8_BITS_PER_CHAR, true);

    /* Sets the type of parity */
    UART_setParityMode(uart, UART_PAR_ODD);
#else
    /* Set the number of bits per char in UART controller */
    UART_setBitCountPerChar(uart, UART_8_BITS_PER_CHAR, false);
#endif

    /* Set the number of stop bits */
    UART_setStopBitCount(uart, UART_ONE_STOP_BIT);

    /* Set MSB bit reverses the order of the bits */
    UART_setMSB(uart, false);

    /* Enable transmitter */
    UART_enableTxModule(uart);

    /* Enable receiver */
    UART_enableRxModule(uart);
}

/**
  * @brief   DMA UART to sram transfer function
  */
static void DMA_uarttosram (uint8_t channel)
{
    EDMA_CommonConfig edma_config = {
        .enableContinuousLinkMode = 0,
        .enableHaltOnError = 1,
        .enableRoundRobinGrpArbitration = 0,
        .enableRoundRobinChnArbitration = 0,
        .enableDebugMode = 0,
        .enableEmlm = 0
    };

    EDMA_TransferConfig edma_trans_config = {
        .channel = channel,
        .srcAddr = (uint32_t)(&UART2->DATA),
        .destAddr = (uint32_t)rxBuff,
        .srcTransferSize  = EDMA_TRANSFERSIZE1BYTES,
        .destTransferSize = EDMA_TRANSFERSIZE1BYTES,
        .srcOffset = 0,
        .destOffset = 1,
        .minorLoopBytes = 1,
        .majorLoopCounts = UART_DATA_LENGTH,
        .slast = 0,
        .dlast = -1 * UART_DATA_LENGTH,
        .enMajorInt = 0,
        .enDreq = 1,
        .enTrigger = 0,
        .enErrInt = 0,
        .startMode = 1
    };

    DMAMUX_setSource(DMAMUX2, channel, DMAMUX2_UART2_RX_REQ);
    DMAMUX_enableChannel(DMAMUX2, channel);
    EDMA_configModule(EDMA2, &edma_config);
    EDMA_configChannel(EDMA2, &edma_trans_config);
}

/**
  * @brief   DMA sram to UART transfer function
  */
static void DMA_sramtouart (uint8_t channel)
{
    EDMA_CommonConfig edma_config = {
        .enableContinuousLinkMode = 0,
        .enableHaltOnError = 1,
        .enableRoundRobinGrpArbitration = 0,
        .enableRoundRobinChnArbitration = 0,
        .enableDebugMode = 0,
        .enableEmlm = 0
    };

    EDMA_TransferConfig edma_trans_config = {
        .channel = channel,
        .srcAddr = (uint32_t)txBuff,
        .destAddr = (uint32_t)(&UART2->DATA),
        .srcTransferSize  = EDMA_TRANSFERSIZE1BYTES,
        .destTransferSize = EDMA_TRANSFERSIZE1BYTES,
        .srcOffset = 1,
        .destOffset = 0,
        .minorLoopBytes = 1,
        .majorLoopCounts = UART_DATA_LENGTH,
        .slast = -1 * UART_DATA_LENGTH,
        .dlast = 0,
        .enMajorInt = 0,
        .enDreq = 1,
        .enTrigger = 0,
        .enErrInt = 0,
        .startMode = 1
    };

    DMAMUX_setSource(DMAMUX2, channel, DMAMUX2_UART2_TX_REQ);
    DMAMUX_enableChannel(DMAMUX2, channel);
    EDMA_configModule(EDMA2, &edma_config);
    EDMA_configChannel(EDMA2, &edma_trans_config);
}
