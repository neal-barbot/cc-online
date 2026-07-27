/**
 * @file       epg_config.h
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/03/26
 * @brief      Header file of epg_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.1|Alex-J|2025/03/26|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#ifndef __EPG_CONFIG_H__
#define __EPG_CONFIG_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define CPOL_CPHA_0_0    0
#define CPOL_CPHA_0_1    1
#define CPOL_CPHA_1_0    2
#define CPOL_CPHA_1_1    3

#define EXAMPLE_MODE    CPOL_CPHA_0_1

#if EXAMPLE_MODE == CPOL_CPHA_0_1  // SPICLK (Rising edge with delay) CPOL=0, CPHA=1

// Data
#define SIG_GEN_DATA0_0_15    0xF0CFU    // 0b1111000011001111U
// Clock - Data latched on rising edge, during idle CLK is LOW
#define SIG_GEN_DATA0_16_31   0xAAAAU    // 0b1010101010101010U

#define SIG_GEN_MODE          EPG_SIGGEN_MODE_ROTATE_RIGHT_ONCE

#elif EXAMPLE_MODE == CPOL_CPHA_0_0  // SPICLK (SPICLK Rising edge without delay) CPOL=0, CPHA=0

// Data
#define SIG_GEN_DATA0_0_15    0xE19FU    // 0b1110000110011111U
// Clock - Data latched on falling edge, during idle CLK is LOW
#define SIG_GEN_DATA0_16_31   0xAAAAU    // 0b1010101010101010U

#define SIG_GEN_MODE          EPG_SIGGEN_MODE_ROTATE_RIGHT_ONCE

#elif EXAMPLE_MODE == CPOL_CPHA_1_1  // SPICLK (SPICLK Falling edge with delay) CPOL=1, CPHA=1

// Data
#define SIG_GEN_DATA0_0_15    0xF0CFU    // 0b1111000011001111U
// Clock - Data latched on falling edge, during idle CLK is HIGH
#define SIG_GEN_DATA0_16_31   0x5555U    // 0b0101010101010101U

#define SIG_GEN_MODE          EPG_SIGGEN_MODE_ROTATE_RIGHT_ONCE

#elif EXAMPLE_MODE == CPOL_CPHA_1_0  // SPICLK (SPICLK Falling edge without delay) CPOL=1, CPHA=0

// Data
#define SIG_GEN_DATA0_0_15    0xE19FU    // 0b1110000110011111U
// Clock - Data latched on rising edge, during idle CLK is HIGH
#define SIG_GEN_DATA0_16_31   0x5555U    // 0b0101010101010101U

#define SIG_GEN_MODE          EPG_SIGGEN_MODE_ROTATE_RIGHT_ONCE

#endif


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * \brief  Board EPG Initialization.
 * \note   Call this function in the application to initialize the EPG
 *         on the board.
 */
void EPG_init (void);


#ifdef __cplusplus
}
#endif


#endif /* __EPG_CONFIG_H__ */
