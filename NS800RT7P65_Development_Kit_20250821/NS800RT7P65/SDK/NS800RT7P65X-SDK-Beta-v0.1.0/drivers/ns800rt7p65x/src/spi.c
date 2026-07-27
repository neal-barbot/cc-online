/**
  * @file       spi.c
  * @author     bilang.xiong
  * @version    v1.0.0
  * @date       2025/5/20
  * @brief      Function file for NS800RT7xxx spi module.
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
#include "spi.h"


/*******************************************************************************
 * Definitions
******************************************************************************/


/*******************************************************************************
 * Variables
******************************************************************************/


/*******************************************************************************
 * Functions
******************************************************************************/
/**
 * @brief  SPI set config
 * @param  spi          SPI pointer to a SPI_TypeDef structure
 *                       - SPI1: SPI1 base address index
 *                       - SPI2: SPI2 base address index
 *                       - SPI3: SPI3 base address index
 *                       - SPI4: SPI4 base address index
 * @param  lspclkHz     input lsp clk 
 *                       This parameter is an unsigned integer that is greater
 *                       than or equal to 0x0UL and less than or equal to 240MHZ
 * @param  protocol     SPI transfer protocol
 *                       This parameter can be any value of @ref SPI_TRANSFERPROTOCOL
 * @param  mode         SPI Work mode
 *                       This parameter can be any value of @ref SPI_MODE
 * @param  commmode     SPI Communication mode
 *                       This parameter can be any value of @ref SPI_COMMMODE
 * @param  bitRate      SPI Transfer bitRate
 *                       This parameter is an unsigned integer that is greater
 *                       than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * @param  dataWidth    SPI transfer data width
 *                       This parameter is an unsigned integer that is greater
 *                       than or equal to 0x0UL and less than or equal to 0x1FUL
 */
void SPI_setConfig (SPI_TypeDef *spi, uint32_t lspclkHz, SPI_TransferProtocol protocol,
                    SPI_Mode mode, SPI_CommMode commmode, uint32_t bitRate, uint32_t dataWidth)
{
    uint32_t spr = 0UL;
    uint32_t brdv = 0UL;
    /* SPI disable */
    CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPE);

    WRITE_REG(spi->SPCMD0.WORDVAL, (spi->SPCMD0.WORDVAL & ~(SPI_SPCMD_CPHA|SPI_SPCMD_CPOL | SPI_SPCMD_SPB_M)) | \
              protocol | (dataWidth << 16UL ));
    WRITE_REG(spi->SPCR1.WORDVAL, (spi->SPCR1.WORDVAL & ~(SPI_SPCR1_MSTR | SPI_SPCR1_TXMD_M)) | (mode << 30UL) | (commmode << 28UL));

    /* Set the clock. */
    spr = (lspclkHz >> 2UL) / bitRate;
    while (spr > 0xFFUL)
    {
        brdv++;
        spr >>= 1UL;
    }
    CLEAR_BIT(spi->SPCMD0.WORDVAL, SPI_SPCMD_BRDV_M);
    SET_BIT(spi->SPCMD0.WORDVAL, brdv << SPI_SPCMD_BRDV_S);
    CLEAR_BIT(spi->SPCR3.WORDVAL, SPI_SPCR3_SPR_M);
    SET_BIT(spi->SPCR3.WORDVAL, (spr - 1UL) << SPI_SPCR3_SPR_S);
    SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPE);
}

/**
 * @brief  SPI set baudrate
 * @param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * @param  lspclkHz    SPI input clk
 *                      This parameter is an unsigned integer that is greater
 *                      than or equal to 0x0UL and less than or equal to 240MHZ
 * @param  bitRate     SPI bitrate
 *                      This parameter is an unsigned integer that is greater
 *                      than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 */
