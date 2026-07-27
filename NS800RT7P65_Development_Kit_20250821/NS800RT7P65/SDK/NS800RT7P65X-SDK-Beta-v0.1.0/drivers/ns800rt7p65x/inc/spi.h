/**
  * @file       spi.h
  * @author     bilang.xiong
  * @version    v1.0.0
  * @date       2025/05/20
  * @brief      Header file for NS800RT7xxx spi module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|bilang.xiong|2025/05/20|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#ifndef __SPI_H__
#define __SPI_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"
#if defined (NS800RT7P65X)
  #include "NS800RT7xxx_TI_spi.h"
#endif


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/** @defgroup SPI_EXPORTED_TYPES SPI Exported Types
 *  @{
 *  @brief  Macro definitions are used with all files publicly about 'SPI' module.
 */

/** @defgroup SPI_INT_PARAMETERS SPI Interrupt Parameters
 *  @{
 *  @brief  Macro definitions about the SPI interrupt parameters for application
 */
#define SPI_INT_RX_OVERRUN          (0x0001UL)    /*!< DON'T SUPPORT */
#define SPI_INT_RX_DATA_TX_EMPTY    (0x0002UL)    /*!< Data received, transmit empty */
#define SPI_INT_RXFF                (0x0004UL)    /*!< Receive FIFO level interrupt */
#define SPI_INT_TXEF                (0x0008UL)    /*!< Send FIFO level interrupt */
#define SPI_INT_RXFF_OVERFLOW       (0x0010UL)    /*!< Receive FIFO overflow */
#define SPI_INT_CEND                (0x0020UL)    /*!< communication interrupt */
#define SPI_INT_IDLE                (0x0040UL)    /*!< idle interrupt */
#define SPI_INT_OTHER_ERROR         (0x0080UL)    /*!< other errors interrupt */
#define SPI_INT_ALL_FLAG            (0x00FFUL)    /*!< all flag set */

/**
 *  @}
 */

/** @defgroup SPI_TRF_FLAG SPI SPI Send/Receive Fifo Flag
 *  @{
 *  @brief  Macro definitions about the SPI send fifo empty or receive fifo full flag
 */
#define SPI_SPTEF_FLAG    (0x20000000UL)    /*!< SPTEF Flag */
#define SPI_SPRF_FLAG     (0x80000000UL)    /*!< SPRF Flag */

/**
 *  @}
 */

/** @defgroup SPI_CMD_NUM_MAX SPI Command Number Maxium
 *  @{
 *  @brief  Macro definitions about the SPI maxium of command-number
 */
#define SPI_CMD_NUM_MAX    (8UL)    /*!< SPI CMD number max */

/**
 *  @}
 */

/** @defgroup SPI_SLAVE_SSL SPI Slave Slave Select Line Config
 *  @{
 *  @brief  Macro definitions about the SPI slave slave select line config select for application
 */
#define SPI1_SLAVE_SSL_PA0     (0x01UL)     /*!< SPI1 slave ssl pa0 */
#define SPI1_SLAVE_SSL_PA5     (0x02UL)     /*!< SPI1 slave ssl pa5 */
#define SPI1_SLAVE_SSL_PA11    (0x03UL)     /*!< SPI1 slave ssl pa11 */
#define SPI1_SLAVE_SSL_PA19    (0x04UL)     /*!< SPI1 slave ssl pa19 */
#define SPI1_SLAVE_SSL_PB25    (0x05UL)     /*!< SPI1 slave ssl pb25 */
#define SPI2_SLAVE_SSL_PA15    (0x08UL)     /*!< SPI2 slave ssl pa15 */
#define SPI2_SLAVE_SSL_PA23    (0x10UL)     /*!< SPI2 slave ssl pa23 */
#define SPI2_SLAVE_SSL_PA27    (0x18UL)     /*!< SPI2 slave ssl pa27 */
#define SPI2_SLAVE_SSL_PA29    (0x20UL)     /*!< SPI2 slave ssl pa29 */
#define SPI2_SLAVE_SSL_PB1     (0x28UL)     /*!< SPI2 slave ssl pb1 */
#define SPI2_SLAVE_SSL_PB21    (0x30UL)     /*!< SPI2 slave ssl pb21 */
#define SPI2_SLAVE_SSL_PB27    (0x38UL)     /*!< SPI2 slave ssl pb27 */
#define SPI2_SLAVE_SSL_PC4     (0x40UL)     /*!< SPI2 slave ssl pc4 */
#define SPI3_SLAVE_SSL_PB18    (0x80UL)     /*!< SPI3 slave ssl pb18 */
#define SPI3_SLAVE_SSL_PC5     (0x100UL)    /*!< SPI3 slave ssl pc5 */

/**
 *  @}
 */

/** @defgroup SPI_MODE_CONFIG SPI Mode Config
 *  @{
 *  @brief  Macro definitions about the SPI master/slave mode config for application
 */
#define SPI_MODE_MASTER    (0x40000000UL)    /*!< SPI Mode Mater */
#define SPI_MODE_SLAVE     (0x00000000UL)    /*!< SPI Mode Slave */

/**
 *  @}
 */

/** @defgroup SPI_CPOL_CONFIG SPI Clock Polarity Config
 *  @{
 *  @brief  Macro definitions about the SPI clock polarity config to low/high for application
 */
#define SPI_CPOL_LOW     (0x00000000UL)    /*!< SPI CPOL Low */
#define SPI_CPOL_HIGH    (0x00000002UL)    /*!< SPI CPOL High */

/**
 *  @}
 */

/** @defgroup SPI_CPHA_CONFIG SPI Clock Phase Config
 *  @{
 *  @brief  Macro definitions about the SPI clock phase config to 1edge/2edge for application
 */
#define SPI_CPHA_1EDGE    (0x00000000UL)    /*!< SPI CPHA 1Edge */
#define SPI_CPHA_2EDGE    (0x00000001UL)    /*!< SPI CPHA 2Edge */

/**
 *  @}
 */

/** @defgroup SPI_SPEN_ENABLE SPI Enable Module Config
 *  @{
 *  @brief  Macro definitions about the SPI enable/disable module for appliction
 */
#define SPI_SPEN_ENABLE     (0x00000001UL)    /*!< SPI SPEN ENABLE */
#define SPI_SPEN_DISABLE    (0x00000000UL)    /*!< SPI SPEN DISABLE */

/**
 *  @}
 */

/** @defgroup SPI_PARAMETER_CONFIG SPI Paramater Config
 *  @{
 *  @brief  Macro definitions about the SPI config delay mask of slave slave selec/spi clock for application
 */
#define SPI_SSL_DELAY_MASK    (0x00000700UL)     /*!< SPI SPEN DISABLE */
#define SPI_SPN_DELAY_MASK    (0x00070000UL)    /*!< SPI SPEN DISABLE */
#define SPI_SCK_DELAY_MASK    (0x00000007UL)            /*!< SPI SPEN DISABLE */

/**
 *  @}
 */

/** @defgroup SPI_SSN_CONFIG SPI Slave Select Signal Config
 *  @{
 *  @brief  Macro definitions about the spi slave select signal config to low/high for application
 */
#define SPI_SSN_LOW     (0x00000000UL)    /*!< SPI SSN LOW */
#define SPI_SSN_HIGH    (0x00000001UL)    /*!< SPI SSN HIGH */

/**
 *  @}
 */

/** @defgroup SPI_INTTYPE SPI Interrupt Number
 *  @{
 *  @brief  Macro definitions about the SPI number of spi interrupt for application
 */
typedef enum {
    SPI_INTERRUPT_RX = 0U,    /*!< SPI receive interrupt number */
    SPI_INTERRUPT_TX,         /*!< SPI send interrupt number */
    SPI_INTERRUPT_COM_END,    /*!< SPI com end interrupt number */
    SPI_INTERRUPT_IDLE,       /*!< SPI idle interrupt number */
    SPI_INTERRUPT_ERROR,      /*!< SPI error interrupt type */
    SPI_INTERRUPT_MAX         /*!< SPI max interrupt number */
} SPI_IntType;

/**
 *  @}
 */

/** @defgroup SPI_MODE SPI Mode Config
 *  @{
 *  @brief  Macro definitions about the SPI number of slave/master for application
 */
typedef enum {
    SPI_SLAVE_MODE = 0U,    /*!< SPI slave mode */
    SPI_MASTER_MODE         /*!< SPI master mode */
} SPI_Mode;

/**
 *  @}
 */

/** @defgroup SPI_CLKPHASE SPI Clk Phase Config
 *  @{
 *  @brief  Macro definitions about the SPI clk phase config to odd or even for application
 */
