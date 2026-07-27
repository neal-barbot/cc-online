/**
 * @file       main.c
 * @author     Haven-X
 * @version    v1.0.0
 * @date       2025/05/22
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Haven-X|2025/05/22|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)
#define I2C_DATA_LENGTH    (8UL)
#define DEVICE_ADDRESS     (0xA0UL)  /* For EEPROM (AT24C02) */
//#define DEVICE_ADDRESS     (0x80UL)    /* For SoftEEPROM (i2c_ex4_slave_(soft)eeprom_polling or i2c_ex5_slave_(soft)eeprom_interrupt) */
#define EDMA2_CHANNEL_I2C1_RX       (0U)
#define EDMA2_CHANNEL_I2C1_TX       (1U)


/*******************************************************************************
 * Variables
 ******************************************************************************/
I2C_TypeDef *hi2c = I2C1;

uint16_t masterTxBuff[I2C_DATA_LENGTH];
uint16_t masterRxBuff[I2C_DATA_LENGTH] = {0};
uint16_t masterTxBuffCache[I2C_DATA_LENGTH + 3U];
uint16_t *pTxBuf;
uint16_t *pRxBuf;
uint16_t gRxCnt;
uint16_t gTxCnt;
uint32_t subAddr = 0;
__IO I2C_Status status = I2C_STATUS_SUCCESS;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void I2C_init (I2C_TypeDef *i2c);
static void EDMA_init (void);
static void EDMA_txConfig (uint32_t channel, uint32_t srcAddr, uint32_t dstAddr, uint32_t size);
static void EDMA_rxConfig (uint32_t channel, uint32_t srcAddr, uint32_t dstAddr, uint32_t size);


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
    /* I2C Initialization */
    I2C_init(hi2c);
    I2C_setMasterDmaRequst(hi2c, I2C_MASTER_DMA_TXRX);

    /* DMA initialize */
    EDMA_init();

    /* Debug information printing */
    printf("I2C ex3 master read/write eeprom by dma mode!\n");

    /* Loop indefinitely */
    while (1)
    {
        printf("\r\n----------------------------------------------\r\n");
        printf("\r\nI2C example -- Master transfer.\r\n\r\n");

        /*-------------------------------------------------------------*/
        /* Prepare Data */
        /*-------------------------------------------------------------*/
        printf("\r\nMaster will Transmit data :\r\n");
        for (uint32_t i = 0U; i < I2C_DATA_LENGTH; i++)
        {
            masterTxBuff[i] = (uint8_t)rand();
            printf("0x%02x  ", masterTxBuff[i]);
        }
        printf("\r\n");

        /*-------------------------------------------------------------*/
        /* Master send data to slave */
        /*-------------------------------------------------------------*/
        /* Prepare Command */
        masterTxBuffCache[0] = I2C_COMMAND_START_EXPACK | DEVICE_ADDRESS;
        masterTxBuffCache[1] = subAddr;
        for (uint32_t i = 0U; i < I2C_DATA_LENGTH; i++)
        {
            masterTxBuffCache[2 + i] = masterTxBuff[i];
        }
        masterTxBuffCache[2 + I2C_DATA_LENGTH] = I2C_COMMAND_STOP;

        /* Config DMA channel, start commond and data transmission */
        EDMA_txConfig(EDMA2_CHANNEL_I2C1_TX, (uint32_t)&masterTxBuffCache, (uint32_t)&hi2c->MTDR, I2C_DATA_LENGTH + 3);
        EDMA_startTransfer(EDMA2, EDMA2_CHANNEL_I2C1_TX);
        /* Wait for the DMA transmission to be completed. */
        while (!DMA_getChannelDoneFlags(EDMA2, EDMA2_CHANNEL_I2C1_TX)) {;}
        EDMA_clearChannelStatusDoneFlags(EDMA2, EDMA2_CHANNEL_I2C1_TX);
        printf("\r\nI2C Master Transmit Over!\r\n");

        /*-------------------------------------------------------------*/
        /* Wait EEPROM Ready */
        /*-------------------------------------------------------------*/
        I2C_isDeviceReady(hi2c, DEVICE_ADDRESS, 1000UL);

        /*-------------------------------------------------------------*/
        /* Master receive data form slave */
        /*-------------------------------------------------------------*/
        /* Config DMA channel, start data receive */
        EDMA_rxConfig(EDMA2_CHANNEL_I2C1_RX, (uint32_t)&hi2c->MRDR, (uint32_t)&masterRxBuff, I2C_DATA_LENGTH);
        EDMA_startTransfer(EDMA2, EDMA2_CHANNEL_I2C1_RX);

        /* Prepare Command */
        masterTxBuffCache[0] = I2C_COMMAND_START_EXPACK | DEVICE_ADDRESS;
        masterTxBuffCache[1] = subAddr;
        masterTxBuffCache[2] = I2C_COMMAND_START_EXPACK | DEVICE_ADDRESS | I2C_DIRECTION_READ;
        masterTxBuffCache[3] = I2C_COMMAND_RXDATA | (I2C_DATA_LENGTH - 1);
        masterTxBuffCache[4] = I2C_COMMAND_STOP;

        /* Config DMA channel, start command transmission */
        EDMA_txConfig(EDMA2_CHANNEL_I2C1_TX, (uint32_t)&masterTxBuffCache, (uint32_t)&hi2c->MTDR, 5);
        EDMA_startTransfer(EDMA2, EDMA2_CHANNEL_I2C1_TX);
        /* Wait for the DMA transmission to be completed. */
        while (!DMA_getChannelDoneFlags(EDMA2, EDMA2_CHANNEL_I2C1_TX)) {;}
        EDMA_clearChannelStatusDoneFlags(EDMA2, EDMA2_CHANNEL_I2C1_TX);

        /* Wait for the DMA receive to be completed. */
        while (!DMA_getChannelDoneFlags(EDMA2, EDMA2_CHANNEL_I2C1_RX)) {;}
        EDMA_clearChannelStatusDoneFlags(EDMA2, EDMA2_CHANNEL_I2C1_RX);
        printf("\r\nI2C Master Receive Over!\r\n");

        /* Invalidate the cache of the memory area where the array is located. */
        SCB_InvalidateDCache_by_Addr(masterRxBuff, I2C_DATA_LENGTH);

        /*-------------------------------------------------------------*/
        /* Compare Data */
        /*-------------------------------------------------------------*/
        printf("\r\nMaster has  received data :\r\n");
        for (uint32_t i = 0U; i < I2C_DATA_LENGTH; i++)
        {
            printf("0x%02x  ", masterRxBuff[i]);
            if (masterRxBuff[i] != masterTxBuff[i])
            {
                status = I2C_STATUS_BUSY;
            }
        }
        printf("\r\n\r\n");

        if (status)
        {
            printf("Compare Data Error!\r\n");
            break;
        }

        /* Modify subAddress */
        subAddr += 8UL;
        if (subAddr >= 256UL)
        {
            subAddr = 0UL;
            GPIO_togglePin(BOARD_LED1_PIN);
        }
    }

    /* If Error Into Here */
    I2C_sendStop(hi2c);
    while (1)
    {
        GPIO_togglePin(BOARD_LED1_PIN);
        GPIO_togglePin(BOARD_LED2_PIN);
        Delay_ms(100);
    }

}

