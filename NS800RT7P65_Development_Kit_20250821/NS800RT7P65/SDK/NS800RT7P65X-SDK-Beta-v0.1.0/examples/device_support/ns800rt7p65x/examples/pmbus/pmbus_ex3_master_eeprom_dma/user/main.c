/**
  * @file       main.c
  * @author     Favian
  * @version    v1.0.0
  * @date       2025/05/30
  * @brief      The objective of this example is to communicate with EEPROM
  *             by DMA way. This example provide Cross-page operation for EEPROM.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther |Date     |Describe
  * -------|-------|---------|-----------------
  * v1.0.0 |Favian |2025/5/30|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define myPMBUS            (PMBUS)
#define DELAY_1S           (1000UL)
#define I2C_DATA_LENGTH    (16UL)
#define DEVICE_PAGESIZE    (8UL)
#define DEVICE_ADDRESS     (0xA0UL)    /* For EEPROM (AT24C02) */
//#define DEVICE_ADDRESS     (0x80UL)    /* For SoftEEPROM (i2c_ex4_slave_(soft)eeprom_polling or i2c_ex5_slave_(soft)eeprom_interrupt) */

#define EDMA2_CHANNEL_PMBUS_RX    (0U)
#define EDMA2_CHANNEL_PMBUS_TX    (1U)

/**
  * @brief  Macro definitions about PMBUS SCL Minimum Constant Values.
  *         These minimum high and low times are in nanoseconds.
  *         They represent the minimum amount of time a bus signal must remain
  *         either high or low to be interpreted as a logical high or low as per
  *         the I2C bus protocol.
  *         These values are used in conjunction with an I2C input clock frequency
  *         to determine the correct values to be written to the clock count registers.
  */
#define PMBUS_SS_MIN_SCL_HIGH    (4000U)
#define PMBUS_SS_MIN_SCL_LOW     (4700U)

typedef struct eeprom_t eeprom_t;
struct eeprom_t
{
    PMBUS_TypeDef *hi2c;
    uint16_t page_size;
    uint16_t address;
    uint8_t state;
    bool (*isReady)(eeprom_t *dev);
    void (*writePage)(eeprom_t *dev, uint16_t address, uint16_t *buffer, uint16_t length);
    void (*writeData)(eeprom_t *dev, uint16_t address, uint16_t *buffer, uint16_t length);
    void (*readData)(eeprom_t *dev, uint16_t address, uint8_t *buffer, uint16_t length);
};


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t subAddr = 5;
eeprom_t heeprom;
uint16_t masterTxBuff[I2C_DATA_LENGTH];
uint8_t masterRxBuff[I2C_DATA_LENGTH];


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void PMBUS_init (void);
static void EDMA_init (void);
static void eeprom_init (eeprom_t *dev, uint16_t deviceAddress, uint16_t page_size);
static void eeprom_writeData (eeprom_t *dev ,uint16_t address, uint16_t *buffer, uint16_t length);
static void PMBUS_eeprom_writePage (eeprom_t *dev, uint16_t address, uint16_t *buffer, uint16_t length);
static void PMBUS_eeprom_readData (eeprom_t *dev, uint16_t address, uint8_t *buffer, uint16_t length);
static bool PMBUS_eeprom_isDeviceReady (eeprom_t *dev);
static void PMBUS_TxData_DMA (eeprom_t *dev, uint16_t *buffer, uint16_t length);
static void PMBUS_RxData_DMA (eeprom_t *dev, uint8_t *buffer, uint16_t length);
static void error_handle(void);


/*******************************************************************************
 * Functions
 ******************************************************************************/
/**
  * @brief  Main function
  * @return int  Force return 0
  */
