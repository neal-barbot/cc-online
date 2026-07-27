/**
 * @file       main.c
 * @author     yangjun, Alex-J
 * @version    v1.0.1
 * @date       2025/03/03
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2024/09/29|create this file.
 * v1.0.0|Alex-J|2025/03/03|Modify this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DAC_MAX_OUT    (4095)


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t outVal = 0;
uint32_t outDir = 0;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void DAC_init (DAC_TypeDef *dac);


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
    /* Initialize DAC1 */
    DAC_init(DAC1);

    /* Debug information printing */
    printf("Dac example 1 triangle wave start!\n");

    /* Loop indefinitely */
    while(1)
    {
        /* Delay 100us times */
        Delay_us(100);
        /* Set DAC value */
        if (outDir == 0) {
            if (++outVal >= DAC_MAX_OUT)
            {
                outDir = 1;
                /* LED4 on, LED5 off */
                GPIO_setPin(BOARD_LED1_PIN);
                GPIO_clearPin(BOARD_LED2_PIN);
            }
        }
        else
        {
            if (--outVal == 0)
            {
                outDir = 0;
                /* LED4 off, LED5 on */
                GPIO_clearPin(BOARD_LED1_PIN);
                GPIO_setPin(BOARD_LED2_PIN);
            }
        }
        DAC_setShadowValue(DAC1, outVal);
    }

}

/**
  * @brief   Initialize DAC function
  */
 static void DAC_init (DAC_TypeDef *dac)
 {
    /* Disable DAC and close output function */

    DAC_disableModule(dac);
    /* DACVALA load on next SYSCLK. Determines when the DACVALA register is updated with the value from DACVALS */
    DAC_setLoadMode(dac, DAC_LOAD_SYSCLK);
    /* DAC delayTime */
    DAC_setDetaDelayTime(dac, 0xFF);
    /* DAC SettlingTime */
    DAC_setSettlingTime(dac, 0xFF);
    /* DAC SettlingTime */
    DAC_setDacVrefMode(dac, DAC_REFSEL_VDAC);
    /* set DAC value is zero */
    DAC_setShadowValue(dac, 0x0);
    /* Enable DAC and close output function */
    DAC_enableModule(dac);
 }
