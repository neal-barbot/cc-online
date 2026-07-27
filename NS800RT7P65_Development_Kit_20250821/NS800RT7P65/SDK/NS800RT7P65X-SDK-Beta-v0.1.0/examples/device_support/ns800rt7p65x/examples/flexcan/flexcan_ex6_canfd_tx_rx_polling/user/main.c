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
 * v1.0.1|Alex-J|2025/03/03|Modify this file.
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
    printf("\r\nFlexcan ex6 canfd tx & rx polling!\r\n");


    /*-------------------------------------------------------------*/
    /* FLEXCAN init config */
    /*-------------------------------------------------------------*/
    printf("----------------------------------------------\r\n");
    printf("\r\nFlexcan init config\r\n");
    FLEXCAN_initCanfdGpio();
    FLEXCAN_initCanfdConfig();

    printf("----------------------------------------------\r\n");
    printf("\r\nFlexcan canfd polling start: \r\n");
    printf("----------------------------------------------\r\n");

    FLEXCANDRV_MsgObjType fdTxMsgObj, fdRxMsgObj;

    /* Loop indefinitely */
    uint32_t count = 0;
    while(1)
    {
        GPIO_togglePin(BOARD_LED1_PIN);
        GPIO_togglePin(BOARD_LED2_PIN);
        Delay_ms(200);

        /* set message buffer id to Tx message object */
        fdTxMsgObj.msgBufId = CAN_FD_TX_MSG_BUF_ID;
        /* set message buffer id to Rx message object */
        fdRxMsgObj.msgBufId = CAN_FD_RX_MSG_BUF_ID;
        /* to prevent false triggering, clear the flag bits before transmission/reception */
        FLEXCANDRV_ClearMsgObjFlag(&canfdDrv, fdTxMsgObj.msgBufId);
        FLEXCANDRV_ClearMsgObjFlag(&canfdDrv, fdRxMsgObj.msgBufId);

        /* prepare the data for Tx message object */
        for(uint8_t j = 0; j < 64; j++)
        {
            fdTxMsgObj.data[j] = count;
        }
        printf("----------------------------------------------\r\n");
        printf("Flexcan canfd Tx start transmit\r\n");
        FLEXCANDRV_SetTxMsg(&canfdDrv, &fdTxMsgObj);
        /* transmit canfd Tx message */
        FLEXCANDRV_TransmitMsg(&canfdDrv, &fdTxMsgObj);

        /* wait until canfd Tx transmission to complete */
        while(!(FLEXCANDRV_GetMsgObjFlag(&canfdDrv, fdTxMsgObj.msgBufId)))
        {
        }
        FLEXCANDRV_ClearMsgObjFlag(&canfdDrv, fdTxMsgObj.msgBufId);
        count++;
        printf("Flexcan canfd Tx transmit over\r\n");
        printf("----------------------------------------------\r\n");

        /* Flexcan canfd Rx receive Func */
        printf("\r\n------------------------------------------\r\n");
        printf("Flexcan canfd Rx start receive\r\n");
        /* wait until receive Rx message echo from CAN */
        while(!(FLEXCANDRV_GetMsgObjFlag(&canfdDrv, fdRxMsgObj.msgBufId)))
        {
            /* message not received stay here */
        }

        /* read Rx data */
        FLEXCANDRV_GetRxMsg(&canfdDrv, &fdRxMsgObj);
        for(uint8_t i = 0; i < 64; i++)
        {
            printf("Rx_Msg_Buff[%d] = 0x%X\r\n", i, fdRxMsgObj.data[i]);
        }
        printf("Flexcan canfd Rx receive over\r\n");
        printf("----------------------------------------------\r\n");

        if(count > 127)
        {
            count = 0;
        }
    }
}