int main (void)
{
    /* Initialize device clock and peripherals */
    Device_init();
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();
    /* PMBUS Initialization */
    PMBUS_init();
    /* EEPROM controler Initialization */
    eeprom_init(&heeprom, DEVICE_ADDRESS, DEVICE_PAGESIZE);
    /* EDMA Initialization */
    EDMA_init();

    /* Debug information printing */
    printf("PMBUS ex1 master read/write EEPROM by polling mode!\n");

    srand(0);
    /* Loop indefinitely */
    while (1)
    {
        printf("\r\n----------------------------------------------\r\n");
        printf("\r\nI2C example -- Master transfer.\r\n");

        for (uint16_t i = 0; i < I2C_DATA_LENGTH; i++)
        {
            masterTxBuff[i] = (uint8_t)rand();
            printf("0x%02x  ", masterTxBuff[i]);
        }
        printf("\r\n");

        /*-------------------------------------------------------------*/
        /* Master send data to slave */
        /*-------------------------------------------------------------*/
        while (false == heeprom.isReady(&heeprom))
        {
        }
        heeprom.writeData(&heeprom, subAddr, masterTxBuff, I2C_DATA_LENGTH);
        printf("\r\nPMBUS Master Transmit Over!\r\n");

        /*-------------------------------------------------------------*/
        /* Master receive data form slave */
        /*-------------------------------------------------------------*/
        while (false == heeprom.isReady(&heeprom))
        {
        }
        heeprom.readData(&heeprom, subAddr, masterRxBuff, I2C_DATA_LENGTH);
        printf("\r\nPMBUS Master Receive Over!\r\n");

        /* Invalidate the cache of the memory area where the array is located. */
        SCB_InvalidateDCache_by_Addr(masterRxBuff, I2C_DATA_LENGTH);

        /*-------------------------------------------------------------*/
        /* Compare Data */
        /*-------------------------------------------------------------*/
        printf("\r\nMaster has  received data :\r\n");
        for (uint32_t i = 0U; i < I2C_DATA_LENGTH; i++)
        {
            printf("0x%02x  ", masterRxBuff[i] & 0xFFU);
            if ((masterRxBuff[i] & 0xFFU) != (masterTxBuff[i] & 0xFFU))
            {
                printf("Compare Data Error!\r\n");
                error_handle();
            }
        }

        /* Modify subAddress */
        subAddr += I2C_DATA_LENGTH;
        if (subAddr >= 256UL - I2C_DATA_LENGTH)
        {
            subAddr = 5UL;
            GPIO_togglePin(BOARD_LED1_PIN);
        }
    }
}

/**
  * @brief  There are errors occurred.
  */
static void error_handle(void)
{
    while (1)
    {
        GPIO_togglePin(BOARD_LED1_PIN);
        GPIO_togglePin(BOARD_LED2_PIN);
        Delay_ms(100);
    }
}

/**
  * @brief  Initialize PMBUS function
  */
static void PMBUS_init (void)
{
    /* GPIO Configuration */
    GPIO_setPinConfig(GPIO_92_PMB_SDA);
    GPIO_setDirectionMode(GPIO_92, GPIO_DIR_MODE_OUT);
    GPIO_setPadConfig(GPIO_92, GPIO_PIN_TYPE_OD | GPIO_PIN_TYPE_PULLUP);
    GPIO_setAnalogMode(GPIO_92, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_14_PMB_SCL);
    GPIO_setDirectionMode(GPIO_14, GPIO_DIR_MODE_OUT);
    GPIO_setPadConfig(GPIO_14, GPIO_PIN_TYPE_OD | GPIO_PIN_TYPE_PULLUP);
    GPIO_setAnalogMode(GPIO_14, GPIO_ANALOG_DISABLED);

    /* PMBUS Configuration */
    uint32_t ic_clk = RCC_getPclk2_4Frequency() / 1000000;
    uint16_t ss_scl_high, ss_scl_low;
    ss_scl_high = ((uint16_t) (((PMBUS_SS_MIN_SCL_HIGH * ic_clk) / 1000) + 1));
    ss_scl_low = ((uint16_t) (((PMBUS_SS_MIN_SCL_LOW * ic_clk) / 1000) + 1));

    PMBUS_disable(myPMBUS);
    PMBUS_disableInterrupt(myPMBUS, PMBUS_INT_ALL);
    PMBUS_setSclCount(myPMBUS, PMBUS_SPEED_STANDARD, PMBUS_SCL_HIGH, ss_scl_high);
    PMBUS_setSclCount(myPMBUS, PMBUS_SPEED_STANDARD, PMBUS_SCL_LOW, ss_scl_low);
    PMBUS_setSpeedMode(myPMBUS, PMBUS_SPEED_STANDARD);
    PMBUS_setMasterAddressMode(myPMBUS, PMBUS_ADDRESS_7BIT);
    PMBUS_enableRestart(myPMBUS);
    PMBUS_setWorkMode(myPMBUS, PMBUS_WORK_MASTER);
    PMBUS_setTxMode(myPMBUS, PMBUS_TX_TARGET);
    PMBUS_setTargetAddress(myPMBUS, DEVICE_ADDRESS >> 1);
    PMBUS_setTxThreshold(myPMBUS, 0);
    PMBUS_enable(myPMBUS);
    PMBUS_enableDMA(myPMBUS, PMBUS_DMA_TX | PMBUS_DMA_RX);
}

