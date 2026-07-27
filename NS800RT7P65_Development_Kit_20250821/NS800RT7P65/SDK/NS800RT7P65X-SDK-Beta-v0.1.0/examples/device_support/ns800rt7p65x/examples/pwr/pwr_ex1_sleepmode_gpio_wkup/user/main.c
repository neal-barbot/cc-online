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
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "exti_line_config.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)

#define PWR_IN_SLEEP_WFI     0U
#define PWR_IN_SLEEP_WFE     1U

#define PWR_IN_SLEEP_MODE    (PWR_IN_SLEEP_WFE)    /*!< How to enter sleep mode */
#define PWR_SLEEP_NO_EXIT    0U


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t key_line_idx = 0;
IRQn_Type key_irq_idx = EXTI3_0_IRQn;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void EXTI_handler (void);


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
     * Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    GPIO_clearPin(BOARD_LED1_PIN);

    key_line_idx = EXTI_enableGpioLine(BOARD_KEY_PIN);

    key_irq_idx = EXTI_getLineIrqn((SYSCON_ExtiSel)key_line_idx);
#if (PWR_IN_SLEEP_MODE == PWR_IN_SLEEP_WFI)
    EXTI_setIntrMaskReg(EXTI, (1 << key_line_idx));
#elif (PWR_IN_SLEEP_MODE == PWR_IN_SLEEP_WFE)
    EXTI_setEvtMaskReg(EXTI, (1 << key_line_idx));
#endif
    EXTI_setFallEdgeTrigSelReg(EXTI, (1 << key_line_idx));

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(key_irq_idx, &EXTI_handler);
    /* Enable the s2 interrupt signals. Enable global interrupts.*/
    Interrupt_enable(key_irq_idx);

    /* Debug information printing */
    printf("Pwr example 1 sleep mode start!\n");

    /* Loop indefinitely */
    while (1)
    {
        /* Protection delay */
        Delay_ms(DELAY_1S*3);
#if (PWR_IN_SLEEP_MODE == PWR_IN_SLEEP_WFI)
        printf("Pwr WFI Sleep Enter...\n");
#if (PWR_SLEEP_NO_EXIT == 0U)
        PWR_enterSleepMode(PWR_WAIT_MODE_WFI);
#else
        PWR_enterSleepOnExitMode(PWR_WAIT_MODE_WFI);
#endif
        printf("Pwr WFI Wakeup!\n");
#elif (PWR_IN_SLEEP_MODE == PWR_IN_SLEEP_WFE)
        printf("Pwr WFE Sleep Enter...\n");
#if (PWR_SLEEP_NO_EXIT == 0U)
        PWR_enterSleepMode(PWR_WAIT_MODE_WFE);
#else
        PWR_enterSleepOnExitMode(PWR_WAIT_MODE_WFE);
#endif
        printf("Pwr WFE Wakeup!\n");
#endif
    }
}

void EXTI_handler (void)
{
    uint32_t tempPr = EXTI_getPendReg(EXTI);

    if (tempPr & (1 << key_line_idx))
    {
        GPIO_togglePin(BOARD_LED1_PIN);
        printf("%s\n", __func__);
    }

    /* According to the manual, wait at least 5 clock cycles */
    __asm("NOP");__asm("NOP");__asm("NOP");__asm("NOP");__asm("NOP");
    __asm("NOP");__asm("NOP");__asm("NOP");__asm("NOP");__asm("NOP");
    EXTI_clearPendReg(EXTI, tempPr);
}
