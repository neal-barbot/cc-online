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
#define ENABLE_FIFO         (1UL)


/*******************************************************************************
 * Variables
 ******************************************************************************/
UART_TypeDef *uart = UART2;

uint8_t txBuff[UART_DATA_LENGTH];
uint8_t rxBuff[UART_DATA_LENGTH];

volatile uint32_t curSendCount = 0UL;
volatile uint32_t curRecvCount = 0UL;
volatile uint8_t  sendFinishFlag = 0UL;
volatile uint8_t  recvFinishFlag = 0UL;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void uart_init(UART_TypeDef *uart);
void UART2_TX_handler(void);
void UART2_RX_handler(void);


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
    printf("UART ex2 send and receive data by interrupt mode!\n");

    /* Loop indefinitely */
    while (1)
    {
        printf("UART receive data :\n");
        UART_enableInterrupt(uart, UART_INT_RX_DATA_REG_FULL);
        while(recvFinishFlag == 0UL)
        {
            ;
        }
        recvFinishFlag = 0UL;
        for (uint32_t i = 0UL; i < UART_DATA_LENGTH; i++)
        {
            printf("0x%02X, ", rxBuff[i]);
        }
        printf("\n");

        printf("UART will transmit data :\n");
        for (uint32_t i = 0UL; i < UART_DATA_LENGTH; i++)
        {
            txBuff[i] = (uint8_t)rand();
            printf("0x%02X, ", txBuff[i]);
        }
        printf("\n");
        UART_enableInterrupt(uart, UART_INT_TX_DATA_REG_EMPTY);
        while(sendFinishFlag == 0UL)
        {
            ;
        }
        sendFinishFlag = 0UL;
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

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(UART2_TX_IRQn, &UART2_TX_handler);
    Interrupt_register(UART2_RX_IRQn, &UART2_RX_handler);
    /* Enable the UART interrupt signals. Enable global interrupts.*/
    Interrupt_enable(UART2_TX_IRQn);
    Interrupt_enable(UART2_RX_IRQn);
}

void UART2_TX_handler(void)
{
    /* Handle transmitter data register empty interrupt */
    if (UART_getIntMode(UART2, UART_INT_TX_DATA_REG_EMPTY))
    {
        if (UART_getStatusFlag(UART2, UART_TX_DATA_REG_EMPTY))
        {
            while((UART_isSpaceAvailable(UART2)) && \
                  (curSendCount < UART_DATA_LENGTH))
            {
                UART_writeChar(UART2, txBuff[curSendCount++]);
            }
            if (curSendCount == UART_DATA_LENGTH)
            {
                UART_disableInterrupt(UART2, UART_INT_TX_DATA_REG_EMPTY);
                UART_enableInterrupt(UART2, UART_INT_TX_COMPLETE);
            }
        }
    }

    /* Handle transmission complete interrupt */
    if (UART_getIntMode(UART2, UART_INT_TX_COMPLETE))
    {
        if (UART_getStatusFlag(UART2, UART_TX_COMPLETE))
        {
            UART_disableInterrupt(UART2, UART_INT_TX_COMPLETE);
            sendFinishFlag = 1UL;
            curSendCount = 0UL;
        }
    }
}

void UART2_RX_handler(void)
{
    /* Handle receive data full interrupt */
    if (UART_getIntMode(UART2, UART_INT_RX_DATA_REG_FULL))
    {
        if (UART_getStatusFlag(UART2, UART_RX_DATA_REG_FULL))
        {
            while ((UART_getRxFifoStatus(UART2) > UART_FIFO_RX0) && \
                   (curRecvCount < UART_DATA_LENGTH))
            {
                rxBuff[curRecvCount++] = UART_readChar(UART2);
            }
            if (curRecvCount == UART_DATA_LENGTH)
            {
                UART_disableInterrupt(UART2, UART_INT_RX_DATA_REG_FULL);
                recvFinishFlag = 1UL;
                curRecvCount = 0UL;
            }
        }
    }
}
