/**
 * @file       main.c
 * @author     yangjun, Alex-J
 * @version    v1.0.1
 * @date       2025/05/27
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2024/09/29|create this file.
 * v1.0.0|Alex-J|2025/05/27|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "ecap_config.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DECREASE_FREQUENCY  0
#define INCREASE_FREQUENCY  1


/*******************************************************************************
 * Variables
 ******************************************************************************/
volatile uint16_t direction;
volatile uint32_t cap1Count;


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
    /*
     * Board Initialization
     * Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();
    /* eCAP Initialization */
    ECAP_init();
    /* Debug information printing */
    printf("eCAP example 1 APWM start!\n");

    /* Loop indefinitely */
    while(1)
    {
        /* Set the duty cycle to 50% */
        ECAP_setAPWMShadowCompare(myECAP0, (ECAP_getEventTimeStamp(myECAP0, ECAP_EVENT_1) >> 1U));
        cap1Count = ECAP_getEventTimeStamp(myECAP0, ECAP_EVENT_1);
        /* Vary frequency */
        if(cap1Count >= 20000000U)
        {
            direction = INCREASE_FREQUENCY;
            // printf("increase\n");
        }
        else if (cap1Count <= 10000000U)
        {
            direction = DECREASE_FREQUENCY;
            // printf("decrease\n");
        }
        if(direction == INCREASE_FREQUENCY)
        {
            ECAP_setAPWMShadowPeriod(myECAP0, (cap1Count - 500000U));
        }
        else
        {
            ECAP_setAPWMShadowPeriod(myECAP0, (cap1Count + 500000U));
        }
    }
}
