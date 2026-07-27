/**
  * @file       main.c
  * @author     Favian
  * @version    v1.0.0
  * @date       2025/05/29
  * @brief      The objective of this example is to communicate with EEPROM device
  *             by interrupt way. This example provide Cross-page operation for EEPROM device.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther |Date     |Describe
  * -------|-------|---------|-----------------
  * v1.0.0 |Favian |2025/5/29|create this file.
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
//#define DEVICE_ADDRESS     (0x80UL)  /* For SoftEEPROM (pmbus_ex4_slave_(soft)eeprom_interrupt) */
#define I2C_DIR_WRITE      (0x0UL)
#define I2C_DIR_READ       (0x1UL)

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

typedef enum
{
    EEPROM_IDLE = 0,
    EEPROM_SUBADDRESS,
    EEPROM_WRITE,
    EEPROM_READ,
    EEPROM_STOP,
    EEPROM_ERROR,
} eeprom_state_t;

typedef struct eeprom_t eeprom_t;
typedef struct eeprom_transfer_t eeprom_transfer_t;

struct eeprom_transfer_t
{
    uint8_t *pData;          /*<! Initialization for buffer ptr at this communication. It also will be modified by isr. */
    uint16_t pos_InPage;     /*<! Initialization for the position of EEPROM's inner page.  It also will be modified by isr. */
    uint16_t sub_address;    /*<! Initialization for sub_address of EEPROM device. It also will be modified by isr. */
    uint32_t txcount;        /*<! Initialization for write-count to DATA_CMD register which in PMBUS. It also will be modified by isr. */
    uint32_t rxcount;        /*<! Initialization for read-count from EEPROM device. It also will be modified by isr. */
};

struct eeprom_t
{
    PMBUS_TypeDef *hi2c;
    uint8_t dir;                      /*<! Initialization for direction to EEPROM device */
    uint16_t page_size;
    uint16_t address;
    volatile eeprom_state_t state;
    volatile uint32_t err_code;

    volatile eeprom_transfer_t transferBackUp;
    volatile eeprom_transfer_t transfer;

    void (*writeData)(eeprom_t *dev, uint16_t address, uint8_t *buffer, uint16_t length);
    void (*readData)(eeprom_t *dev, uint16_t address, uint8_t *buffer, uint16_t length);
};


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t subAddr = 5;
eeprom_t heeprom;
uint8_t masterTxBuff[I2C_DATA_LENGTH];
uint8_t masterRxBuff[I2C_DATA_LENGTH];


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void PMBUS_init (void);
static void PMBUS_irq_handler(void);
static void eeprom_init (eeprom_t *dev, uint16_t deviceAddress, uint16_t page_size);
static void PMBUS_eeprom_writeData (eeprom_t *dev ,uint16_t address, uint8_t *buffer, uint16_t length);
static void PMBUS_eeprom_readData (eeprom_t *dev, uint16_t Address, uint8_t *Buffer, uint16_t length);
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

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(PMBUS_IRQn, &PMBUS_irq_handler);
    /* Enable the I2C1 Master interrupt signals. Enable global interrupts.*/
    Interrupt_enable(PMBUS_IRQn);

    /* Debug information printing */
    printf("PMBUS ex2 master read/write EEPROM by interrupt mode!\n");

    srand(0);
    /* Loop indefinitely */
    while (1)
    {
        printf("\r\n----------------------------------------------\r\n");
        printf("\r\nPMBUS example -- Master transfer.\r\n");

        for (uint16_t i = 0; i < I2C_DATA_LENGTH; i++)
        {
            masterTxBuff[i] = (uint8_t)rand();
            printf("0x%02x  ", masterTxBuff[i]);
        }
        printf("\r\n");

        /*-------------------------------------------------------------*/
        /* Master send data to slave */
        /*-------------------------------------------------------------*/
        heeprom.writeData(&heeprom, subAddr, masterTxBuff, I2C_DATA_LENGTH);
        while ((EEPROM_IDLE != heeprom.state) && (EEPROM_ERROR != heeprom.state)) { }
        if (EEPROM_ERROR == heeprom.state)
        {
            error_handle();
        }
        printf("\r\nPMBUS Master Transmit Over!\r\n");

        /*-------------------------------------------------------------*/
        /* Master receive data form slave */
        /*-------------------------------------------------------------*/
        heeprom.readData(&heeprom, subAddr, masterRxBuff, I2C_DATA_LENGTH);
        while ((EEPROM_IDLE != heeprom.state) && (EEPROM_ERROR != heeprom.state)) { }
        if (EEPROM_ERROR == heeprom.state)
        {
            error_handle();
        }
        printf("\r\nPMBUS Master Receive Over!\r\n");

        /*-------------------------------------------------------------*/
        /* Compare Data */
        /*-------------------------------------------------------------*/
        printf("\r\nMaster has  received data :\r\n");
        for (uint32_t i = 0U; i < I2C_DATA_LENGTH; i++)
        {
            printf("0x%02x  ", masterRxBuff[i]);
            if (masterRxBuff[i] != masterTxBuff[i])
            {
                printf("Compare Data Error!\r\n");
                error_handle();
            }
        }
        /* Modify subAddress */
        subAddr += I2C_DATA_LENGTH;
        if (subAddr > 256UL - I2C_DATA_LENGTH)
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
    dev->writeData = PMBUS_eeprom_writeData;
    dev->readData = PMBUS_eeprom_readData;
}

