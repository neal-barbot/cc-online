/**
 * @file       lin_config.c
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/03/21
 * @brief      Function file for NS800RTxxx LIN module configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/03/21|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#include "lin_config.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

void LIN_initPin (void)
{
#if (LIN_SELECT_NUM == LIN_NUM_1)
    GPIO_setPinConfig(GPIO_14_LIN1_TX);
    GPIO_setAnalogMode(GPIO_14, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_15_LIN1_RX);
    GPIO_setAnalogMode(GPIO_15, GPIO_ANALOG_DISABLED);
#elif (LIN_SELECT_NUM == LIN_NUM_2)

#endif
}

void LIN_initUartRecv (void)
{
    LIN_enterInitMode(MY_LIN_DEF);

    while ((LIN_getStatus(MY_LIN_DEF) & LIN_INIT_MODE_STATUS) == 0)
    {
        /* code */
    }

    LIN_enableUart(MY_LIN_DEF);

    LIN_setBaudrateConfig(MY_LIN_DEF, LIN_UART_BAUDRATE_921600);

    LIN_configUartWordLength(MY_LIN_DEF, LIN_UART_8_BITS_DATA);

    LIN_configUartParity(MY_LIN_DEF, LIN_UART_NO_PARITY);

    LIN_setUartStopBit(MY_LIN_DEF, LIN_UART_1_STOP_BIT);
#if LIN_UART_BUFF_MODE_EN
    LIN_setUartRxFBModeConfig(MY_LIN_DEF, LIN_UART_BUFFER_MODE, LIN_UART_TRDFL_4_BYTES);

    // LIN_setRecvBufferLockMode(MY_LIN_DEF, LIN_RECV_BUFF_LOCK);
#else
    LIN_setUartRxFBModeConfig(MY_LIN_DEF, LIN_UART_FIFO_MODE, LIN_UART_TRDFL_1_BYTE);
#endif
    // LIN_configUartTimeout(MY_LIN_DEF, 1, BUFFER_LEN);

    LIN_setUartRecvEnable(MY_LIN_DEF, ENABLE);

    LIN_enterNormalMode(MY_LIN_DEF);

    while ((LIN_getStatus(MY_LIN_DEF) & LIN_INIT_MODE_STATUS) != 0)
    {
        /* code */
    }
}
