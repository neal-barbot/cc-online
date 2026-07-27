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

const FLEXCANDRV_MsgCfgType stdMsgCfgObj[] = {
    /* CAN 2.0 RX message1 */
    {CAN_STD_RX_MSG_BUF_ID, 1UL, 0x3F0UL, false, FLEXCANDRV_MSGTYPE_RX, DLC_BYTE_8, false, false, 0x7FFUL << 18, false, false},
    /* CAN 2.0 TX message */
    {CAN_STD_TX_MSG_BUF_ID, 1UL, 0x400UL, false, FLEXCANDRV_MSGTYPE_TX, DLC_BYTE_8, false, false, 0x7FFUL << 18, false, false},
};

/*******************************************************************************
 * Functions
 ******************************************************************************/

void FLEXCAN_initGpio(void)
{
    GPIO_setAnalogMode(GPIO_4, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_5, GPIO_ANALOG_DISABLED);
    GPIO_setPinConfig(GPIO_4_CAN1_TX);
    GPIO_setPinConfig(GPIO_5_CAN1_RX);
}

/* Initialize the HXTL oscillator and use it as the working clock for FLEXCAN */
void FLEXCAN_initClock(void)
{
    /* unlock RCC register access */
    RCC_unlockRccRegister();

#if CAN_CLOCK_SELECTION == CAN_USING_EXTERNAL_OSC

    /* setup external OSC if selected */
    /* Configure HXTL */
    WRITE_REG(RCC->HXTLCR.WORDVAL, (HXTL_CONFIG | RCC_HTXLCTRL_KEY));
    RCC_enableHxtl();
    RCC_disableHxtlBypass();

    uint32_t wait_time = 5000000UL;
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

void FLEXCAN_initConfig(void)
{
    FLEXCAN_initClock();

    FLEXCANDRV_InitHwParType initHwPar;
    /* CAN1:   canInstanceIdx = 0, canRamNum = 1
       CANDFD: canInstanceIdx = 1, canRamNum = 4 */
    initHwPar.canInstanceIdx = 0;
    initHwPar.canRamNum = 1;
    FLEXCANDRV_Init(&can1Drv, FLEXCAN1, &initHwPar);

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
                             2500,             /* SJW: 20% */
                             0);               /* classic CAN bit timing */

#if CAN_CLOCK_SELECTION == CAN_USING_INTERNAL_CLOCK
    can1Cfg.clkSrc                      = FLEXCANDRV_CLKSRC_CHICLK;
#elif CAN_CLOCK_SELECTION == CAN_USING_EXTERNAL_OSC
    can1Cfg.clkSrc                      = FLEXCANDRV_CLKSRC_OSC;
#endif

    can1Cfg.msgNum                      = sizeof(stdMsgCfgObj) / sizeof(FLEXCANDRV_MsgCfgType);
    can1Cfg.msgCfg                      = stdMsgCfgObj;
    can1Cfg.rxMBGlobalMask              = 0xFFFFFFFF;
    can1Cfg.individualMaskEnable        = true;
    can1Cfg.loopbackEnable              = false;

    /* initialize FLEXCAN module */
    FLEXCANDRV_Configure(&can1Drv, &can1Cfg);
}