void SPI_setBaudRate (SPI_TypeDef *spi, uint32_t lspclkHz, uint32_t bitRate)
{
    uint32_t spr = 0UL;
    uint32_t brdv = 0UL;

    /* SPI disable */
    CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPE);

    /* Set the clock.*/
    spr = (lspclkHz >> 1UL) / bitRate;
    while (spr > 0xFFUL)
    {
        brdv++;
        spr >>= 1UL;
    }
    CLEAR_BIT(spi->SPCMD0.WORDVAL, SPI_SPCMD_BRDV_M);
    SET_BIT(spi->SPCMD0.WORDVAL, brdv << SPI_SPCMD_BRDV_S);
    CLEAR_BIT(spi->SPCR3.WORDVAL, SPI_SPCR3_SPR_M);
    SET_BIT(spi->SPCR3.WORDVAL, (spr - 1UL) << SPI_SPCR3_SPR_S);
    /* enable SPI */
    SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPE);
}

/**
 * @brief  SPI enable interrupt
 * @param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * @param  intFlags    SPI interrupt flags
 *                      This parameter is an unsigned integer that is greater
 *                      than or equal to 0x0UL and less than or equal to 0xFFUL
 */
void SPI_enableInterrupt (SPI_TypeDef *spi, uint32_t intFlags)
{
    /* Enable the specified non-FIFO interrupts.*/
    if ((intFlags & SPI_INT_RX_DATA_TX_EMPTY) != 0UL)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPTIE | SPI_SPCR1_SPRIE);
    }

    if ((intFlags & SPI_INT_TXEF) != 0UL)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPTIE);
    }

    if ((intFlags & SPI_INT_RXFF) != 0UL)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPRIE);
    }

    if ((intFlags & SPI_INT_RXFF_OVERFLOW) != 0UL)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPEIE);
    }

    if ((intFlags & SPI_INT_CEND) != 0UL)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_CENDIE);
    }

    if ((intFlags & SPI_INT_IDLE) != 0UL)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPIIE);
    }

    if ((intFlags & SPI_INT_OTHER_ERROR) != 0UL)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPEIE | SPI_SPCR1_SPPE | SPI_SPCR1_PTE | SPI_SPCR1_MODFEN);
    }
}

/**
 * @brief  SPI disable interrupt
 * @param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * @param  intFlags    SPI interrupt flags
 *                      This parameter is an unsigned integer that is greater
 *                      than or equal to 0x0UL and less than or equal to 0xFFUL
 */
void SPI_disableInterrupt (SPI_TypeDef *spi, uint32_t intFlags)
{
    if ((intFlags & SPI_INT_RX_DATA_TX_EMPTY) != 0UL)
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPTIE | SPI_SPCR1_SPRIE);
    }

    if ((intFlags & SPI_INT_RXFF_OVERFLOW) != 0UL)
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPEIE);
    }

    if ((intFlags & SPI_INT_TXEF) != 0UL)
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPTIE);
    }

    if ((intFlags & SPI_INT_RXFF) != 0UL)
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPRIE);
    }

    if ((intFlags & SPI_INT_CEND) != 0UL)
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_CENDIE);
    }

    if ((intFlags & SPI_INT_IDLE) != 0UL)
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPIIE);
    }

    if ((intFlags & SPI_INT_OTHER_ERROR) != 0UL)
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPPE | SPI_SPCR1_PTE | SPI_SPCR1_MODFEN);
    }
}

/**
 * @brief  SPI get interrupt status
 * @param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * @return returned spi interrupt status
 *                 This parameter is an unsigned integer that is greater
 *                 than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 */
