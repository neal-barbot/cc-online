/**
 * @file       eqep_ex2_calculation.c
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/05/27
 * @brief      Frequency Measurement Using eQEP (Calculations)
 *
 * @note       This file includes the eQEP frequency calculation function called by
 *             eqep_ex2_pos_speed.  The position and speed calculation steps performed
 *             by PosSpeed_calculate() are described below:
 *
 *             1. This program calculates: **thetaMech**
 *
 *                thetaMech = QPOSCNT / mechScaler
 *                          = QPOSCNT / 4000, where 4000 is the number of counts in 1 rev
 *                                (4000 / 4 = 1000 line/rev quadrature encoder)
 *
 *             Note this example uses mechScaler = (1 / 4000)
 *
 *             2. This program calculates: **thetaElec**
 *
 *                  thetaElec = (pole pairs) * thetaMech = 2 * QPOSCNT / 4000 in this case
 *
 *             3. This program calculates: **speedRPMFR**
 *
 *                  speedRPMFR = [(x2 - x1) / 4000] / T                         -Equation 1
 *
 *                T = 10ms, so
 *
 *                  speedRPMFR = [(x2 - x1) / 4000] / 10ms
 *                             = 60U * 100U * (x2-x1) / 4000U                   -Final Equation
 *
 *             4. **min rpm ** = selected at 10 rpm based on CCPS prescaler options
 *             available (128 is greatest)
 *
 *             5. **speedRPMPR**
 *                  speedRPMPR = X / (t2 - t1)                                  -Equation 2
 *
 *             where 32 = QCAPCTL[UPPS] (Unit timeout once every 32 edges)
 *
 *                  32 / 4000 = position in 1 rev (position as a fraction of 1 revolution)
 *
 *                  t2 - t1 / (SYSCLKFREQ / 64), t2 - t1 = # of QCAPCLK cycles
 *
 *                  QCAPCLK cycle = 1 / (SYSCLKFREQ / 64)
 *                                = QCPRDLAT
 *
 *             To convert speedPR to RPM -
 *             speedRPMPR = 60 * (32 / 4000) / [(t2 - t1) / (SYSCLKFREQ / 64)]
 *                        = 60 * (32 / 4000) * (SYSCLKFREQ / 64) / (t2 - t1)
 *                        = 1950000 / (t2 - t1)
 *                                                                         -Final Equation
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/04/18|create this file.
 * v1.0.1|Alex-J|2025/05/27|modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "eqep_ex2_calculation.h"
#include "eqep_config.h"


/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief  PosSpeed_calculate
 * @note   Function to calculate the frequency of the input signal using both the unit
 *         timer and the quadrature capture units.
 */
void PosSpeed_calculate(PosSpeed_Object *p, uint32_t *c)
{
    float32_t temp;
    uint16_t pos16bVal, temp1;
    int16_t temp2 = 0;
    uint16_t newPosCnt, oldPosCnt;

    /*
     * **** Position calculation - mechanical and electrical motor angle ****
     *
     * Get the motor direction: -1 = CCW/reverse, 1 = CW/forward
     */
    p->directionQEP = EQEP_getDirection(myEQEP);

    /* Capture position once per QA/QB period */
    pos16bVal = (uint16_t)EQEP_getPosition(myEQEP);

    /* Raw theta = current pos. + ang. offset from QA */
    p->thetaRaw = pos16bVal + p->calAngle;

    /* Check for an index occurrence */
    if((EQEP_getInterruptStatus(myEQEP) & (EQEP_INT_INDEX_EVNT_LATCH << 1)) != 0U)
    {
        EQEP_clearInterruptStatus(myEQEP, (EQEP_INT_INDEX_EVNT_LATCH << 1));
    }

    /*
     * **** High Speed Calculation using QEP Position counter ****
     *
     * Check for unit position event
     */
    if((EQEP_getInterruptStatus(myEQEP) & (EQEP_INT_UNIT_TIME_OUT << 1)) != 0)
    {
        /*
         * The following lines calculate position:
         * (x2 - x1) / 4000 (position in 1 revolution)
         */

        (*c)++; // Incrementing the count value
        pos16bVal = (uint16_t)EQEP_getPositionLatch(myEQEP);

        newPosCnt = pos16bVal;
        oldPosCnt = p->oldPos;

        /* POSCNT is counting down */
        if(p->directionQEP == -1)
        {
            if(newPosCnt > oldPosCnt)
            {
                /* x2 - x1 should be negative */
                temp2 = -(65536 - newPosCnt + oldPosCnt);
            }
            else
            {
                temp2 = newPosCnt -oldPosCnt;
            }
        }
        /* POSCNT is counting up */
        else if(p->directionQEP == 1)
        {
            if(newPosCnt < oldPosCnt)
            {
                temp2 = 65536 + newPosCnt - oldPosCnt;
            }
            else
            {
                /* x2 - x1 should be positive */
                temp2 = newPosCnt - oldPosCnt;
            }
        }

        /* Update the electrical angle */
        p->oldPos = newPosCnt;

        /* Change motor speed from pu value to rpm value */
        p->speedRPMFR = (int16_t)(60U * 100U * temp2 / p->mechScaler);        /* 10ms */

        /* Clear unit time out flag */
        EQEP_clearInterruptStatus(myEQEP, (EQEP_INT_UNIT_TIME_OUT << 1));
    }

    /*
     * **** Low-speed computation using QEP capture counter ****
     *
     * Check for unit position event
     */
    if((EQEP_getStatus(myEQEP) & EQEP_STS_UNIT_POS_EVNT) != 0)
    {
        /* No Capture overflow */
        if((EQEP_getStatus(myEQEP) & EQEP_STS_CAP_OVRFLW_ERROR) == 0)
        {
            temp1 = (uint32_t)EQEP_getCapturePeriodLatch(myEQEP);
        }
        else
        {
            /* Capture overflow, saturate the result */
            temp1 = 0xFFFF;
        }

        /* p->speedPR = p->speedScaler / temp1 */
        p->speedPR = (p->speedScaler / temp1);

        /*
         * Convert p->speedPR to RPM
         *
         * Reverse direction = negative
         */
        if(p->directionQEP == -1)
        {
            p->speedRPMPR = -(int16_t)(p->speedPR);
        }
        else  /* Forward direction = positive */
        {
            p->speedRPMPR = (int16_t)(p->speedPR);
        }

        /* Clear unit position event flag and overflow error flag */
        EQEP_clearStatus(myEQEP, (EQEP_STS_UNIT_POS_EVNT |
                                      EQEP_STS_CAP_OVRFLW_ERROR));
    }

    temp = (float32_t)p->thetaRaw / p->mechScaler;

    p->thetaMech = temp;
    /* The following lines calculate p->elec_mech */
    p->thetaElec = (int16_t)(p->polePairs * p->thetaMech);
}