/**
  * @brief  Initialize DMA function
  */
static void EDMA_init (void)
{
    EDMA_CommonConfig   initDmaConfig;

    /* Config DMA channel for I2C1 DMA RX/TX request */
    DMAMUX_setSource(DMAMUX2, EDMA2_CHANNEL_PMBUS_RX, DMAMUX2_PMBUS_RX_REQ);
    DMAMUX_setSource(DMAMUX2, EDMA2_CHANNEL_PMBUS_TX, DMAMUX2_PMBUS_TX_REQ);
    DMAMUX_enableChannel(DMAMUX2, EDMA2_CHANNEL_PMBUS_RX);
    DMAMUX_enableChannel(DMAMUX2, EDMA2_CHANNEL_PMBUS_TX);

    initDmaConfig.enableContinuousLinkMode       = false;
    initDmaConfig.enableHaltOnError              = true;
    initDmaConfig.enableRoundRobinChnArbitration = false;
    initDmaConfig.enableDebugMode                = false;
    initDmaConfig.enableEmlm                     = false;

    EDMA_initialize(EDMA2);
    EDMA_configModule(EDMA2, &initDmaConfig);
}

/**
  * @brief  Initialize EEPROM soft handler.
  *
  * @param  dev             handler block pointer that EEPROM.
  * @param  deviceAddress   7bit device adress.
  * @param  page_size       page size.
  */
static void eeprom_init (eeprom_t *dev, uint16_t deviceAddress, uint16_t page_size)
{
    dev->hi2c = PMBUS;
    dev->address = deviceAddress;
    dev->page_size = page_size;
    dev->writeData = eeprom_writeData;
    dev->writePage = PMBUS_eeprom_writePage;
    dev->readData = PMBUS_eeprom_readData;
    dev->isReady = PMBUS_eeprom_isDeviceReady;
}

/**
  * @brief  This function Start a Read operation to EEPROM device.
  *
  * @param  dev     handler block pointer that EEPROM device.
  * @param  address sub-adress that need to operate.
  * @param  buffer  buffer pointer.
  * @param  length  data length.
  */
static void PMBUS_eeprom_readData (eeprom_t *dev, uint16_t address, uint8_t *buffer, uint16_t length)
{
    PMBUS_TxData_DMA(dev, (uint16_t *)&address, 0x01);
    PMBUS_RxData_DMA(dev, (uint8_t *)buffer, length);

    PMBUS_abort(dev->hi2c);

    while ((PMBUS_INT_TX_ABRT | PMBUS_INT_STOP_DET) !=
            (PMBUS_getInterruptStatus(dev->hi2c) & (PMBUS_INT_TX_ABRT | PMBUS_INT_STOP_DET)))
    {
    }
    PMBUS_clearInterruptStatus(dev->hi2c, PMBUS_INT_TX_ABRT | PMBUS_INT_STOP_DET);
}

/**
  * @brief  This function Start a Write operation in the EEPROM.
  *
  * @param  dev     handler block pointer that EEPROM.
  * @param  address sub-adress that need to operate.
  * @param  buffer  buffer pointer.
  * @param  length  data length.
  */
static void eeprom_writeData (eeprom_t *dev ,uint16_t address, uint16_t *buffer, uint16_t length)
{
    uint16_t start = 0;
    uint16_t startCount = 0, PageNumber = 0, FinalCount = 0;

    if ((address % dev->page_size) == 0)
    {
        startCount = 0;
        PageNumber = length / dev->page_size;
        FinalCount = length % dev->page_size;
    }
    else
    {
        start = address % dev->page_size;

        if (((start + length) / dev->page_size) == 0)
        {
            startCount = length;
            PageNumber = 0;
            FinalCount = 0;
        }
        else
        {
            startCount = dev->page_size - start;
            PageNumber = (length - startCount) / dev->page_size;
            FinalCount = (length - startCount) % dev->page_size;
        }
    }

    if (startCount)
    {
        dev->writePage(dev, address, buffer, startCount);

        address += startCount;
        buffer  += startCount;

        while (false == dev->isReady(dev))
        {
        }
    }

    while (PageNumber--)
    {
        dev->writePage(dev, address, buffer, dev->page_size);

        address += dev->page_size;
        buffer  += dev->page_size;

        while (false == dev->isReady(dev))
        {
        }
    }

    if (FinalCount)
    {
        dev->writePage(dev, address, buffer, FinalCount);
    }
}

