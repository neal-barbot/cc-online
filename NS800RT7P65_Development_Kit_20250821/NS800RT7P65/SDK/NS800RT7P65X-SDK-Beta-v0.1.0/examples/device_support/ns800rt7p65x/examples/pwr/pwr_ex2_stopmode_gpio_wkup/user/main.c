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

#define PWR_IN_STOP_WFI     0U
#define PWR_IN_STOP_WFE     1U

#define PWR_IN_STOP_MODE    (PWR_IN_STOP_WFE)    /*!< How to enter stop mode */
#define PWR_STOP_NO_EXIT    1U

#define PWR_STOP_LDO_CHANGE           1U
#define PWR_STOP_FLASH_IN_PWR_DOWN    1U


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
#if (PWR_IN_STOP_MODE == PWR_IN_STOP_WFI)
    EXTI_setIntrMaskReg(EXTI, (1 << key_line_idx));
#elif (PWR_IN_STOP_MODE == PWR_IN_STOP_WFE)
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
    printf("Pwr example 2 stop mode start!\n");

    /* Loop indefinitely */
    while (1)
    {
        /* Protection delay */
        Delay_ms(DELAY_1S*3);

#if (PWR_STOP_LDO_CHANGE == 0U)
        PWR_selectStopLdoVolt(PWR, PWR_STOP_LDO_1_1V);
#else
        PWR_selectStopLdoVolt(PWR, PWR_STOP_LDO_0_9V);
#endif

#if (PWR_STOP_FLASH_IN_PWR_DOWN == 0U)
        PWR_selectFlashPwr(PWR, PWR_STOP_FLASH_NO_PWR_DOWN);
#else
        PWR_selectFlashPwr(PWR, PWR_STOP_FLASH_PWR_DOWN);
#endif

#if (PWR_IN_STOP_MODE == PWR_IN_STOP_WFI)
        printf("Pwr WFI Stop Enter...\n");
#if (PWR_STOP_NO_EXIT == 0U)
        PWR_enterStopMode(PWR_WAIT_MODE_WFI);
#else
        PWR_enterStopOnExitMode(PWR_WAIT_MODE_WFI);
#endif
        /* When the MCU enters stop mode, the clock will be turned off,
           so after exiting stop mode, the clock needs to be reinitialized. */
        System_setClock();
        printf("Pwr WFI Wakeup!\n");
#elif (PWR_IN_STOP_MODE == PWR_IN_STOP_WFE)
        printf("Pwr WFE Stop Enter...\n");
#if (PWR_STOP_NO_EXIT == 0U)
        PWR_enterStopMode(PWR_WAIT_MODE_WFE);
#else
        PWR_enterStopOnExitMode(PWR_WAIT_MODE_WFE);
#endif
        /* When the MCU enters stop mode, the clock will be turned off,
           so after exiting stop mode, the clock needs to be reinitialized. */
        System_setClock();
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
