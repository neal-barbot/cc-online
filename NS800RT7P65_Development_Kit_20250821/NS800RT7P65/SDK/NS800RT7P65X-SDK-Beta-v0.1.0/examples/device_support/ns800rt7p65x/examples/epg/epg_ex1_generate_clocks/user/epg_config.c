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
#define CLK_GEN_PERIOD         9U
#define CLK_GEN_OFFSET         0U
#define SIG_GEN_DATA_LENGTH    12U
#define SIG_GEN_DATA0_0_12     0x07EU                     //(0b000001111110U)
#define SIG_GEN_DATA0_16_27    (SIG_GEN_DATA0_0_12 << 2)  //(0b000111111000U)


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
    uint32_t sigGenData = 0;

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
    /*
     * Select Signal Generator output 0,2 for EPG output 0,1
     * This makes sure that bit 0, bit 16 of the transformed data
     * are sent to the output when bit bang is disabled
     */
    EPG_selectSignalOutput(EPG, EPG_OUT0, EPG_SIGGEN0_DATATRANOUT0);
    EPG_selectSignalOutput(EPG, EPG_OUT1, EPG_SIGGEN0_DATATRANOUT2);
    /* Set Clock Generator 0 period to 0 which is divide by 1 */
    EPG_setClkGenPeriod(EPG, EPG_CLKGEN0, CLK_GEN_PERIOD);
    /* Set offset of clock generator output 0 to 0 */
    EPG_setClkGenOffset(EPG, EPG_CLKGEN0, 0, CLK_GEN_OFFSET);
    /* Set the source of signal generator 0 to clk generator output 0 */
    EPG_selectSigGenClkSource(EPG, EPG_SIGGEN0, EPG_CLKGEN0_CLKOUT0_GCLK);
    /*
     * Set signal generator bit length to 12. When it completes
     * shifting of 12 bits, it loads the data0 and data1 registers to
     * to the active data register
     */
    EPG_setDataBitLen(EPG, EPG_SIGGEN0, SIG_GEN_DATA_LENGTH);
    /* Set signal generator mode to right shift and repeat for 12 bits. */
    EPG_setSignalGenMode(EPG, EPG_SIGGEN0, EPG_SIGGEN_MODE_ROTATE_RIGHT_REPEAT);
    /*
     * Set the first 12 bits of data for signal generator output 0 to
     * generator a 50% duty cycle clock with 1 cycle offset and next
     * 12 bits with 3 cycle offset
     */
    sigGenData = (SIG_GEN_DATA0_0_12 | (uint32_t)SIG_GEN_DATA0_16_27 << 16);
    EPG_setData0Word(EPG, EPG_SIGGEN0, sigGenData);
    /* Enable EPG */
    EPG_enableGlobal(EPG);
    /* Enable signal generator */
    EPG_enableSignalGen(EPG, EPG_SIGGEN0);
}