typedef enum {
    SPI_CLK_PHASE_EDGE_ODD = 0U,    /*!< SPI clk phase edge odd */
    SPI_CLK_PHASE_EDGE_EVEN         /*!< SPI clk phase edge even */
} SPI_ClkPhase;

/**
 *  @}
 */

/** @defgroup SPI_CLKPOL SPI Clk Polarity Config
 *  @{
 *  @brief  Macro definitions about the SPI clk polarity config to low or high for application
 */
typedef enum {
    SPI_CLK_POLARITY_LOW = 0U,    /*!< SPI clk polarity low*/
    SPI_CLK_POLARITY_HIGH         /*!< SPI clk polarity high */
} SPI_ClkPol;

/**
 *  @}
 */

/** @defgroup SPI_SSLPOL SPI Slave Select Lines Polarity Config
 *  @{
 *  @brief  Macro definitions about SPI slave select line polarity active low or high for application
 */
typedef enum {
    SPI_SSL_POLARITY_ACTIVE_LOW = 0U,    /*!< SPI ssl polarity low*/
    SPI_SSL_POLARITY_ACTIVE_HIGH         /*!< SPI ssl polarity high*/
} SPI_SslPol;

/**
 *  @}
 */

/** @defgroup SPI_BITORDER SPI Bit Order Config
 *  @{
 *  @brief  Macro definitions about SPI bit order MSB or LSB config for application
 */
typedef enum {
    SPI_BIT_ORDER_MSB_FIRST = 0U,    /*!< SPI bit order first msb */
    SPI_BIT_ORDER_LSB_FIRST          /*!< SPI bit order first lsb */
} SPI_BitOrder;

/**
 *  @}
 */

/** @defgroup SPI_SSLMODE SPI Slave Select Line Mode Config
 *  @{
 *  @brief  Macro definitions about SPI slave select line mode or clk syn mode config for application
 */
typedef enum {
    SPI_SSL_MODE_SPI = 0U,    /*!< SPI ssl mode */
    SPI_SSL_MODE_CLK_SYN      /*!< SPI clk syn mode */
} SPI_SslMode;

/**
 *  @}
 */

/** @defgroup SPI_COMMMODE SPI Communication Mode Config
 *  @{
 *  @brief  Macro definitions about SPI communication mode full-duplex/send-only/receive-only config for application
 */
typedef enum {
    SPI_FULL_DUPLEX_COMM_MODE = 0U,    /*!< SPI full duplex comm mode */
    SPI_TX_ONLY_COMM_MODE,             /*!< SPI send only comm mode */
    SPI_RX_ONLY_COMM_MODE              /*!< SPI receive only comm mode */
} SPI_CommMode;

/**
 *  @}
 */

/** @defgroup SPI_SLAVESELNO SPI Slave Number Select
 *  @{
 *  @brief  Macro definitions about SPI slave select number for application
 */
typedef enum {
    SPI_SLAVE_SEL_NO_0 = 0U,    /*!< SPI slave select NO.0 */
    SPI_SLAVE_SEL_NO_1,         /*!< SPI slave select NO.1 */
    SPI_SLAVE_SEL_NO_2,         /*!< SPI slave select NO.2 */
    SPI_SLAVE_SEL_NO_3,         /*!< SPI slave select NO.3 */
    SPI_SLAVE_SEL_NO_4,         /*!< SPI slave select NO.4 */
    SPI_SLAVE_SEL_NO_5,         /*!< SPI slave select NO.5 */
    SPI_SLAVE_SEL_NO_6,         /*!< SPI slave select NO.6 */
    SPI_SLAVE_SEL_NO_7          /*!< SPI slave select NO.7 */
} SPI_SlaveSelNo;

/**
 *  @}
 */

/** @defgroup SPI_MOSIIDLEVALUEFIX SPI Master Output Slave Input line Idle Value Config
 *  @{
 *  @brief  Macro definitions about SPI master output slave input line idle status low or high config
 */
typedef enum {
    SPI_MOSI_IDLE_VALUE_FIXING_LOW = 0U,    /*!< MOSI level low during MOSI idling */
    SPI_MOSI_IDLE_VALUE_FIXING_HIGH,        /*!<  MOSI level high during MOSI idling */
} SPI_MosiIdleValueFix;

/**
 *  @}
 */

/** @defgroup SPI_PARITY SPI Parity Mode Config
 *  @{
 *  @brief  Macro definitions about SPI parity mode odd or even config
 */
typedef enum {
    SPI_PARITY_MODE_ODD = 0U,    /*!< Select even parity */
    SPI_PARITY_MODE_EVEN         /*!< Select odd parity */
} SPI_Parity;

/**
 *  @}
 */

/** @defgroup SPI_DMATYPE SPI DMA Work Mode Config
 *  @{
 *  @brief  Macro definitions about SPI dma work mode send/receive/duplex config
 */
typedef enum {
    SPI_DMA_MODE_SEND = 0U,    /*!< Select DMA send */
    SPI_DMA_MODE_RECEIVE,      /*!< Select DMA receive */
    SPI_DMA_MODE_DUPLEX        /*!< Select DMA duplex */
} SPI_DmaType;

/**
 *  @}
 */

/** @defgroup SPI_CLKDIV SPI Clk Divider Config
 *  @{
 *  @brief  Macro definitions about SPI divider 1/2/4/8 config
 */
typedef enum {
    SPI_DIV_1 = 0U,    /*!< SPI CLK 1DIV */
    SPI_DIV_2,         /*!< SPI CLK 2DIV */
    SPI_DIV_4,         /*!< SPI CLK 4DIV */
    SPI_DIV_8,         /*!< SPI CLK 8DIV */
} SPI_ClkDiv;

/**
 *  @}
 */

/** @defgroup SPI_BITWIDTH SPI Data Width Config
 *  @{
 *  @brief  Macro definitions about SPI bit width 4~32 config for application
 */
typedef enum {
    SPI_BIT_WIDTH_4_BITS = 3U,    /*!< SPI WIDTH 4BITS */
    SPI_BIT_WIDTH_5_BITS,         /*!< SPI WIDTH 5BITS */
    SPI_BIT_WIDTH_6_BITS,         /*!< SPI WIDTH 6BITS */
    SPI_BIT_WIDTH_7_BITS,         /*!< SPI WIDTH 7BITS */
    SPI_BIT_WIDTH_8_BITS,         /*!< SPI WIDTH 8BITS */
    SPI_BIT_WIDTH_9_BITS,         /*!< SPI WIDTH 9BITS */
    SPI_BIT_WIDTH_10_BITS,        /*!< SPI WIDTH 10BITS */
    SPI_BIT_WIDTH_11_BITS,        /*!< SPI WIDTH 11BITS */
    SPI_BIT_WIDTH_12_BITS,        /*!< SPI WIDTH 12BITS */
    SPI_BIT_WIDTH_13_BITS,        /*!< SPI WIDTH 13BITS */
    SPI_BIT_WIDTH_14_BITS,        /*!< SPI WIDTH 14BITS */
    SPI_BIT_WIDTH_15_BITS,        /*!< SPI WIDTH 15BITS */
    SPI_BIT_WIDTH_16_BITS,        /*!< SPI WIDTH 16BITS */
    SPI_BIT_WIDTH_17_BITS,        /*!< SPI WIDTH 17BITS */
    SPI_BIT_WIDTH_18_BITS,        /*!< SPI WIDTH 18BITS */
    SPI_BIT_WIDTH_19_BITS,        /*!< SPI WIDTH 19BITS */
    SPI_BIT_WIDTH_20_BITS,        /*!< SPI WIDTH 20BITS */
    SPI_BIT_WIDTH_21_BITS,        /*!< SPI WIDTH 21BITS */
    SPI_BIT_WIDTH_22_BITS,        /*!< SPI WIDTH 22BITS */
    SPI_BIT_WIDTH_23_BITS,        /*!< SPI WIDTH 23BITS */
    SPI_BIT_WIDTH_24_BITS,        /*!< SPI WIDTH 24BITS */
    SPI_BIT_WIDTH_25_BITS,        /*!< SPI WIDTH 25BITS */
    SPI_BIT_WIDTH_26_BITS,        /*!< SPI WIDTH 26BITS */
    SPI_BIT_WIDTH_27_BITS,        /*!< SPI WIDTH 27BITS */
    SPI_BIT_WIDTH_28_BITS,        /*!< SPI WIDTH 28BITS */
    SPI_BIT_WIDTH_29_BITS,        /*!< SPI WIDTH 29BITS */
    SPI_BIT_WIDTH_30_BITS,        /*!< SPI WIDTH 30BITS */
    SPI_BIT_WIDTH_31_BITS,        /*!< SPI WIDTH 31BITS*/
    SPI_BIT_WIDTH_32_BITS         /*!< SPI WIDTH 32BITS */
} SPI_BitWidth;

