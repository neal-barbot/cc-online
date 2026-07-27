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
#define FIR_INPUT_LEN      (16U)
#define FIR_TAP_LEN        (12U)

#define FLOAT_2_Q31(x)     ((int32_t)((x)*2147483648.0f))
#define FLOAT_2_Q15(x)     (int16_t) __SSAT(((int32_t)((x)*32768.0f)), 16)
#define ARRAY_SIZE(x)      (sizeof(x) / sizeof((x)[0]))

/*******************************************************************************
 * Variables
 ******************************************************************************/
static const float firInput[FIR_INPUT_LEN] = {
    0.16, 0.15, 0.14, 0.13, 0.12, 0.11, 0.10, 0.09, 0.08, 0.07, 0.06, 0.05, 0.04, 0.03, 0.02, 0.01,
};

static const float firTaps[FIR_TAP_LEN] = {
    0.05, 0.03, 0.07, 0.03, 0.06, 0.03, 0.09, 0.08, 0.06, 0.11, 0.09, 0.07,
};

static const float firRef[FIR_INPUT_LEN] = {
    0.0112, 0.0249, 0.0409, 0.0478, 0.0573, 0.0676, 0.0674, 0.0717,
    0.0706, 0.0756, 0.0735, 0.0743, 0.0666, 0.0589, 0.0512, 0.0435,
};

