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

    /* Debug information printing */

    uint8_t swapflag_por = FLASH_isSwaped();
    printf("\n\n========================================\n");
    printf("After reset, SwapFlag = %d\n\n", swapflag_por);
    if (swapflag_por)
    {
        printf("Bank1 and Bank2 is [swaped].\n\n\n");
    }
    else
    {
        printf("Bank1 and Bank2 is [not swaped].\n\n\n");
    }

    /* GPIO23 as Key Input */
    GPIO_setAnalogMode(GPIO_23, GPIO_ANALOG_DISABLED);
    GPIO_setDirectionMode(GPIO_23, GPIO_DIR_MODE_IN);

    /* Loop indefinitely */
    while (1)
    {
        if (GPIO_readPin(GPIO_23) == 0)    /* user press key at GPIO_23 */
        {
            uint8_t tag = FLASH_getSwapTag();
            uint8_t SwapEn = (tag==0x5A ? 0 : 1);
            uint8_t OpFlag = FLASH_writeSwapTag(SwapEn);
            if (OpFlag != 0)
            {
                printf("Modify bank swap tag success.\n");
            }
            else
            {
                printf("Modify bank swap tag fail.\n");
            }

            tag = FLASH_getSwapTag();
            printf("Current bank swap tag = 0x%02X.\n", tag);
            if (tag)
            {
                printf("Bank1 and Bank2 will [swap] after reset.\n\n\n");
            }
            else
            {
                printf("Bank1 and Bank2 will [not swap] after reset.\n\n\n");
            }

             /* user release key at GPIO_23 */
            while(GPIO_readPin(GPIO_23) == 0);
        }
    }
}
