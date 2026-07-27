/**
  * @file       system_it_NS800RT7xxx.c
  * @author   	Alex-J
  * @version    v1.0.0
  * @date       2025/05/08
  * @brief      system interrupt handler functions.
  *
  * @htmlonly
  * <span style="font-weight: bold">History</span>
  * @endhtmlonly
  * Version|Auther|Date|Describe
  * ------|----|------|--------
  * v1.0.0|Alex-J|2025/03/03|create this file.
  * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
  * All rights reserved.</center></h2>
  */
#include "system_it_NS800RT7xxx.h"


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
 * @brief   NMI interrupt vector Handler
 */
void NMI_Handler (void)
{
    while (1)
    {
    }
}

/**
 * @brief   HardFault interrupt vector Handler
 */
void HardFault_Handler (void)
{
    while (1)
    {
    }
}

/**
 * @brief   MemManage interrupt vector Handler
 */
void MemManage_Handler (void)
{
    while (1)
    {
    }
}

/**
 * @brief   BusFault interrupt vector Handler
 */
void BusFault_Handler (void)
{
    while (1)
    {
    }
}

/**
 * @brief   UsageFault interrupt vector Handler
 */
void UsageFault_Handler (void)
{
    while (1)
    {
    }
}

/**
 * @brief   SVC interrupt vector Handler
 */
void SVC_Handler (void)
{
}

/**
 * @brief   DebugMon interrupt vector Handler
 */
void DebugMon_Handler (void)
{
}

/**
 * @brief   PendSV interrupt vector Handler
 */
void PendSV_Handler (void)
{
}

/**
 * @brief   SysTick interrupt vector Handler
 */
void SysTick_Handler (void)
{
    /* User codes */
}
