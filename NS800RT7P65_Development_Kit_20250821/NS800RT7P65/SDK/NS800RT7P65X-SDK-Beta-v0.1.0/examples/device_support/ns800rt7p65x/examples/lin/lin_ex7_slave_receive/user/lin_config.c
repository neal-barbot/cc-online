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

void LIN_slaveRecvData(LIN_TypeDef *lin, uint8_t *data, uint8_t size)
{
    LIN_getData(lin, data, size);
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

#if (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_NO_FILTER)
void LIN_initSlaveReceive (void)
{
    LIN_enterInitMode(MY_LIN_DEF);

    while ((LIN_getStatus(MY_LIN_DEF) & LIN_INIT_MODE_STATUS) == 0)
    {
        /* code */
    }

    LIN_setLINMode(MY_LIN_DEF, LIN_SLAVE_MODE);

    LIN_setAutoSyncConfig(MY_LIN_DEF, DISABLE);

    LIN_setBaudrateConfig(MY_LIN_DEF, LIN_BAUDRATE_19200);

    LIN_enableInterrupt(MY_LIN_DEF, (LIN_LINIER_DRIE_M | LIN_LINIER_HRIE_M));

    LIN_enterNormalMode(MY_LIN_DEF);

    while ((LIN_getStatus(MY_LIN_DEF) & LIN_INIT_MODE_STATUS) != 0)
    {
        /* code */
    }
}

#elif (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_WITH_FILTER_LIST)
void LIN_initSlaveRecvFilterList (void)
{
    LIN_enterInitMode(MY_LIN_DEF);

    while ((LIN_getStatus(MY_LIN_DEF) & LIN_INIT_MODE_STATUS) == 0)
    {
        /* code */
    }

    LIN_setLINMode(MY_LIN_DEF, LIN_SLAVE_MODE);

    LIN_setAutoSyncConfig(MY_LIN_DEF, 0);

    LIN_setBaudrateConfig(MY_LIN_DEF, LIN_BAUDRATE_19200);

    // If bypass filter enable, a RX IRQ is generated on ID not matching any filter!
    // LIN_setBypassFilter(MY_LIN_DEF, 0);

    LIN_setIdFilterEnableConfig(MY_LIN_DEF, (LIN_FILTER_0_ACT | LIN_FILTER_1_ACT));

    LIN_setIdFilterModeConfig(MY_LIN_DEF, ((uint8_t)LIN_FILTER_NOT_MASK));

    LIN_setIdFilterCtrl0Config(MY_LIN_DEF, MY_LIN_ID_0, LIN_CHECKSUM_ENHANCE, LIN_BUFFER_RECV_DATA, LIN_DFL_8_BYTES);
    LIN_setIdFilterCtrl1Config(MY_LIN_DEF, MY_LIN_ID_1, LIN_CHECKSUM_ENHANCE, LIN_BUFFER_RECV_DATA, LIN_DFL_8_BYTES);

    LIN_enableInterrupt(MY_LIN_DEF, (LIN_LINIER_DRIE_M | LIN_LINIER_HRIE_M));

    LIN_enterNormalMode(MY_LIN_DEF);

    while ((LIN_getStatus(MY_LIN_DEF) & LIN_INIT_MODE_STATUS) != 0)
    {
        /* code */
    }
}

#elif (LIN_SLAVE_FILTER_MODE == LIN_SLAVE_WITH_FILTER_MASK)
void LIN_initSlaveRecvFilterMask (void)
{
    LIN_enterInitMode(MY_LIN_DEF);

    while ((LIN_getStatus(MY_LIN_DEF) & LIN_INIT_MODE_STATUS) == 0)
    {
        /* code */
    }

    LIN_setLINMode(MY_LIN_DEF, LIN_SLAVE_MODE);

    LIN_setAutoSyncConfig(MY_LIN_DEF, 0);

    LIN_setBaudrateConfig(MY_LIN_DEF, LIN_BAUDRATE_19200);

    // If bypass filter enable, a RX IRQ is generated on ID not matching any filter!
    // LIN_setBypassFilter(MY_LIN_DEF, 0);

    LIN_setIdFilterEnableConfig(MY_LIN_DEF, (LIN_FILTER_0_ACT | LIN_FILTER_1_ACT));

    LIN_setIdFilterModeConfig(MY_LIN_DEF, ((uint8_t)LIN_FILTER_0_1_MASK));

    LIN_setIdFilterCtrl0Config(MY_LIN_DEF, MY_LIN_ID_0, LIN_CHECKSUM_ENHANCE, LIN_BUFFER_RECV_DATA, LIN_DFL_8_BYTES);
    LIN_setIdFilterCtrl1Config(MY_LIN_DEF, MY_LIN_ID_0_MASK, LIN_CHECKSUM_ENHANCE, LIN_BUFFER_RECV_DATA,
                               LIN_DFL_8_BYTES);

    LIN_enableInterrupt(MY_LIN_DEF, (LIN_LINIER_DRIE_M | LIN_LINIER_HRIE_M));

    LIN_enterNormalMode(MY_LIN_DEF);

    while ((LIN_getStatus(MY_LIN_DEF) & LIN_INIT_MODE_STATUS) != 0)
    {
        /* code */
    }
}

#endif