uint32_t SPI_getInterruptStatus (SPI_TypeDef *spi)
{
    uint32_t temp = 0UL;

    if ((READ_REG(spi->SPSCR.WORDVAL) & (SPI_SPSCR_SPRFC | SPI_SPSCR_SPTEFC)) != 0UL)
    {
        temp |= SPI_INT_RX_DATA_TX_EMPTY;
    }

    if ((READ_REG(spi->SPSCR.WORDVAL) & SPI_SPSCR_SPTEFC) != 0UL)
    {
        temp |= SPI_INT_TXEF;
    }

    if ((READ_REG(spi->SPSCR.WORDVAL) & SPI_SPSCR_SPRFC) != 0UL)
    {
        temp |= SPI_INT_RXFF;
    }

    if ((READ_REG(spi->SPSCR.WORDVAL) & SPI_SPSCR_CENDFC) != 0UL)
    {
        temp |= SPI_INT_CEND;
    }

    if ((READ_REG(spi->SPSCR.WORDVAL) & SPI_SPSCR_OVRFC) != 0UL)
    {
        temp |= SPI_INT_RXFF_OVERFLOW;
    }

    if ((READ_REG(spi->SPSCR.WORDVAL) & (SPI_SPSCR_MODFC | SPI_SPSCR_PERFC | SPI_SPSCR_UDRFC)) != 0UL)
    {
        temp |= SPI_INT_OTHER_ERROR;
    }

    return (temp);
}

/**
 * @brief  SPI clear interrupt status
 * @param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * @param  intFlags    SPI interrupt flags
 *                      This parameter is an unsigned integer that is greater
 *                      than or equal to 0x0UL and less than or equal to 0xFFUL
 */
void SPI_clearInterruptStatus (SPI_TypeDef *spi, uint32_t intFlags)
{
    /* Clear the specified non-FIFO interrupt sources */
    if ((intFlags & SPI_INT_RX_DATA_TX_EMPTY) != 0UL)
    {
        SET_BIT(spi->SPSCR.WORDVAL, SPI_SPSCR_SPTEFC | SPI_SPSCR_SPRFC);
    }

    if ((intFlags & SPI_INT_RXFF_OVERFLOW) != 0UL)
    {
        SET_BIT(spi->SPSCR.WORDVAL, SPI_SPSCR_OVRFC);
    }

    if ((intFlags & SPI_INT_TXEF) != 0UL)
    {
        SET_BIT(spi->SPSCR.WORDVAL, SPI_SPSCR_SPTEFC);
    }

    if ((intFlags & SPI_INT_RXFF) != 0UL)
    {
        SET_BIT(spi->SPSCR.WORDVAL, SPI_SPSCR_SPRFC);
    }

    if ((intFlags & SPI_INT_CEND) != 0UL)
    {
        SET_BIT(spi->SPSCR.WORDVAL, SPI_SPSCR_CENDFC);
    }

    if ((intFlags & SPI_INT_OTHER_ERROR) != 0UL)
    {
        SET_BIT(spi->SPSCR.WORDVAL, SPI_SPSCR_MODFC | SPI_SPSCR_PERFC | SPI_SPSCR_UDRFC);
    }
}

/**
 * @brief  SPI Transaction polling no fifo
 * @param  spi           SPI pointer to a SPI_TypeDef structure
 *                        - SPI1: SPI1 base address index
 *                        - SPI2: SPI2 base address index
 *                        - SPI3: SPI3 base address index
 *                        - SPI4: SPI4 base address index
 * @param  charLength    SPI send char length
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x1FUL
 * @param  data          SPI transmit data
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 */
uint32_t SPI_pollingNonFifoTransaction (SPI_TypeDef *spi, uint32_t charLength, uint32_t data)
{
    uint32_t rxData = 0UL;

    /* Write to SPI Transmit buffer */
    if (charLength <= 8UL)
    {
        SPI_writeDataBlockingNonFifo(spi, (data & 0xFFUL));
    }
    else if ((charLength > 8UL) && (charLength <= 16UL))
    {
        SPI_writeDataBlockingNonFifo(spi, (data & 0xFFFFUL));
    }
    else if ((charLength > 16UL) && (charLength <= 24UL))
    {
        SPI_writeDataBlockingNonFifo(spi, (data & 0xFFFFFFUL));
    }
    else
    {
        SPI_writeDataBlockingNonFifo(spi, data);
    }

    /* Read SPI Receive buffer */
    rxData = SPI_readDataBlockingNonFifo(spi);

    return (rxData);
}