/**
 * @brief   Initialize I2C function
 */
static void I2C_init (I2C_TypeDef *i2c)
{
    /* I2C1 SCL pinmux control */
    GPIO_setPinConfig(GPIO_1_I2CA_SCL);
    GPIO_setAnalogMode(GPIO_1, GPIO_ANALOG_DISABLED);
    //GPIO_setPadConfig(GPIO_1, GPIO_PIN_TYPE_OD);
    GPIO_setPadConfig(GPIO_1, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_1, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_1, GPIO_DIR_MODE_IN);
    /* I2C1 SDA pinmux control */
    GPIO_setPinConfig(GPIO_0_I2CA_SDA);
    GPIO_setAnalogMode(GPIO_0, GPIO_ANALOG_DISABLED);
    //GPIO_setPadConfig(GPIO_0, GPIO_PIN_TYPE_OD);
    GPIO_setPadConfig(GPIO_0, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_0, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_0, GPIO_DIR_MODE_IN);

    /* Reset module before configuring it. */
    I2C_resetMaster(i2c);

    /* Disable debug mode */
    /* Disable doze mode */
    I2C_disableMasterDebug(i2c);
    I2C_disableMasterDoze(i2c);

    /* Set master water marks. */
    I2C_setMasterWatermarks(i2c, I2C_MASTER_WATERMARK_0, I2C_MASTER_WATERMARK_0);

    /* Configure master glitch filters.
       And set FILTSDA to 0 disables the fileter, so the min value is 1. */
    I2C_setMasterGlitchFilter(i2c, I2C_MASTER_FILTER_PCLK1, I2C_MASTER_FILTER_PCLK1);

    /* Configure baudrate after the SDA/SCL glitch filter setting,
       since the baudrate calculation needs them as parameter. */
    I2C_configMasterBaudRate(i2c, RCC_getPclk2_4Frequency(), 400000UL);

    /* Configure bus idle timeouts after baudrate setting.
       The value is equal to BUSIDLE cycles of functional clock divided by prescaler.
       And set BUSIDLE to 0 disables the fileter, so the min value is 1. */
    I2C_setMasterBusIdleTimeout(i2c, 1U);

    /* Configure pin low timeouts after baudrate setting.
       The value is equal to PINLOW cycles of functional clock divided by prescaler.
       And set PINLOW to 0 disables the fileter, so the min value is 1. */
    I2C_setMasterPinLowTimeout(i2c, I2C_MASTER_PINLOW_SCLSDA, 0U);

    /* Config master data match mode, match code and rxmatchonly. */
    I2C_configMasterDataMatch(i2c, I2C_MASTER_MATCHMODE_DISABLED, 0U, 0U, I2C_MASTER_RXMATCHDATAONLY_DISABLE);

    /* enable master module */
    I2C_enableMasterModule(i2c);
}

