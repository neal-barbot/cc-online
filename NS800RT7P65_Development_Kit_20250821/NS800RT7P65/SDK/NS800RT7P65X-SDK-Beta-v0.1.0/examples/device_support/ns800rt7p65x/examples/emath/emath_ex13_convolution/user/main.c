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
#define CONV_A_LEN         (5U)
#define CONV_B_LEN         (5U)
#define CONV_RESULT_LEN    (CONV_A_LEN + CONV_B_LEN - 1U)

#define FLOAT_2_Q31(x)     ((int32_t)((x)*2147483648.0f))
#define FLOAT_2_Q15(x)     (int16_t) __SSAT(((int32_t)((x)*32768.0f)), 16)
#define ARRAY_SIZE(x)      (sizeof(x) / sizeof((x)[0]))

/*******************************************************************************
 * Variables
 ******************************************************************************/
static const float convInputA[] = {0.01f, 0.02f, 0.03f, 0.04f, 0.05f};
static const float convInputB[] = {0.02f, 0.04f, 0.06f, 0.08f, 0.10f};
static const float convRef[] = {
    0.0002, 0.0008, 0.0020, 0.0040, 0.0070, 0.0088, 0.0092, 0.0080, 0.0050,
};


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void Ex_emath_conv_q15(void);
static void Ex_emath_conv_q31(void);
static void Ex_emath_conv_f32(void);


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
    printf("eMath Convolution example!\n");

    Ex_emath_conv_q15();
    Ex_emath_conv_q31();
    Ex_emath_conv_f32();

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
 * @brief   Calc conv for q15
 */
static void Ex_emath_conv_q15(void)
{
    int16_t inputA[CONV_A_LEN];
    int16_t inputB[CONV_B_LEN];
    int16_t ref[CONV_RESULT_LEN];
    int16_t result[CONV_RESULT_LEN] = {0};
    uint32_t i;
    uint32_t  statusflag = 0;

    for (i = 0; i < CONV_A_LEN; i++)
    {
        inputA[i] = FLOAT_2_Q15(convInputA[i]);
    }

    for (i = 0; i < CONV_B_LEN; i++)
    {
        inputB[i] = FLOAT_2_Q15(convInputB[i]);
    }

    for (i = 0; i < CONV_RESULT_LEN; i++)
    {
        ref[i] = FLOAT_2_Q15(convRef[i]);
    }

    EMATH_setFormat(EMATH_CP_FIR, EMATH_16Bit, 0, -15);
    EMATH_configFir((void *)EDMA_getAbsAddrForMultiCore((uint32_t)inputA), CONV_A_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)inputB), CONV_B_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)result), EMATH_FIR_CONVOLUTION);
    EMATH_waitDone();

    for (i = 0; i < ARRAY_SIZE(result); i++)
    {
        if(((ref[i] - result[i]) > 1) || ((ref[i] - result[i]) < -1) )
        {
            printf("emath_conv_q15 test wrong!\r\n");
            statusflag = 1;
            break;
        }
    }

    if(statusflag == 0)
    {
        printf("emath_conv_q15 test ok!\r\n");
    }
}

/**
 * @brief   Calc conv for q31
 */
static void Ex_emath_conv_q31(void)
{
    int32_t inputA[CONV_A_LEN];
    int32_t inputB[CONV_B_LEN];
    int32_t ref[CONV_RESULT_LEN];
    int32_t result[CONV_RESULT_LEN] = {0};
    uint32_t i;
    uint32_t  statusflag = 0;

    for (i = 0; i < CONV_A_LEN; i++)
    {
        inputA[i] = FLOAT_2_Q31(convInputA[i]);
    }

    for (i = 0; i < CONV_B_LEN; i++)
    {
        inputB[i] = FLOAT_2_Q31(convInputB[i]);
    }

    for (i = 0; i < CONV_RESULT_LEN; i++)
    {
        ref[i] = FLOAT_2_Q31(convRef[i]);
    }

    EMATH_setFormat(EMATH_CP_FIR, EMATH_32Bit, 0, -31);
    EMATH_configFir((void *)EDMA_getAbsAddrForMultiCore((uint32_t)inputA), CONV_A_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)inputB), CONV_B_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)result), EMATH_FIR_CONVOLUTION);
    EMATH_waitDone();

    for (uint32_t i = 0; i < ARRAY_SIZE(ref); i++)
    {
        if(((ref[i] - result[i]) > 10) || ((ref[i] - result[i]) < -10) )
        {
            printf("emath_conv_q31 test wrong!\r\n");
            statusflag = 1;
            break;
        }
    }

    if(statusflag == 0)
    {
        printf("emath_conv_q31 test ok!\r\n");
    }
}

/**
 * @brief   Calc conv for float
 */
static void Ex_emath_conv_f32(void)
{
    float32_t inputA[CONV_A_LEN];
    float32_t inputB[CONV_B_LEN];
    float32_t ref[CONV_RESULT_LEN];
    float32_t result[CONV_RESULT_LEN] = {0};
    uint32_t i;
    uint32_t  statusflag = 0;

    for (i = 0; i < CONV_A_LEN; i++)
    {
        inputA[i] = convInputA[i] * 100.0f;
    }

    for (i = 0; i < CONV_B_LEN; i++)
    {
        inputB[i] = convInputB[i] * 100.0f;
    }

    for (i = 0; i < CONV_RESULT_LEN; i++)
    {
        ref[i] = convRef[i] * 10000.0f;
    }

    EMATH_setFormat(EMATH_CP_FIR, EMATH_Float, 0, 0);
    EMATH_configFir((void *)EDMA_getAbsAddrForMultiCore((uint32_t)inputA), CONV_A_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)inputB), CONV_B_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)result), EMATH_FIR_CONVOLUTION);
    EMATH_waitDone();

    for (uint32_t i = 0; i < ARRAY_SIZE(ref); i++)
    {
        if((((double)(ref[i] - result[i])) > 0.00001) || (((double)(ref[i] - result[i])) < -0.00001))
        {
            printf("emath_conv_f32 test wrong!\r\n");
            statusflag = 1;
            break;
        }
    }

    if(statusflag == 0)
    {
        printf("emath_conv_f32 test ok!\r\n");
    }
}
