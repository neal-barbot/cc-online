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
 * v1.0.0|xuzhongxing|2025/05/29|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define M_PI               (3.141592653f)

#define CALC_SEPARATE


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
#ifdef CALC_SEPARATE
static void CalcSinCosSeparately(void);
#else
static void CalcSinCosSimultaneously(void);
#endif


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
    printf("MMATH sin&cos example!\n");


#ifdef CALC_SEPARATE
    CalcSinCosSeparately();
#else
    CalcSinCosSimultaneously();
#endif

    /* Loop indefinitely */
    while(1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(100);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(100);
    }
}

#ifdef CALC_SEPARATE
/**
 * @brief   Calc Sin & Cos separately
 */
static void CalcSinCosSeparately(void)
{
    float32_t sine, cosine;
    int16_t degree = 0;
    uint32_t sineCnt, cosCnt;
    float32_t rad;

    while(degree < 360)
    {
        rad = degree * 2 * M_PI / 360.0f;

        DWT_CYCLE_COUNT(sineCnt, sine = MMATH_sinF32(rad));
        DWT_CYCLE_COUNT(cosCnt, cosine = MMATH_cosF32(rad));
        printf("%d, %f, %f, Calc sin & cos separately used %d, %d cycles\r\n", degree, sine, cosine, sineCnt, cosCnt);

        degree++;
    }
}
#else
/**
 * @brief   Calc Sin & Cos simultaneously
 */
static void CalcSinCosSimultaneously(void)
{
    float32_t sine, cosine;
    int16_t degree = 0;
    uint32_t cycle;
    float32_t rad;

    while(degree < 360)
    {
        rad = degree * 2 * M_PI / 360.0f;
        DWT_CYCLE_COUNT(cycle, MMATH_sincosF32(rad, &sine, &cosine));
        printf("%d, %f, %f, Calc sin & cos simultaneously used %d cycles\r\n", degree, sine, cosine, cycle);

        degree++;
    }
}
#endif
