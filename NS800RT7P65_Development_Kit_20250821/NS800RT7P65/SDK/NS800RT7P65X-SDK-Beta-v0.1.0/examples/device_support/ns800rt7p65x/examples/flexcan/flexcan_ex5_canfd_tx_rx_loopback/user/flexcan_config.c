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
FLEXCANDRV_Type canfdDrv;

const FLEXCANDRV_MsgCfgType fdMsgCfgObj[] = {
    /* CANFD RX message1 */
    {CAN_FD_RX_MSG_BUF_ID, 1UL, 0x3F0UL, false, FLEXCANDRV_MSGTYPE_RX, DLC_BYTE_64, true, false, 0x00UL, false, false},
    /* CANFD TX message */
    {CAN_FD_TX_MSG_BUF_ID, 1UL, 0x400UL, false, FLEXCANDRV_MSGTYPE_TX, DLC_BYTE_64, true, false, 0x00UL, false, false},
};

/*******************************************************************************
 * Functions
 ******************************************************************************/

void FLEXCAN_initCanfdGpio(void)
{
    GPIO_setAnalogMode(GPIO_4, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_10, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(GPIO_4_CANFD1_TX);
    GPIO_setPinConfig(GPIO_10_CANFD1_RX);
}

/* Initialize the HXTL oscillator and use it as the working clock for FLEXCAN */
void FLEXCAN_initCanfdClock(void)
{
    /* unlock RCC register access */
    RCC_unlockRccRegister();

#if CAN_CLOCK_SELECTION == CAN_USING_EXTERNAL_OSC

    /* setup external OSC if selected */
    /* Configure HXTL */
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
    /* select the HXTL as the working clocks for CANFD */
    RCC_selectCanfdOscClkSource(RCC_CANFD1SEL, RCC_CANFD_OSCCLK_SEL_HXTLKER);
#elif CAN_CLOCK_SELECTION == CAN_USING_INTERNAL_CLOCK

    /* enable MIRC2 kernal func */
    RCC_enableKernalUseMirc2();
    /* select the MIRC2 as the working clocks for CANFD */
    RCC_selectCanfdOscClkSource(RCC_CANFD_OSCCLK_SEL_MIRC2KER);
#endif

    /* enable CANFD1 clocks */
    RCC_enableCanfd1Clock();
    /* lock RCC register access */
    RCC_lockRccRegister();
}

void FLEXCAN_initCanfdConfig(void)
{
    FLEXCAN_initCanfdClock();

    FLEXCANDRV_InitHwParType initHwPar;
    initHwPar.canRamNum = 4;
    initHwPar.canInstanceIdx = 1;
    FLEXCANDRV_Init(&canfdDrv, FLEXCAN2, &initHwPar);

#if CAN_CLOCK_SELECTION == CAN_USING_EXTERNAL_OSC
    uint32_t FlexcanClockFreq = 20000000;
#elif CAN_CLOCK_SELECTION == CAN_USING_INTERNAL_CLOCK
    uint32_t FlexcanClockFreq = 10000000;
#endif

    /* configure the can1 module */
    FLEXCANDRV_ControllerCfgType    canfdCfg;
    /* get FLEXCAN controller default configuration */
    FLEXCANDRV_GetDefaultCfg(&canfdCfg);

    FLEXCANDRV_BitTimingCalc(&canfdCfg.bitTiming,
                             FlexcanClockFreq, /* module clock source*/
                             500000,           /* baudrate: 500K */
                             7500,             /* sample point: 75% */
                             2500,             /* SJW: 20% */
                             0);               /* classic CAN bit timing */

    FLEXCANDRV_BitTimingCalc(&canfdCfg.fdBitTiming,
                             FlexcanClockFreq, /* module clock source*/
                             1000000,          /* baudrate: 500K */
                             7500,             /* sample point: 75% */
                             2500,             /* SJW: 20% */
                             1);               /* CANFD bit timing */

#if CAN_CLOCK_SELECTION == CAN_USING_INTERNAL_CLOCK
    can1Cfg.clkSrc                   = FLEXCANDRV_CLKSRC_CHICLK;
#elif CAN_CLOCK_SELECTION == CAN_USING_EXTERNAL_OSC
    canfdCfg.clkSrc                  = FLEXCANDRV_CLKSRC_OSC;
#endif

    canfdCfg.msgNum                  = sizeof(fdMsgCfgObj) / sizeof(FLEXCANDRV_MsgCfgType);
    canfdCfg.msgCfg                  = fdMsgCfgObj;
    canfdCfg.msgBufDataLenSel        = FLEXCANDRV_MB_SIZE_BYTE_64;
    canfdCfg.individualMaskEnable    = 0;
    canfdCfg.rxMBGlobalMask          = 0;
    canfdCfg.loopbackEnable          = true;
    canfdCfg.fdEnable                = true;
    canfdCfg.fdISOEnable             = true;

    /* initialize FLEXCAN module */
    FLEXCANDRV_Configure(&canfdDrv, &canfdCfg);
}

