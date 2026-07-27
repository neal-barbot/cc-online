/**
 * @file       main.c
 * @author     xuzhongxing
 * @version    v1.0.0
 * @date       2025/05/21
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|xuzhongxing|2025/05/21|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define M_PI               (3.141592653f)

/** @defgroup DWT cycle count
  * @{
  * @brief  Macro definitions are used with get DWT cycle count.
  */

/** @defgroup Enable DWT counter
  * @{
  * @brief  Macro definitions are used with Enable DWT counter.
  */
#define ENABLE_DWT_CYCCNT()  do { DCB->DEMCR |= DCB_DEMCR_TRCENA_Msk; DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk; } while (0)

/**
  * @}
  */

/** @defgroup Reset DWT counter
  * @{
  * @brief  Macro definitions are used with Reset DWT counter.
  */
#define RESET_DWT_CYCCNT()   do { DWT->CYCCNT = 0; } while (0)

/**
  * @}
  */

/** @defgroup Get DWT cycle count
  * @{
  * @brief  Macro definitions are used with get DWT cycle count.
  * @param  count            variable to store DWT cycle count
  * @param  code_to_run      code block whose DWT cycle count needs to be measured
  */
#define DWT_CYCLE_COUNT(count, code_to_run)      \
    do {                                         \
        __disable_irq();                         \
        ENABLE_DWT_CYCCNT();                     \
        RESET_DWT_CYCCNT();                      \
        code_to_run;                             \
        count = DWT->CYCCNT;                     \
        __enable_irq();                          \
    } while (0)

/**
  * @}
  */

/**
  * @}
  */

/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void CalcAtanF32(void);
static void CalcAtanQ15(void);
static void CalcAtanQ27(void);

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
    printf("MMATH atan example!\n");

    CalcAtanF32();
    CalcAtanQ15();
    CalcAtanQ27();

    /* Loop indefinitely */
    while(1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(100);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(100);
    }
}

/**
 * @brief   Calc atan Float
 */
static void CalcAtanF32(void)
{
    uint32_t cycle;
    float32_t sine, cosine, radout;
    int16_t degree = 0;
    float32_t rad;

    while(degree <= 360)
    {
        rad = degree * 2 * M_PI / 360.0;
        MMATH_sincosF32(rad, &sine, &cosine);

        DWT_CYCLE_COUNT(cycle, radout = MMATH_atanF32(sine, cosine));
        printf("%d, %f, Calc float atan used %d cycles\r\n", degree, radout, cycle);

        degree++;
    }
}

/**
 * @brief   Calc atan Fixed Q15
 */
static void CalcAtanQ15(void)
{
    uint32_t cycle;
    float32_t sine, cosine;
    int16_t degree = 0;
    float32_t rad;
    int16_t x, y, radout;

    while(degree <= 360)
    {
        rad = degree * 2 * M_PI / 360.0;
        MMATH_sincosF32(rad, &sine, &cosine);
        x = (int16_t)(cosine * 0x7FFF);
        y = (int16_t)(sine * 0x7FFF);

        DWT_CYCLE_COUNT(cycle, radout = MMATH_atanQ15(y, x));

        printf("%d, %d, Calc atan Q15 used %d cycles\r\n", degree, radout, cycle);

        degree++;
    }
}

/**
 * @brief   Calc atan Fixed Q27
 */
static void CalcAtanQ27(void)
{
    uint32_t cycle;
    float32_t sine, cosine;
    int16_t degree = 0;
    float32_t rad;
    int32_t x, y, radout;

    while(degree <= 360)
    {
        rad = degree * 2 * M_PI / 360.0;
        MMATH_sincosF32(rad, &sine, &cosine);
        x = 0x7FFFFFF;
        y = 0x7FFFFFF;
        x = (int32_t)(cosine * x);
        y = (int32_t)(sine * y);

        DWT_CYCLE_COUNT(cycle, radout = MMATH_atanQ27(y, x));
        printf("%d, %d, Calc atan Q27 used %d cycles\r\n", degree, radout, cycle);

        degree++;
    }
}
