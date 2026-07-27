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

void LIN_masterSendData (LIN_TypeDef *lin, uint8_t *data, uint8_t size)
{
    LIN_sendData(lin, data, size);

    LIN_setHeaderTransRequest(lin, 1);
}

void LIN_masterRecvData (LIN_TypeDef *lin, uint8_t *data, uint8_t size)
{
    LIN_getData(lin, data, size);

    LIN_clearDataReceivedFlag(lin);

    LIN_releaseMsgBuffer(lin);
}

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

void LIN_initLoopbackInterrupt (void)
{
    uint8_t id = LIN_MASTER_ID;

    LIN_enterInitMode(MY_LIN_DEF);

    while ((LIN_getStatus(MY_LIN_DEF) & LIN_INIT_MODE_STATUS) == 0)
    {
        /* code */
    }

    LIN_setLINMode(MY_LIN_DEF, LIN_MASTER_MODE);

    LIN_setAutoSyncConfig(MY_LIN_DEF, DISABLE);

    LIN_setBaudrateConfig(MY_LIN_DEF, LIN_BAUDRATE_19200);

    LIN_setMasterBreakLen(MY_LIN_DEF, LIN_BREAK_13_BIT);

    LIN_setLoopBackMode(MY_LIN_DEF, ENABLE);

    LIN_setBufferIdRegConfig(MY_LIN_DEF, id, LIN_CHECKSUM_ENHANCE, LIN_BUFFER_SEND_DATA, LIN_DFL_8_BYTES);

    LIN_enableInterrupt(MY_LIN_DEF, LIN_LINIER_DTIE_M);

    LIN_enterNormalMode(MY_LIN_DEF);

    while ((LIN_getStatus(MY_LIN_DEF) & LIN_INIT_MODE_STATUS) != 0)
    {
        /* code */
    }
}