/**
  * @brief   Initialize DMA function
  */
static void EDMA_init (void)
{
    EDMA_CommonConfig   initDmaConfig;

    /* Config DMA channel for I2C1 DMA RX/TX request */
    DMAMUX_setSource(DMAMUX2, EDMA2_CHANNEL_I2C1_RX, DMAMUX2_I2C1_RX_REQ);
    DMAMUX_setSource(DMAMUX2, EDMA2_CHANNEL_I2C1_TX, DMAMUX2_I2C1_TX_REQ);
    DMAMUX_enableChannel(DMAMUX2, EDMA2_CHANNEL_I2C1_RX);
    DMAMUX_enableChannel(DMAMUX2, EDMA2_CHANNEL_I2C1_TX);

    initDmaConfig.enableContinuousLinkMode       = false;
    initDmaConfig.enableHaltOnError              = true;
    initDmaConfig.enableRoundRobinChnArbitration = false;
    initDmaConfig.enableDebugMode                = false;
    initDmaConfig.enableEmlm                     = false;

    EDMA_initialize(EDMA2);
    EDMA_configModule(EDMA2, &initDmaConfig);
}

/**
  * @brief   Config DMA channel for I2C transmission
  */
static void EDMA_txConfig (uint32_t channel, uint32_t srcAddr, uint32_t dstAddr, uint32_t size)
{
    EDMA_TransferConfig transDmaConfig;

    /* config the corresponding dma channel */
    transDmaConfig.channel          = channel;
    transDmaConfig.srcAddr          = srcAddr;
    transDmaConfig.destAddr         = dstAddr;
    transDmaConfig.srcTransferSize  = EDMA_TRANSFERSIZE2BYTES;
    transDmaConfig.destTransferSize = EDMA_TRANSFERSIZE2BYTES;
    transDmaConfig.srcOffset        = 2;    /* Half word */
    transDmaConfig.destOffset       = 0;
    transDmaConfig.slast            = -((int32_t)size);
    transDmaConfig.dlast            = 0;
    transDmaConfig.minorLoopBytes   = 2;    /* Half word */
    transDmaConfig.majorLoopCounts  = size;
    transDmaConfig.enMajorInt       = true;
    transDmaConfig.enDreq           = true;
    transDmaConfig.enTrigger        = false;
    transDmaConfig.enErrInt         = false;
    transDmaConfig.startMode        = false;

    EDMA_configChannel(EDMA2, &transDmaConfig);
}

/**
  * @brief   Config DMA channel for I2C receive
  */
static void EDMA_rxConfig (uint32_t channel, uint32_t srcAddr, uint32_t dstAddr, uint32_t size)
{
    EDMA_TransferConfig transDmaConfig;

    /* config the corresponding dma channel */
    transDmaConfig.channel          = channel;
    transDmaConfig.srcAddr          = srcAddr;
    transDmaConfig.destAddr         = dstAddr;
    transDmaConfig.srcTransferSize  = EDMA_TRANSFERSIZE2BYTES;
    transDmaConfig.destTransferSize = EDMA_TRANSFERSIZE2BYTES;
    transDmaConfig.srcOffset        = 0;
    transDmaConfig.destOffset       = 2;    /* Half word */
    transDmaConfig.slast            = 0;
    transDmaConfig.dlast            = -((int32_t)size);
    transDmaConfig.minorLoopBytes   = 2;    /* Half word */
    transDmaConfig.majorLoopCounts  = size;
    transDmaConfig.enMajorInt       = true;
    transDmaConfig.enDreq           = true;
    transDmaConfig.enTrigger        = false;
    transDmaConfig.enErrInt         = false;
    transDmaConfig.startMode        = false;

    EDMA_configChannel(EDMA2, &transDmaConfig);
}
