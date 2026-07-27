/**
 * @file       exti_line_config.h
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/03/07
 * @brief      Header file of exti_line_config.c
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.1|Alex-J|2025/03/07|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#ifndef __EXTI_LINE_CONFIG_H__
#define __EXTI_LINE_CONFIG_H__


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


/*******************************************************************************
 * Functions
 ******************************************************************************/

extern SYSCON_ExtiSel EXTI_enableGpioLine (GPIO_TypeDef *port, GPIO_PinNum pin);

extern IRQn_Type EXTI_getLineIrqn (SYSCON_ExtiSel line);


#ifdef __cplusplus
}
#endif


#endif /* __EXTI_LINE_CONFIG_H__ */
