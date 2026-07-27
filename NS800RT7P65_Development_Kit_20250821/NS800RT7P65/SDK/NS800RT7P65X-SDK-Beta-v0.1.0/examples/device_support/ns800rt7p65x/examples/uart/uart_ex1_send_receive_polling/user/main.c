/**
 * @file       main.c
 * @author     yangjun
 * @version    v1.0.0
 * @date       2025/05/16
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2025/05/16|create this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S            (1000UL)
#define UART_DATA_LENGTH    (10UL)
#define ENABLE_PARITY       (0UL)
#define ENABLE_FIFO         (0UL)
#define STATUS_NO_ERROR     (0xFF)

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
static uint32_t UART_receiveDataPolling(UART_TypeDef* uart, uint8_t *const array, uint16_t length);
static void UART_sendDataPolling(UART_TypeDef* uart, const uint8_t *array, uint16_t length);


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

    /* Debug information printing */
    printf("UART ex1 send and receive data by polling mode!\n");

    /* Loop indefinitely */
    while (1)
    {
        printf("UART receive data :\n");
        // UART_readCharArray(uart, rxBuff, UART_DATA_LENGTH);
        if (UART_receiveDataPolling(uart, rxBuff, UART_DATA_LENGTH) == 0)
        {
            printf("receive success: ");
            for (uint32_t i = 0U; i < UART_DATA_LENGTH; i++)
            {
                printf("0x%02X, ", rxBuff[i]);
            }
            printf("\n");
        }
        else
        {
            printf("receive fail!\n");
        }

        printf("UART will transmit data :\n");
        for (uint32_t i = 0U; i < UART_DATA_LENGTH; i++)
        {
            txBuff[i] = (uint8_t)rand();
            printf("0x%02X, ", txBuff[i]);
        }
        printf("\n");
        // UART_writeCharArray(uart, txBuff, UART_DATA_LENGTH);
        UART_sendDataPolling(uart, txBuff, UART_DATA_LENGTH);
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

#if ENABLE_FIFO
    /* Config tx fifo */
    UART_enableTxFifo(uart);
    UART_resetTxFifo(uart);
    UART_setTxFifoWatermark(uart, UART_FIFO_TX6);

    /* Config rx fifo */
    UART_enableRxFifo(uart);
    UART_resetRxFifo(uart);
    UART_setRxFifoWatermark(uart, UART_FIFO_RX6);
    UART_setRxIdleCharacter(uart, UART_IDLE_CHARACTER_CNT1);
#endif

    /* Enable transmitter */
    UART_enableTxModule(uart);

    /* Enable receiver */
    UART_enableRxModule(uart);
}

/**
 * @brief   Receive multiple bytes of data using polling method.
 * @return  Return 0 if reception is successful, 1 if reception fails.
 */
uint32_t UART_receiveDataPolling(UART_TypeDef* uart, uint8_t *const array, uint16_t length)
{
    uint16_t i;
    uint32_t status = STATUS_NO_ERROR;
    uint32_t retval = 0;

    /* Flush receive FIFO/Buffer */
    UART_resetRxFifo(uart);

    /* Clear the error flags */
    UART_clearErrorFlags(uart, UART_STAT_OR | UART_STAT_NF | UART_STAT_FE | UART_STAT_PF);

    /* Enable receiver */
    UART_enableRxModule(uart);

    for (i = 0; i < length; i++)
    {
        /* Wait until a character is available in UART receiver */
        while (UART_getRxFifoStatus(uart) == UART_FIFO_RX0);

        /* Read a character from UART receiver */
        array[i] = UART_readChar(uart);

        if (UART_getStatusFlag(uart, UART_FRAME_ERR))
        {
            status = UART_FRAME_ERR;

            /* Disable the UART receiver */
            UART_disableRxModule(uart);

            /* Clear the flag */
            UART_clearStatusFlag(uart, UART_FRAME_ERR);
        }
        if (UART_getStatusFlag(uart, UART_NOISE_DETECT))
        {
            status = UART_NOISE_DETECT;

            /* Disable the UART receiver */
            UART_disableRxModule(uart);

            /* Clear the flag */
            UART_clearStatusFlag(uart, UART_NOISE_DETECT);
        }
        if (UART_getStatusFlag(uart, UART_PARITY_ERR))
        {
            status = UART_PARITY_ERR;

            /* Disable the UART receiver */
            UART_disableRxModule(uart);

            /* Clear the flag */
            UART_clearStatusFlag(uart, UART_PARITY_ERR);
        }
        if (UART_getStatusFlag(uart, UART_RX_OVERRUN))
        {
            status = UART_RX_OVERRUN;

            /* Disable the UART receiver */
            UART_disableRxModule(uart);

            /* Clear the flag */
            UART_clearStatusFlag(uart, UART_RX_OVERRUN);
        }

        if (status != 0xFF)
        {
            break;
        }
    }

    if ((i == length) && ((status == UART_RX_OVERRUN) || status == STATUS_NO_ERROR))
    {
        retval = 0;
        /* Disable the UART receiver */
        UART_disableRxModule(uart);
    }
    else
    {
        retval = 1;
    }

    /* Read dummy to clear RDRF flag */
    while (UART_getStatusFlag(uart, UART_RX_DATA_REG_FULL))
    {
        (void)UART_readChar(uart);
    }

    return retval;
}

/**
 * @brief  Send out multiple bytes of data using polling method.
 */
void UART_sendDataPolling(UART_TypeDef* uart, const uint8_t *array, uint16_t length)
{
    /* Flush transmit FIFO/Buffer */
    UART_resetTxFifo(uart);

    /* Enable the UART transmitter */
    UART_enableTxModule(uart);

    for (uint16_t i = 0; i < length; i++)
    {
        /* Wait until space is available in UART transmitter */
        while (!UART_getStatusFlag(uart, UART_TX_DATA_REG_EMPTY));

        /* Send a character to UART transmitter */
        UART_writeChar(uart, array[i]);
    }

    /* Wait until transmission completes */
    while (!UART_getStatusFlag(uart, UART_TX_COMPLETE));

    /* Disable the UART transmitter */
    UART_disableTxModule(uart);
}
