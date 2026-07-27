/**
 * @file       main.c
 * @author     yangjun, Alex-J, XuZhongxing
 * @version    v1.0.1
 * @date       2025/05/26
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2024/09/29|create this file.
 * v1.0.0|Alex-J|2025/03/03|Modify this file.
 * v1.0.1|XuZhongxing|2025/05/26|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)
#define DELTA_THRESHOLD    (0.1f)

/*******************************************************************************
 * Variables
 ******************************************************************************/
float32_t refAdd[] = {5.0, 5.0, 5.0, 5.0};
float32_t refSub[] = {-3.0, -1.0, 1.0, 3.0};
float32_t refMul[] = {8.0, 5.0, 20.0, 13.0};
float32_t refProd[] = {4.0, 6.0, 6.0, 4.0};
float32_t refInv[] = {-2.0, 1.0, 1.5, -0.5};
float32_t refTrans[] = {1.0, 3.0, 2.0, 4.0};
float32_t refScale[] = {2.0, 4.0, 6.0, 8.0};
float32_t refVect = 20.0;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void CalcMatrixInt32(void);
static void CalcMatrixInt16(void);
static void CalcMatrixF32(void);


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
    printf("EMATH matrix example!\n");

    CalcMatrixInt32();
    CalcMatrixInt16();
    CalcMatrixF32();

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
 * @brief   Calc matrix for q31
 */
