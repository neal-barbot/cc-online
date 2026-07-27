/**
 * @file       main.c
 * @author     bilang.xiong
 * @version    v1.0
 * @date       2025/05/20
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0|bilang.xiong|2025/05/20|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void WWDG_Init_Config(void);
void WWDG_Handler(void);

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

    /* Debug information printing */
    printf("----------------------------------------------\r\n");
    printf("\r\nWWDG Ex2 Refresh WWDG Count Value!\r\n");
    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(WWDG_IRQn, &WWDG_Handler);
    /* Enable the WWDG interrupt signals. Enable global interrupts.*/
    Interrupt_enable(WWDG_IRQn);

    /*-------------------------------------------------------------*/
    /* WWDG init config */
    /*-------------------------------------------------------------*/
    printf("\r\n----------------------------------------------\r\n");
    printf("\r\nWWDG Init Config\r\n");
    WWDG_Init_Config();

    printf("\r\n----------------------------------------------\r\n");
    printf("\r\nWait for WWDG counter to decrement to 0x40\r\n");
    printf("\r\n----------------------------------------------\r\n");

    /* Loop indefinitely */
    while (1)
    {
        GPIO_togglePin(BOARD_LED1_PIN);
        GPIO_togglePin(BOARD_LED2_PIN);
        Delay_ms(10);
    }

}

/**
 * @brief  Initialize WWDG function
 */
static void WWDG_Init_Config(void)
{
    WWDG_configModule(WWDG, WWDG_EARLY_WAKEUP_INT, WWDG_PRESCALE_DIV128, 0x7F);
    WWDG_enableModule(WWDG,0x7F);
}

/* WWDG Interrupt Handler For User define */
void WWDG_Handler(void)
{
    printf("\r\nEnter wwdg IRQ!\r\n");

    WWDG_clearIntStatus(WWDG);
    while(WWDG_getIntStatus(WWDG) == 1)
    {
        ;
    }
    WWDG_refreshModule(WWDG, 0x7F);
}

