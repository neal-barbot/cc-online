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
#include "lin_config.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint8_t recvBuffer[BUFFER_LEN] = { 0 };
volatile uint8_t recvNum = 0;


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

    LIN_initUartRecv();
    /* Debug information printing */
    printf("LIN example 12 uart mode receive data start!\n");

    /* Loop indefinitely */
    while (1)
    {
#if LIN_UART_BUFF_MODE_EN
        if((LIN_getUartStatus(MY_LIN_DEF) & LIN_UARTSR_DRFRFE_M)  != 0)
        {
            LIN_uartRecvBufferData(MY_LIN_DEF, recvBuffer, BUFFER_LEN);

            for(uint8_t n=0; n < BUFFER_LEN; n++)
            {
                printf("%02x ", recvBuffer[n]);
            }

            LIN_clearUartStatus(MY_LIN_DEF, (LIN_UARTSR_DRFRFE_M | LIN_UARTSR_RMB_M | LIN_UARTSR_BOF_M | LIN_UARTSR_TO_M));
        }
#else
        if((LIN_getUartStatus(MY_LIN_DEF) & LIN_UARTSR_DRFRFE_M) == 0)
        {
            recvBuffer[recvNum++] = LIN_uartRecvFifoData(MY_LIN_DEF);
        }
        else if((LIN_getUartStatus(MY_LIN_DEF) & LIN_UARTSR_RFNE_M) == 0)
        {
            if(recvNum != 0)
            {
                /*
                 * Since the MCU main frequency is too high and the data is read too quickly,
                 * the FIFO may be emptied prematurely, so a delay of several us is required to
                 * re-judge the FIFO status.
                 */
                Delay_us(20);
                if((LIN_getUartStatus(MY_LIN_DEF) & LIN_UARTSR_DRFRFE_M) != 0)
                {
                    for(uint8_t n=0; n < recvNum; n++)
                    {
                        printf("%02x ", recvBuffer[n]);
                    }
                    recvNum = 0;
                }
            }
        }
#endif
    }
}
