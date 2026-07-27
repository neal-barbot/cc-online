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
#define DELAY_1S                  (1000UL)
#define I2C_DATA_LENGTH           (8UL)
#define DEVICE_ADDRESS            (0x10UL)
#define EDMA2_CHANNEL_MASTER_RX    (0U)
#define EDMA2_CHANNEL_MASTER_TX    (1U)
#define EDMA2_CHANNEL_SLAVE_RX     (2U)
#define EDMA2_CHANNEL_SLAVE_TX     (3U)


/*******************************************************************************
 * Variables
 ******************************************************************************/
I2C_TypeDef *hi2cMaster = I2C1;
I2C_TypeDef *hi2cSlave  = I2C2;

uint16_t masterTxBuff[I2C_DATA_LENGTH];
uint16_t masterRxBuff[I2C_DATA_LENGTH] = {0};
uint16_t masterTxBuffCache[I2C_DATA_LENGTH + 3U];
uint16_t slaveTxRxBuff[I2C_DATA_LENGTH];
uint16_t *pTxBuf;
uint16_t *pRxBuf;
uint16_t gRxCnt;
uint16_t gTxCnt;
__IO uint8_t errFlag = false;
__IO uint32_t counter = 0;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void I2C_masterPortInit (void);
static void I2C_slavePortInit (void);
static void I2C_masterInit (I2C_TypeDef *i2c);
static void I2C_slaveInit (I2C_TypeDef *i2c);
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
    /* I2C master initialization */
    I2C_masterInit(hi2cMaster);
    I2C_slaveInit(hi2cSlave);
    I2C_setMasterDmaRequst(hi2cMaster, I2C_MASTER_DMA_TXRX);
    I2C_setSlaveDmaRequst(hi2cSlave,  I2C_SLAVE_DMA_TXRX);

    /* DMA initialize */
    EDMA_init();

    /* Debug information printing */
    printf("I2C ex8 transmit/receive by dma mode!\n");

    /* Loop indefinitely */
    while (1)
    {
        /*-------------------------------------------------------------------*
         * Master transmit and slave receive                                 *
         * ------------------------------------------------------------------*/

        printf("\r\n----------------------------------------------\r\n");
        printf("\r\nI2C example -- Master transfer and slave receive.\r\n\r\n");

        /* Prepare master data */
        printf("\r\nMaster will Transmit data :\r\n");
        for (uint32_t i = 0U; i < I2C_DATA_LENGTH; i++)
        {
            masterTxBuff[i] = (uint8_t)rand();
            masterTxBuffCache[1 + i] = masterTxBuff[i];
            printf("0x%02x  ", masterTxBuff[i]);
        }
        printf("\r\n");

        /* Prepare master command */
        masterTxBuffCache[0] = I2C_COMMAND_START_EXPACK | DEVICE_ADDRESS;
        masterTxBuffCache[1 + I2C_DATA_LENGTH] = I2C_COMMAND_STOP;

        /* Config master/slave I2C DMA channel, prepare slave receive and mastert ransmit data */
        EDMA_rxConfig(EDMA2_CHANNEL_SLAVE_RX, (uint32_t)&hi2cSlave->SRDR, (uint32_t)&slaveTxRxBuff, I2C_DATA_LENGTH);
        EDMA_txConfig(EDMA2_CHANNEL_MASTER_TX, (uint32_t)&masterTxBuffCache, (uint32_t)&hi2cMaster->MTDR, I2C_DATA_LENGTH + 2);

        /* Start master/slave DMA */
        EDMA_startTransfer(EDMA2, EDMA2_CHANNEL_SLAVE_RX);
        EDMA_startTransfer(EDMA2, EDMA2_CHANNEL_MASTER_TX);

        /* Wait for the master I2C DMA transmission to be completed. */
        while (!DMA_getChannelDoneFlags(EDMA2, EDMA2_CHANNEL_SLAVE_RX)) {;}
        EDMA_clearChannelStatusDoneFlags(EDMA2, EDMA2_CHANNEL_SLAVE_RX);

        /* Invalidate the cache of the memory area where the array is located. */
        SCB_InvalidateDCache_by_Addr(slaveTxRxBuff, sizeof(slaveTxRxBuff));

        /* Compare slave receive data */
        printf("\r\nSlave has  received data :\r\n");
        for (uint32_t i = 0U; i < I2C_DATA_LENGTH; i++)
        {
            if (i == 0) slaveTxRxBuff[i] &= 0xFFU;
            printf("0x%02x  ", slaveTxRxBuff[i]);
            if (slaveTxRxBuff[i] != masterTxBuff[i])
            {
                errFlag = true;
            }
        }
        printf("\r\n\r\n");

        if (errFlag)
        {
            printf("Compare Data Error!\r\n");
            break;
        }

        /*-------------------------------------------------------------------*
         * Master receive and slave transmit                                 *
         * ------------------------------------------------------------------*/

        printf("\r\n----------------------------------------------\r\n");
        printf("\r\nI2C example -- Master receive and slave transfer.\r\n\r\n");

        printf("\r\nSlave will Transmit data :\r\n");
        for (uint32_t i = 0U; i < I2C_DATA_LENGTH; i++)
        {
            printf("0x%02x  ", slaveTxRxBuff[i]);
        }
        printf("\r\n");

        /* Prepare master command */
        masterTxBuffCache[0] = I2C_COMMAND_START_EXPACK | DEVICE_ADDRESS | I2C_DIRECTION_READ;
        masterTxBuffCache[1] = I2C_COMMAND_RXDATA | (I2C_DATA_LENGTH - 1);
        masterTxBuffCache[2] = I2C_COMMAND_STOP;

        /* Config master/slave I2C DMA channel, prepare slave receive and master transmit receive data */
        EDMA_txConfig(EDMA2_CHANNEL_SLAVE_TX, (uint32_t)&slaveTxRxBuff, (uint32_t)&hi2cSlave->STDR, I2C_DATA_LENGTH);
        EDMA_txConfig(EDMA2_CHANNEL_MASTER_TX, (uint32_t)&masterTxBuffCache, (uint32_t)&hi2cMaster->MTDR, 3U);
        EDMA_rxConfig(EDMA2_CHANNEL_MASTER_RX, (uint32_t)&hi2cMaster->MRDR, (uint32_t)&masterRxBuff, I2C_DATA_LENGTH);

        /* Start master/slave DMA */
        EDMA_startTransfer(EDMA2, EDMA2_CHANNEL_SLAVE_TX);
        EDMA_startTransfer(EDMA2, EDMA2_CHANNEL_MASTER_RX);
        EDMA_startTransfer(EDMA2, EDMA2_CHANNEL_MASTER_TX);

        /* Wait for the master I2C DMA receive to be completed. */
        while (!DMA_getChannelDoneFlags(EDMA2, EDMA2_CHANNEL_MASTER_RX)) {;}
        EDMA_clearChannelStatusDoneFlags(EDMA2, EDMA2_CHANNEL_MASTER_RX);

        /* Invalidate the cache of the memory area where the array is located. */
        SCB_InvalidateDCache_by_Addr(masterRxBuff, sizeof(masterRxBuff));

        /* Compare master receive data */
        printf("\r\nMaster has  received data :\r\n");
        for (uint32_t i = 0U; i < I2C_DATA_LENGTH; i++)
        {
            printf("0x%02x  ", masterRxBuff[i]);
            if (masterRxBuff[i] != masterTxBuff[i])
            {
                errFlag = true;
            }
        }
        printf("\r\n\r\n");

        if (errFlag)
        {
            printf("Compare Data Error!\r\n");
            break;
        }

        if (++counter >= 100UL)
        {
            counter = 0;
            GPIO_togglePin(BOARD_LED1_PIN);
        }
    }

    /* If Error Into Here */
    I2C_sendStop(hi2cMaster);
    while (1)
    {
        GPIO_togglePin(BOARD_LED1_PIN);
        GPIO_togglePin(BOARD_LED2_PIN);
        Delay_ms(100);
    }

}

