/**
 * @file       main.c
 * @author     yangjun, Alex-J
 * @version    v1.0.1
 * @date       2025/05/08
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2024/09/29|create this file.
 * v1.0.0|Alex-J|2025/03/03|Modify this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "exti_line_config.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)


/*******************************************************************************
 * Variables
 ******************************************************************************/
volatile uint32_t s2_line_idx;
IRQn_Type s2_irq_idx;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void EXTI7_4_handler (void);


/*******************************************************************************
 * Functions
 ******************************************************************************/

/**
 * @brief   Main function
 * @return  int  Force return 0
 */
int main(void)
{
    /* Initialize device clock and peripherals */
    Device_init();
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    s2_line_idx = EXTI_enableGpioLine(BOARD_KEY_PIN);

    s2_irq_idx = EXTI_getLineIrqn((SYSCON_ExtiSel)s2_line_idx);

    EXTI_setIntrMaskReg(EXTI, (1 << s2_line_idx));

    EXTI_setFallEdgeTrigSelReg(EXTI, (1 << s2_line_idx));

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(s2_irq_idx, &EXTI7_4_handler);
    /* Enable the s2 interrupt signals. Enable global interrupts.*/
    Interrupt_enable(s2_irq_idx);

    /* Debug information printing */
    printf("Exti example 1 interrupt start!\n");

    /* Loop indefinitely */
    while (1)
    {
        Delay_ms(DELAY_1S);
    }
}

void EXTI7_4_handler (void)
{
    uint32_t tempPr = EXTI_getPendReg(EXTI);

    if (tempPr & (1 << s2_line_idx))
    {
        GPIO_togglePin(BOARD_LED1_PIN);
        printf("%s\n", __func__);
    }

    /* According to the manual, wait at least 5 clock cycles */
    __asm("NOP");__asm("NOP");__asm("NOP");__asm("NOP");__asm("NOP");
    __asm("NOP");__asm("NOP");__asm("NOP");__asm("NOP");__asm("NOP");
    EXTI_clearPendReg(EXTI, tempPr);
}