/**
 *  @}
 */

/** @defgroup SPI_INTFLAG SPI Interrupt Flag
 *  @{
 *  @brief  Macro definitions about SPI interrupt flag for application
 */
typedef enum {
    SPI_SPDRFC_FLAG = 23U,    /*!< SPI SPDRFC FLAG */
    SPI_OVRFC_FLAG,           /*!< SPI OVRFC FLAG */
    SPI_MODFC_FLAG = 26U,     /*!< SPI MODFC FLAG */
    SPI_PERFC_FLAG,           /*!< SPI PERFC FLAG */
    SPI_UDRFC_FLAG,           /*!< SPI UDRFC FLAG */
    SPI_SPTEFC_FLAG,          /*!< SPI SPTEFC FLAG */
    SPI_CENDFC_FLAG,          /*!< SPI CENDFC FLAG */
    SPI_SPRFC_FLAG,           /*!< SPI SPRFC FLAG */
} SPI_IntFlag;

/**
 *  @}
 */

/** @defgroup SPI_SPDRTXRX SPI Data For Receive or Send
 *  @{
 *  @brief  Macro definitions about SPI data for receive or send config for application
 */
typedef enum {
    SPI_SPDR_RECEIVE = 0U,    /*!< SPI SPDR Receive */
    SPI_SPDR_SEND             /*!< SPI SPDR Send */
} SPI_SpdrTxRx;

/**
 *  @}
 */

/** @defgroup SPI_SPCR1SPMS SPI Work Line Config
 *  @{
 *  @brief  Macro definitions about SPI work mode 3lines/4lines mode config
 */
typedef enum {
    SPI_SPMS_4LINE = 0U,    /*!< SPI SPMS 4line */
    SPI_SPMS_3LINE          /*!< SPI SPMS 3line */
} SPI_Spcr1Spms;

/**
 *  @}
 */

/** @defgroup SPI_SPCR2SPOM SPI Pin Work Mode
 *  @{
 *  @brief  Macro definitions about SPI pin work mode config cmos or opendrain for application
 */
typedef enum {
    SPI_SPOM_CMOS = 0U,    /*!< SPI SPOM CMOS */
    SPI_SPMS_OPENDRAIN     /*!< SPI SPMS OPENDRAIN */
} SPI_Spcr2Spom;

/**
 *  @}
 */

/** @defgroup SPI_SPCR2PLP2 SPI Work Mode2 Config
 *  @{
 *  @brief  Macro definitions about SPI work mode2 config normal or loopback for application
 */
typedef enum {
    SPI_SPLP2_NORMAL = 0U,    /*!< SPI SPLP2 Normal */
    SPI_SPLP2_LOOPBACK        /*!< SPI SPLP2 Loopback */
} SPI_Spcr2Splp2;

/**
 *  @}
 */

/** @defgroup SPI_SPCRSPLP1 SPI Work Mode1 Config
 *  @{
 *  @brief  Macro definitions about SPI work mode1 config normal or loopback for application
 */
typedef enum {
    SPI_SPLP1_NORMAL = 0U,    /*!< SPI SPLP1 Normal */
    SPI_SPLP1_LOOPBACK        /*!< SPI SPLP1 Loopback */
} SPI_SpcrSplp1;

/**
 *  @}
 */

/** @defgroup SPI_TXFIFOLEVEL SPI Send Fifo Level Config
 *  @{
 *  @brief  Macro definitions about SPI send fifo level config 0x00~0x10 for application
 */
typedef enum {
    SPI_FIFO_TXFULL = 0x0000U,     /*!< Transmit FIFO full */
    SPI_FIFO_TX0 = 0x0000U,        /*!< Transmit FIFO full */
    SPI_FIFO_TX1,                  /*!< Transmit FIFO 15/16 full */
    SPI_FIFO_TX2,                  /*!< Transmit FIFO 14/16 full */
    SPI_FIFO_TX3,                  /*!< Transmit FIFO 13/16 full */
    SPI_FIFO_TX4,                  /*!< Transmit FIFO 12/16 full */
    SPI_FIFO_TX5,                  /*!< Transmit FIFO 11/16 full */
    SPI_FIFO_TX6,                  /*!< Transmit FIFO 10/16 full */
    SPI_FIFO_TX7,                  /*!< Transmit FIFO 9/16 full */
    SPI_FIFO_TX8,                  /*!< Transmit FIFO 8/16 full */
    SPI_FIFO_TX9,                  /*!< Transmit FIFO 7/16 full */
    SPI_FIFO_TX10,                 /*!< Transmit FIFO 6/16 full */
    SPI_FIFO_TX11,                 /*!< Transmit FIFO 5/16 full */
    SPI_FIFO_TX12,                 /*!< Transmit FIFO 4/16 full */
    SPI_FIFO_TX13,                 /*!< Transmit FIFO 3/16 full */
    SPI_FIFO_TX14,                 /*!< Transmit FIFO 2/16 full */
    SPI_FIFO_TX15,                 /*!< Transmit FIFO 1/16 full */
    SPI_FIFO_TX16,                 /*!< Transmit FIFO empty */
    SPI_FIFO_TXEMPTY = 0x0010U,    /*!< Transmit FIFO empty */
    SPI_FIFO_TX_DEPTH = 0x0010U    /*!< Transmit FIFO depth */
} SPI_TxFifoLevel;

/**
 *  @}
 */

/** @defgroup SPI_RXFIFOLEVEL SPI Receive Fifo Level Config
 *  @{
 *  @brief  Macro definitions about SPI Receive fifo level config 0x00~0x10 for application
 */
typedef enum {
    SPI_FIFO_RXEMPTY = 0x0000U,     /*!< Receive FIFO empty */
    SPI_FIFO_RX0 = 0x0000U,         /*!< Receive FIFO empty */
    SPI_FIFO_RX1,                   /*!< Receive FIFO 1/16 full */
    SPI_FIFO_RX2,                   /*!< Receive FIFO 2/16 full */
    SPI_FIFO_RX3,                   /*!< Receive FIFO 3/16 full */
    SPI_FIFO_RX4,                   /*!< Receive FIFO 4/16 full */
    SPI_FIFO_RX5,                   /*!< Receive FIFO 5/16 full */
    SPI_FIFO_RX6,                   /*!< Receive FIFO 6/16 full */
    SPI_FIFO_RX7,                   /*!< Receive FIFO 7/16 full */
    SPI_FIFO_RX8,                   /*!< Receive FIFO 8/16 full */
    SPI_FIFO_RX9,                   /*!< Receive FIFO 9/16 full */
    SPI_FIFO_RX10,                  /*!< Receive FIFO 10/16 full */
    SPI_FIFO_RX11,                  /*!< Receive FIFO 11/16 full */
    SPI_FIFO_RX12,                  /*!< Receive FIFO 12/16 full */
    SPI_FIFO_RX13,                  /*!< Receive FIFO 13/16 full */
    SPI_FIFO_RX14,                  /*!< Receive FIFO 14/16 full */
    SPI_FIFO_RX15,                  /*!< Receive FIFO 15/16 full */
    SPI_FIFO_RX16,                  /*!< Receive FIFO full */
    SPI_FIFO_RXFULL = 0x0010U,      /*!< Receive FIFO full */
    SPI_FIFO_RXDEFAULT = 0x001FU    /*!< To prevent interrupt at reset */
} SPI_RxFifoLevel;

/**
 *  @}
 */

/** @defgroup SPI_PTEPOLARITY SPI Polarity Config
 *  @{
 *  @brief  Macro definitions about SPI polarity config low or high for application
 */
typedef enum {
    SPI_PTE_ACTIVE_LOW  = 0x0000U,    /*!< SPIPTE is active low (normal) */
    SPI_PTE_ACTIVE_HIGH = 0x0001U     /*!< SPIPTE is active high (inverted) */
} SPI_PtePolarity;

/**
 *  @}
 */

/** @defgroup SPI_TRANSFERPROTOCOL SPI Transfer Protocol Config
 *  @{
 *  @brief  Macro definitions about SPI transfer protocol config for application
 */