float32_t FirInputTable[512] = {
    0.000000, 0.544943, 0.462827, -0.039010, -0.194808, 0.300526, 0.885358, 0.878658, 0.386221, 0.159818, 0.596727, 1.210997,  1.280067, 0.806253, 0.513610, 0.884341,
    1.517054, 1.660856, 1.214544, 0.861226, 1.159227, 1.799043, 2.015164, 1.604718, 1.197390, 1.417423, 2.052860, 2.337555,  1.970671, 1.516968, 1.655208, 2.274848,
    2.623103, 2.306664, 1.815052, 1.869148, 2.461844, 2.867463, 2.607412, 2.087030, 2.056149, 2.611224, 3.066945, 2.868174,  2.328663, 2.213500, 2.720943, 3.218564,
    3.084820, 2.536147, 2.338912, 2.789557, 3.320084, 3.253902, 2.706175, 2.430554, 2.816243, 3.370057, 3.372710, 2.835993,  2.487072, 2.800808, 3.367835, 3.439312,
    2.923439, 2.507616, 2.743690, 3.313585, 3.452587, 2.966984, 2.491852, 2.645940, 3.208280, 3.412248, 2.965757, 2.439962,  2.509213, 3.053682, 3.318841, 2.919564,
    2.352650, 2.335732, 2.852313, 3.173743, 2.828891, 2.231125, 2.128255, 2.607415, 2.979141, 2.694904, 2.077092, 1.890031,  2.322894, 2.737998, 2.519435, 1.892724,
    1.624746, 2.003258, 2.454007, 2.304955, 1.680633, 1.336469, 1.653548, 2.131537, 2.054542, 1.443834, 1.029587, 1.279256,  1.775563, 1.771839, 1.185703, 0.708740,
    0.886236, 1.391591, 1.460998, 0.909929, 0.378751, 0.480616, 0.985571, 1.126622, 0.620465, 0.044549, 0.068699, 0.563804,  0.773695, 0.321466, -0.288896, -0.343135,
    0.132845, 0.407510, 0.017238, -0.616656, -0.748526, -0.300598, 0.033589, -0.287831, -0.933910, -1.141235, -0.729774, -0.342399,  -0.589326, -1.236020, -1.515240, -1.147988,
    -0.714727, -0.882876, -1.518593, -1.864829, -1.548713, -1.077695, -1.164208, -1.777549, -2.184686, -1.925686, -1.425719, -1.429217,  -2.009176, -2.469972, -2.273011, -1.753416,
    -1.674019, -2.210184, -2.716399, -2.585249, -2.055687, -1.895011, -2.377750, -2.920297, -2.857506, -2.327798, -2.088924, -2.509559,  -3.078662, -3.085507, -2.565455, -2.252867,
    -2.603831, -3.189206, -3.265669, -2.764873, -2.384374, -2.659348, -3.250387, -3.395150, -2.922831, -2.481442, -2.675465, -3.261430,  -3.471902, -3.036734, -2.542557, -2.652120,
    -3.222337, -3.494696, -3.104646, -2.566720, -2.589829, -3.133883, -3.463150, -3.125331, -2.553466, -2.489675, -2.997602, -3.377728,  -3.098272, -2.502868, -2.353293, -2.815757,
    -3.239738, -3.023682, -2.415542, -2.182837, -2.591308, -3.051310, -2.902507, -2.292639, -1.980949, -2.327857, -2.815363, -2.736410,  -2.135830, -1.750720, -2.029593, -2.535560,
    -2.527757, -1.947287, -1.495639, -1.701227, -2.216252, -2.279576, -1.729650, -1.219540, -1.347912, -1.862407, -1.995517, -1.485993,  -0.926548, -0.975164, -1.479534, -1.679799,
    -1.219780, -0.621015, -0.588778, -1.073599, -1.337148, -0.934821, -0.307453, -0.194733, -0.650928, -0.972723, -0.635212, 0.009526,  0.200897, -0.218110, -0.592042, -0.325281,
    0.325281, 0.592042, 0.218110, -0.200897, -0.009526, 0.635212, 0.972723, 0.650928, 0.194733, 0.307453, 0.934821, 1.337148,  1.073599, 0.588778, 0.621015, 1.219780,
    1.679799, 1.479534, 0.975164, 0.926548, 1.485993, 1.995517, 1.862407, 1.347912, 1.219540, 1.729650, 2.279576, 2.216252,  1.701227, 1.495639, 1.947287, 2.527757,
    2.535560, 2.029593, 1.750720, 2.135830, 2.736410, 2.815363, 2.327857, 1.980949, 2.292639, 2.902507, 3.051310, 2.591308,  2.182837, 2.415542, 3.023682, 3.239738,
    2.815757, 2.353293, 2.502868, 3.098272, 3.377728, 2.997602, 2.489675, 2.553466, 3.125331, 3.463150, 3.133883, 2.589829,  2.566720, 3.104646, 3.494696, 3.222337,
    2.652120, 2.542557, 3.036734, 3.471902, 3.261430, 2.675465, 2.481442, 2.922831, 3.395150, 3.250387, 2.659348, 2.384374,  2.764873, 3.265669, 3.189206, 2.603831,
    2.252867, 2.565455, 3.085507, 3.078662, 2.509559, 2.088924, 2.327798, 2.857506, 2.920297, 2.377750, 1.895011, 2.055687,  2.585249, 2.716399, 2.210184, 1.674019,
    1.753416, 2.273011, 2.469972, 2.009176, 1.429217, 1.425719, 1.925686, 2.184686, 1.777549, 1.164208, 1.077695, 1.548713,  1.864829, 1.518593, 0.882876, 0.714727,
    1.147988, 1.515240, 1.236020, 0.589326, 0.342399, 0.729774, 1.141235, 0.933910, 0.287831, -0.033589, 0.300598, 0.748526,  0.616656, -0.017238, -0.407510, -0.132845,
    0.343135, 0.288896, -0.321466, -0.773695, -0.563804, -0.068699, -0.044549, -0.620465, -1.126622, -0.985571, -0.480616, -0.378751,  -0.909929, -1.460998, -1.391591, -0.886236,
    -0.708740, -1.185703, -1.771839, -1.775563, -1.279256, -1.029587, -1.443834, -2.054542, -2.131537, -1.653548, -1.336469, -1.680633,  -2.304955, -2.454007, -2.003258, -1.624746,
    -1.892724, -2.519435, -2.737998, -2.322894, -1.890031, -2.077092, -2.694904, -2.979141, -2.607415, -2.128255, -2.231125, -2.828891,  -3.173743, -2.852313, -2.335732, -2.352650,
    -2.919564, -3.318841, -3.053682, -2.509213, -2.439962, -2.965757, -3.412248, -3.208280, -2.645940, -2.491852, -2.966984, -3.452587,  -3.313585, -2.743690, -2.507616, -2.923439,
    -3.439312, -3.367835, -2.800808, -2.487072, -2.835993, -3.372710, -3.370057, -2.816243, -2.430554, -2.706175, -3.253902, -3.320084,  -2.789557, -2.338912, -2.536147, -3.084820,
    -3.218564, -2.720943, -2.213500, -2.328663, -2.868174, -3.066945, -2.611224, -2.056149, -2.087030, -2.607412, -2.867463, -2.461844,  -1.869148, -1.815052, -2.306664, -2.623103,
    -2.274848, -1.655208, -1.516968, -1.970671, -2.337555, -2.052860, -1.417423, -1.197390, -1.604718, -2.015164, -1.799043, -1.159227,  -0.861226, -1.214544, -1.660856, -1.517054,
    -0.884341, -0.513610, -0.806253, -1.280067, -1.210997, -0.596727, -0.159818, -0.386221, -0.878658, -0.885358, -0.300526, 0.194808,  0.039010, -0.462827, -0.544943, 0.000000,
};

