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
static void SPI1_init(void);

/*******************************************************************************
 * Functions
 ******************************************************************************/


/**
 * @brief   Main function
 * @return  int  Force return 0
 */
int main(void)
{
    __IO uint16_t sData = 0;                  // Send data
    __IO uint16_t rData = 0;                  // Receive data

    /* Initialize device clock and peripherals */
    Device_init();
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    /* SPI1 init*/
    SPI1_init();

    /* Debug information printing */
    printf("SPI example 1 loopback polling!\n");

    /* Loop indefinitely */
    while (1)
    {
        // get tx fifo empty status
        while(SPI_getTxFifoEmptyUnitStatus(SPI1) == 0UL)
        {;}

        // Transmit data
        SPI_writeDataNonBlocking(SPI1, sData);

        // get rx fifo status
        while(SPI_getRxFifoDataUnitStatus(SPI1) == 0UL)
        {;}

        // Block until data is received and then return it
        rData = SPI_readDataBlockingNonFifo(SPI1);

        // Check received data against sent data
        if(rData != sData)
        {
            // Something went wrong. rData doesn't contain expected data.
            while(1)
            {;}
        }

        sData++;
    }

}

/**
 * @brief  Board SPI1 Initialization.
 * @note   Call this function in the application to initialize the Switch
 *         on the board.
 */
static void SPI1_init(void)
{
    SPI_enableModule(SPI1, DISABLE);
    SPI_setConfig(SPI1, 200000000, SPI_PROT_POL0PHA0, SPI_MASTER_MODE, SPI_FULL_DUPLEX_COMM_MODE,9600, 31);
    SPI_setSpclkSignalPolarity(SPI1, SPI_PTE_ACTIVE_LOW);
    SPI_setFifoTxtrg(SPI1,6);
    SPI_setFifoRxtrg(SPI1,6);
    /* SPI Enable TX/RX Interrupt */
    SPI_enableInterrupt(SPI1,SPI_INT_TXEF);
    SPI_enableInterrupt(SPI1,SPI_INT_RXFF);
    SPI_enableLoopback(SPI1);
    SPI_enableModule(SPI1, ENABLE);
}