typedef enum {
    SPI_PROT_POL0PHA0 = 0U,    /*!< SPI PROT POL0PHA0 */
    SPI_PROT_POL0PHA1,         /*!< SPI PROT POL0PHA1 */
    SPI_PROT_POL1PHA0,         /*!< SPI PROT POL1PHA0 */
    SPI_PROT_POL1PHA1          /*!< SPI PROT POL1PHA1 */
} SPI_TransferProtocol;

/**
 *  @}
 */

/** @defgroup SPI_ENDIANNESS SPI Endianness Config
 *  @{
 *  @brief  Macro definitions about SPI endianness config litter or big endian mode
 */
typedef enum {
    SPI_DATA_LITTLE_ENDIAN = 0U,    /*!< LITTLE ENDIAN */
    SPI_DATA_BIG_ENDIAN             /*!< BIG ENDIAN */
} SPI_Endianness;

/**
 *  @}
 */

/** @defgroup SPI_MODECONTROLLER SPI Mode Controller
 *  @{
 *  @brief  Macro definitions about SPI mode controller config for application
 */
typedef enum {
    SPI_MODE_PERIPHERAL    = 0x0000U,        /*!< SPI peripheral */
    SPI_MODE_CONTROLLER    = 0x40000000U,    /*!< SPI controller */
    SPI_MODE_PERIPHERAL_OD = 0x20000000U,    /*!< SPI peripheral w/ output disabled */
    SPI_MODE_CONTROLLER_OD = 0x60000000U     /*!< SPI controller w/ output disabled */
} SPI_ModeController;

/**
 *  @}
 */

/** @defgroup SPI_FUNCTIONALSTATE SPI Functional State
 *  @{
 *  @brief  Macro definitions about SPI functional state enable or disable config
 */
typedef enum logicVal SPI_FunctionalState;

/**
 *  @}
 */

/**
 *  @}
 */


/*******************************************************************************
 * Functions
 ******************************************************************************/
/**
 * \brief  SPI get Receive fifo data unit status
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned the status of receive fifo data
 *                 - 0~32: Data quantity of receive fifo
 */
static inline uint32_t SPI_getRxFifoDataUnitStatus (SPI_TypeDef *spi)
{
    return READ_REG(spi->SPRFSR.WORDVAL) & SPI_SPRFSR_RFDN_M;
}

/**
 * \brief  SPI get send fifo empty unit status
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned the status of send fifo data
 *                 - 0~32: Data quantity of receive fifo
 */
static inline uint32_t SPI_getTxFifoEmptyUnitStatus (SPI_TypeDef *spi)
{
    return READ_REG(spi->SPTFSR.WORDVAL) & SPI_SPTFSR_TFDN_M;
}

/**
 * \brief  SPI send/receive data in master mode
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  data    data: Data spi send
 * \return returned spi receive data
 *                  - data: Data spi receive or SPI_TIMEOUT_ERROR
 */
static inline uint32_t SPI_txrxIntMasterMode (SPI_TypeDef *spi, uint32_t data)
{
    uint32_t recvData = 0UL;

    if (READ_BIT(spi->SPSR.WORDVAL, SPI_SPSR_SPTEF) == 0UL)
    {
        WRITE_REG(spi->SPDR.WORDVAL, data);
    }

    while (READ_BIT(spi->SPSR.WORDVAL, SPI_SPSR_CENDF) == 0UL)
    {
        ;
    }

    if (READ_REG(spi->SPSR.WORDVAL) == 0UL)
    {
        /* Do nothing, just for read SPSR reg and avoid compile warning */
    }

    CLEAR_BIT(spi->SPDCR1.WORDVAL, SPI_SPDCR1_SPRDTD);
    /* READ DATA */
    recvData = READ_REG(spi->SPDR.WORDVAL);

    WRITE_REG(spi->SPSCR.WORDVAL, 0xFD800000UL);

    return recvData;
}

/**
 * \brief  SPI send/receive data
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  data    data: Data spi send
 * \return returned spi receive data
 *                  - data: Data spi receive
 */
static inline uint32_t SPI_transmitReceive (SPI_TypeDef *spi, uint32_t data)
{
    while(spi->SPSR.BIT.SPTEF == 0){};
    WRITE_REG(spi->SPDR.WORDVAL, data);
    while(spi->SPSR.BIT.SPRF == 0){}
    return READ_REG(spi->SPDR.WORDVAL);
}

/**
 * \brief  SPI send data in master mode
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  data    data: Data spi send
 */
static inline void SPI_sendIntMasterMode (SPI_TypeDef *spi, uint32_t data)
{
    if (READ_BIT(spi->SPSR.WORDVAL, SPI_SPSR_SPTEF) == 0UL)
    {
        WRITE_REG(spi->SPDR.WORDVAL, data);
    }

}

/**
 * \brief  SPI send data in slave mode
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  data    data: Data spi send
 */
static inline void SPI_sendIntSlaveMode (SPI_TypeDef *spi, uint32_t data)
{
    if (READ_BIT(spi->SPSR.WORDVAL, SPI_SPSR_SPTEF) == 0UL)
    {
        WRITE_REG(spi->SPDR.WORDVAL, data);
    }
}

/**
 * \brief  SPI receive data in slave interrupt mode
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi receive data
 *                 - data: Data spi receive
 */
static inline uint32_t SPI_receiveIntSlaveMode (SPI_TypeDef *spi)
{
    uint32_t recvData = 0x0UL;

    if (READ_BIT (spi->SPSR.WORDVAL, SPI_SPSR_SPRF) == 0UL)
    {
        /* choose rxdata_buf */
        CLEAR_BIT(spi->SPDCR1.WORDVAL, SPI_SPDCR1_SPRDTD);
        recvData = READ_REG(spi->SPDR.WORDVAL);
        WRITE_REG(spi->SPSCR.WORDVAL, 0xFD800000UL);
    }

    return recvData;
}

/**
 * \brief  SPI receive data in master interrupt mode
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi receive data
 *                 - data: Data spi receive
 */
static inline uint32_t SPI_receiveIntMasterMode (SPI_TypeDef *spi)
{
    uint32_t recvData = 0x0UL;

    if (READ_BIT(spi->SPSR.WORDVAL, SPI_SPSR_SPTEF) == 0UL)
    {
        WRITE_REG(spi->SPDR.WORDVAL, 0xFFUL);
        SET_BIT(spi->SPCR2.WORDVAL, SPI_SPCR2_RMSTTG);
    }

    if (READ_BIT(spi->SPSR.WORDVAL, SPI_SPSR_SPRF) == 0UL)
    {
        SET_BIT(spi->SPCR2.WORDVAL, SPI_SPCR2_RMEDTG);
        if (READ_REG(spi->SPSR.WORDVAL) == 0UL)
        {
            /* Do nothing, just for read SPSR reg and avoid compile warning */
        }
        /* choose rxdata_buf */
        CLEAR_BIT(spi->SPDCR1.WORDVAL, SPI_SPDCR1_SPRDTD);
        /* READ DATA */
        recvData = READ_REG(spi->SPDR.WORDVAL);
        SET_BIT(spi->SPSCR.WORDVAL, SPI_SPSCR_SPRFC);
    }

    return recvData;
}

/**
 * \brief  SPI receive and send data in slave interrupt mode
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi receive data
 *                 - data: Data spi receive
 */
static inline uint32_t SPI_txrxIntSlaveMode (SPI_TypeDef *spi, uint32_t data)
{
    uint32_t recvData = 0x0UL;

    if (READ_BIT(spi->SPSR.WORDVAL, SPI_SPSR_SPTEF) == 0UL)
    {
        WRITE_REG(spi->SPDR.WORDVAL, data);
    }

    if (READ_BIT(spi->SPSR.WORDVAL, SPI_SPSR_SPRF) == 0UL)
    {
        /* choose rxdata_buf */
        CLEAR_BIT(spi->SPDCR1.WORDVAL, SPI_SPDCR1_SPRDTD);
        recvData = READ_REG(spi->SPDR.WORDVAL);
        WRITE_REG(spi->SPSCR.WORDVAL, 0xFD800000UL);
    }

    return recvData;
}

/**
 * \brief  SPI receive and send data in slave interrupt mode frist step
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  data    data: Data spi send
 */
static inline void SPI_txrxIntSlaveModeFirstStep (SPI_TypeDef *spi, uint32_t data)
{
    WRITE_REG(spi->SPDR.WORDVAL, data);
    SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPE);
}

/**
 * \brief  SPI receive/send data start DMA
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  mode    SPI DMA Typedef
 *                  This parameter can be any value of @ref SPI_DMATYPE
 */
