/**
 * @file       epg_config.c
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/05/27
 * @brief      Function file for NS800RTxxx EPG module configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/05/27|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#include "epg_config.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define TEN_BIT            0
#define TWENTY_BIT         1
#define BIT_LENGTH_MODE    TEN_BIT

#if (BIT_LENGTH_MODE == TEN_BIT)

#define CLK_GEN_PERIOD         13U-1U
#define CLK_GEN_OFFSET         0U
#define SIG_GEN_DATA_LENGTH    10U
#define SIG_GEN_DATA0_0_10     0x01FU    //0b0000011111U
#define SIG_GEN_DATA0_16_27    (SIG_GEN_DATA0_0_10 << 2)

/* Uncomment to offset by 3 */
// #define SIG_GEN_DATA0_16_27 (SIG_GEN_DATA0_0_10 << 3)

#else

#define CLK_GEN_PERIOD         13U-1U
#define CLK_GEN_OFFSET         0U
#define SIG_GEN_DATA_LENGTH    20U
#define SIG_GEN_DATA0_0_20     0x003FFUL    //0b00000000001111111111U
#define SIG_GEN_DATA1_0_20     (SIG_GEN_DATA0_0_20 << 5)

#endif


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief  Board EPG Initialization.
 * @note   Call this function in the application to initialize the EPG
 *         on the board.
 */
void EPG_init (void)
{
    /* EPG Oytput 0-----IO24 */
    GPIO_setPinConfig(GPIO_24_OUTPUTXBAR1);
    GPIO_setAnalogMode(GPIO_24, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_24, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_24, GPIO_QUAL_SYNC);
    GPIO_setDirectionMode(GPIO_24, GPIO_DIR_MODE_OUT);
    /* EPG Oytput 1-----IO37 */
    GPIO_setPinConfig(GPIO_37_OUTPUTXBAR2);
    GPIO_setAnalogMode(GPIO_37, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(GPIO_37, GPIO_PIN_TYPE_STD);
    GPIO_setQualificationMode(GPIO_37, GPIO_QUAL_SYNC);
    GPIO_setDirectionMode(GPIO_37, GPIO_DIR_MODE_OUT);
    /* Connect EPG Output to GPIO through xbar */
    XBAR_setOutputMuxConfig(XBAR, XBAR_OUTPUT1, XBAR_OUT_MUX30_EPG1_OUT0);
    XBAR_setOutputMuxConfig(XBAR, XBAR_OUTPUT2, XBAR_OUT_MUX31_EPG1_OUT1);
    XBAR_enableOutputMux(XBAR, XBAR_OUTPUT1, XBAR_MUX30);
    XBAR_enableOutputMux(XBAR, XBAR_OUTPUT2, XBAR_MUX31);
    /* Select Signal Generator output for EPG output of 0,1 */
    EPG_selectEPGOutput(EPG, EPG_OUT0, EPG_OUT_SEL_SIG);
    EPG_selectEPGOutput(EPG, EPG_OUT1, EPG_OUT_SEL_SIG);

    EPG_selectSignalOutput(EPG, EPG_OUT0, EPG_SIGGEN0_DATATRANOUT0);
#if BIT_LENGTH_MODE == TEN_BIT
    EPG_selectSignalOutput(EPG, EPG_OUT1, EPG_SIGGEN0_DATATRANOUT2);
#else
    EPG_selectSignalOutput(EPG, EPG_OUT1, EPG_SIGGEN0_DATATRANOUT4);
#endif
    /* Set Clock Generator 0 period to 0 which is divide by 1 */
    EPG_setClkGenPeriod(EPG, EPG_CLKGEN0, CLK_GEN_PERIOD);
    /* Set offset of clock generator output 0 to 0 */
    EPG_setClkGenOffset(EPG, EPG_CLKGEN0, 0, CLK_GEN_OFFSET);
    /* Set the source of signal generator 0 to clk generator output 0 */
    EPG_selectSigGenClkSource(EPG, EPG_SIGGEN0, EPG_CLKGEN0_CLKOUT0_GCLK);

    EPG_setDataBitLen(EPG, EPG_SIGGEN0, SIG_GEN_DATA_LENGTH);
    /* Set signal generator mode to right shift and repeat for 12 bits. */
    EPG_setSignalGenMode(EPG, EPG_SIGGEN0, EPG_SIGGEN_MODE_ROTATE_RIGHT_REPEAT);

#if BIT_LENGTH_MODE == TEN_BIT
    EPG_setData0Word(EPG, EPG_SIGGEN0, (SIG_GEN_DATA0_0_10 | (uint32_t)SIG_GEN_DATA0_16_27 << 16));
#else
    EPG_setData0Word(EPG, EPG_SIGGEN0, SIG_GEN_DATA0_0_20);
    EPG_setData1Word(EPG, EPG_SIGGEN0, SIG_GEN_DATA1_0_20);
#endif
    /* Enable EPG */
    EPG_enableGlobal(EPG);
    /* Enable signal generator */
    EPG_enableSignalGen(EPG, EPG_SIGGEN0);
}
