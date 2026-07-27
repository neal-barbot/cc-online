/**
 * @file       eqep_ex1_calculation.h
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/04/18
 * @brief      Header file for eqep_ex1_calculation.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/04/18|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#ifndef __EQEP_EX1_CALCULATION_H__
#define __EQEP_EX1_CALCULATION_H__


#ifdef __cplusplus
extern "C" {
#endif


#include "NS800RTxxxx.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/

typedef struct
{
    uint32_t freqScalerPR;  // Parameter: Scaler converting 1/N cycles to a
                            // GLOBAL_Q freq (Q0) - independently with global Q
    uint32_t freqScalerFR;  // Parameter: Scaler converting 1/N cycles to a
                            // GLOBAL_Q freq (Q0) - independently with global Q
    uint32_t baseFreq;      // Parameter: Maximum freq

    float32_t freqPR;       // Output: Freq in per-unit using capture unit
    int32_t freqHzPR;       // Output: Freq in Hz, measured using Capture unit
    uint32_t differPos;
    uint32_t oldPos;

    float32_t freqFR;       // Output: Freq in per-unit using position counter
    int32_t freqHzFR;       // Output: Freq in Hz, measured using Capture unit
} FreqCal_Object;

typedef FreqCal_Object *FreqCal_Handle;


/*******************************************************************************
 * Functions
 ******************************************************************************/

extern void FreqCal_calculate (FreqCal_Object *freq, uint32_t *count);


#ifdef __cplusplus
}
#endif


#endif /* __EQEP_EX1_CALCULATION_H__ */
