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
static void IWDG2_initConfig(void);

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
    printf("\r\nIWDG2 Ex1 Timeout for Reset!\r\n");

    printf("\r\n----------------------------------------------\r\n");
    printf("\r\nIWDG2 Init Config\r\n");
    /* Enable LIRC oscillator for IWDG2 */
    RCC_enableLircOscillator();
    /* IWDG2 Init Config */
    IWDG2_initConfig();

    printf("\r\n----------------------------------------------\r\n");
    printf("\r\nWait for IWDG2 Timeout\r\n");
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
 * @brief   Initialize IWDG2 function
 */
static void IWDG2_initConfig(void)
{
    uint8_t flag = 0xFF;

    flag = IWDG2_configModule(IWDG2, RESET_SEL, IWDG2_PRESCALE_DIV512, 256);
    while (IWDG2_getRVUStatus(IWDG2) != 0)
    {
        ;
    }
    if (flag == 1)
    {
        printf("IWDG2 config succeed!\r\n");
    }
    else
    {
        printf("IWDG2 config FAILED!!!\r\n");
    }

    IWDG2_disableInterrupt(IWDG2);
    IWDG2_enableModule(IWDG2);

    /* NOTE: User should feed the dog immediately, after enable the iwdg2.
       The purpose of this operation is to truly reload the value to IWDG2_RLR
     */
    IWDG2_refreshModule(IWDG2);
}