/**
  * @brief  This function Start a Read operation in EEPROM.
  *
  * @param  dev     handler block pointer that EEPROM.
  * @param  address sub-adress that need to operate.
  * @param  buffer  buffer pointer.
  * @param  length  data length.
  */
static void PMBUS_eeprom_readData (eeprom_t *dev, uint16_t address, uint8_t *buffer, uint16_t length)
{
    volatile eeprom_transfer_t *transfer = &dev->transfer;

    dev->err_code = 0;
    dev->state = EEPROM_SUBADDRESS;
    dev->dir = I2C_DIR_READ;
    transfer->sub_address = address;
    transfer->pData = buffer;
    transfer->txcount = length;
    transfer->rxcount = length;
    transfer->pos_InPage = address % dev->page_size;
    heeprom.transferBackUp = *transfer;
    PMBUS_clearInterruptStatus(dev->hi2c, PMBUS_INT_ALL);
    PMBUS_enableInterrupt(dev->hi2c,
        PMBUS_INT_TX_EMPTY | PMBUS_INT_RX_FULL |
        PMBUS_INT_TX_ABRT  | PMBUS_INT_RX_OVER |
        PMBUS_INT_RX_UNDER | PMBUS_INT_TX_OVER |
        PMBUS_INT_SCL_LOW  | PMBUS_INT_STOP_DET);
}

/**
  * @brief  This function Start a Write operation in the EEPROM.
  *
  * @param  dev     handler block pointer that EEPROM device.
  * @param  address sub-adress that need to operate.
  * @param  buffer  buffer pointer.
  * @param  length  data length.
  */
static void PMBUS_eeprom_writeData (eeprom_t *dev ,uint16_t address, uint8_t *buffer, uint16_t length)
{
    volatile eeprom_transfer_t *transfer = &dev->transfer;

    dev->err_code = 0;
    dev->state = EEPROM_SUBADDRESS;
    dev->dir = I2C_DIR_WRITE;
    transfer->sub_address = address;
    transfer->pData = buffer;
    transfer->txcount = length;
    transfer->rxcount = 0;
    transfer->pos_InPage = address % dev->page_size;
    heeprom.transferBackUp = *transfer;
    PMBUS_clearInterruptStatus(dev->hi2c, PMBUS_INT_ALL);
    PMBUS_enableInterrupt(dev->hi2c,
        PMBUS_INT_TX_EMPTY | PMBUS_INT_RX_FULL |
        PMBUS_INT_TX_ABRT  | PMBUS_INT_RX_OVER |
        PMBUS_INT_RX_UNDER | PMBUS_INT_TX_OVER |
        PMBUS_INT_SCL_LOW  | PMBUS_INT_STOP_DET);
}

/**
  * @brief  PMBUS master interrupt service routine
  */
