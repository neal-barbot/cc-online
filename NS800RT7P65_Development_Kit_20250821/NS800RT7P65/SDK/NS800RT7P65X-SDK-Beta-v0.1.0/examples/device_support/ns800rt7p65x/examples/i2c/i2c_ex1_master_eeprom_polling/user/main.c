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
#define DEVICE_ADDRESS     (0xA0UL)    /* For EEPROM (AT24C02) */
//#define DEVICE_ADDRESS     (0x80UL)  /* For SoftEEPROM (i2c_ex4_slave_(soft)eeprom_polling or i2c_ex5_slave_(soft)eeprom_interrupt) */


/*******************************************************************************
 * Variables
 ******************************************************************************/
I2C_TypeDef *hi2c = I2C1;

uint8_t masterTxBuff[I2C_DATA_LENGTH];
uint8_t masterRxBuff[I2C_DATA_LENGTH];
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
static void i2c_init (I2C_TypeDef *i2c);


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
    i2c_init(hi2c);

    /* Debug information printing */
    printf("I2C ex1 master read/write eeprom by polling mode!\n");

    /* Loop indefinitely */
    while (1)
    {
        printf("\r\n----------------------------------------------\r\n");
        printf("\r\nI2C example -- Master transfer.\r\n");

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
        status = I2C_sendStart(hi2c, DEVICE_ADDRESS, I2C_DIRECTION_WRITE);
        if (I2C_STATUS_SUCCESS == status)
        {
            status = I2C_sendSubAddrMaster(hi2c, subAddr, I2C_SUBADDRSIZE_1BYTE);
        }
        if (I2C_STATUS_SUCCESS == status)
        {
            status = I2C_sendDataMaster(hi2c, &masterTxBuff, I2C_DATA_LENGTH);
        }
        if (I2C_STATUS_SUCCESS == status)
        {
            status = I2C_sendStop(hi2c);
        }
        if (I2C_STATUS_SUCCESS == status)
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
        I2C_isDeviceReady(hi2c, DEVICE_ADDRESS, 1000);

        /*-------------------------------------------------------------*/
        /* Master receive data form slave */
        /*-------------------------------------------------------------*/
        status = I2C_sendStart(hi2c, DEVICE_ADDRESS, I2C_DIRECTION_WRITE);
        if (I2C_STATUS_SUCCESS == status)
        {
            status = I2C_sendSubAddrMaster(hi2c, subAddr, I2C_SUBADDRSIZE_1BYTE);
        }
        if (I2C_STATUS_SUCCESS == status)
        {
            status = I2C_sendReStart(hi2c, DEVICE_ADDRESS, I2C_DIRECTION_READ);
        }
        if (I2C_STATUS_SUCCESS == status)
        {
            status = I2C_receiveDataMaster(hi2c, &masterRxBuff, I2C_DATA_LENGTH);
        }
        if (I2C_STATUS_SUCCESS == status)
        {
            status = I2C_sendStop(hi2c);
        }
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
 * @brief   Initialize i2c function
 */
static void i2c_init (I2C_TypeDef *i2c)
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
