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
#define DELAY_1S           (1000UL)

#define BUFFER_LEN         8U


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint8_t sendBuffer[BUFFER_LEN] = { 0 };
uint8_t recvBuffer[BUFFER_LEN] = { 0 };
volatile uint8_t lin_recv_over = 0;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void LIN1_handler (void);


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
    /* LIN Master Intialization */
    LIN_initMaster();
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration.  */
    Interrupt_register(LIN1_IRQn, &LIN1_handler);
    /* Enable the LIN1 interrupt signals. Enable global interrupts.*/
    Interrupt_enable(LIN1_IRQn);
    /* LIN Master Send Header */
    LIN_masterSendHeader(MY_LIN_DEF, LIN_MASTER_ID, LIN_CHECKSUM_ENHANCE, LIN_BUFFER_RECV_DATA, LIN_DFL_8_BYTES);
    /* Debug information printing */
    printf("LIN example 6 master receive start!\n");

    /* Loop indefinitely */
    while (1)
    {
        if (lin_recv_over == 1)
        {
            printf("Master recv: ");
            for(uint8_t i=0; i<BUFFER_LEN; i++)
            {
                printf("%02x ", recvBuffer[i]);
            }
            printf("\n");

            LIN_masterSendHeader(MY_LIN_DEF, LIN_MASTER_ID, LIN_CHECKSUM_ENHANCE, LIN_BUFFER_RECV_DATA, LIN_DFL_8_BYTES);
            lin_recv_over = 0;
        }

        Delay_ms(DELAY_1S);
    }
}

void LIN1_handler (void)
{
    if ((LIN_getStatusRegValue(MY_LIN_DEF) & LIN_LINSR_DRF_M) != 0)
    {
        LIN_masterRecvData(MY_LIN_DEF, recvBuffer, BUFFER_LEN);
        lin_recv_over = 1;
    }
}
