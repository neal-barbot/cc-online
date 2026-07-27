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


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/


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
    printf("\r\nFlexcan ex1 can tx & rx loopback!\r\n");

    /*-------------------------------------------------------------*/
    /* FLEXCAN init config */
    /*-------------------------------------------------------------*/
    printf("----------------------------------------------\r\n");
    printf("\r\nFlexcan init config\r\n");
    FLEXCAN_initGpio();
    FLEXCAN_initConfig();

    printf("----------------------------------------------\r\n");
    printf("\r\nFlexcan loopback start\r\n");
    printf("----------------------------------------------\r\n");

    FLEXCANDRV_MsgObjType stdTxMsgObj, stdRxMsgObj;
    /* Loop indefinitely */
    uint32_t count = 0;
    while(1)
    {
        GPIO_togglePin(BOARD_LED1_PIN);
        GPIO_togglePin(BOARD_LED2_PIN);
        Delay_ms(100);

        /* send the CAN 2.0 messages to the bus */
        stdTxMsgObj.msgBufId = CAN_STD_TX_MSG_BUF_ID;
        /* set message buffer id to Rx message object */
        stdRxMsgObj.msgBufId = CAN_STD_RX_MSG_BUF_ID;

        FLEXCANDRV_ClearMsgObjFlag(&can1Drv, stdRxMsgObj.msgBufId);
        for(uint8_t j = 0; j < 8; j++)
        {
            stdTxMsgObj.data[j] = count;
        }
        FLEXCANDRV_SetTxMsg(&can1Drv, &stdTxMsgObj);
        /* transmit standard CAN Tx message */
        FLEXCANDRV_TransmitMsg(&can1Drv, &stdTxMsgObj);

        /* wait until receive Rx message echo from CAN */
        while(!(FLEXCANDRV_GetMsgObjFlag(&can1Drv, stdRxMsgObj.msgBufId)))
        {
            /* message not received stay here */
        }
        /* read rx data */
        FLEXCANDRV_GetRxMsg(&can1Drv, &stdRxMsgObj);
        for(uint8_t i = 0; i < 8; i++)
        {
            printf("Rx_Msg_Buff[%d] = 0x%X\r\n", i, stdRxMsgObj.data[i]);
        }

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