/**
  * @brief  This function Start a Page Write cycle in the EEPROM.
  *
  * @note   Do not support cross-page operation.
  * @param  dev     handler block pointer that EEPROM.
  * @param  address sub-adress that need to operate.
  * @param  buffer  buffer pointer.
  * @param  length  data length.
  */
static void PMBUS_eeprom_writePage (eeprom_t *dev, uint16_t address, uint16_t *buffer, uint16_t length)
{
    PMBUS_TxData_DMA(dev, (uint16_t *)&address, 0x01);
    PMBUS_TxData_DMA(dev, (uint16_t *)buffer, length);

    while (!(PMBUS_STATUS_TFE & PMBUS_getStatus(dev->hi2c)))
    {
    }

    PMBUS_abort(dev->hi2c);

    while ((PMBUS_INT_TX_ABRT | PMBUS_INT_STOP_DET) !=
            (PMBUS_getInterruptStatus(dev->hi2c) & (PMBUS_INT_TX_ABRT | PMBUS_INT_STOP_DET)))
    {
    }
    PMBUS_clearInterruptStatus(dev->hi2c, PMBUS_INT_TX_ABRT | PMBUS_INT_STOP_DET);
}

/**
  * @brief  This function sent data by polling way.
  *
  * @param  dev     handler block pointer that EEPROM.
  * @param  buffer  buffer pointer.
  * @param  length  data length.
  */
static void PMBUS_TxData_DMA (eeprom_t *dev, uint16_t *buffer, uint16_t length)
{
    EDMA_TransferConfig transDmaConfig;

    /* config the corresponding dma channel */
    transDmaConfig.channel          = EDMA2_CHANNEL_PMBUS_TX;
    transDmaConfig.srcAddr          = EDMA_getAbsAddrForMultiCore((uint32_t)buffer);
    transDmaConfig.destAddr         = (uint32_t)&dev->hi2c->DATA_CMD;
    transDmaConfig.srcTransferSize  = EDMA_TRANSFERSIZE2BYTES;
    transDmaConfig.destTransferSize = EDMA_TRANSFERSIZE2BYTES;
    transDmaConfig.srcOffset        = 2;    /* Byte */
    transDmaConfig.destOffset       = 0;
    transDmaConfig.slast            = -((int32_t)length);
    transDmaConfig.dlast            = 0;
    transDmaConfig.minorLoopBytes   = 2;    /* Byte */
    transDmaConfig.majorLoopCounts  = length;
    transDmaConfig.enMajorInt       = true;
    transDmaConfig.enDreq           = true;
    transDmaConfig.enTrigger        = false;
    transDmaConfig.enErrInt         = false;
    transDmaConfig.startMode        = true;

    EDMA_configChannel(EDMA2, &transDmaConfig);
    EDMA_startTransfer(EDMA2, EDMA2_CHANNEL_PMBUS_TX);
    while (!DMA_getChannelDoneFlags(EDMA2, EDMA2_CHANNEL_PMBUS_TX)) { }
    EDMA_clearChannelStatusDoneFlags(EDMA2, EDMA2_CHANNEL_PMBUS_TX);
}

/**
  * @brief  This function read data by polling way.
  *
  * @param  dev     handler block pointer that EEPROM.
  * @param  buffer  buffer pointer.
  * @param  length  data length.
  */