/**
 * @brief   Initialize I2C master port function
 */
static void I2C_masterPortInit (void)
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
}

/**
 * @brief   Initialize I2C slave port function
 */
static void I2C_slavePortInit (void)
{
    /* I2C2 SCL pinmux control */
    GPIO_setPinConfig(GPIO_3_I2CB_SCL);
    GPIO_setAnalogMode(GPIO_3, GPIO_ANALOG_DISABLED);
    //GPIO_setPadConfig(GPIO_3, GPIO_PIN_TYPE_OD);
    GPIO_setPadConfig(GPIO_3, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_3, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_3, GPIO_DIR_MODE_IN);
    /* I2C2 SDA pinmux control */
    GPIO_setPinConfig(GPIO_2_I2CB_SDA);
    GPIO_setAnalogMode(GPIO_2, GPIO_ANALOG_DISABLED);
    //GPIO_setPadConfig(GPIO_2, GPIO_PIN_TYPE_OD);
    GPIO_setPadConfig(GPIO_2, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_0, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_2, GPIO_DIR_MODE_IN);
}

/**
 * @brief   Initialize I2C master function
 */
static void I2C_masterInit (I2C_TypeDef *i2c)
{
    /* Init master I2C port */
    I2C_masterPortInit();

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
    I2C_configMasterBaudRate(i2c, RCC_getPclk2_4Frequency(), 100000UL);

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
 * @brief   Initialize I2C slave function
 */
static void I2C_slaveInit (I2C_TypeDef *i2c)
{
    /* Init slave I2C port */
    I2C_slavePortInit();

    /* Reset module before configuring it. */
    I2C_resetSlave(i2c);

    /* Configure slave own address and match mode. */
    I2C_configSlaveAddressMatch(i2c, I2C_SLAVE_MATCHMODE_ADDR0_7B, DEVICE_ADDRESS, 0x00);

    /* Disable slave General Call address match */
    /* Disable slave SMBus Alert match */
    I2C_setSlaveGeneralCall(i2c, I2C_SLAVE_GENERALCALL_DISABLE);
    I2C_setSlaveSMBusAlert(i2c, I2C_SLAVE_SMBUSALERT_DISABLE);

    /* Set slave Tx Rx expand config */
    I2C_setSlaveTxRxExpand(i2c, I2C_SLAVE_TXFLAGCFG_NEED2SEND, I2C_SLAVE_RXDATACFG_DATA);

    /* Disable ignore nack */
    I2C_setSlaveIgnoreNack(i2c, I2C_SLAVE_IGNORENACK_DISABLE);

    /* Configure slave ack_stall/tx_stall/rx_stall/address_stall. */
    I2C_setSlaveStall(i2c, I2C_SLAVE_ACKSTALL_DISABLE, I2C_SLAVE_TXSTALL_ENABLE,
                           I2C_SLAVE_RXSTALL_ENABLE, I2C_SLAVE_ADRSTALL_DISABLE);

    /* Configure SCL and SDA filter. The width is equal to FILTSDA+3 cycles of functional clock.
       And set FILTSCL/FILTSDA to 0 disables the fileter, so the min value is 4. */
    I2C_setSalveGlitchFilter(i2c, I2C_SLAVE_FILTER_PCLK4, I2C_SLAVE_FILTER_PCLK4, I2C_SLAVE_FLTDOZEOFF_ENABLE);

    /* Configure data valid clk. The clk is equal to FILTSCL+DATAVD+3 cycles of functional clock.
       So the min value is FILTSCL+3. */
    I2C_setSlaveDataValid(i2c, 0U);

    /* Configure clock hold clk. The clk is equal to CLKHOLD+3 cycles of functional clock.
       So the min value is 3. */
    I2C_setSlaveClkHold(i2c, I2C_SLAVE_CLKHOLD_PCLK3);

    /* Ack by default. */
    I2C_sendSlaveResponse(i2c, I2C_SLAVE_RESPONSE_ACK);

    /* Clear all flags. */
    I2C_clearSlaveStatusFlags(i2c, (uint32_t)I2C_SLAVE_FLAG_CLEAR);

    /* enable slave module */
    I2C_enableSlaveModule(i2c);
}

/**
  * @brief   Initialize DMA function
  */
static void EDMA_init (void)
{
    EDMA_CommonConfig   initDmaConfig;

    /* Config DMA channel for I2C1 DMA RX/TX request */
    DMAMUX_setSource(DMAMUX2, EDMA2_CHANNEL_MASTER_RX, DMAMUX2_I2C1_RX_REQ);
    DMAMUX_setSource(DMAMUX2, EDMA2_CHANNEL_MASTER_TX, DMAMUX2_I2C1_TX_REQ);
    DMAMUX_enableChannel(DMAMUX2, EDMA2_CHANNEL_MASTER_RX);
    DMAMUX_enableChannel(DMAMUX2, EDMA2_CHANNEL_MASTER_TX);

    /* Config DMA channel for I2C2 DMA RX/TX request */
    DMAMUX_setSource(DMAMUX2, EDMA2_CHANNEL_SLAVE_RX, DMAMUX2_I2C2_RX_REQ);
    DMAMUX_setSource(DMAMUX2, EDMA2_CHANNEL_SLAVE_TX, DMAMUX2_I2C2_TX_REQ);
    DMAMUX_enableChannel(DMAMUX2, EDMA2_CHANNEL_SLAVE_RX);
    DMAMUX_enableChannel(DMAMUX2, EDMA2_CHANNEL_SLAVE_TX);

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
