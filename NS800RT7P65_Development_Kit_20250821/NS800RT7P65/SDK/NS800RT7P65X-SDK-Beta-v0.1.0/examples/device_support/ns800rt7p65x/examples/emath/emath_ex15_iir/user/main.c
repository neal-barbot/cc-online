/**
 * @file       main.c
 * @author     yangjun, Alex-J, XuZhongxing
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
 * v1.0.0|Alex-J|2025/03/03|Modify this file.
 * v1.0.1|XuZhongxing|2025/05/27|Modify this file.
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

/* The structure of a single second-order IIR filter (Biquad) */
typedef struct {
    float b0, b1, b2; /* forward coefficient */
    float a1, a2;     // feedback factor
    float w1, w2;     // state variable (delay unit)
} Biquad;

// Cascade IIR filter structure
typedef struct {
    Biquad *biquads; // Biquad array
    int num_biquads; // Biquad num
} CascadedIIRFilter;

/*******************************************************************************
 * Variables
 ******************************************************************************/


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void EMATH_IirTest(void);
static void EMATH_IirCascade(void);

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
    printf("eMath iir example!\n");

    EMATH_IirTest();
    EMATH_IirCascade();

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
 * @brief   Calc iir
 */
static void EMATH_IirTest(void)
{
    uint8_t status = 0u;
    EMATH_BiquadState state = {
        .compreg = 0,
        .param =
        {
            .vn1 = 0.0f,
            .vn = 0.0f,
            .a1 = 0.2514f,
            .a2 = 0.5028f,
            .b0 = 0.2514f,
            .b1 = -0.1712f,
            .b2 = 0.1768f,
        }
    };

    float32_t data[16] = {1024.0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    float32_t result[16] = {0};
    float32_t ref[16] = {257.43359, -240.027618, 111.948532, 92.542015, -79.552780, -26.530556,
                        46.668919, 1.606997, -23.869129, 5.192701, 10.695952, -5.299852,
                        -4.045542, 3.681815, 1.108490, -2.129891};

    EMATH_restoreBiquadState(0, &state);
    EMATH_df2BiquadIirF32(0, data, result, 16);

    for(int8_t i=0; i<16; i++)
    {
        printf("%f, %f, %f\r\n", data[i], result[i], ref[i]);

        if(((result[i] - ref[i]) > 0.001) || ((result[i] - ref[i]) < -0.001))
        {
            status = 1u;
            printf("eMath IIR test fail!\r\n");
            break;
        }
    }

    if(status == 0u)
    {
        printf("eMath IIR test Ok!\r\n");
    }
}

/* Initialize a single Biquad */
static void Biquad_Init(Biquad *biquad, float b0, float b1, float b2, float a1, float a2)
{
    biquad->b0 = b0;
    biquad->b1 = b1;
    biquad->b2 = b2;
    biquad->a1 = a1;
    biquad->a2 = a2;
    biquad->w1 = 0.0f;
    biquad->w2 = 0.0f;
}

/* Process an input sample (single Biquad) */
static float Biquad_ProcessSample(Biquad *biquad, float input)
{
    float w0 = input - biquad->a1 * biquad->w1 - biquad->a2 * biquad->w2;

    float output = biquad->b0 * w0 + biquad->b1 * biquad->w1 + biquad->b2 * biquad->w2;

    biquad->w2 = biquad->w1;
    biquad->w1 = w0;

    return output;
}

/* Initializing the cascade IIR filter */
static void CascadedIIRFilter_Init(CascadedIIRFilter *filter, Biquad *biquads, int num_biquads)
{
    filter->biquads = biquads;
    filter->num_biquads = num_biquads;
}

/* Process an input sample (cascaded IIR filter) */
static float CascadedIIRFilter_ProcessSample(CascadedIIRFilter *filter, float input)
{
    float output = input;
    for (int i = 0; i < filter->num_biquads; i++) {
        output = Biquad_ProcessSample(&filter->biquads[i], output);
    }
    return output;
}

/* Process an input array (cascaded IIR filter) */
static void CascadedIIRFilter_ProcessBuffer(CascadedIIRFilter *filter, float *input, float *output, int length) {
    for (int i = 0; i < length; i++) {
        output[i] = CascadedIIRFilter_ProcessSample(filter, input[i]);
    }
}

static void EMATH_IirCascade(void)
{
    uint32_t cycle, cycle1;
    EMATH_BiquadState state = {
        .compreg = 0,
        .param =
        {
            .vn1 = 0.0f,
            .vn = 0.0f,
            .a1 = -1.14298f,
            .a2 = 0.412802f,
            .b0 = 0.0674553f,
            .b1 = 0.134911f,
            .b2 = 0.0674553f,
        }
    };

    EMATH_BiquadState state1 = {
        .compreg = 0,
        .param =
        {
            .vn1 = 0.0f,
            .vn = 0.0f,
            .a1 = -1.15843f,
            .a2 = 0.41124f,
            .b0 = 0.245237f,
            .b1 = -0.490473f,
            .b2 = 0.245237f,
        }
    };

    // Biquad 1: Low-pass Filter(Assume a sampling rate of 1000 Hz and a cut-off frequency of 100 Hz)
    Biquad biquad1;
    Biquad_Init(&biquad1, 0.0674553f, 0.134911f, 0.0674553f, -1.14298f, 0.412802f);

    // Biquad 2: High-pass filter (assuming sample rate of 1000 Hz, cut-off frequency of 200 Hz)
    Biquad biquad2;
    Biquad_Init(&biquad2, 0.245237f, -0.490473f, 0.245237f, -1.15843f, 0.41124f);

    Biquad biquads[] = {biquad1, biquad2};
    CascadedIIRFilter filter;
    CascadedIIRFilter_Init(&filter, biquads, 2);

    float input[10] = {1.0f, 0.5f, -0.5f, -1.0f, 0.0f, 0.7f, -0.7f, 0.3f, -0.3f, 0.1f};
    float output[10], result[10], result1[10];

    __disable_irq();
    ENABLE_DWT_CYCCNT();
    RESET_DWT_CYCCNT();

    CascadedIIRFilter_ProcessBuffer(&filter, input, output, 10);

    cycle = DWT->CYCCNT;
    __enable_irq();


    EMATH_restoreBiquadState(0, &state);
    EMATH_restoreBiquadState(1, &state1);

    __disable_irq();
    ENABLE_DWT_CYCCNT();
    RESET_DWT_CYCCNT();

    EMATH_df2BiquadIirF32(0, input, result, 10);
    EMATH_df2BiquadIirF32(1, result, result1, 10);

    cycle1 = DWT->CYCCNT;
    __enable_irq();

    for (int i = 0; i < 10; i++) {
        printf("%f, %f, %f\n", input[i], output[i], result1[i]);
    }
    printf("C function used %d cycles. eMath used %d cycles.\r\n", cycle, cycle1);
}
