/**
 * @file       eqep_ex2_calculation.h
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/04/18
 * @brief      Header file for eqep_ex2_calculation.c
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

#ifndef __EQEP_EX2_CALCULATION_H__
#define __EQEP_EX2_CALCULATION_H__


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

typedef struct {
    int16_t thetaElec;      // Output: Motor electrical angle
    float32_t thetaMech;    // Output: Motor mechanical angle
    int16_t directionQEP;   // Output: Motor rotation direction
    int16_t thetaRaw;       // Variable: Raw angle from timer 2
    uint32_t mechScaler;    // Parameter: total count = 4000

    int16_t polePairs;      // Parameter: Number of pole pairs
    int16_t calAngle;       // Parameter: Raw angular offset between encoder
                            //            and Phase A

    uint32_t speedScaler;   // Parameter: Speed Scaler

    uint32_t speedPR;       // Output: Speed in per-unit

    int16_t speedRPMPR;     // Output: Speed in rpm

    uint32_t oldPos;

    int16_t speedRPMFR;     // Output: Speed in rpm
} PosSpeed_Object;

typedef PosSpeed_Object *PosSpeed_Handle;


/*******************************************************************************
 * Functions
 ******************************************************************************/

extern void PosSpeed_calculate(PosSpeed_Object *p, uint32_t *c);


#ifdef __cplusplus
}
#endif


#endif /* __EQEP_EX2_CALCULATION_H__ */
