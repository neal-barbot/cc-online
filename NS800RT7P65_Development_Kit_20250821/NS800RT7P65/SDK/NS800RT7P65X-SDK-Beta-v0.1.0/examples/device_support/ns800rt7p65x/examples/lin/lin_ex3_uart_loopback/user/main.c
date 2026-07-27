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
#include "lin_uart_config.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)

#define BUFFER_LEN         4U


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint8_t sendBuffer[BUFFER_LEN] = { 0 };
uint8_t recvBuffer[BUFFER_LEN] = { 0 };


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
    /* LIN Pin Intialization */
    LIN_initPin();
    /* LIN uart Loopback Internal Intialization */
    LIN_initUartLoopbackInternal();
    /* sendbuffer Data Filling */
    for(uint8_t i=0; i<BUFFER_LEN; i++)
    {
        sendBuffer[i] = (0x11 * (i+1));
    }
    /* Debug information printing */
    printf("LIN example 3 uart loopback start!\n");

    /* Loop indefinitely */
    while (1)
    {
        LIN_uartSendBufferData(MY_LIN_DEF, sendBuffer, BUFFER_LEN);

        while ((LIN_getUartStatus(MY_LIN_DEF) & LIN_UARTSR_DRFRFE_M) == 0)
        {
            /* code */
        }

        LIN_uartRecvBufferData(MY_LIN_DEF, recvBuffer, BUFFER_LEN);

        for(uint8_t i=0; i<BUFFER_LEN; i++)
        {
            printf("%02x ", recvBuffer[i]);
        }
        printf("\n");

        Delay_ms(DELAY_1S);
    }
}
