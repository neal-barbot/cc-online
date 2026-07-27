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

void DMA_init (void)
{
    EDMA_CommonConfig   initDmaConfig;

    /* config dma channel for lin1 dma tx request */
    DMAMUX_setSource(DMAMUX2, 0, DMAMUX2_LIN1_RX_REQ);
    DMAMUX_enableChannel(DMAMUX2, 0);

    initDmaConfig.enableContinuousLinkMode       = false;
    initDmaConfig.enableHaltOnError              = true;
    initDmaConfig.enableRoundRobinChnArbitration = false;
    initDmaConfig.enableDebugMode                = false;
    initDmaConfig.enableEmlm                     = false;
    EDMA_initialize(EDMA2);
    EDMA_configModule(EDMA2, &initDmaConfig);
}

void DMA_config (uint8_t *pDar, uint8_t size)
{
    EDMA_TransferConfig transDmaConfig;

    /* config the corresponding dma channel */
    transDmaConfig.srcAddr          = (uint32_t)(LIN1_BASE + 0x38);
    transDmaConfig.destAddr         = EDMA_getAbsAddrForMultiCore((uint32_t)pDar);
    transDmaConfig.srcTransferSize  = EDMA_TRANSFERSIZE1BYTES;
    transDmaConfig.destTransferSize = EDMA_TRANSFERSIZE1BYTES;
    transDmaConfig.srcOffset        = 1;
    transDmaConfig.destOffset       = 1;
    transDmaConfig.slast            = -((int32_t)size);
    transDmaConfig.dlast            = -((int32_t)size);
    transDmaConfig.minorLoopBytes   = size;
    transDmaConfig.majorLoopCounts  = 1;
    transDmaConfig.channel          = 0;
    transDmaConfig.enMajorInt       = true;
    transDmaConfig.enDreq           = true;
    transDmaConfig.enTrigger        = false;
    transDmaConfig.enErrInt         = true;
    transDmaConfig.startMode        = true;

    EDMA_configChannel(EDMA2, &transDmaConfig);
}

void DMA_startTransfer (void)
{
    EDMA_startTransfer(EDMA2, 0);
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

void LIN_initSlaveReceiveDma(void)
{
    LIN_enterInitMode(MY_LIN_DEF);

    while ((LIN_getStatus(MY_LIN_DEF) & LIN_INIT_MODE_STATUS) == 0)
    {
        /* code */
    }

    LIN_setLINMode(MY_LIN_DEF, LIN_SLAVE_MODE);

    LIN_setAutoSyncConfig(MY_LIN_DEF, DISABLE);

    LIN_setBaudrateConfig(MY_LIN_DEF, LIN_BAUDRATE_19200);

    LIN_setIdFilterEnableConfig(MY_LIN_DEF, ((LIN_FILTER_0_ACT | LIN_FILTER_1_ACT)));

    LIN_setIdFilterModeConfig(MY_LIN_DEF, ((uint8_t)LIN_FILTER_0_1_MASK));

    LIN_setIdFilterCtrl0Config(MY_LIN_DEF, MY_LIN_ID_0, LIN_CHECKSUM_ENHANCE, LIN_BUFFER_RECV_DATA, LIN_DFL_8_BYTES);
    LIN_setIdFilterCtrl1Config(MY_LIN_DEF, MY_LIN_ID_1, LIN_CHECKSUM_ENHANCE, LIN_BUFFER_RECV_DATA, LIN_DFL_8_BYTES);

    LIN_enableDmaRx(MY_LIN_DEF);

    LIN_enableInterrupt(MY_LIN_DEF, LIN_LINIER_HRIE_M);

    LIN_enterNormalMode(MY_LIN_DEF);

    while ((LIN_getStatus(MY_LIN_DEF) & LIN_INIT_MODE_STATUS) != 0)
    {
        /* code */
    }
}