/**
 * @brief  SPI polling fifo transaction
 * @param  spi           SPI pointer to a SPI_TypeDef structure
 *                        - SPI1: SPI1 base address index
 *                        - SPI2: SPI2 base address index
 *                        - SPI3: SPI3 base address index
 *                        - SPI4: SPI4 base address index
 * @param  charLength    SPI send char length
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x1FUL
 * @param  *pTxBuffer    SPI Tx Buffer pointer
 * @param  *pRxBuffer    SPI Rx Buffer pointer
 * @param  numOfWords    SPI Transfer data length
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * @param  txDelay       SPI transmit data delay
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x07UL
 */
void SPI_pollingFifoTransaction (SPI_TypeDef *spi, uint32_t charLength,\
                                 uint32_t *pTxBuffer, uint32_t *pRxBuffer,\
                                 uint32_t numOfWords, uint32_t txDelay)
{
    /* Determine the number of 16-level words from number of words to be */
    /* transmitted / received */
    uint32_t numOfSixteenWords = numOfWords / (uint32_t)SPI_FIFO_TX_DEPTH;

    /* Determine the number of remaining words from number of words to be */
    /* transmitted / received */
    uint32_t remainingWords = numOfWords % (uint32_t)SPI_FIFO_TX_DEPTH;

    uint32_t count = 0UL;
    uint32_t i = 0UL;
    uint32_t txBuffer_pos = 0UL;
    uint32_t rxBuffer_pos = 0UL;

    /* Configure the FIFO Transmit Delay */
    SPI_setTxFifoTransmitDelay(spi, txDelay);

    /* Number of transactions is based on numOfSixteenWords */
    /* Each transaction will transmit and receive 16 words. */
    while (count < numOfSixteenWords)
    {
        /* Fill-up the SPI Transmit FIFO buffers */
        for (i = 1UL; i <= (uint32_t)SPI_FIFO_TX_DEPTH; i++)
        {
            SPI_writeDataBlockingFifo(spi, pTxBuffer[txBuffer_pos] << (16UL - charLength));
            txBuffer_pos++;
        }

        /* Wait till SPI Receive FIFO buffer is full */
        while (SPI_getRxFifoStatus(spi) < SPI_FIFO_RXFULL)
        {
        }

        /* Read the SPI Receive FIFO buffers */
        for (i = 1UL; i <= (uint32_t)SPI_FIFO_RXFULL; i++)
        {
            if (pRxBuffer == NULL)
            {
                SPI_readDataBlockingFifo(spi);
            }
            else
            {
                pRxBuffer[rxBuffer_pos] = SPI_readDataBlockingFifo(spi);
                rxBuffer_pos++;
            }
        }
        count++;
    }

    /* Number of transactions is based on remainingWords */
    for (i = 0UL; i < remainingWords; i++)
    {
        SPI_writeDataBlockingFifo(spi, pTxBuffer[txBuffer_pos] << (16UL - charLength));
        txBuffer_pos++;
    }

    /* Wait till SPI Receive FIFO buffer remaining words */
    while ((uint32_t)SPI_getRxFifoStatus(spi) < remainingWords)
    {
    }

    /* Read the SPI Receive FIFO buffers */
    for (i = 0UL; i < remainingWords; i++)
    {
        if (pRxBuffer == NULL)
        {
            SPI_readDataBlockingFifo(spi);
        }
        else
        {
            pRxBuffer[rxBuffer_pos] = SPI_readDataBlockingFifo(spi);
            rxBuffer_pos++;
        }
    }
}

/**
 * @brief  SPI transmit 24bits
 * @param  spi        SPI pointer to a SPI_TypeDef structure
 *                     - SPI1: SPI1 base address index
 *                     - SPI2: SPI2 base address index
 *                     - SPI3: SPI3 base address index
 *                     - SPI4: SPI4 base address index
 * @param  data       SPI transmit data
 *                     This parameter is an unsigned integer that is greater
 *                     than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * @param  txDelay    SPI transmit data delay
 *                     This parameter is an unsigned integer that is greater
 *                     than or equal to 0x0UL and less than or equal to 0x07UL
 */
