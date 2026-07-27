/**
 * @file       main.c
 * @author     xuzhongxing
 * @version    v1.0.0
 * @date       2025/05/28
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|xuzhongxing|2025/05/28|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define CALC_SQRT_F32
#define CALC_SQRT_FIXED
#define CALC_INV_SQRT_F32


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
#ifdef CALC_SQRT_F32
static void CalcSqrtF32(void);
#endif

#ifdef CALC_SQRT_FIXED
static void CalcSqrtFixed(void);
#endif

#ifdef CALC_INV_SQRT_F32
static void CalcInvSqrtF32(void);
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
    printf("MMATH Sqrt example!\n");

#ifdef CALC_SQRT_F32
    CalcSqrtF32();
#endif

#ifdef CALC_SQRT_FIXED
    CalcSqrtFixed();
#endif

#ifdef CALC_INV_SQRT_F32
    CalcInvSqrtF32();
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

#ifdef CALC_SQRT_F32
/**
 * @brief   Calc Sqrt Float
 */
static void CalcSqrtF32(void)
{
    float32_t output;
    uint16_t x = 0;
    uint32_t cycle;

    while(x < 10000u)
    {
        DWT_CYCLE_COUNT(cycle, output = MMATH_sqrtF32((float32_t)x));
        printf("%d, %f, Calc float Sqrt used %d cycles\r\n", x, output, cycle);
        x++;
    }
}
#endif

#ifdef CALC_SQRT_FIXED
/**
 * @brief   Calc Sqrt Fixed
 */
static void CalcSqrtFixed(void)
{
    uint32_t x = 0u;
    uint32_t output, cycle;

    while(x < 10000u)
    {
        DWT_CYCLE_COUNT(cycle, output = MMATH_sqrtFixed(x));
        printf("%d, %d, Calc Fixed Sqrt used %d cycles\r\n", x, output, cycle);

        x = x+1;
    }
}
#endif

#ifdef CALC_INV_SQRT_F32
static void CalcInvSqrtF32(void)
{
    float32_t output;
    uint16_t x = 0;
    uint32_t cycle;

    while(x < 10000u)
    {
        DWT_CYCLE_COUNT(cycle, output = MMATH_invSqrtF32((float32_t)x));
        printf("%d, %f, Calc float Inv Sqrt used %d cycles\r\n", x, output, cycle);
        x++;
    }
}
#endif
