/**
 * @file       main.c
 * @author     bilang.xiong
 * @version    v1.0
 * @date       2025/05/20
 * @brief      main function file for NS800RT7xxx.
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

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)


/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void SPI_init(void);
static void SPI_GpioInit(void);
uint32_t data_send[1024];
uint32_t data_spi1_receive[1024];
uint32_t data_spi2_receive[1024];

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

    /* SPI1 init*/
    SPI_init();
    SPI_GpioInit();

    /* Debug information printing */
    printf("SPI example 5 duplex mode!\r\n");

    for(uint16_t i=0; i < 256; i++)
    {
        data_send[i] = 0x0001 + i;
    }
    SPI_writeDataNonBlocking(SPI2,data_send[0]);
    for(uint16_t i=0; i < 256; i++)
    {
        data_spi1_receive[i]=SPI_transmitReceive(SPI1,data_send[i]);
        data_spi2_receive[i]=SPI_transmitReceive(SPI2,data_send[i]);
    }

    for(uint16_t i=0; i < 256; i++)
    {
        printf("0x%-10x    0x%-10x\r\n",data_spi1_receive[i],data_spi2_receive[i]);
    }
    while (1)
    {
    }

}

/**
 * @brief  Board SPI1 Initialization.
 * @note   Call this function in the application to initialize the Switch
 *         on the board.
 */
static void SPI_init(void)
{
    SPI_enableModule(SPI1, DISABLE);
    SPI_setConfig(SPI1, 200000000, SPI_PROT_POL0PHA0, SPI_MASTER_MODE, SPI_FULL_DUPLEX_COMM_MODE,1000000, 31);
    SPI_setFifoTxtrg(SPI1,0);
    SPI_setFifoRxtrg(SPI1,0);
    SPI_resetFifo (SPI1);
    SPI_enableModule(SPI1, ENABLE);

    SPI_enableModule(SPI2, DISABLE);
    SPI_setConfig(SPI2, 200000000, SPI_PROT_POL0PHA0, SPI_SLAVE_MODE, SPI_FULL_DUPLEX_COMM_MODE,1000000, 31);
    SPI_setFifoTxtrg(SPI2,0);
    SPI_setFifoRxtrg(SPI2,0);
    SPI_resetFifo (SPI2);

    SYSCON->UNLOCK.WORDVAL = 0x55aa6699;
    SYSCON->SPISSNCR.WORDVAL = 0x5a690000 | 0x40;
    SYSCON->UNLOCK.WORDVAL = 0x55aa6698;

    SPI_enableModule(SPI2, ENABLE);

}

static void SPI_GpioInit(void)
{
    //SPI1
    GPIO_setPinConfig(GPIO_16_SPIA_PICO);
    GPIO_enableDigtalModePortPins(GPIOA,GPIO_PIN_BIT_16);
    GPIO_setPadConfig(GPIO_16, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_16, GPIO_QUAL_SYNC);
    GPIO_setDirectionMode(GPIO_16, GPIO_DIR_MODE_OUT);

    GPIO_setPinConfig(GPIO_17_SPIA_POCI);
    GPIO_enableDigtalModePortPins(GPIOA,GPIO_PIN_BIT_17);
    GPIO_setPadConfig(GPIO_17, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_17, GPIO_QUAL_SYNC);
    GPIO_setDirectionMode(GPIO_17, GPIO_DIR_MODE_IN);

    GPIO_setPinConfig(GPIO_18_SPIA_CLK);
    GPIO_enableDigtalModePortPins(GPIOA,GPIO_PIN_BIT_18);
    GPIO_setPadConfig(GPIO_18, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_18, GPIO_QUAL_SYNC);
    GPIO_setDirectionMode(GPIO_18, GPIO_DIR_MODE_OUT);

    GPIO_setPinConfig(GPIO_19_SPIA_PTE);
    GPIO_enableDigtalModePortPins(GPIOA,GPIO_PIN_BIT_19);
    GPIO_setPadConfig(GPIO_19, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_19, GPIO_QUAL_SYNC);
    GPIO_setDirectionMode(GPIO_19, GPIO_DIR_MODE_OUT);

    //SPI2
    GPIO_setPinConfig(GPIO_63_SPIB_PICO);
    GPIO_enableDigtalModePortPins(GPIOB, GPIO_PIN_BIT_31);
    GPIO_setPadConfig(GPIO_63, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_63, GPIO_QUAL_SYNC);
    GPIO_setDirectionMode(GPIO_63, GPIO_DIR_MODE_IN);

    GPIO_setPinConfig(GPIO_64_SPIB_POCI);
    GPIO_enableDigtalModePortPins(GPIOC, GPIO_PIN_BIT_0);
    GPIO_setPadConfig(GPIO_64, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_64, GPIO_QUAL_SYNC);
    GPIO_setDirectionMode(GPIO_64, GPIO_DIR_MODE_OUT);

    GPIO_setPinConfig(GPIO_65_SPIB_CLK);
    GPIO_enableDigtalModePortPins(GPIOC, GPIO_PIN_BIT_1);
    GPIO_setPadConfig(GPIO_65, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_65, GPIO_QUAL_SYNC);
    GPIO_setDirectionMode(GPIO_65, GPIO_DIR_MODE_IN);

    GPIO_setPinConfig(GPIO_66_SPIB_PTE);
    GPIO_enableDigtalModePortPins(GPIOC, GPIO_PIN_BIT_2);
    GPIO_setPadConfig(GPIO_66, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_66, GPIO_QUAL_SYNC);
    GPIO_setDirectionMode(GPIO_66, GPIO_DIR_MODE_IN);
}