void SPI_transmit24Bits (SPI_TypeDef *spi, uint32_t data, uint32_t txDelay)
{
    uint32_t i = 0UL;
    uint32_t rxBuffer[3] = {0UL};
    uint32_t txBuffer[3] = {0UL};

    /* Empty Receive buffer */
    for (i = 0UL; i < 3UL; i++)
    {
        rxBuffer[i] = 0UL;
    }

    /* Fill Transmit buffer with appropriate data */
    /* data[23:16] */
    txBuffer[0] = (uint32_t)(data >> 16UL);
    /* data[15:8] */    
    txBuffer[1] = (uint32_t)(data >> 8UL);  
    /* data[7:0] */    
    txBuffer[2] = (uint32_t)(data & 0x00FFUL); 

    /* Three 8-bits make a 24-bit
    Character length = 8
    number of bytes = 3 */
    SPI_pollingFifoTransaction(spi, 8UL, txBuffer, rxBuffer, 3UL, txDelay);
}

/**
 * @brief  SPI receive 16bits
 * @param  spi           SPI pointer to a SPI_TypeDef structure
 *                        - SPI1: SPI1 base address index
 *                        - SPI2: SPI2 base address index
 *                        - SPI3: SPI3 base address index
 *                        - SPI4: SPI4 base address index
 * @param  endianness    SPI set endianess
 *                        This parameter can be any value of @ref SPI_ENDIANESS
 * @param  dummyData     SPI transmit data
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * @param  txDelay       SPI transmit data delay
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x07UL
 */
uint32_t SPI_receive16Bits (SPI_TypeDef *spi, SPI_Endianness endianness, uint32_t dummyData, uint32_t txDelay)
{
    uint32_t i = 0UL;
    uint32_t txBuffer[2] = {0UL};
    uint32_t rxBuffer[2] = {0UL};
    uint32_t rxData = 0UL;

    /* Empty Transmit buffer */
    for (i = 0UL; i < 2UL; i++)
    {
        txBuffer[i] = dummyData;
        rxBuffer[i] = 0UL;
    }

    /* Send dummy words to receive data from peripheral */
    SPI_pollingFifoTransaction(spi, 8UL, txBuffer, rxBuffer, 2UL, txDelay);

    if (endianness == SPI_DATA_LITTLE_ENDIAN)
    {
        /* LITTLE_ENDIAN */
        rxData = (rxBuffer[1] << 8UL) | rxBuffer[0];
    }
    else
    {
        /* BIG_ENDIAN */
        rxData = (rxBuffer[0] << 8UL) | rxBuffer[1];
    }

    return (rxData);
}

/**
 * @brief  SPI receive 24bits
 * @param  spi           SPI pointer to a SPI_TypeDef structure
 *                        - SPI1: SPI1 base address index
 *                        - SPI2: SPI2 base address index
 *                        - SPI3: SPI3 base address index
 *                        - SPI4: SPI4 base address index
 * @param  endianness    SPI set endianess
 *                        This parameter can be any value of @ref SPI_ENDIANNESS
 * @param  dummyData     SPI transmit data
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * @param  txDelay       SPI transmit data delay
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x07UL
 */
uint32_t SPI_receive24Bits (SPI_TypeDef *spi, SPI_Endianness endianness, uint32_t dummyData, uint32_t txDelay)
{
    uint32_t i = 0UL;
    uint32_t txBuffer[3] = {0UL};
    uint32_t rxBuffer[3] = {0UL};
    uint32_t rxData = 0UL;

    /* Empty Transmit buffer */
    for (i = 0UL; i < 3UL; i++)
    {
        txBuffer[i] = dummyData;
        rxBuffer[i] = 0UL;
    }

    /* Send dummy words to receive data from peripheral
     Two 8-bits make a 16-bit
     Character length = 8
     number of bytes = 2 */
    SPI_pollingFifoTransaction(spi, 8UL, txBuffer, rxBuffer, 3UL, txDelay);

    if (endianness == SPI_DATA_LITTLE_ENDIAN)
    {
        /* LITTLE_ENDIAN */
        rxData = ((uint32_t)rxBuffer[2] << 16UL) |\
                 ((uint32_t)rxBuffer[1] << 8UL)  |\
                 (uint32_t)rxBuffer[0];
    }
    else
    {
        /* BIG_ENDIAN */
        rxData = ((uint32_t)rxBuffer[0] << 16UL) |\
                 ((uint32_t)rxBuffer[1] << 8UL)  |\
                 (uint32_t)rxBuffer[2];
    }

    return (rxData);
}

