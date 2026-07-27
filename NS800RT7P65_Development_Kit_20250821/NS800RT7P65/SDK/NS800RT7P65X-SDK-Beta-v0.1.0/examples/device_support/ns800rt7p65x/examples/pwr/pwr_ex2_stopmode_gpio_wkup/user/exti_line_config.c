/**
 * @file       exti_line_config.c
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/05/15
 * @brief      Function file for NS800RTxxx EXTI module configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/05/15|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#include "exti_line_config.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions
 ******************************************************************************/

SYSCON_ExtiSel EXTI_enableGpioLine (GPIO_TypeDef *port, GPIO_PinNum pin)
{
    SYSCON_ExtiSel retLine;

    retLine = (SYSCON_ExtiSel)((uint16_t)pin % 16);
    /* Unlock SYSCON register writing function */
    SYSCON_UNLOCK;

    if (port == GPIOA)
    {
        if (pin < GPIO_PIN_16)
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_0);
        }
        else
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_8);
        }
    }
    else if (port == GPIOB)
    {
        if (pin < GPIO_PIN_16)
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_1);
        }
        else
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_9);
        }
    }
    else if (port == GPIOC)
    {
        if (pin < GPIO_PIN_16)
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_2);
        }
        else
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_10);
        }
    }
    else if (port == GPIOD)
    {
        if (pin < GPIO_PIN_16)
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_3);
        }
        else
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_11);
        }
    }
    else if (port == GPIOE)
    {
        if (pin < GPIO_PIN_16)
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_4);
        }
        else
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_12);
        }
    }
    else if (port == GPIOF)
    {
        if (pin < GPIO_PIN_16)
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_5);
        }
        else
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_13);
        }
    }
    else if (port == GPIOG)
    {
        if (pin < GPIO_PIN_16)
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_6);
        }
        else
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_14);
        }
    }
    else if (port == GPIOH)
    {
        if (pin < GPIO_PIN_16)
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_7);
        }
        else
        {
            SYSCON_setExtiSel(SYSCON, retLine, SYSCON_EXTI_PINSEL_15);
        }
    }

    /* Lock SYSCON register writing function */
    SYSCON_LOCK;

    return retLine;
}

IRQn_Type EXTI_getLineIrqn (SYSCON_ExtiSel line)
{
    IRQn_Type irq = EXTI3_0_IRQn;

    switch (line)
    {
        case SYSCON_EXTISEL_0:
        case SYSCON_EXTISEL_1:
        case SYSCON_EXTISEL_2:
        case SYSCON_EXTISEL_3:
        {
            irq = EXTI3_0_IRQn;
        }
        break;

        case SYSCON_EXTISEL_4:
        case SYSCON_EXTISEL_5:
        case SYSCON_EXTISEL_6:
        case SYSCON_EXTISEL_7:
        {
            irq = EXTI7_4_IRQn;
        }
        break;

        case SYSCON_EXTISEL_8:
        case SYSCON_EXTISEL_9:
        case SYSCON_EXTISEL_10:
        case SYSCON_EXTISEL_11:
        {
            irq = EXTI11_8_IRQn;
        }
        break;

        case SYSCON_EXTISEL_12:
        case SYSCON_EXTISEL_13:
        case SYSCON_EXTISEL_14:
        case SYSCON_EXTISEL_15:
        {
            irq = EXTI15_12_IRQn;
        }
        break;

        default:
            break;
    }

    return irq;
}
