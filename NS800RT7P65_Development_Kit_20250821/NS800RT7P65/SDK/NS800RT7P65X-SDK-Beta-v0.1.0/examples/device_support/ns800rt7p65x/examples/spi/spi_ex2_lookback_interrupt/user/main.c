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
__IO uint8_t sData[256] = {0};    // Send data buffer
__IO uint8_t rData[256] = {0};    // Receive data buffer
uint32_t tcount = 0;
uint32_t rcount = 0;
uint32_t tcount1 = 0;
uint32_t rcount1 = 0;
/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void SPI1_RXINT_Handler(void);
static void SPI1_TXINT_Handler(void);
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
    /* Initialize device clock and peripherals */
    Device_init();
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */

    Board_init();



    /* SPI init */
    SPI1_init();

    /* Debug information printing */
    printf("SPI example 2 loopback interrupt!\n");

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(SPI1_RX_IRQn, &SPI1_RXINT_Handler);
    /* Enable the AWK interrupt signals. Enable global interrupts.*/
    Interrupt_enable(SPI1_RX_IRQn);

    /* Interrupt handler function registration. */
    Interrupt_register(SPI1_TX_IRQn, &SPI1_TXINT_Handler);
    /* Enable the AWK interrupt signals. Enable global interrupts.*/
    Interrupt_enable(SPI1_TX_IRQn);



    for(int i = 0;i<256;i++)
    {
        sData[i] =  i;
    }
    SPI_enableInterrupt(SPI1,SPI_INT_TXEF);
    SPI_enableInterrupt(SPI1,SPI_INT_RXFF);
    SPI_writeDataNonBlocking(SPI1, sData[0]);
    tcount = 0;
    rcount = 0;
    /* SPI Enable TX/RX Interrupt */


    /* check data */
    while(1)
    {
       if(tcount == 256 && rcount == 256)
       {
           for(int i =0 ;i < 256;i++)
           {
              if(sData[i] != rData[i])
              {
                    while(1)
                    {;}
              }
           }

       }
    }
}

/**
 * @brief  Board SPI1 Initialization.
 * @note   Call this function in the application to initialize the Switch
 *         on the board.
 */
static void SPI1_init(void)
{
    SPI_enableModule(SPI1, ENABLE);
    SPI_setConfig(SPI1, 200000000, SPI_PROT_POL0PHA0, SPI_MASTER_MODE, SPI_FULL_DUPLEX_COMM_MODE,9600, 31);
    SPI_setSpclkSignalPolarity(SPI1, SPI_PTE_ACTIVE_LOW);
    SPI_setFifoTxtrg(SPI1,6);
    SPI_setFifoRxtrg(SPI1,0);
    /* SPI Enable TX/RX Interrupt */
    SPI_enableInterrupt(SPI1,SPI_INT_TXEF);
    SPI_enableInterrupt(SPI1,SPI_INT_RXFF);
    SPI_enableLoopback(SPI1);
    SPI_enableModule(SPI1, ENABLE);
}

/**
  * @brief   SPI1 Receive IRQ function
  */
static void SPI1_TXINT_Handler(void)
{
    tcount1++;
    // get tx fifo empty status
    while(SPI_getTxFifoEmptyUnitStatus(SPI1) != 0UL)
    {
        SPI_writeDataNonBlocking(SPI1, sData[++tcount]);
        if(tcount == 256)
        {
          SPI_disableInterrupt(SPI1,SPI_INT_TXEF);
//          SPI_disableInterrupt(SPI1,SPI_INT_RXFF);
          break;
        }
    }

    // Clear interrupt flag
    SPI_clearInterruptStatus(SPI1, SPI_INT_TXEF);
}

/**
  * @brief   SPI1 Receive IRQ function
  */
static void SPI1_RXINT_Handler(void)
{
    rcount1++;
   if (rcount < 256)
   {
        // get rx fifo status
        while(SPI_getRxFifoDataUnitStatus(SPI1) != 0UL)
        {
            rData[rcount++] = SPI_readDataNonBlocking(SPI1);
        }
   }

    // Clear interrupt flag and issue ACK
    SPI_clearInterruptStatus(SPI1, SPI_INT_RXFF);
}