static inline void SPI_startDMASendAndReceive (SPI_TypeDef *spi, SPI_DmaType mode)
{
    if (mode == SPI_DMA_MODE_RECEIVE)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_RXDMAEN | SPI_SPCR1_SPE);
    }
    else if (mode == SPI_DMA_MODE_SEND)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPE | SPI_SPCR1_TXDMAEN);
    }
    else
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_RXDMAEN | SPI_SPCR1_SPE | SPI_SPCR1_TXDMAEN);
    }
}

/**
 * \brief  SPI enale module
 * \param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * \param  newState    ENABLE/DISABLE
 *                      This parameter can be any value of @ref SPI_FUNCTIONALSTATE
 */
static inline void SPI_enableModule (SPI_TypeDef *spi, SPI_FunctionalState newState)
{
    if (newState == ENABLE)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPE);
    }
    else
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPE);
    }
}

/**
 * \brief  SPI set work pin number 4lines/3lines
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  mode    SPMS 4LINES/3LINES
 *                  This parameter can be any value of @ref SPI_SPCR1SPMS
 */
static inline void SPI_setWorkPinNumber (SPI_TypeDef *spi, SPI_Spcr1Spms mode)
{
    if (mode == SPI_SPMS_4LINE)
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPMS);
    }
    else
    {
        /* LINE mode */
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPMS);
    }
}

/**
 * \brief  SPI Set pin work mode
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  mode    SPOM CMOS/OPEN DRIVER
 *                  This parameter can be any value of @ref SPI_SPCR2SPOM
 */
static inline void SPI_setPinMode (SPI_TypeDef *spi, SPI_Spcr2Spom mode)
{
    if (mode == SPI_SPOM_CMOS)
    {
        CLEAR_BIT(spi->SPCR2.WORDVAL, SPI_SPCR2_SPOM);
    }
    else
    {
        SET_BIT(spi->SPCR2.WORDVAL, SPI_SPCR2_SPOM);
    }
}

/**
 * \brief  SPI Set Work Mode nomal or loopback mode2
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  mode    SPLP2 NORMAL/LOOPBACK
 *                  This parameter can be any value of @ref SPI_SPCR2SPLP2
 */
static inline void SPI_setWorkMode2 (SPI_TypeDef *spi, SPI_Spcr2Splp2 mode)
{
    if (mode == SPI_SPLP2_NORMAL)
    {
        CLEAR_BIT(spi->SPCR2.WORDVAL, SPI_SPCR2_SPLP2);
    }
    else
    {
        SET_BIT(spi->SPCR2.WORDVAL, SPI_SPCR2_SPLP2);
    }
}

/**
 * \brief  SPI Set Work Mode nomal or loopback mode1
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  mode    SPLP1 NORMAL/LOOPBACK
 *                  This parameter can be any value of @ref SPI_SPCRSPLP1
 */
static inline void SPI_setWorkMode1 (SPI_TypeDef *spi, SPI_SpcrSplp1 mode)
{
    if (mode == SPI_SPLP1_NORMAL)
    {
        CLEAR_BIT(spi->SPCR2.WORDVAL, SPI_SPCR2_SPLP1);
    }
    else
    {
        SET_BIT(spi->SPCR2.WORDVAL, SPI_SPCR2_SPLP1);
    }
}

/**
 * \brief  SPI get data from receive fifo or send fifo
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  mode    SPDR RECEIVE/SEND
 *                  This parameter can be any value of @ref SPI_SPCRSPLP1
 */
static inline void SPI_getDataFromFifo (SPI_TypeDef *spi, SPI_SpcrSplp1 mode)
{
    if (mode == SPI_SPLP1_NORMAL)
    {
        CLEAR_BIT(spi->SPDCR1.WORDVAL, SPI_SPDCR1_SPRDTD);
    }
    else
    {
        SET_BIT(spi->SPDCR1.WORDVAL, SPI_SPDCR1_SPRDTD);
    }
}

/**
 * \brief  SPI Set fifo send trg
 * \param  spi      SPI pointer to a SPI_TypeDef structure
 *                   - SPI1: SPI1 base address index
 *                   - SPI2: SPI2 base address index
 *                   - SPI3: SPI3 base address index
 *                   - SPI4: SPI4 base address index
 * \param  Depth    Sending FIFO empty flag threshold setting
 *                   This parameter is an unsigned integer that is greater
 *                   than or equal to 0x0UL and less than or equal to 0x0FUL
 */
static inline void SPI_setFifoTxtrg (SPI_TypeDef *spi, uint32_t Depth)
{
    CLEAR_BIT(spi->SPDCR2.WORDVAL, SPI_SPDCR2_TTRG_M);
    SET_BIT(spi->SPDCR2.WORDVAL, (uint32_t)(Depth << SPI_SPDCR2_TTRG_S));
}

/**
 * \brief  SPI Set fifo receive trg
 * \param  spi      SPI pointer to a SPI_TypeDef structure
 *                   - SPI1: SPI1 base address index
 *                   - SPI2: SPI2 base address index
 *                   - SPI3: SPI3 base address index
 *                   - SPI4: SPI4 base address index
 * \param  Depth    Sending FIFO empty flag threshold setting
 *                   This parameter is an unsigned integer that is greater
 *                   than or equal to 0x0UL and less than or equal to 0x0FUL
 */
static inline void SPI_setFifoRxtrg (SPI_TypeDef *spi, uint32_t Depth)
{
    CLEAR_BIT(spi->SPDCR2.WORDVAL, SPI_SPDCR2_RTRG_M);
    SET_BIT(spi->SPDCR2.WORDVAL, (uint32_t)(Depth << SPI_SPDCR2_RTRG_S));
}

/**
 * \brief  SPI enable send fifo empty interrupt
 * \param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * \param  newState    ENABLE/DISABLE
 *                      This parameter can be any value of @ref SPI_FUNCTIONALSTATE
 */
static inline void SPI_enableTxFifoEmptyInt (SPI_TypeDef *spi, SPI_FunctionalState newState)
{
    if (newState == ENABLE)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPTIE);
    }
    else
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPTIE);
    }
}

/**
 * \brief  SPI enable idle interrupt
 * \param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * \param  newState    ENABLE/DISABLE
 *                      This parameter can be any value of @ref SPI_FUNCTIONALSTATE
 */
static inline void SPI_enableIdleInt (SPI_TypeDef *spi, SPI_FunctionalState newState)
{
    if (newState == ENABLE)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPIIE);
    }
    else
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPIIE);
    }
}

/**
 * \brief  SPI enable receive fifo full interrupt
 * \param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * \param  newState    ENABLE/DISABLE
 *                      This parameter can be any value of @ref SPI_FUNCTIONALSTATE
 */
static inline void SPI_enableRxFifoFullInt (SPI_TypeDef *spi, SPI_FunctionalState newState)
{
    if (newState == ENABLE)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPRIE);
    }
    else
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPRIE);
    }
}

/**
 * \brief  SPI enable error interrupt
 * \param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * \param  newState    ENABLE/DISABLE
 *                      This parameter can be any value of @ref SPI_FUNCTIONALSTATE
 */
static inline void SPI_enableErrorInt (SPI_TypeDef *spi, SPI_FunctionalState newState)
{
    if (newState == ENABLE)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPEIE);
    }
    else
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPEIE);
    }
}

/**
 * \brief  SPI Set mode error detection
 * \param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * \param  newState    ENABLE/DISABLE
 *                      This parameter can be any value of @ref SPI_FUNCTIONALSTATE
 */
static inline void SPI_setModeErrotDetect (SPI_TypeDef *spi, SPI_FunctionalState newState)
{
    if (newState == ENABLE)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_MODFEN);
    }
    else
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_MODFEN);
    }
}

/**
 * \brief  SPI Set Burst transmission insert frame delay
 * \param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * \param  newState    ENABLE/DISABLE
 *                      This parameter can be any value of @ref SPI_FUNCTIONALSTATE
 */
static inline void SPI_setInsertFrameDelay (SPI_TypeDef *spi, SPI_FunctionalState newState)
{
    if (newState == ENABLE)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_BFDS);
    }
    else
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_BFDS);
    }
}

/**
 * \brief  SPI Set spck auto stop function
 * \param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * \param  newState    ENABLE/DISABLE
 *                      This parameter can be any value of @ref SPI_FUNCTIONALSTATE
 */
static inline void SPI_setSpckAutoStopFunction (SPI_TypeDef *spi, SPI_FunctionalState newState)
{
    if (newState == ENABLE)
    {
        SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_CLKASE);
    }
    else
    {
        CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_CLKASE);
    }
}

