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

#define PWR_IN_STANDBY_WFI     0U
#define PWR_IN_STANDBY_WFE     1U

#define PWR_IN_STANDBY_MODE    (PWR_IN_STANDBY_WFE)    /*!< How to enter standby mode */
#define PWR_STANDBY_NO_EXIT    0U


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
#if 0
void EXTI_handler (void);
#endif


/*******************************************************************************
 * Functions
 ******************************************************************************/

#if (DUAL_CORE_ENABLE == 1)
/**
 * @brief   CPU1 release the CPU2 Process Function
 */
void CPU1_releaseCpu2Proc (void)
{
    SYSCON_UNLOCK;
    SYSCON_releaseCore2(SYSCON);
    SYSCON_LOCK;
    /* Waiting for CPU2 to be released. */
    while ((SYSCON->RSTSTAT.WORDVAL & 0x01) == 0x00);
}
#endif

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

    PWR_setCtrlReg3(PWR, (PWR_CR3_WKUPE4_M | PWR_CR3_WKUPE3_M | PWR_CR3_WKUPE2_M | PWR_CR3_WKUPE1_M | PWR_CR3_APC_M));

    PWR_clearCtrlReg4(PWR, (PWR_CR4_WKP4_M | PWR_CR4_WKP3_M | PWR_CR4_WKP2_M | PWR_CR4_WKP1_M));
    printf("Pwr status 1: %04x\n", PWR_getStatusReg1(PWR));

    PWR_setStatusClr(PWR,
                     (PWR_SCR_CWKUPF4_M | PWR_SCR_CWKUPF3_M | PWR_SCR_CWKUPF2_M | PWR_SCR_CWKUPF1_M | PWR_SCR_CSDYF_M));

    /* Configure GPIO4 to enable pull-up and pull-down output in standby mode */
    PWR_setPortAPullEnCtrl1(PWR, ((uint16_t)1 << 4));
    /* Configure GPIO4 to pull up in standby mode */
    PWR_setPortAPullSelCtrl1(PWR, ((uint16_t)1 << 4));

    /* Configure GPIO133 to enable pull-up and pull-down output in standby mode */
    PWR_setPortEPullEnCtrl1(PWR, ((uint16_t)1 << 5));
    /* Configure GPIO133 to pull up in standby mode */
    PWR_setPortEPullSelCtrl1(PWR, ((uint16_t)1 << 5));

    /* Debug information printing */
    printf("Pwr example 3 standby mode start!\n");

#if (DUAL_CORE_ENABLE == 1)
    /* CPU1 release the CPU2 reset, CPU2 is running. */
    CPU1_releaseCpu2Proc();
#endif

    /* Loop indefinitely */
    while (1)
    {
        /* Protection delay */
        Delay_ms(DELAY_1S*3);

#if (DUAL_CORE_ENABLE == 1)
        /* Wait for CPU2 to enter the stop mode. */
        while(PWR_getCPU2LowPowerStatus(PWR) != 0x02);
#endif

#if (PWR_IN_STANDBY_MODE == PWR_IN_STANDBY_WFI)
        printf("Pwr WFI Standby Enter...\n");
#if (PWR_STANDBY_NO_EXIT == 0U)
        PWR_enterStandbyMode(PWR_WAIT_MODE_WFI);
#else
        PWR_enterStandbyOnExitMode(PWR_WAIT_MODE_WFI);
#endif
        printf("Pwr WFI Wakeup!\n");
#elif (PWR_IN_STANDBY_MODE == PWR_IN_STANDBY_WFE)
        printf("Pwr WFE Standby Enter...\n");
#if (PWR_STANDBY_NO_EXIT == 0U)
        PWR_enterStandbyMode(PWR_WAIT_MODE_WFE);
#else
        PWR_enterStandbyOnExitMode(PWR_WAIT_MODE_WFE);
#endif
        printf("Pwr WFE Wakeup!\n");
#endif
    }
}

#if 0
void EXTI_handler (void)
{
    uint32_t tempPr = EXTI_getPendReg(EXTI);

    if (tempPr & (1 << s2_line_idx))
    {
        GPIO_togglePin(BOARD_LED3_PIN);
        printf("%s\n", __func__);
    }

    /* According to the manual, wait at least 5 clock cycles */
    __asm("NOP");__asm("NOP");__asm("NOP");__asm("NOP");__asm("NOP");
    __asm("NOP");__asm("NOP");__asm("NOP");__asm("NOP");__asm("NOP");
    EXTI_clearPendReg(EXTI, tempPr);
}
#endif
