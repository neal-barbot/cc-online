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
#define M_PI           (3.141592653f)

/*******************************************************************************
 * Variables
 ******************************************************************************/
float32_t sine;
int16_t degree = 0;
float32_t rad;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void DAC_init (DAC_TypeDef *dac);
 static void DAC_VrefhiConfig (void);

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
    printf("Dac example 2 triangle wave start!\n");

    while (1)
    {
        rad = degree * 2 * M_PI / 360.0f;
        sine = 2047 * (EMATH_sinF32(rad) + 1);
        DAC_setShadowValue(DAC1, (uint16_t)sine);
        Delay_us(10);
        degree++;
        if(degree>=360)
        {
            degree=0;
        }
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
    DAC_setDacVrefMode(dac, DAC_REFSEL_VREFHI);
    DAC_VrefhiConfig();
    /* set DAC value is zero */
    DAC_setShadowValue(dac, 0x0);
    /* Enable DAC and close output function */
    DAC_enableModule(dac);
 }

 static void DAC_VrefhiConfig (void)
 {
    /* 0:Internal reference voltage    1:External reference voltage */
    ANASS->ANAREFCTL.BIT.ANAREFSEL = 0;
    /* 0:  1.65V    1:  2.5V */
    ANASS->ANAREFCTL.BIT.ANAREF2P5SEL = 0;
 }
