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
static void WWDG_initConfig(void);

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
    printf("\r\nWWDG Ex1 Timeout for Reset!\r\n");

    printf("\r\n----------------------------------------------\r\n");
    printf("\r\nWWDG Init Config\r\n");
    /* WWDG init config */
    WWDG_initConfig();

    printf("\r\n----------------------------------------------\r\n");
    printf("\r\nWait for WWDG counter to decrement to 0x40\r\n");
    printf("\r\n----------------------------------------------\r\n");

    /* Loop indefinitely */
    while (1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(500);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(500);
    }
}

/**
 * @brief  Initialize WWDG function
 */
static void WWDG_initConfig(void)
{
    WWDG_configModule(WWDG, WWDG_DIRECT_RESET, WWDG_PRESCALE_DIV128, 0x7F);
    WWDG_enableModule(WWDG,0x7F);
}
