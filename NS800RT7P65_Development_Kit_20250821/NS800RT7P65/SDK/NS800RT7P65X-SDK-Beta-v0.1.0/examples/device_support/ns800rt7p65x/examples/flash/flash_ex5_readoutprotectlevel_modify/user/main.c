/**
 * @file       main.c
 * @author     Xiacj
 * @version    v1.0.1
 * @date       2025/05/23
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Xiacj|2025/05/23|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "stdlib.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)

/*******************************************************************************
 * Variables
 ******************************************************************************/



/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/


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

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();

    /* Maintain OptionBytes */
    FLASH_maintainOptionBytes();

    /* ReadoutProtectLevel information printing */
    uint8_t RDP_POR = FLASH_getReadoutProtectLevel();
    printf("\n\n========================================\n");
    printf("After reset, ReadoutProtectLevel = %d\n\n", RDP_POR);

    /* GPIO23 as Key Input */
    GPIO_setAnalogMode(GPIO_23, GPIO_ANALOG_DISABLED);
    GPIO_setDirectionMode(GPIO_23, GPIO_DIR_MODE_IN);

    /* Loop indefinitely */
    while (1)
    {
        if (GPIO_readPin(GPIO_23) == 0)    /* user press key at GPIO_23 */
        {
            uint8_t RDP_OPT = FLASH_getReadoutProtectLevel();
            RDP_OPT = !RDP_OPT;

            if ((RDP_POR == 1) && (RDP_OPT == 0))
            {
                printf("I will modify ReadoutProtectLevel to 0.\n");
                printf("This action will kill myself.\n");
                printf("Bye-bye.\n");
                FLASH_configReadoutProtectLevel(0UL);
                /* Flash will be erased, cpu will stop */
            }
            else
            {
                uint8_t OpFlag = FLASH_configReadoutProtectLevel(RDP_OPT);
                if (OpFlag != 0)
                {
                    printf("Modify optionbytes success.\n");
                }
                else
                {
                    printf("Modify optionbytes fail.\n");
                }
                RDP_OPT = FLASH_getReadoutProtectLevel();
                printf("Current ReadoutProtectLevel = %d\n", RDP_OPT);
                printf("ReadoutProtectLevel will takes effect after reset.\n\n\n");
            }

            /* user release key at GPIO_23 */
            while(GPIO_readPin(GPIO_23) == 0);
        }
    }
}