/**
 * \brief  SPI Set SSL invalid delay
 * \param  spi          SPI pointer to a SPI_TypeDef structure
 *                       - SPI1: SPI1 base address index
 *                       - SPI2: SPI2 base address index
 *                       - SPI3: SPI3 base address index
 *                       - SPI4: SPI4 base address index
 * \param  newState     ENABLE/DISABLE
 *                       This parameter can be any value of @ref SPI_FUNCTIONALSTATE
 * \param  cmd_index    cmd index
 *                       This parameter is an unsigned integer that is greater
 *                       than or equal to 0x0UL and less than or equal to 0x07UL
 */
static inline void SPI_setSslInvalidDelay (SPI_TypeDef *spi, SPI_FunctionalState newState, uint32_t cmd_index)
{
    if (newState != DISABLE)
    {
        SET_BIT(TYPE32(&(spi->SPCMD1.WORDVAL) + cmd_index), SPI_SPCMD_SLNDEN);
    }
    else
    {
        CLEAR_BIT(TYPE32(&(spi->SPCMD1.WORDVAL) + cmd_index), SPI_SPCMD_SLNDEN);
    }
}

/**
 * \brief  SPI Set next visit delay
 * \param  spi          SPI pointer to a SPI_TypeDef structure
 *                       - SPI1: SPI1 base address index
 *                       - SPI2: SPI2 base address index
 *                       - SPI3: SPI3 base address index
 *                       - SPI4: SPI4 base address index
 * \param  newState     ENABLE/DISABLE
 *                       This parameter can be any value of @ref SPI_FUNCTIONALSTATE
 * \param  cmd_index    cmd index
 *                       This parameter is an unsigned integer that is greater
 *                       than or equal to 0x0UL and less than or equal to 0x07UL
 */
static inline void SPI_setNextVisitDelay (SPI_TypeDef *spi, SPI_FunctionalState newState, uint32_t cmd_index)
{
    if (newState != DISABLE)
    {
        SET_BIT(TYPE32(&(spi->SPCMD1.WORDVAL) + cmd_index), SPI_SPCMD_SPNDEN);
    }
    else
    {
        CLEAR_BIT(TYPE32(&(spi->SPCMD1.WORDVAL) + cmd_index), SPI_SPCMD_SPNDEN);
    }
}

/**
 * \brief  SPI set spck delay
 * \param  spi          SPI pointer to a SPI_TypeDef structure
 *                       - SPI1: SPI1 base address index
 *                       - SPI2: SPI2 base address index
 *                       - SPI3: SPI3 base address index
 *                       - SPI4: SPI4 base address index
 * \param  newState     ENABLE/DISABLE
 *                       This parameter can be any value of @ref SPI_FUNCTIONALSTATE
 * \param  cmd_index    cmd index
 *                       This parameter is an unsigned integer that is greater
 *                       than or equal to 0x0UL and less than or equal to 0x07UL
 */
static inline void SPI_setSpckDelay (SPI_TypeDef *spi, SPI_FunctionalState newState, uint32_t cmd_index)
{
    if ((newState != DISABLE))
    {
        SET_BIT(TYPE32(&(spi->SPCMD1.WORDVAL) + cmd_index), SPI_SPCMD_CLKDEN);
    }
    else
    {
        CLEAR_BIT(TYPE32(&(spi->SPCMD1.WORDVAL) + cmd_index), SPI_SPCMD_CLKDEN);
    }
}

/**
 * \brief  SPI receive and send data in master interrupt mode
 * \param  spi       SPI pointer to a SPI_TypeDef structure
 *                    - SPI1: SPI1 base address index
 *                    - SPI2: SPI2 base address index
 *                    - SPI3: SPI3 base address index
 *                    - SPI4: SPI4 base address index
 * \param  TxData    SPI sending data
 * \return returned spi receive data or SPI_TIMEOUT_ERROR
 *                    - data: Data spi receive
 */
static inline uint32_t SPI_transmitReceiveIntMaster (SPI_TypeDef *spi, uint32_t TxData)
{
    uint32_t recvData = 0x0UL;

    if (READ_REG(spi->SPTFSR.WORDVAL) == 0)
    {
        WRITE_REG(spi->SPDR.WORDVAL, TxData);
    }

    if (READ_REG(spi->SPRFSR.WORDVAL) == 0)
    {
        recvData = READ_REG(spi->SPDR.WORDVAL);
    }

    return recvData;
}

/**
 * \brief  SPI reset fifo
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 */
static inline void SPI_resetFifo (SPI_TypeDef *spi)
{
    WRITE_REG(spi->SPFCR.WORDVAL, SPI_SPFCR_SPFRST);
}

/**
 * \brief  SPI clear interrupt flag
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  Flag    SPI interrupt flag
 *                  This parameter can be any value of @ref SPI_INTFLAG
 */
static inline void SPI_clearFlag (SPI_TypeDef *spi, SPI_IntFlag Flag)
{
    SET_BIT(spi->SPSCR.WORDVAL, 0x1UL << Flag);
}

/**
 * \brief  SPI get sending fifo empty value
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi sending fifo empty value
 */
static inline uint32_t SPI_getSendFifoEmptyStatus (SPI_TypeDef *spi)
{
    return READ_REG(spi->SPTFSR.WORDVAL);
}

/**
 * \brief  SPI get receive fifo value
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi receive fifo value
 *                 This parameter is an unsigned integer that is greater
 *                 than or equal to 0x0UL and less than or equal to 16UL
 */
static inline uint32_t SPI_getReceiveFifoStatus (SPI_TypeDef *spi)
{
    return READ_REG(spi->SPRFSR.WORDVAL);
}

/**
 * \brief  SPI get Status register value
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi Status register value
 */
static inline uint32_t SPI_getStatusRegister (SPI_TypeDef *spi)
{
    return READ_REG(spi->SPSR.WORDVAL);
}

/**
 * \brief  SPI Set send data Length
 * \param  spi           SPI pointer to a SPI_TypeDef structure
 *                        - SPI1: SPI1 base address index
 *                        - SPI2: SPI2 base address index
 *                        - SPI3: SPI3 base address index
 *                        - SPI4: SPI4 base address index
 * \param  charLength    send data length
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x1FUL
 */
static inline void SPI_setcharLength (SPI_TypeDef *spi, uint32_t charLength)
{
    CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPE);
    WRITE_REG(spi->SPCMD0.WORDVAL, (READ_REG(spi->SPCMD0.WORDVAL) & ~SPI_SPCMD_SPB_M ) |\
              ((charLength - 1UL) << SPI_SPCMD_SPB_S ));
    SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPE);
}

/**
 * \brief  SPI reset send fifo
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 */
static inline void SPI_resetTxFifo (SPI_TypeDef *spi)
{
    /* Reset the TX FIFO.*/
    SET_BIT(spi->SPFCR.WORDVAL, SPI_SPFCR_SPFRST);
}

/**
 * \brief  SPI reset receive fifo
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 */
static inline void SPI_resetRxFifo (SPI_TypeDef *spi)
{
    /* Reset the RX FIFO.*/
    SET_BIT(spi->SPFCR.WORDVAL, SPI_SPFCR_SPFRST);
}

/**
 * \brief  SPI set fifo interrupt level
 * \param  spi        SPI pointer to a SPI_TypeDef structure
 *                     - SPI1: SPI1 base address index
 *                     - SPI2: SPI2 base address index
 *                     - SPI3: SPI3 base address index
 *                     - SPI4: SPI4 base address index
 * \param  txLevel    SPI send fifo level
 *                     This parameter can be any value of @ref SPI_TXFIFOLEVEL
 * \param  rxLevel    SPI receive fifo level
 *                     This parameter can be any value of @ref SPI_RXFIFOLEVEL
 */
static inline void SPI_setFifoInterruptLevel (SPI_TypeDef *spi, SPI_TxFifoLevel txLevel, SPI_RxFifoLevel rxLevel)
{
    /* Set the FIFO interrupt levels.*/
    WRITE_REG(spi->SPDCR2.WORDVAL, ((uint32_t)txLevel << SPI_SPDCR2_TTRG_S) | (uint32_t)rxLevel);
}

/**
 * \brief  SPI get fifo interrupt level
 * \param  spi        SPI pointer to a SPI_TypeDef structure
 *                     - SPI1: SPI1 base address index
 *                     - SPI2: SPI2 base address index
 *                     - SPI3: SPI3 base address index
 *                     - SPI4: SPI4 base address index
 * \param  txLevel    SPI send fifo level
 *                     This parameter can be any value of @ref SPI_TXFIFOLEVEL
 * \param  rxLevel    SPI receive fifo level
 *                     This parameter can be any value of @ref SPI_RXFIFOLEVEL
 */
