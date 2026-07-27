/**
 * @file       main.c
 * @author     miaozc
 * @version    v1.0.0
 * @date       2025/06/07
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|miaozc|2025/06/07|create this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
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
static void TRNG_init(void);

/*******************************************************************************
 * Functions
 ******************************************************************************/

uint32_t EntropyValue[16];

/**
 * @brief   Main function
 * @return  int  Force return 0
 */

int main(void)
{
    uint16_t i;

    /* Initialize device clock and peripherals */
    Device_init();

    /* Disable peripheral register locks */
    Device_unlockPeriphReg();

    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    /* Initialize TRNG */
    TRNG_init();

    /* Debug information printing */
    printf("Trng example 1 generate random numbers!\n");

    /* Waite for TRNG entropy valid */
    while(!TRNG_isEntropyValid(TRNG))
    {
        if(TRNG_getErrorStatus(TRNG))
        {
            TRNG_clearErrorStatus(TRNG);
        }
    }

    for(i = 0; i < 16; i++)
    {
        EntropyValue[i] = TRNG_getEntropyValue(TRNG, (TRNG_EntropyIndex)i);
    }

    for(i = 0; i < 16; i++)
    {
        printf("TRNG entropy %d value:0x%8X. \n", i, EntropyValue[i]);
    }

    /* Loop indefinitely */
    while (1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        GPIO_setPin(BOARD_LED2_PIN);
        Delay_ms(100);
        GPIO_setPin(BOARD_LED1_PIN);
        GPIO_clearPin(BOARD_LED2_PIN);
        Delay_ms(100);
    }
}

/**
  * @brief   Initialize TRNG function
  */
static void TRNG_init (void)
{
    /* Enter programming mode */
    TRNG_setWorkMode(TRNG, TRNG_PROG_MODE);

    /* Reset to default */
    TRNG_restDefault(TRNG);

    /* Set TRNG oscillator divide */
    TRNG_setRingOscDivide(TRNG, TRNG_RING_OSC_DIV1);

    /* Set TRNG poker maximum limit. */
    TRNG_setPokerMax(TRNG, 0x0645);

    /* Set TRNG Entropy delay. */
    TRNG_setEntropyDelay(TRNG, 0x900);

    /* Set TRNG sample size. */
    TRNG_setSampleSize(TRNG, 0x080);

    /* Set TRNG sparse bit limit. */
    TRNG_setSparseBitLimit(TRNG, 0x3FF);

    /* Set TRNG monobit range. */
    TRNG_setMonobitRange(TRNG, 0xFFFF);

    /* Set TRNG monobit maximum limit. */
    TRNG_setMonobitMax(TRNG, 0xFFFF);

    /* Set TRNG run length 1 range. */
    TRNG_setRunLength1Range(TRNG, 0x7FFF);

    /* Set TRNG run length 1 maximum limit. */
    TRNG_setRunLength1Max(TRNG, 0x7FFF);

    /* Set TRNG run length 2 range. */
    TRNG_setRunLength2Range(TRNG, 0x3FFF);

    /* Set TRNG run length 2 maximum limit. */
    TRNG_setRunLength2Max(TRNG, 0x3FFF);

    /* Set TRNG run length 3 range. */
    TRNG_setRunLength3Range(TRNG, 0x1FFF);

    /* Set TRNG run length 3 maximum limit. */
    TRNG_setRunLength3Max(TRNG, 0x1FFF);

    /* Set TRNG run length 4 range. */
    TRNG_setRunLength4Range(TRNG, 0xFFF);

    /* Set TRNG run length 4 maximum limit. */
    TRNG_setRunLength4Max(TRNG, 0xFFF);

    /* Set TRNG run length 5 range. */
    TRNG_setRunLength5Range(TRNG, 0x7FF);

    /* Set TRNG run length 5 maximum limit. */
    TRNG_setRunLength5Max(TRNG, 0x7FF);

    /* Set TRNG run length 6+ range. */
    TRNG_setRunLength6PlusRange(TRNG, 0x7FF);

    /* Set TRNG run length 6+ maximum limit. */
    TRNG_setRunLength6PlusMax(TRNG, 0x7FF);

    /* Exist progamming mode */
    TRNG_setWorkMode(TRNG, TRNG_RUN_MODE);

    /* Enable Access mode */
    TRNG_enableAccessMode(TRNG);
}



