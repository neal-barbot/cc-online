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
uint8_t recvId = 0;
volatile uint8_t lin_recv_over = 0;
uint8_t recvBuffer[BUFFER_LEN] = { 0 };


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
#if (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_NO_FILTER)
    /* LIN Slave Receive Intialization */
    LIN_initSlaveReceive();
#elif (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_WITH_FILTER_LIST)
    /* LIN Slave Receive by Filter List Intialization */
    LIN_initSlaveRecvFilterList();
#elif (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_WITH_FILTER_MASK)
    /* LIN Slave Receive by Filter Mask Intialization */
    LIN_initSlaveRecvFilterMask();
#endif
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration.  */
    Interrupt_register(LIN1_IRQn, &LIN1_handler);
    /* Enable the LIN1 interrupt signals. Enable global interrupts.*/
    Interrupt_enable(LIN1_IRQn);

    /* Debug information printing */
    printf("LIN example 7 slave receive start!\n");

    /* Loop indefinitely */
    while (1)
    {
        if (lin_recv_over == 1)
        {
            printf("Filter ID: 0x%02X\n", recvId);

            printf("Slave recv: ");
            for (uint8_t n = 0; n < BUFFER_LEN; n++)
            {
                printf("0x%02x ", recvBuffer[n]);
            }
            printf("\r\n");

            lin_recv_over = 0;
        }
    }
}

#if (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_NO_FILTER)
void LIN1_handler (void)
{
    if ((LIN_getStatusRegValue(MY_LIN_DEF) & LIN_LINSR_HRF_M) != 0)
    {
        recvId = LIN_getIdentifier(MY_LIN_DEF);
        LIN_setBufferIdRegConfig(MY_LIN_DEF, recvId, LIN_CHECKSUM_ENHANCE, LIN_BUFFER_RECV_DATA, LIN_DFL_8_BYTES);
        LIN_clearStatusRegValue(MY_LIN_DEF, LIN_LINSR_HRF_M);
    }

    if ((LIN_getStatusRegValue(MY_LIN_DEF) & LIN_LINSR_DRF_M) != 0)
    {
        LIN_slaveRecvData(MY_LIN_DEF, recvBuffer, BUFFER_LEN);

        lin_recv_over = 1;

        LIN_clearStatusRegValue(MY_LIN_DEF, (LIN_LINSR_DRF_M | LIN_LINSR_RMB_M));
    }
}

#elif ((LIN_SLAVE_FILTER_MODE == LIN_SLAVE_WITH_FILTER_LIST) | \
       (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_WITH_FILTER_MASK))
void LIN1_handler (void)
{
    if ((LIN_getStatusRegValue(MY_LIN_DEF) & LIN_LINSR_HRF_M) != 0)
    {
        recvId = LIN_getIdentifier(MY_LIN_DEF);
        printf("Received ID: 0x%02X\n", recvId);
        LIN_clearStatusRegValue(MY_LIN_DEF, LIN_LINSR_HRF_M);
    }

    if ((LIN_getStatusRegValue(MY_LIN_DEF) & LIN_LINSR_DRF_M) != 0)
    {
        LIN_slaveRecvData(MY_LIN_DEF, recvBuffer, BUFFER_LEN);

        recvId = LIN_getIdentifier(MY_LIN_DEF);
        lin_recv_over = 1;

        LIN_clearStatusRegValue(MY_LIN_DEF, (LIN_LINSR_DRF_M | LIN_LINSR_RMB_M));
    }
}

#endif
