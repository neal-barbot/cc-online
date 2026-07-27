/**
  * @file       stim.c
  * @author   	yangjun
  * @version    v1.0.0
  * @date       2025/05/16
  * @brief      Function file for NS800RT7xxx stim module.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|yangjun|2025/05/16|create this file.
  * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#include "stim.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
  * @brief  Configure the STIM time base unit.
  * @param  stim            STIM pointer to a STIM_TypeDef structure
  *                          - STIM: STIM base address index
  * @param  cntMode         the STIMx MODE.
  *                          This parameter can be any value of @ref STIM_MODE
  * @param  ch1LoadValue    STIM Channel1 Load Value.
  *                          - uint32_t
  * @param  ch2LoadValue    STIM Channel2 Load Value.
  *                          - uint32_t
  */
void STIM_configModule (STIM_TypeDef *stim, STIM_Mode cntMode, uint32_t ch1LoadValue, uint32_t ch2LoadValue)
{
    WRITE_REG(stim->ARR1.WORDVAL, ch1LoadValue);
    WRITE_REG(stim->ARR2.WORDVAL, ch2LoadValue);
    STIM_setMode(stim, cntMode);
}
