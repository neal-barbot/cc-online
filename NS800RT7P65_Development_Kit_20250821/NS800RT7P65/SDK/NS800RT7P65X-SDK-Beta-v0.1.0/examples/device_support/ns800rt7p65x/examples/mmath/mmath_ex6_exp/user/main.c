/**
 * @file       main.c
 * @author     xuzhongxing
 * @version    v1.0.0
 * @date       2025/05/29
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
static void CalcNatureExp(void);
static void CalcInvNatureExp(void);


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
    printf("MMATH exp example!\n");

    CalcNatureExp();
    CalcInvNatureExp();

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
 * @brief   Calc the nature exponential
 */
static void CalcNatureExp(void)
{
    float32_t output;
    uint32_t cycle;
    float32_t x = 0.0;

    while(x < 20.0)
    {
        DWT_CYCLE_COUNT(cycle, output = MMATH_etoxF32((float32_t)x));

        printf("%f, %f, MMATH_etoxF32 calc used %d cycles.\r\n", x, output, cycle);
        x = x + 0.01;
    }
}

/**
 * @brief   Calc the inv nature exponential
 */
static void CalcInvNatureExp(void)
{
    float32_t output;
    uint32_t cycle;
    float32_t x = 0.0;

    while(x < 20.0)
    {
        DWT_CYCLE_COUNT(cycle, output = MMATH_etonxF32((float32_t)x));

        printf("%f, %f, MMATH_etonxF32 calc used %d cycles.\r\n", x, output, cycle);
        x = x + 0.01;
    }
}