static void PMBUS_RxData_DMA (eeprom_t *dev, uint8_t *buffer, uint16_t length)
{
    uint16_t ReadStatus = 0x100;
    EDMA_TransferConfig transDmaConfig;

    /* config the corresponding TX dma channel */
    transDmaConfig.channel          = EDMA2_CHANNEL_PMBUS_TX;
    transDmaConfig.srcAddr          = EDMA_getAbsAddrForMultiCore((uint32_t)&ReadStatus);
    transDmaConfig.destAddr         = (uint32_t)&dev->hi2c->DATA_CMD;
    transDmaConfig.srcTransferSize  = EDMA_TRANSFERSIZE2BYTES;
    transDmaConfig.destTransferSize = EDMA_TRANSFERSIZE2BYTES;
    transDmaConfig.srcOffset        = 0;    /* Byte */
    transDmaConfig.destOffset       = 0;
    transDmaConfig.slast            = -((int32_t)length);
    transDmaConfig.dlast            = 0;
    transDmaConfig.minorLoopBytes   = 2;    /* Byte */
    transDmaConfig.majorLoopCounts  = length;
    transDmaConfig.enMajorInt       = true;
    transDmaConfig.enDreq           = true;
    transDmaConfig.enTrigger        = false;
    transDmaConfig.enErrInt         = false;
    transDmaConfig.startMode        = true;

    EDMA_configChannel(EDMA2, &transDmaConfig);

    /* config the corresponding RX dma channel */
    transDmaConfig.channel          = EDMA2_CHANNEL_PMBUS_RX;
    transDmaConfig.srcAddr          = (uint32_t)&dev->hi2c->DATA_CMD;
    transDmaConfig.destAddr         = EDMA_getAbsAddrForMultiCore((uint32_t)buffer);
    transDmaConfig.srcTransferSize  = EDMA_TRANSFERSIZE1BYTES;
    transDmaConfig.destTransferSize = EDMA_TRANSFERSIZE1BYTES;
    transDmaConfig.srcOffset        = 0;    /* Byte */
    transDmaConfig.destOffset       = 1;
    transDmaConfig.slast            = 0;
    transDmaConfig.dlast            = -((int32_t)length);
    transDmaConfig.minorLoopBytes   = 1;    /* Byte */
    transDmaConfig.majorLoopCounts  = length;
    transDmaConfig.enMajorInt       = true;
    transDmaConfig.enDreq           = true;
    transDmaConfig.enTrigger        = false;
    transDmaConfig.enErrInt         = false;
    transDmaConfig.startMode        = true;

    EDMA_configChannel(EDMA2, &transDmaConfig);

    EDMA_startTransfer(EDMA2, EDMA2_CHANNEL_PMBUS_TX);
    EDMA_startTransfer(EDMA2, EDMA2_CHANNEL_PMBUS_RX);
    while (!DMA_getChannelDoneFlags(EDMA2, EDMA2_CHANNEL_PMBUS_TX)) { }
    while (!DMA_getChannelDoneFlags(EDMA2, EDMA2_CHANNEL_PMBUS_RX)) { }
    EDMA_clearChannelStatusDoneFlags(EDMA2, EDMA2_CHANNEL_PMBUS_TX);
    EDMA_clearChannelStatusDoneFlags(EDMA2, EDMA2_CHANNEL_PMBUS_RX);
}

/**
  * @brief  This function judged EEPROM device whether ready by polling way.
  *
  * @param  dev handler block pointer that EEPROM.
  * @return Ready statu.
  */
static bool PMBUS_eeprom_isDeviceReady (eeprom_t *dev)
{
    PMBUS_write(dev->hi2c, 0);
    while (!(PMBUS_STATUS_MST_HOLD_TFE & PMBUS_getStatus(dev->hi2c)))
    {
        if ((PMBUS_INT_TX_ABRT | PMBUS_INT_STOP_DET) ==
            (PMBUS_getInterruptStatus(dev->hi2c) & (PMBUS_INT_TX_ABRT | PMBUS_INT_STOP_DET)))
        {
            PMBUS_clearInterruptStatus(dev->hi2c, PMBUS_INT_TX_ABRT | PMBUS_INT_STOP_DET);
            return false;
        }
    }

    PMBUS_abort(dev->hi2c);
    while ((PMBUS_INT_TX_ABRT | PMBUS_INT_STOP_DET) !=
            (PMBUS_getInterruptStatus(dev->hi2c) & (PMBUS_INT_TX_ABRT | PMBUS_INT_STOP_DET)))
    {
    }
    __DSB();
    PMBUS_clearInterruptStatus(dev->hi2c, PMBUS_INT_TX_ABRT | PMBUS_INT_STOP_DET);
    return true;
}