static inline void SPI_getFifoInterruptLevel (SPI_TypeDef *spi, SPI_TxFifoLevel *txLevel, SPI_RxFifoLevel *rxLevel)
{
    /* Extract the transmit and receive FIFO levels.*/
    *txLevel = (SPI_TxFifoLevel)(((uint32_t)READ_REG(spi->SPDCR2.WORDVAL) & SPI_SPDCR2_TTRG_M) >> SPI_SPDCR2_TTRG_S);
    *rxLevel = (SPI_RxFifoLevel)((uint32_t)(READ_REG(spi->SPDCR2.WORDVAL) & SPI_SPDCR2_RTRG_M));
}

/**
 * \brief  SPI get sending fifo level
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi send fifo level
 *                 This parameter is an unsigned integer that is greater
 *                 than or equal to 0x0UL and less than or equal to 16UL
 */
static inline SPI_TxFifoLevel SPI_getTxFifoStatus (SPI_TypeDef *spi)
{
    /* Get the current FIFO status */
    return (SPI_TxFifoLevel)(READ_REG(spi->SPTFSR.WORDVAL) & SPI_SPTFSR_TFDN_M);
}

/**
 * \brief  SPI get receive fifo level
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi receive fifo value
 *                 This parameter is an unsigned integer that is greater
 *                 than or equal to 0x0UL and less than or equal to 16UL
 */
static inline SPI_RxFifoLevel SPI_getRxFifoStatus (SPI_TypeDef *spi)
{
    /* Get the current FIFO status */
    return (SPI_RxFifoLevel)(READ_REG(spi->SPRFSR.WORDVAL) & SPI_SPRFSR_RFDN_M);
}

/**
 * \brief  SPI is busy detect
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi busy status
 *                 - 1: busy
 *                 - 0: no busy
 */
static inline bool SPI_isBusy (SPI_TypeDef *spi)
{
    /* Determine if the SPI is busy.*/
    return ((READ_REG(spi->SPSR.WORDVAL) & SPI_SPSR_IDLNF) != 0UL) ? 0x1UL : 0x0UL;
}

/**
 * \brief  SPI write data to DR register
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  data    SPI sending data
 *                  This parameter is an unsigned integer that is greater
 *                  than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 */
static inline void SPI_writeDataNonBlocking (SPI_TypeDef *spi, uint32_t data)
{
    /* Write data to the transmit buffer.*/
	WRITE_REG(spi->SPDR.WORDVAL, data);
	
}

/**
 * \brief  SPI read data from DR register
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi read data
 *                 This parameter is an unsigned integer that is greater
 *                 than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 */
static inline uint32_t SPI_readDataNonBlocking (SPI_TypeDef *spi)
{
    /* Check for data to read.*/
    return (READ_REG(spi->SPDR.WORDVAL));
}

/**
 * \brief  SPI write data to DR register in blocking fifo
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  data    SPI sending data or SPI_TIMEOUT_ERROR
 *                  This parameter is an unsigned integer that is greater
 *                  than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 */
static inline void SPI_writeDataBlockingFifo (SPI_TypeDef *spi, uint32_t data)
{
    /* Wait until the transmit buffer is not full.*/
    if (SPI_getTxFifoStatus(spi) != SPI_FIFO_TXFULL)
    {
        /* Write data to the transmit buffer.*/
        WRITE_REG(spi->SPDR.WORDVAL, data);
    }

}

/**
 * \brief  SPI read data from DR register in blocking fifo
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi read data or SPI_TIMEOUT_ERROR
 *                 This parameter is an unsigned integer that is greater
 *                 than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 */
static inline uint32_t SPI_readDataBlockingFifo (SPI_TypeDef *spi)
{
    uint32_t rxData = 0x0UL;

    /* Check for data to read.*/
    while (SPI_getRxFifoStatus(spi) == SPI_FIFO_RXEMPTY)
    {  
    }
    rxData = READ_REG(spi->SPDR.WORDVAL);
    return rxData;
}

/**
 * \brief  SPI write data to DR register in blocking no fifo
 * \param  spi     SPI pointer to a SPI_TypeDef structure
 *                  - SPI1: SPI1 base address index
 *                  - SPI2: SPI2 base address index
 *                  - SPI3: SPI3 base address index
 *                  - SPI4: SPI4 base address index
 * \param  data    SPI sending data or SPI_TIMEOUT_ERROR
 *                  This parameter is an unsigned integer that is greater
 *                  than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 */
static inline void SPI_writeDataBlockingNonFifo (SPI_TypeDef *spi, uint32_t data)
{
    /* Wait until the transmit buffer is not full.*/
    if (READ_REG(spi->SPTFSR.WORDVAL) == 0UL)
    {
        /* Write data to the transmit buffer.*/
        WRITE_REG(spi->SPDR.WORDVAL, data);
    }
}

/**
 * \brief  SPI read data to DR register in blocking no fifo
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi read data
 *                 This parameter is an unsigned integer that is greater
 *                 than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 */
static inline uint32_t SPI_readDataBlockingNonFifo (SPI_TypeDef *spi)
{
    /* Check for data to read.*/
    return (READ_REG(spi->SPDR.WORDVAL));
}

/**
 * \brief  SPI enable tri wires
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 */
static inline void SPI_enableTriWire (SPI_TypeDef *spi)
{
    /* Set the tri-wire bit to enable 3-wire mode.*/
    SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPMS);
}

/**
 * \brief  SPI disable tri wires
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 */
static inline void SPI_disableTriWire (SPI_TypeDef *spi)
{
    /* Clear the tri-wire bit to disable 3-wire mode.*/
    CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPMS);
}

/**
 * \brief  SPI enable loopback
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 */
static inline void SPI_enableLoopback (SPI_TypeDef *spi)
{
    /* Set the bit that enables loopback mode.*/
    SET_BIT(spi->SPCR2.WORDVAL, SPI_SPCR2_SPLP2);
}

/**
 * \brief  SPI disable loopback
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 */
static inline void SPI_disableLoopback (SPI_TypeDef *spi)
{
    /* Clear the bit that enables loopback mode.*/
    CLEAR_BIT(spi->SPCR2.WORDVAL, SPI_SPCR2_SPLP2);
}

/**
 * \brief  SPI set spclk signal polarity
 * \param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * \param  polarity    SPI spclk signal polarity
 *                      This parameter can be any value of @ref SPI_PTEPOLARITY
 */
static inline void SPI_setSpclkSignalPolarity (SPI_TypeDef *spi, SPI_PtePolarity polarity)
{
    /* Write the polarity of the SPIPTE signal to the register.*/
    if (polarity == SPI_PTE_ACTIVE_LOW)
    {
        CLEAR_BIT(spi->SPCMD0.WORDVAL, SPI_SPCMD_CPOL);
    }
    else
    {
        SET_BIT(spi->SPCMD0.WORDVAL, SPI_SPCMD_CPOL);
    }
}

/**
 * \brief  SPI set send fifo transmit delay
 * \param  spi      SPI pointer to a SPI_TypeDef structure
 *                   - SPI1: SPI1 base address index
 *                   - SPI2: SPI2 base address index
 *                   - SPI3: SPI3 base address index
 *                   - SPI4: SPI4 base address index
 * \param  delay    SPI send fifo delay
 *                   This parameter is an unsigned integer that is greater
 *                   than or equal to 0x0UL and less than or equal to 0x07UL
 */
static inline void SPI_setTxFifoTransmitDelay (SPI_TypeDef *spi, uint32_t delay)
{
    CLEAR_BIT(spi->SPDLR.WORDVAL, SPI_SPDLR_SCKDL_M);
    SET_BIT(spi->SPDLR.WORDVAL, delay);
}

/**
 * \brief  SPI enable talk
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 */
static inline void SPI_enableTalk (SPI_TypeDef *spi)
{
    SET_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPE);
}

/**
 * \brief  SPI disable talk
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 */
static inline void SPI_disableTalk (SPI_TypeDef *spi)
{
    CLEAR_BIT(spi->SPCR1.WORDVAL, SPI_SPCR1_SPE);
}

/**
 * \brief  SPI reset module
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 */
static inline void SPI_resetModule (SPI_TypeDef *spi)
{
    /* Write to SPRST bit the TX FIFO.*/
    SET_BIT(spi->SPFCR.WORDVAL, SPI_SPFCR_SPFRST);
}

