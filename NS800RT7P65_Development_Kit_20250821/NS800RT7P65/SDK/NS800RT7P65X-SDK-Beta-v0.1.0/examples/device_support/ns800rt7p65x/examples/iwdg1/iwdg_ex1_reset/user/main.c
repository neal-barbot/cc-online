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
static void IWDG1_initConfig(void);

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
    printf("\r\nIWDG1 Ex1 Timeout for Reset!\r\n");

    printf("\r\n----------------------------------------------\r\n");
    printf("\r\nIWDG1 Init Config\r\n");
    /* IWDG1 Init Config */
    IWDG1_initConfig();

    printf("\r\n----------------------------------------------\r\n");
    printf("\r\nWait for IWDG1 Timeout......\r\n");
    printf("\r\n----------------------------------------------\r\n");

    /* Loop indefinitely */
    while (1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(1000);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(1000);
    }

}

/**
 * @brief   Initialize IWDG1 function
 */
static void IWDG1_initConfig(void)
{
    IWDG1_configModule(IWDG1, RESET_EN, LPSTOP, IWDG1_PRESCALE_DIV2048, HEAD_PERCENT25, END_PERCENT75,\
                       IWDG1_TIMEOUT_4096);
    IWDG1_enableModule(IWDG1);
}
