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
#define DELAY_1S           (1000UL)
#define CORR_A_LEN         (5U)
#define CORR_B_LEN         (5U)
#define CORR_RESULT_LEN    (CORR_A_LEN + CORR_B_LEN - 1)

#define FLOAT_2_Q31(x)     ((int32_t)((x)*2147483648.0f))
#define FLOAT_2_Q15(x)     (int16_t) __SSAT(((int32_t)((x)*32768.0f)), 16)
#define ARRAY_SIZE(x)      (sizeof(x) / sizeof((x)[0]))

/*******************************************************************************
 * Variables
 ******************************************************************************/
static const float corrInputA[] = {0.01f, 0.02f, 0.03f, 0.04f, 0.05f};
static const float corrInputB[] = {0.02f, 0.04f, 0.06f, 0.08f, 0.10f};
static const float corrRef[] = {
    0.0010, 0.0028, 0.0052, 0.0080, 0.0110, 0.0080, 0.0052, 0.0028, 0.0010,
};


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void Ex_emath_correlate_q15(void);
static void Ex_emath_correlate_q31(void);
static void Ex_emath_correlate_f32(void);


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
    printf("eMath Correlation example!\n");

    Ex_emath_correlate_q15();
    Ex_emath_correlate_q31();
    Ex_emath_correlate_f32();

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
 * @brief   Calc correlation for q15
 */
static void Ex_emath_correlate_q15(void)
{
    int16_t inputA[CORR_A_LEN];
    int16_t inputB[CORR_B_LEN];
    int16_t ref[CORR_RESULT_LEN];
    int16_t result[CORR_RESULT_LEN] = {0};
    uint32_t i;
    uint32_t statusflag = 0;

    for (i = 0; i < CORR_A_LEN; i++)
    {
        inputA[i] = FLOAT_2_Q15(corrInputA[i]);
    }

    for (i = 0; i < CORR_B_LEN; i++)
    {
        inputB[i] = FLOAT_2_Q15(corrInputB[i]);
    }

    for (i = 0; i < CORR_RESULT_LEN; i++)
    {
        ref[i] = FLOAT_2_Q15(corrRef[i]);
    }

    EMATH_setFormat(EMATH_CP_FIR, EMATH_16Bit, 0, -15);
    EMATH_configFir((void *)EDMA_getAbsAddrForMultiCore((uint32_t)inputA), CORR_A_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)inputB), CORR_B_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)result), EMATH_FIR_CORRELATION);
    EMATH_waitDone();

    for (uint32_t i = 0; i < ARRAY_SIZE(ref); i++)
    {
        if(((ref[i] - result[i]) > 1) || ((ref[i] - result[i]) < -1))
        {
            printf("emath_correlate_q15 test wrong!\r\n");
            statusflag = 1;
            break;
        }
    }

    if(statusflag == 0)
    {
        printf("emath_correlate_q15 test ok!\r\n");
    }
}

/**
 * @brief   Calc correlation for q31
 */
static void Ex_emath_correlate_q31(void)
{
    int32_t inputA[CORR_A_LEN];
    int32_t inputB[CORR_B_LEN];
    int32_t ref[CORR_RESULT_LEN];
    int32_t result[CORR_RESULT_LEN] = {0};
    uint32_t i;
    uint32_t statusflag = 0;

    for (i = 0; i < CORR_A_LEN; i++)
    {
        inputA[i] = FLOAT_2_Q31(corrInputA[i]);
    }

    for (i = 0; i < CORR_B_LEN; i++)
    {
        inputB[i] = FLOAT_2_Q31(corrInputB[i]);
    }

    for (i = 0; i < CORR_RESULT_LEN; i++)
    {
        ref[i] = FLOAT_2_Q31(corrRef[i]);
    }

    EMATH_setFormat(EMATH_CP_FIR, EMATH_32Bit, 0, -31);
    EMATH_configFir((void *)EDMA_getAbsAddrForMultiCore((uint32_t)inputA), CORR_A_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)inputB), CORR_B_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)result), EMATH_FIR_CORRELATION);
    EMATH_waitDone();

    for (uint32_t i = 0; i < ARRAY_SIZE(ref); i++)
    {
       if(((ref[i] - result[i]) > 2) || ((ref[i] - result[i]) < -2))
       {
            printf("emath_correlate_q31 test wrong!\r\n");
            statusflag = 1;
            break;
       }
    }

    if(statusflag == 0)
    {
        printf("emath_correlate_q31 test ok!\r\n");
    }
}

/**
 * @brief   Calc correlation for float
 */
static void Ex_emath_correlate_f32(void)
{
    float32_t inputA[CORR_A_LEN];
    float32_t inputB[CORR_B_LEN];
    float32_t ref[CORR_RESULT_LEN];
    float32_t result[CORR_RESULT_LEN] = {0};
    uint32_t i;
    uint32_t statusflag = 0;

    for (i = 0; i < CORR_A_LEN; i++)
    {
        inputA[i] = corrInputA[i] * 100.0f;
    }

    for (i = 0; i < CORR_B_LEN; i++)
    {
        inputB[i] = corrInputB[i] * 100.0f;
    }

    for (i = 0; i < CORR_RESULT_LEN; i++)
    {
        ref[i] = corrRef[i] * 10000.0f;
    }

    EMATH_setFormat(EMATH_CP_FIR, EMATH_Float, 0, 0);
    EMATH_configFir((void *)EDMA_getAbsAddrForMultiCore((uint32_t)inputA), CORR_A_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)inputB), CORR_B_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)result), EMATH_FIR_CORRELATION);
    EMATH_waitDone();

    for (uint32_t i = 0; i < ARRAY_SIZE(ref); i++)
    {
        if((((double)(ref[i] - result[i])) > 0.00001) || (((double)(ref[i] - result[i])) < -0.00001))
        {
            printf("emath_correlate_f32 test wrong!\r\n");
            statusflag = 1;
            break;
        }
    }

    if(statusflag == 0)
    {
        printf("emath_correlate_f32 test ok!\r\n");
    }
}