/**
 * \brief  SPI set config
 * \param  spi          SPI pointer to a SPI_TypeDef structure
 *                       - SPI1: SPI1 base address index
 *                       - SPI2: SPI2 base address index
 *                       - SPI3: SPI3 base address index
 *                       - SPI4: SPI4 base address index
 * \param  lspclkHz     input lsp clk
 *                       This parameter is an unsigned integer that is greater
 *                       than or equal to 0x0UL and less than or equal to 240MHZ
 * \param  protocol     SPI transfer protocol
 *                       This parameter can be any value of @ref SPI_TRANSFERPROTOCOL
 * \param  mode         SPI Work mode
 *                       This parameter can be any value of @ref SPI_MODE
 * \param  commmode     SPI Communication mode
 *                       This parameter can be any value of @ref SPI_COMMMODE
 * \param  bitRate      SPI Transfer bitRate
 *                       This parameter is an unsigned integer that is greater
 *                       than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * \param  dataWidth    SPI transfer data width
 *                       This parameter is an unsigned integer that is greater
 *                       than or equal to 0x0UL and less than or equal to 0x1FUL
 */
extern void SPI_setConfig (SPI_TypeDef *spi, uint32_t lspclkHz, SPI_TransferProtocol protocol,
                           SPI_Mode mode, SPI_CommMode commmode, uint32_t bitRate, uint32_t dataWidth);

/**
 * \brief  SPI set baudrate
 * \param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * \param  lspclkHz    SPI input clk
 *                      This parameter is an unsigned integer that is greater
 *                      than or equal to 0MHZ and less than or equal to 240MHZ
 * \param  bitRate     SPI bitrate
 *                      This parameter is an unsigned integer that is greater
 *                      than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 */
extern void SPI_setBaudRate (SPI_TypeDef *spi, uint32_t lspclkHz, uint32_t bitRate);

/**
 * \brief  SPI enable interrupt
 * \param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * \param  intFlags    SPI interrupt flags
 *                      This parameter is an unsigned integer that is greater
 *                      than or equal to 0x0UL and less than or equal to 0xFFUL
 */
extern void SPI_enableInterrupt (SPI_TypeDef *spi, uint32_t intFlags);

/**
 * \brief  SPI disable interrupt
 * \param  spi         SPI pointer to a SPI_TypeDef structure
 *                      - SPI1: SPI1 base address index
 *                      - SPI2: SPI2 base address index
 *                      - SPI3: SPI3 base address index
 *                      - SPI4: SPI4 base address index
 * \param  intFlags    SPI interrupt flags
 *                      This parameter is an unsigned integer that is greater
 *                      than or equal to 0x0UL and less than or equal to 0xFFUL
 */
extern void SPI_disableInterrupt (SPI_TypeDef *spi, uint32_t intFlags);

/**
 * \brief  SPI get interrupt status
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 * \return returned spi interrupt status
 *                 This parameter is an unsigned integer that is greater
 *                 than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 */
extern uint32_t SPI_getInterruptStatus (SPI_TypeDef *spi);

/**
 * \brief  SPI clear interrupt status
 * \param  spi    SPI pointer to a SPI_TypeDef structure
 *                 - SPI1: SPI1 base address index
 *                 - SPI2: SPI2 base address index
 *                 - SPI3: SPI3 base address index
 *                 - SPI4: SPI4 base address index
 */
extern void SPI_clearInterruptStatus (SPI_TypeDef *spi, uint32_t intFlags);

/**
 * \brief  SPI transmit 24bits
 * \param  spi        SPI pointer to a SPI_TypeDef structure
 *                     - SPI1: SPI1 base address index
 *                     - SPI2: SPI2 base address index
 *                     - SPI3: SPI3 base address index
 *                     - SPI4: SPI4 base address index
 * \param  data       SPI transmit data
 *                     This parameter is an unsigned integer that is greater
 *                     than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * \param  txDelay    SPI transmit data delay
 *                     This parameter is an unsigned integer that is greater
 *                     than or equal to 0x0UL and less than or equal to 0x07UL
 */
extern void SPI_transmit24Bits (SPI_TypeDef *spi, uint32_t data, uint32_t txDelay);

/**
 * \brief  SPI transmit 32bits
 * \param  spi        SPI pointer to a SPI_TypeDef structure
 *                     - SPI1: SPI1 base address index
 *                     - SPI2: SPI2 base address index
 *                     - SPI3: SPI3 base address index
 *                     - SPI4: SPI4 base address index
 * \param  data       SPI transmit data
 *                     This parameter is an unsigned integer that is greater
 *                     than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * \param  txDelay    SPI transmit data delay
 *                     This parameter is an unsigned integer that is greater
 *                     than or equal to 0x0UL and less than or equal to 0x07UL
 */
extern void SPI_transmit32Bits (SPI_TypeDef *spi, uint32_t data, uint32_t txDelay);

/**
 * \brief  SPI receive 16bits
 * \param  spi           SPI pointer to a SPI_TypeDef structure
 *                        - SPI1: SPI1 base address index
 *                        - SPI2: SPI2 base address index
 *                        - SPI3: SPI3 base address index
 *                        - SPI4: SPI4 base address index
 * \param  endianness    SPI set endianess
 *                        This parameter can be any value of @ref SPI_ENDIANESS
 * \param  dummyData     SPI transmit data
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * \param  txDelay       SPI transmit data delay
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x07UL
 */
extern uint32_t SPI_receive16Bits (SPI_TypeDef *spi, SPI_Endianness endianness, uint32_t dummyData, uint32_t txDelay);

/**
 * \brief  SPI receive 24bits
 * \param  spi           SPI pointer to a SPI_TypeDef structure
 *                        - SPI1: SPI1 base address index
 *                        - SPI2: SPI2 base address index
 *                        - SPI3: SPI3 base address index
 *                        - SPI4: SPI4 base address index
 * \param  endianness    SPI set endianess
 *                        This parameter can be any value of @ref SPI_ENDIANESS
 * \param  dummyData     SPI transmit data
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * \param  txDelay       SPI transmit data delay
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x07UL
 */
extern uint32_t SPI_receive24Bits (SPI_TypeDef *spi, SPI_Endianness endianness, uint32_t dummyData, uint32_t txDelay);

/**
 * \brief  SPI receive 32bits
 * \param  spi           SPI pointer to a SPI_TypeDef structure
 *                        - SPI1: SPI1 base address index
 *                        - SPI2: SPI2 base address index
 *                        - SPI3: SPI3 base address index
 *                        - SPI4: SPI4 base address index
 * \param  endianness    SPI set endianess
 *                        This parameter can be any value of @ref SPI_ENDIANESS
 * \param  dummyData     SPI transmit data
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * \param  txDelay       SPI transmit data delay
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x07UL
 */
extern uint32_t SPI_receive32Bits (SPI_TypeDef *spi, SPI_Endianness endianness, uint32_t dummyData, uint32_t txDelay);

/**
 * \brief  SPI Transaction polling no fifo
 * \param  spi           SPI pointer to a SPI_TypeDef structure
 *                        - SPI1: SPI1 base address index
 *                        - SPI2: SPI2 base address index
 *                        - SPI3: SPI3 base address index
 *                        - SPI4: SPI4 base address index
 * \param  charLength    SPI send char length
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x1FUL
 * \param  data          SPI transmit data
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 */
extern uint32_t SPI_pollingNonFifoTransaction (SPI_TypeDef *spi, uint32_t charLength, uint32_t data);

/**
 * \brief  SPI set config
 * \param  spi           SPI pointer to a SPI_TypeDef structure
 *                        - SPI1: SPI1 base address index
 *                        - SPI2: SPI2 base address index
 *                        - SPI3: SPI3 base address index
 *                        - SPI4: SPI4 base address index
 * \param  charLength    SPI send char length
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x1FUL
 * \param  *pTxBuffer    SPI Send Buffer pointer
 * \param  *pRxBuffer    SPI Receive Buffer pointer
 * \param  numOfWords    SPI Transfer data length
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0xFFFFFFFFUL
 * \param  txDelay       SPI transmit data delay
 *                        This parameter is an unsigned integer that is greater
 *                        than or equal to 0x0UL and less than or equal to 0x07UL
 */
extern void SPI_pollingFifoTransaction (SPI_TypeDef *spi, uint32_t charLength,\
                                        uint32_t *pTxBuffer, uint32_t *pRxBuffer,\
                                        uint32_t numOfWords, uint32_t txDelay);


#ifdef __cplusplus
}
#endif


#endif    /* _SPI_H */