float TapsTable[12] ={
   -0.003658148227,-0.008882652968, 0.008001023903,  0.08090485632,   0.2035239488,
     0.3040703535,   0.3040703535,   0.2035239488,  0.08090485632, 0.008001023903,
   -0.008882652968,-0.003658148227};
/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void Ex_emath_fir_q15(void);
static void Ex_emath_fir_q27(void);
static void Ex_emath_fir_f32(void);
static void Ex_emath_continuous_fir_f32(void);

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
    printf("eMath FIR example!\n");

    Ex_emath_fir_q15();
    Ex_emath_fir_q27();
    Ex_emath_fir_f32();
    Ex_emath_continuous_fir_f32();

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
 * @brief   Calc FIR for q15
 */
static void Ex_emath_fir_q15(void)
{
    int16_t dataForFIR[FIR_INPUT_LEN];
    int16_t taps[FIR_TAP_LEN];
    int16_t FIRRef[FIR_INPUT_LEN];
    int16_t FIRResult[FIR_INPUT_LEN] = {0};
    int16_t tempBuf[FIR_INPUT_LEN+FIR_TAP_LEN+1];
    uint32_t i;
    uint32_t  statusflag = 0;
    EMATH_FirInstanceQ15 s;

    for (i = 0; i < FIR_INPUT_LEN; i++)
    {
        dataForFIR[i] = FLOAT_2_Q15(firInput[i]);
    }

    for (i = 0; i < FIR_TAP_LEN; i++)
    {
        taps[i] = FLOAT_2_Q15(firTaps[FIR_TAP_LEN-i-1]);
    }

    for (i = 0; i < FIR_INPUT_LEN; i++)
    {
        FIRRef[i] = FLOAT_2_Q15(firRef[i]);
    }

    EMATH_setFormat(EMATH_CP_FIR, EMATH_16Bit, 0, -15);

    EMATH_configFir((void *)EDMA_getAbsAddrForMultiCore((uint32_t)dataForFIR), FIR_INPUT_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)taps), FIR_TAP_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)FIRResult), EMATH_FIR_FIR);

    EMATH_waitDone();

    for (i = 0; i < ARRAY_SIZE(FIRRef); i++)
    {
        if(((FIRRef[i] - FIRResult[i]) > 1) || ((FIRRef[i] - FIRResult[i]) < -1))
        {
            printf("emath_fir_q15 test wrong!\r\n");
            statusflag = 1;
            break;
        }
    }

    for (i = 0; i < FIR_TAP_LEN; i++)
    {
        taps[i] = FLOAT_2_Q15(firTaps[i]);
    }
    EMATH_initFirQ15(&s, FIR_TAP_LEN, taps, tempBuf);
    EMATH_firQ15(&s, dataForFIR, FIRResult, FIR_INPUT_LEN);

    for (i = 0; i < ARRAY_SIZE(FIRRef); i++)
    {
        if(((FIRRef[i] - FIRResult[i]) > 1) || ((FIRRef[i] - FIRResult[i]) < -1))
        {
            printf("emath_fir_q15 test wrong!\r\n");
            statusflag = 1;
            break;
        }
    }

    if(statusflag == 0)
    {
        printf("emath_fir_q15 test ok!\r\n");
    }
}

/**
 * @brief   Calc FIR for q27
 */
static void Ex_emath_fir_q27(void)
{
    int32_t dataForFIR[FIR_INPUT_LEN];
    int32_t taps[FIR_TAP_LEN];
    int32_t FIRRef[FIR_INPUT_LEN];
    int32_t FIRResult[FIR_INPUT_LEN] = {0};
    int32_t tempBuf[FIR_INPUT_LEN+FIR_TAP_LEN+1];
    uint32_t i;
    uint32_t  statusflag = 0;
    EMATH_FirInstanceQ27 s;

    for (i = 0; i < FIR_INPUT_LEN; i++)
    {
        dataForFIR[i] = FLOAT_2_Q31(firInput[i]);
    }

    for (i = 0; i < FIR_TAP_LEN; i++)
    {
        taps[i] = FLOAT_2_Q31(firTaps[FIR_TAP_LEN-i-1]);
    }

    for (i = 0; i < FIR_INPUT_LEN; i++)
    {
        FIRRef[i] = FLOAT_2_Q31(firRef[i]);
    }

    EMATH_setFormat(EMATH_CP_FIR, EMATH_32Bit, 0, -31);
    EMATH_configFir((void *)EDMA_getAbsAddrForMultiCore((uint32_t)dataForFIR), FIR_INPUT_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)taps), FIR_TAP_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)FIRResult), EMATH_FIR_FIR);
    EMATH_waitDone();

    for (i = 0; i < ARRAY_SIZE(FIRRef); i++)
    {
        if(((FIRRef[i] - FIRResult[i]) >= 20) || ((FIRRef[i] - FIRResult[i]) <= -20) )
        {
            printf("emath_fir_q27 test wrong!\r\n");
            statusflag = 1;
            break;
        }
    }

    for (i = 0; i < FIR_TAP_LEN; i++)
    {
        taps[i] = FLOAT_2_Q31(firTaps[i]);
    }
    EMATH_initFirQ27(&s, FIR_TAP_LEN, taps, tempBuf);
    EMATH_firQ27(&s, dataForFIR, FIRResult, FIR_INPUT_LEN);

    for (i = 0; i < ARRAY_SIZE(FIRRef); i++)
    {
        if(((FIRRef[i] - FIRResult[i]) >= 20) || ((FIRRef[i] - FIRResult[i]) <= -20) )
        {
            printf("emath_fir_q27 test wrong!\r\n");
            statusflag = 1;
            break;
        }
    }

    if(statusflag == 0)
    {
        printf("emath_fir_q27 test ok!\r\n");
    }
}

