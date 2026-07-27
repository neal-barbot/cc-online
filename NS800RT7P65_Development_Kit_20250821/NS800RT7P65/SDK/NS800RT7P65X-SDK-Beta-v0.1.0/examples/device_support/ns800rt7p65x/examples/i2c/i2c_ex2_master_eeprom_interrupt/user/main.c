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


/*******************************************************************************
 * Variables
 ******************************************************************************/
I2C_TypeDef *hi2c = I2C1;

uint16_t masterTxBuff[I2C_DATA_LENGTH];
uint16_t masterRxBuff[I2C_DATA_LENGTH];
uint16_t masterTxBuffCache[I2C_DATA_LENGTH + 3U];
uint16_t *pTxBuf;
uint16_t *pRxBuf;
uint16_t gRxCnt;
uint16_t gTxCnt;
uint32_t subAddr = 0;
__IO I2C_Status status;

/* Error description by @ref I2C_Status */
char *errCodeString[] =
{
    "SUCCESS",
    "BUSY",
    "IDLE",
    "NAK",
    "FIFOERROR",
    "BITERROR",
    "ARBLOST",
    "PINLOWTIMEOUT",
    "NOTRANSFER",
    "DMAREQUESTFAIL",
    "TIMEOUT",
    "INVALIDARGUMENT"
};


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void I2C_init (I2C_TypeDef *i2c);
static void I2C_MST_handler(void);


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

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(I2C1_MST_IRQn, &I2C_MST_handler);
    /* Enable the I2C1 Master interrupt signals. Enable global interrupts.*/
    Interrupt_enable(I2C1_MST_IRQn);

    /* Debug information printing */
    printf("I2C ex2 master read/write eeprom by interrupt mode!\n");

    /* Loop indefinitely */
    while(1)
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

        /* Prepare global variables for use within interrupts */
        pTxBuf = masterTxBuffCache;
        pRxBuf = 0U;
        gTxCnt = I2C_DATA_LENGTH + 3U;    /* datalength + command */
        gRxCnt = 0U;
        status = I2C_STATUS_BUSY;

        /* Enable interrupts, start data transmission */
        I2C_disableMasterInterrupts(hi2c, I2C_MASTER_INTERRUPT_ALL);
        I2C_resetMasterFIFO(hi2c, I2C_FIFORESET_TXRX);
        I2C_clearMasterStatusFlags(hi2c, I2C_MASTER_FLAG_IRQ);
        I2C_enableMasterInterrupts(hi2c, I2C_MASTER_INTERRUPT_TXREADY | I2C_MASTER_INTERRUPT_STOP | I2C_MASTER_INTERRUPT_NACK);

        /* Wait for the interrupted transmission to be completed. */
        while (status == I2C_STATUS_BUSY);
        if (status == I2C_STATUS_SUCCESS)
        {
            printf("\r\nI2C Master Transmit Over!\r\n");
        }
        else
        {
            printf("\r\nI2C Master Transmit FAIL! --> Error = %s\r\n", errCodeString[status]);
            break;
        }

        /*-------------------------------------------------------------*/
        /* Wait EEPROM Ready */
        /*-------------------------------------------------------------*/
        I2C_isDeviceReady(hi2c, DEVICE_ADDRESS, 1000UL);

        /*-------------------------------------------------------------*/
        /* Master receive data form slave */
        /*-------------------------------------------------------------*/
        /* Prepare Command */
        masterTxBuffCache[0] = I2C_COMMAND_START_EXPACK | DEVICE_ADDRESS;
        masterTxBuffCache[1] = subAddr;
        masterTxBuffCache[2] = I2C_COMMAND_START_EXPACK | DEVICE_ADDRESS | I2C_DIRECTION_READ;
        masterTxBuffCache[3] = I2C_COMMAND_RXDATA | (I2C_DATA_LENGTH - 1);
        masterTxBuffCache[4] = I2C_COMMAND_STOP;

        /* Prepare global variables for use within interrupts */
        pTxBuf = masterTxBuffCache;
        pRxBuf = masterRxBuff;
        gTxCnt = 5U;
        gRxCnt = I2C_DATA_LENGTH;
        status = I2C_STATUS_BUSY;

        /* Enable interrupts, start data transmission */
        I2C_resetMasterFIFO(hi2c, I2C_FIFORESET_TXRX);
        I2C_clearMasterStatusFlags(hi2c, I2C_MASTER_FLAG_IRQ);
        I2C_disableMasterInterrupts(hi2c, I2C_MASTER_INTERRUPT_ALL);
        I2C_enableMasterInterrupts(hi2c, I2C_MASTER_INTERRUPT_TXREADY | I2C_MASTER_INTERRUPT_RXREADY |
                                         I2C_MASTER_INTERRUPT_STOP | I2C_MASTER_INTERRUPT_NACK);

        /* Wait for the interrupted transmission to be completed. */
        while (status == I2C_STATUS_BUSY);
        if (I2C_STATUS_SUCCESS == status)
        {
            printf("\r\nI2C Master Receive Over!\r\n");
        }
        else
        {
            printf("\r\nI2C Master Receive FAIL! --> Error = %s\r\n", errCodeString[status]);
        }

        /*-------------------------------------------------------------*/
        /* Compare Data */
        /*-------------------------------------------------------------*/
        printf("\r\nMaster has  received data :\r\n");
        for (uint32_t i = 0U; i < I2C_DATA_LENGTH; i++)
        {
            printf("0x%02x  ", masterRxBuff[i]);
            if (masterRxBuff[i] != masterTxBuff[i])
            {
                status = (I2C_Status)1U;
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
    I2C_setMasterWatermarks(i2c, I2C_MASTER_WATERMARK_8, I2C_MASTER_WATERMARK_8);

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
 * @brief   I2C master interrupt service routine
 */
static void I2C_MST_handler(void)
{
    uint16_t tmpIsrFlag = I2C_getMasterEnabledInterrupts(hi2c) & I2C_getMasterStatusFlags(hi2c);

    if (tmpIsrFlag & I2C_MASTER_FLAG_TXREADY)
    {
        WRITE_REG(hi2c->MTDR.WORDVAL, (uint32_t)*pTxBuf++);
        if (--gTxCnt == 0)
        {
            I2C_disableMasterInterrupts(hi2c, I2C_MASTER_INTERRUPT_TXREADY);
        }
    }
    if (tmpIsrFlag & I2C_MASTER_FLAG_RXREADY)
    {
        *pRxBuf++ = READ_BIT(hi2c->MRDR.WORDVAL, I2C_MRDR_DATA_M);
        if (--gRxCnt == 0)
        {
            I2C_disableMasterInterrupts(hi2c, I2C_MASTER_INTERRUPT_RXREADY);
        }
    }
    if (tmpIsrFlag & I2C_MASTER_FLAG_NACK)
    {
        I2C_clearMasterStatusFlags(hi2c, I2C_MASTER_FLAG_CLEAR);
        I2C_disableMasterInterrupts(hi2c, I2C_MASTER_INTERRUPT_ALL);
        status = I2C_STATUS_NAK;
    }
    if (tmpIsrFlag & I2C_MASTER_FLAG_STOP)
    {
        I2C_clearMasterStatusFlags(hi2c, I2C_MASTER_FLAG_CLEAR);
        I2C_disableMasterInterrupts(hi2c, I2C_MASTER_INTERRUPT_ALL);
        while (gRxCnt && I2C_getMasterRxFifoCounts(hi2c))
        {
            *pRxBuf++ = READ_BIT(hi2c->MRDR.WORDVAL, I2C_MRDR_DATA_M);
            gRxCnt--;
        }
        if (gRxCnt == 0)
        {
            status = I2C_STATUS_SUCCESS;
        }
        else
        {
            status = I2C_STATUS_BUSY;
        }
    }

    __DSB();
}
