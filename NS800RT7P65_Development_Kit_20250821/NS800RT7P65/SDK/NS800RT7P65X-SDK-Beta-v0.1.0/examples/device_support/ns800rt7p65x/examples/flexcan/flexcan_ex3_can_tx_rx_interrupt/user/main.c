/**
 * @file       main.c
 * @author     yangjun, Alex-J
 * @version    v1.0.1
 * @date       2025/03/03
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2024/09/29|create this file.
 * v1.0.0|Alex-J|2025/03/03|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#include "main.h"
#include "flexcan_config.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
/*
  FLEXCAN TX or RX Interrupt Func Selection
  0: TX interrupt enable
  1: RX interrupt enable
*/
#define TX_RX_FUNC    0UL

/*******************************************************************************
 * Variables
 ******************************************************************************/
volatile uint8_t tx_flag = 0xFF;
volatile uint8_t rx_flag = 0xFF;

FLEXCANDRV_MsgObjType stdTxMsgObj, stdRxMsgObj;
/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void CAN1_1_Handler(void);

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

    /* Debug information printing */
    printf("----------------------------------------------\r\n");
    printf("\r\nFlexcan ex3 can tx & rx interrupt!\r\n");

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(CAN1_1_IRQn, &CAN1_1_Handler);
    /* Enable the CAN1 interrupt signals. Enable global interrupts.*/
    Interrupt_enable(CAN1_1_IRQn);

    /*-------------------------------------------------------------*/
    /* FLEXCAN init config */
    /*-------------------------------------------------------------*/
    printf("----------------------------------------------\r\n");
    printf("\r\nFlexcan init config\r\n");
    printf("----------------------------------------------\r\n");
    FLEXCAN_initGpio();
    FLEXCAN_initConfig();

    /* Loop indefinitely */
    uint32_t count = 0;
    tx_flag = 0x00;
    rx_flag = 0x00;
    while(1)
    {
        GPIO_togglePin(BOARD_LED1_PIN);
        GPIO_togglePin(BOARD_LED2_PIN);
        Delay_ms(100);

        /* send the CAN 2.0 messages to the bus */
        stdTxMsgObj.msgBufId = CAN_STD_TX_MSG_BUF_ID;
        /* set message buffer id to Rx message object */
        stdRxMsgObj.msgBufId = CAN_STD_RX_MSG_BUF_ID;

#if (TX_RX_FUNC == 0)
        printf("----------------------------------------------\r\n");
        printf("Flexcan Tx transmit start\r\n");
        for (uint8_t j = 0; j < 8; j++)
        {
            stdTxMsgObj.data[j] = count;
        }
        FLEXCANDRV_SetTxMsg(&can1Drv, &stdTxMsgObj);
        /* transmit standard CAN Tx message */
        FLEXCANDRV_TransmitMsg(&can1Drv, &stdTxMsgObj);
        while(tx_flag != 0x55)
        {
            /* wait until CAN TX transmission to complete */
        }
        tx_flag = 0x00;
        printf("Flexcan Tx transmit over\r\n");
        printf("----------------------------------------------\r\n");
#endif

#if (TX_RX_FUNC == 1)
        printf("\r\n----------------------------------------------\r\n");
        printf("Flexcan Rx receive start\r\n");
        /* wait until receive Rx message echo from CAN */
        while(rx_flag != 0xAA)
        {
            /* message not received stay here */
        }
        rx_flag = 0x00;
        /* read rx data */
        FLEXCANDRV_GetRxMsg(&can1Drv, &stdRxMsgObj);
        for(uint8_t i = 0; i < 8; i++)
        {
            printf("Rx_Msg_Buff[%d] = 0x%X\r\n", i, stdRxMsgObj.data[i]);
        }
        printf("Flexcan Rx receive over\r\n");
        printf("----------------------------------------------\r\n");
#endif
        count++;
        if(count > 32)
        {
            while(1)
            {
                GPIO_togglePin(BOARD_LED1_PIN);
                GPIO_togglePin(BOARD_LED2_PIN);
                Delay_ms(20);
            }
        }
    }
}

/* CAN1 Interrupt Handler For User define */
void CAN1_1_Handler(void)
{
#if (TX_RX_FUNC == 0)
    FLEXCANDRV_ClearMsgObjFlag(&can1Drv, stdTxMsgObj.msgBufId);
    tx_flag = 0x55;
#endif

#if (TX_RX_FUNC == 1)
    FLEXCANDRV_ClearMsgObjFlag(&can1Drv, stdRxMsgObj.msgBufId);
    rx_flag = 0xAA;
#endif
}