static void CalcMatrixInt32(void)
{
    int32_t matrixA[] = {1, 2, 3, 4};
    int32_t matrixB[] = {4, 3, 2, 1};
    int32_t tmp[4];
    volatile int32_t matrixC[4];
    uint32_t len;
    int32_t result;
    int8_t ret = 0;

    printf("\r\n Q31 matrix example\r\n");

    EMATH_setFormat(EMATH_CP_MTX, EMATH_32Bit, 0, 0);
    len = EMATH_MAKE_MATRIX_LEN(2, 2, 2);

    EMATH_matrixAddition((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                         (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                         (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int32_t)refAdd[i])
        {
            printf("int32_t matrix add test Error\r\n");
            ret = 1;
            break;
        }
    }

    if(ret == 0)
    {
        printf("int32_t matrix add test OK.\r\n");
    }

    ret = 0;
    EMATH_matrixSubtraction((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                            (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                            (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int32_t)refSub[i])
        {
            printf("int32_t matrix sub test Error\r\n");
            ret = 1;
            break;
        }
    }

    if(ret == 0)
    {
        printf("int32_t matrix sub test OK\r\n");
    }

    ret = 0;
    EMATH_matrixMultiplication((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                               (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                               (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int32_t)refMul[i])
        {
            printf("int32_t matrix multiply test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("int32_t matrix multiply test OK\r\n");
    }

    ret = 0;
    EMATH_matrixProduct((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                        (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                        (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int32_t)refProd[i])
        {
            printf("int32_t matrix product test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("int32_t matrix product test OK\r\n");
    }

    ret = 0;
    EMATH_matrixInversion((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                          (void *)EDMA_getAbsAddrForMultiCore((uint32_t)tmp), len,
                          (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));        /* Fix point matrix calc inv is wrong */
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int32_t)refInv[i])
        {
            printf("int32_t matrix inversion test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("int32_t matrix inversion test OK\r\n");
    }

    ret = 0;
    EMATH_matrixTranspose((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA), len,
                          (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int32_t)refTrans[i])
        {
            printf("int32_t matrix transpose test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("int32_t matrix transpose test OK\r\n");
    }

    ret = 0;
    EMATH_matrixScale((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA), len, 2.0,
                      (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int32_t)refScale[i])
        {
            printf("int32_t matrix scale test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("int32_t matrix scale test OK\r\n");
    }

    ret = 0;
    EMATH_vectorDotProduct((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                           (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), 4,
                           (void *)EDMA_getAbsAddrForMultiCore((uint32_t)&result));
    EMATH_waitDone();

    if(result != (int32_t)refVect)
    {
        printf("int32_t vector dot product test Error\r\n");
    }
    else
    {
        printf("int32_t vector dot product test OK\r\n");
    }
}

/**
 * @brief   Calc matrix for q15
 */
static void CalcMatrixInt16(void)
{
    int16_t matrixA[] = {1, 2, 3, 4};
    int16_t matrixB[] = {4, 3, 2, 1};
    int16_t tmp[4u];
    volatile int16_t matrixC[4];
    uint32_t len;
    int16_t result;
    int8_t ret = 0;

    printf("\r\n Q15 matrix example\r\n");

    EMATH_setFormat(EMATH_CP_MTX, EMATH_16Bit, 0, 0);
    len = EMATH_MAKE_MATRIX_LEN(2, 2, 2);
    EMATH_matrixAddition((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                         (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                         (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int16_t)refAdd[i])
        {
            printf("int16_t matrix add test Error\r\n");
            ret = 1;
            break;
        }
    }

    if(ret == 0)
    {
        printf("int16_t matrix add test OK\r\n");
    }

    ret = 0;
    EMATH_matrixSubtraction((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                            (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                            (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int16_t)refSub[i])
        {
            printf("int16_t matrix sub test Error\r\n");
            ret = 1;
            break;
        }
    }

    if(ret == 0)
    {
        printf("int16_t matrix sub test OK\r\n");
    }

    ret = 0;
    EMATH_matrixMultiplication((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                               (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                               (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int16_t)refMul[i])
        {
            printf("int16_t matrix multiply test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("int16_t matrix multiply test OK\r\n");
    }

    ret = 0;
    EMATH_matrixProduct((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                        (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                        (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int16_t)refProd[i])
        {
            printf("int16_t matrix product test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("int16_t matrix product test OK\r\n");
    }

    ret = 0;
    EMATH_matrixInversion((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                          (void *)EDMA_getAbsAddrForMultiCore((uint32_t)tmp), len,
                          (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));             /* Fix point matrix calc inv is wrong */
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int16_t)refInv[i])
        {
            printf("int16_t matrix inversion test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("int16_t matrix inversion test OK\r\n");
    }

    ret = 0;
    EMATH_matrixTranspose((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA), len,
                          (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int16_t)refTrans[i])
        {
            printf("int16_t matrix transpose test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("int16_t matrix transpose test OK\r\n");
    }

    ret = 0;
    EMATH_matrixScale((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA), len, 2.0,
                      (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(matrixC[i] != (int16_t)refScale[i])
        {
            printf("int16_t matrix scale test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("int16_t matrix scale test OK\r\n");
    }

    ret = 0;
    EMATH_vectorDotProduct((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                           (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), 4,
                           (void *)EDMA_getAbsAddrForMultiCore((uint32_t)&result));
    EMATH_waitDone();
    if(result != (int16_t)refVect)
    {
        printf("int16_t vector dot product test Error\r\n");
    }
    else
    {
        printf("int16_t vector dot product test OK\r\n");
    }
}

static float32_t sfabs(float32_t input)
{
    return (input < 0) ? (-input) : (input);
}

/**
 * @brief   Calc matrix for float
 */
static void CalcMatrixF32(void)
{
    float32_t matrixA[] = {1.0, 2.0, 3.0, 4.0};
    float32_t matrixB[] = {4.0, 3.0, 2.0, 1.0};
    float32_t tmp[4];
    volatile float32_t matrixC[4];
    float32_t result;
    uint32_t len;
    int8_t ret = 0;

    printf("\r\n float matrix example\r\n");

    EMATH_setFormat(EMATH_CP_MTX, EMATH_Float, 0, 0);
    len = EMATH_MAKE_MATRIX_LEN(2, 2, 2);
    EMATH_matrixAddition((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                         (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                         (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(sfabs(matrixC[i] - refAdd[i]) > DELTA_THRESHOLD)
        {
            printf("float32_t matrix add test Error\r\n");
            ret = 1;
            break;
        }
    }

    if(ret == 0)
    {
        printf("float32_t matrix add test OK\r\n");
    }

    ret = 0;
    EMATH_matrixSubtraction((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                            (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                            (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(sfabs(matrixC[i] - refSub[i]) > DELTA_THRESHOLD)
        {
            printf("float32_t matrix sub test Error\r\n");
            ret = 1;
            break;
        }
    }

    if(ret == 0)
    {
        printf("float32_t matrix sub test OK\r\n");
    }

    ret = 0;
    EMATH_matrixMultiplication((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                               (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                               (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(sfabs(matrixC[i] - refMul[i]) > DELTA_THRESHOLD)
        {
            printf("float32_t matrix multiply test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("float32_t matrix multiply test OK\r\n");
    }

    ret = 0;
    EMATH_matrixProduct((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                        (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                        (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(sfabs(matrixC[i] - refProd[i]) > DELTA_THRESHOLD)
        {
            printf("float32_t matrix product test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("float32_t matrix product test OK\r\n");
    }

    ret = 0;
    EMATH_matrixInversion((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                          (void *)EDMA_getAbsAddrForMultiCore((uint32_t)tmp), len,
                          (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(sfabs(matrixC[i] - refInv[i]) > DELTA_THRESHOLD)
        {
            printf("float32_t matrix inversion test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("float32_t matrix inversion test OK\r\n");
    }

    ret = 0;
    EMATH_matrixTranspose((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA), len,
                          (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(sfabs(matrixC[i] - refTrans[i]) > DELTA_THRESHOLD)
        {
            printf("float32_t matrix transpose test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("float32_t matrix transpose test OK\r\n");
    }

    ret = 0;
    EMATH_matrixScale((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA), len, 2.0,
                      (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixC));
    EMATH_waitDone();

    for (uint8_t i=0u; i<4u; i++)
    {
        if(sfabs(matrixC[i] - (int16_t)refScale[i]) > DELTA_THRESHOLD)
        {
            printf("float32_t matrix scale test Error\r\n");
            ret = 1;
            break;
        }
    }
    if(ret == 0)
    {
        printf("float32_t matrix scale test OK\r\n");
    }

    ret = 0;
    len = EMATH_MAKE_MATRIX_LEN(4, 1, 1);
    EMATH_vectorDotProduct((void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixA),
                           (void *)EDMA_getAbsAddrForMultiCore((uint32_t)matrixB), len,
                           (void *)EDMA_getAbsAddrForMultiCore((uint32_t)&result));
    EMATH_waitDone();

    if(sfabs(result - refVect) > DELTA_THRESHOLD)
    {
        printf("float32_t vector dot product test Error\r\n");
    }
    else
    {
        printf("float32_t vector dot product test OK\r\n");
    }
}
