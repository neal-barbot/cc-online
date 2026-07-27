/**
 * @file       flexcan_config.c
 * @author     Gordon_zheng
 * @version    v1.0.0
 * @date       2025/05/20
 * @brief      Function file for NS800RTxxx Flexcan module configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Gordon_zheng|2025/05/20|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#include "flexcan_config.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/* FLEXACAN Instance Define */
#define FLEXCAN1                  ((FLEXCANREG_TypeDef *)CAN1_BASE)
#define FLEXCAN2                  ((FLEXCANREG_TypeDef *)CANFD1_BASE)
#define FLEXCAN3                  ((FLEXCANREG_TypeDef *)CANFD2_BASE)

/*******************************************************************************
 * Variables
 ******************************************************************************/
FLEXCANDRV_Type can1Drv;

volatile uint32_t dmaDataBuf[4] = {0};

const FLEXCANDRV_MsgCfgType fifoMsgCfgObj[1] = {
    {8, 1, 0x444, false, FLEXCANDRV_MSGTYPE_TX, DLC_BYTE_8, false, false, 0x7FFUL << 18, false, false},
};

/*******************************************************************************
 * Functions
 ******************************************************************************/

void FLEXCAN_initGpio (void)
{
    GPIO_setAnalogMode(GPIO_4, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_5, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(GPIO_4_CAN1_TX);
    GPIO_setPinConfig(GPIO_5_CAN1_RX);
}

/* Initialize the HXTL oscillator and use it as the working clock for FLEXCAN */
void FLEXCAN_initClock (void)
{
    /* unlock RCC register access */
    RCC_unlockRccRegister();

#if CAN_CLOCK_SELECTION == CAN_USING_EXTERNAL_OSC
    /* setup external OSC if selected */
    WRITE_REG(RCC->HXTLCR.WORDVAL, (HXTL_CONFIG | RCC_HTXLCTRL_KEY));
    RCC_enableHxtl();
    RCC_disableHxtlBypass();

    uint32_t wait_time = 5000000;
    while ((RCC_readHxtlRdyFlag() != 1) && (--wait_time));
    while (wait_time == 0)
    {
    }

    /* enable MIRC2 and HXTL kernal func */
    RCC_enableKernalUseMirc2();
    RCC_enableKernalUseHxtl();
    /* select the HXTL as the working clocks for CAN1 */
    RCC_selectCan1OscClkSource(RCC_CAN1_OSCCLK_SEL_HXTLKER);
#elif CAN_CLOCK_SELECTION == CAN_USING_INTERNAL_CLOCK

    /* enable MIRC2 kernal func */
    RCC_enableKernalUseMirc2();
    /* select the HXTL as the working clocks for CAN1 */
    RCC_selectCan1OscClkSource(RCC_CAN1_OSCCLK_SEL_MIRC2KER);
#endif

    /* enable CAN1 clocks */
    RCC_enableCan1Clock();

    /* lock RCC register access */
    RCC_lockRccRegister();
}

void FLEXCAN_initConfig (void)
{
    FLEXCAN_initClock();

    /* Flexcan legacy fifo table for format type A */
    const FLEXCANDRV_FifoFilterIdTable rxfifoObj[8] = {
          {FLEXCAN_RX_FIFO_ID_FORMAT_A, 0, 0, 0x0A0},
          {FLEXCAN_RX_FIFO_ID_FORMAT_A, 0, 0, 0x0A1},
          {FLEXCAN_RX_FIFO_ID_FORMAT_A, 0, 0, 0x0A2},
          {FLEXCAN_RX_FIFO_ID_FORMAT_A, 0, 0, 0x0A3},
          {FLEXCAN_RX_FIFO_ID_FORMAT_A, 0, 0, 0x0A4},
          {FLEXCAN_RX_FIFO_ID_FORMAT_A, 0, 0, 0x0A5},
          {FLEXCAN_RX_FIFO_ID_FORMAT_A, 0, 0, 0x0A6},
          {FLEXCAN_RX_FIFO_ID_FORMAT_A, 0, 0, 0x0A7}
    };

    FLEXCANDRV_InitHwParType initHwPar;
    initHwPar.canRamNum = 1;
    initHwPar.canInstanceIdx = 0;
    FLEXCANDRV_Init(&can1Drv, FLEXCAN1, &initHwPar);

    /* dma and dmamux channle config for can1 legacy fifo */
    LegacyFifoDmaConfig(((uint32_t *)can1Drv.flexCanReg->MSGBUF), (uint32_t *)dmaDataBuf, 16);

#if CAN_CLOCK_SELECTION == CAN_USING_EXTERNAL_OSC
    uint32_t FlexcanClockFreq = 8000000;
#elif CAN_CLOCK_SELECTION == CAN_USING_INTERNAL_CLOCK
    uint32_t FlexcanClockFreq = 10000000;
#endif

    /* configure the can1 module */
    FLEXCANDRV_ControllerCfgType    can1Cfg;
    /* get FLEXCAN controller default configuration */
    FLEXCANDRV_GetDefaultCfg(&can1Cfg);

    FLEXCANDRV_BitTimingCalc(&can1Cfg.bitTiming,
                             FlexcanClockFreq, /* module clock source*/
                             500000,           /* baudrate: 500K */
                             7500,             /* sample point: 75% */
                             2500,             /* SJW: 25% */
                             0);               /* classic CAN bit timing */

#if CAN_CLOCK_SELECTION == CAN_USING_INTERNAL_CLOCK
    can1Cfg.clkSrc               = FLEXCANDRV_CLKSRC_CHICLK;
#elif CAN_CLOCK_SELECTION == CAN_USING_EXTERNAL_OSC
    can1Cfg.clkSrc               = FLEXCANDRV_CLKSRC_OSC;
#endif

    can1Cfg.msgNum               = sizeof(fifoMsgCfgObj) / sizeof(FLEXCANDRV_MsgCfgType);
    can1Cfg.msgCfg               = fifoMsgCfgObj;
    can1Cfg.rxFifoFilternum      = sizeof(rxfifoObj) / sizeof(FLEXCANDRV_FifoFilterIdTable);
    can1Cfg.filterIdtable        = rxfifoObj;
    can1Cfg.individualMaskEnable = 0;
    can1Cfg.rxMBGlobalMask       = 0xFFFFFFFF;
    can1Cfg.rxFifoGlobalMask     = 0xFFFFFFFF;
    can1Cfg.fifoEnable           = true;
    can1Cfg.dmaEnable            = true;
    /* initialize FLEXCAN module */
    FLEXCANDRV_Configure(&can1Drv, &can1Cfg);
}

void LegacyFifoDmaConfig (uint32_t *rxBufSrcAdd, uint32_t *rxBufDestAdd, uint8_t size)
{
    EDMA_CommonConfig   canDmaInitConfig;
    EDMA_TransferConfig canDmaTransferConfig;

    /* config dma channel for can1 dma request */
    DMAMUX_setSource(DMAMUX2, 0, DMAMUX2_CAN1_REQ);
    DMAMUX_enableChannel(DMAMUX2, 0);

    canDmaInitConfig.enableContinuousLinkMode       = false;
    canDmaInitConfig.enableHaltOnError              = false;
    canDmaInitConfig.enableRoundRobinChnArbitration = false;
    canDmaInitConfig.enableRoundRobinGrpArbitration = false;
    canDmaInitConfig.enableDebugMode                = false;
    canDmaInitConfig.enableEmlm                     = false;
    EDMA_initialize(EDMA2);
    EDMA_configModule(EDMA2, &canDmaInitConfig);

    /* config the corresponding dma channel */
    canDmaTransferConfig.srcAddr          = (uint32_t)rxBufSrcAdd;
    canDmaTransferConfig.destAddr         = (uint32_t)rxBufDestAdd;
    canDmaTransferConfig.srcTransferSize  = EDMA_TRANSFERSIZE4BYTES;
    canDmaTransferConfig.destTransferSize = EDMA_TRANSFERSIZE4BYTES;
    canDmaTransferConfig.srcOffset        = 4;
    canDmaTransferConfig.destOffset       = 4;
    canDmaTransferConfig.slast            = -16;
    canDmaTransferConfig.dlast            = -16;
    canDmaTransferConfig.minorLoopBytes   = size;
    canDmaTransferConfig.majorLoopCounts  = 1;
    canDmaTransferConfig.channel          = 0;
    canDmaTransferConfig.enMajorInt       = false;
    canDmaTransferConfig.enDreq           = false;
    canDmaTransferConfig.enTrigger        = false;
    canDmaTransferConfig.enErrInt         = false;
    canDmaTransferConfig.startMode        = true;
    EDMA_configChannel(EDMA2, &canDmaTransferConfig);
    EDMA_startTransfer(EDMA2, 0);
}