/**
 * @brief   Calc FIR for float
 */
static void Ex_emath_fir_f32(void)
{
    float32_t dataForFIR[FIR_INPUT_LEN];
    float32_t taps[FIR_TAP_LEN];
    float32_t FIRRef[FIR_INPUT_LEN];
    float32_t FIRResult[FIR_INPUT_LEN] = {0};
    float32_t tempBuf[FIR_INPUT_LEN+FIR_TAP_LEN+1];
    uint32_t i;
    uint32_t  statusflag = 0;
    EMATH_FirInstanceF32 s;

    for (i = 0; i < FIR_INPUT_LEN; i++)
    {
        dataForFIR[i] = firInput[i] * 100.0f;
    }

    for (i = 0; i < FIR_TAP_LEN; i++)
    {
        taps[i] = firTaps[FIR_TAP_LEN-i-1] * 100.0f;
    }

    for (i = 0; i < FIR_INPUT_LEN; i++)
    {
        FIRRef[i] = firRef[i] * 10000.0f;
    }

    EMATH_setFormat(EMATH_CP_FIR, EMATH_Float, 0, 0);
    EMATH_configFir((void *)EDMA_getAbsAddrForMultiCore((uint32_t)dataForFIR), FIR_INPUT_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)taps), FIR_TAP_LEN,
                    (void *)EDMA_getAbsAddrForMultiCore((uint32_t)FIRResult), EMATH_FIR_FIR);
    EMATH_waitDone();

    for (i = 0; i < ARRAY_SIZE(FIRRef); i++)
    {
        if((((double)(FIRRef[i] - FIRResult[i])) > 0.0001) || (((double)(FIRRef[i] - FIRResult[i])) < -0.0001))
        {
            printf("emath_fir_f32 test wrong!\r\n");
            statusflag = 1;
            break;
        }
    }

    for (i = 0; i < FIR_TAP_LEN; i++)
    {
        taps[i] = firTaps[i] * 100.0f;
    }
    EMATH_initFirF32(&s, FIR_TAP_LEN, taps, tempBuf);
    EMATH_firF32(&s, dataForFIR, FIRResult, FIR_INPUT_LEN);

    for (i = 0; i < ARRAY_SIZE(FIRRef); i++)
    {
        if((((double)(FIRRef[i] - FIRResult[i])) > 0.0001) || (((double)(FIRRef[i] - FIRResult[i])) < -0.0001))
        {
            printf("emath_fir_f32 test wrong!\r\n");
            statusflag = 1;
            break;
        }
    }

    if(statusflag == 0)
    {
        printf("emath_fir_f32 test ok!\r\n");
    }
}

/**
 * @brief   Calc continuous FIR for float
 */
static void Ex_emath_continuous_fir_f32(void)
{
    float32_t FIRResult[512] = {0};
    float32_t tempBuf[512+12+1];
    EMATH_FirInstanceF32 s;
    uint8_t index = 0u;

    EMATH_initFirF32(&s, FIR_TAP_LEN, TapsTable, tempBuf);

    while(index < 4u)
    {
        EMATH_firF32(&s, &FirInputTable[128*index], &FIRResult[128*index], 128);
        index++;
    }

    for (uint32_t i = 0; i < ARRAY_SIZE(FirInputTable); i++)
    {
        printf("%f, %f\r\n", FirInputTable[i], FIRResult[i]);
    }
}