/**
 * @brief  SPI transmit 32bits
 * @param  spi        SPI pointer to a SPI_TypeDef structure
 *                     - SPI1: SPI1 base address index
 *                     - SPI2: SPI2 base address index
 *                     - SPI3: SPI3 base address index
 *                     - SPI4: SPI4 base address index
 * @param  data       SPI transmit data
 *                     This parameter is an unsigned integer that is greater
 *                     than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * @param  txDelay    SPI transmit data delay
 *                     This parameter is an unsigned integer that is greater
 *                     than or equal to 0x0UL and less than or equal to 0x07UL
 */
void SPI_transmit32Bits (SPI_TypeDef *spi, uint32_t data, uint32_t txDelay)
{
    uint32_t i = 0UL;
    uint32_t txBuffer[2] = {0UL};
    uint32_t rxBuffer[2] = {0UL};

    /* Empty Receive buffer */
    for (i = 0UL; i < 2UL; i++)
    {
        rxBuffer[i] = 0UL;
    }

    /* Fill Transmit buffer with appropriate data */
    /* data[31:16] */
    txBuffer[0] = (uint32_t)(data >> 16UL); 
    /* data[15:0] */    
    txBuffer[1] = (uint32_t)(data);         

    /*Two 16-bits make a 32-bit
    Character length = 16
    number of bytes = 2 */
    SPI_pollingFifoTransaction(spi, 16UL, txBuffer, rxBuffer, 2UL, txDelay);
}

/**
 * @brief  SPI receive 32bits
 * @param  spi           SPI pointer to a SPI_TypeDef structure
 *                        - SPI1: SPI1 base address index
 *                        - SPI2: SPI2 base address index
 *                        - SPI3: SPI3 base address index
 *                        - SPI4: SPI4 base address index
 * @param  endianness    SPI set endianess
 *                        This parameter can be any value of @ref SPI_ENDIANNESS
 * @param  dummyData     SPI transmit data
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * @param  txDelay       SPI transmit data delay
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x07UL
 */
uint32_t SPI_receive32Bits (SPI_TypeDef *spi, SPI_Endianness endianness, uint32_t dummyData, uint32_t txDelay)
{
    uint32_t i = 0UL;
    uint32_t txBuffer[4] = {0UL};
    uint32_t rxBuffer[4] = {0UL};
    uint32_t rxData = 0UL;

    /* Empty Transmit buffer */
    for (i = 0UL; i < 4UL; i++)
    {
        txBuffer[i] = dummyData;
        rxBuffer[i] = 0UL;
    }

    /* Send dummy words to receive data from peripheral
    Four 8-bits make a 32-bit
    Character length = 8
    number of bytes = 4 */
    SPI_pollingFifoTransaction(spi, 8UL, txBuffer, rxBuffer, 4UL, txDelay);

    if (endianness == SPI_DATA_LITTLE_ENDIAN)
    {
        /* LITTLE_ENDIAN */
        rxData = ((uint32_t)rxBuffer[3] << 24UL) |\
                 ((uint32_t)rxBuffer[2] << 16UL) |\
                 ((uint32_t)rxBuffer[1] << 8UL)  |\
                 (uint32_t)rxBuffer[0];
    }
    else
    {
        /* BIG_ENDIAN */
        rxData = ((uint32_t)rxBuffer[0] << 24UL) |\
                 ((uint32_t)rxBuffer[1] << 16UL) |\
                 ((uint32_t)rxBuffer[2] << 8UL)  |\
                 (uint32_t)rxBuffer[3];
    }

    return(rxData);
}