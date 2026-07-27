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
    printf("\r\nFlexcan ex5 canfd tx & rx loopback!\r\n");

    /*-------------------------------------------------------------*/
    /* FLEXCAN init config */
    /*-------------------------------------------------------------*/
    printf("----------------------------------------------\r\n");
    printf("\r\nFlexcan init config\r\n");
    FLEXCAN_initCanfdGpio();
    FLEXCAN_initCanfdConfig();

    printf("----------------------------------------------\r\n");
    printf("\r\nFlexcan canfd loopback start\r\n");
    printf("----------------------------------------------\r\n");

    FLEXCANDRV_MsgObjType fdTxMsgObj, fdRxMsgObj;

    /* Loop indefinitely */
    uint32_t count = 0;
    while(1)
    {
        GPIO_togglePin(BOARD_LED1_PIN);
        GPIO_togglePin(BOARD_LED2_PIN);
        Delay_ms(500);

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
            fdTxMsgObj.data[j] = count++;
        }
        FLEXCANDRV_SetTxMsg(&canfdDrv, &fdTxMsgObj);
        /* transmit CANFD Tx message */
        FLEXCANDRV_TransmitMsg(&canfdDrv, &fdTxMsgObj);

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

        printf("----------------------------------------------\r\n");
        if(count > 255)
        {
            /* After the CANFD transmission of 128 bytes is complete,
               the LED blink frequency will increases */
            while(1)
            {
                GPIO_togglePin(BOARD_LED1_PIN);
                GPIO_togglePin(BOARD_LED2_PIN);
                Delay_ms(100);
            }
        }
    }
}