static void PMBUS_irq_handler (void)
{
    uint32_t interrupt = PMBUS_getMaskedInterruptStatus(myPMBUS);
    volatile eeprom_transfer_t *transfer = &heeprom.transfer;
    uint32_t clearInterrupts = 0;

    /* check error interrupts first */
    if (interrupt & (PMBUS_INT_TX_ABRT | PMBUS_INT_RX_OVER | PMBUS_INT_SCL_LOW))
    {
        if (interrupt & PMBUS_INT_TX_ABRT)
        {
            heeprom.state = EEPROM_STOP;
            heeprom.transfer = heeprom.transferBackUp;
            heeprom.err_code = PMBUS_INT_TX_ABRT;
            clearInterrupts = PMBUS_INT_TX_ABRT;
        }
        else if (interrupt & PMBUS_INT_RX_OVER)
        {
            heeprom.err_code = PMBUS_INT_RX_OVER;
            clearInterrupts = PMBUS_INT_RX_OVER;
            heeprom.state = EEPROM_ERROR;
        }
        else if (interrupt & PMBUS_INT_SCL_LOW)
        {
            heeprom.err_code = PMBUS_INT_SCL_LOW;
            clearInterrupts = PMBUS_INT_SCL_LOW;
            heeprom.state = EEPROM_ERROR;
        }
    }
    /* Rx full interrupt */
    else if (interrupt & PMBUS_INT_RX_FULL)
    {
        /* read rx data */
        uint32_t rxcount = PMBUS_getRxFifoLevel(heeprom.hi2c);
        for (uint32_t i = 0; i < rxcount; i++)
        {
            *transfer->pData++ = PMBUS_read(heeprom.hi2c);
        }
        transfer->rxcount -= rxcount;
        transfer->pos_InPage += rxcount;
        if (transfer->pos_InPage >= heeprom.page_size)
        {
            transfer->pos_InPage = 0;
        }
    }
    /* Tx empty interrupt */
    else if (interrupt & PMBUS_INT_TX_EMPTY)
    {
        uint32_t txcount = PMBUS_TXFIFO_DEPTH - PMBUS_getTxFifoLevel(heeprom.hi2c);

        switch (heeprom.state)
        {
        case EEPROM_READ:
        {
            /* continue perform rx */
            uint32_t real_txcount = MIN(transfer->txcount, txcount);
            if (real_txcount > 0)
            {
                for (uint32_t i = 0; i < (real_txcount - 1); i++)
                {
                    PMBUS_issueRead(heeprom.hi2c);
                }
                if (transfer->txcount == real_txcount)
                {
                    PMBUS_writeCmd(heeprom.hi2c, PMBUS_CMD_STOP | PMBUS_CMD_READ);

                    /* PMBUS waiting stop */
                    heeprom.state = EEPROM_STOP;
                    PMBUS_disableInterrupt(heeprom.hi2c, PMBUS_INT_TX_EMPTY);
                }
                else
                {
                     PMBUS_issueRead(heeprom.hi2c);
                }
                transfer->txcount -= real_txcount;
            }
        }
        break;

        case EEPROM_SUBADDRESS:
        {
            PMBUS_write(heeprom.hi2c, transfer->sub_address);
            if (heeprom.dir == I2C_DIR_WRITE)
            {
                heeprom.state = EEPROM_WRITE;
            }
            else
            {
                heeprom.state = EEPROM_READ;
            }
        }
        break;

        case EEPROM_WRITE:
        {
            /* continue perform tx */
            uint32_t inPage_count = heeprom.page_size - transfer->pos_InPage;
            txcount = MIN(transfer->txcount, txcount);

            /* condition 1: Sending data exceeds or equal the page boundary */
            if (txcount >= inPage_count)
            {
                txcount = inPage_count;
                for (uint32_t i = 0; i < (txcount - 1); i++)
                {
                    PMBUS_write(heeprom.hi2c, *transfer->pData++);
                }
                PMBUS_writeCmd(heeprom.hi2c, PMBUS_CMD_STOP | *transfer->pData++);
                transfer->pos_InPage = 0;

                /* PMBUS waiting stop */
                heeprom.state = EEPROM_STOP;
                PMBUS_disableInterrupt(heeprom.hi2c, PMBUS_INT_TX_EMPTY);
            }

            /* condition 2: Sending data less than the page boundary */
            else
            {
                for (uint32_t i = 0; i < (txcount - 1); i++)
                {
                    PMBUS_write(heeprom.hi2c, *transfer->pData++);
                }

                if (transfer->txcount == txcount)
                {
                    PMBUS_writeCmd(heeprom.hi2c, PMBUS_CMD_STOP | *transfer->pData++);

                    /* PMBUS waiting stop */
                    heeprom.state = EEPROM_STOP;
                    PMBUS_disableInterrupt(heeprom.hi2c, PMBUS_INT_TX_EMPTY);
                }
                else
                {
                    PMBUS_write(heeprom.hi2c, *transfer->pData++);
                }

                transfer->pos_InPage += txcount;
            }
            transfer->txcount -= txcount;
            transfer->sub_address += txcount;
        }
        break;

        default:
            break;
        }
    }
    /* Stop Detect interrupt */
    else if (interrupt & PMBUS_INT_STOP_DET)
    {
        clearInterrupts |= PMBUS_INT_STOP_DET;
        if (transfer->txcount > 0)
        {
            heeprom.transferBackUp = heeprom.transfer;
            heeprom.state = EEPROM_SUBADDRESS;
            PMBUS_enableInterrupt(heeprom.hi2c, PMBUS_INT_TX_EMPTY);
        }
        else
        {
            heeprom.state = EEPROM_IDLE;
            PMBUS_disableInterrupt(heeprom.hi2c, PMBUS_INT_ALL);
        }

    }

    PMBUS_clearInterruptStatus(heeprom.hi2c, clearInterrupts);
    __DSB();
}
