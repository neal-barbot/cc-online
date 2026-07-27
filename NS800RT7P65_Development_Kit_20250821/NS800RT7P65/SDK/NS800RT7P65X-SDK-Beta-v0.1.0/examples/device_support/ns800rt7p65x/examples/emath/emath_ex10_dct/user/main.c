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
#define DCT_INPUT_LEN      (32U)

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
int32_t dct32_twiddle[64] = {
    2965821,  0,        4189252,  -205805,  4174107,  -411114,  4148907,  -615432,  4113712,  -818268,  4068606,
    -1019133, 4013699,  -1217542, 3949122,  -1413018, 3875032,  -1605091, 3791606,  -1793296, 3699046,  -1977181,
    3597575,  -2156303, 3487436,  -2330230, 3368897,  -2498544, 3242241,  -2660838, 3107774,  -2816722, 2965821,
    -2965821, 2816722,  -3107774, 2660838,  -3242241, 2498544,  -3368897, 2330230,  -3487436, 2156303,  -3597575,
    1977181,  -3699046, 1793296,  -3791606, 1605091,  -3875032, 1413018,  -3949122, 1217542,  -4013699, 1019133,
    -4068606, 818268,   -4113712, 615432,   -4148907, 411114,   -4174107, 205805,   -4189252};

int32_t idct32_twiddle[64] = {
    94906266, 0,        67028028, 3292876,  66785716, 6577819,  66382512, 9846915,  65819386, 13092290, 65097695,
    16306124, 64219179, 19480675, 63185953, 22608295, 62000506, 25681450, 60665695, 28692737, 59184734, 31634900,
    57561193, 34500851, 55798981, 37283687, 53902345, 39976704, 51875853, 42573413, 49724388, 45067559, 47453133,
    47453133, 45067559, 49724388, 42573413, 51875853, 39976704, 53902345, 37283687, 55798981, 34500851, 57561193,
    31634900, 59184734, 28692737, 60665695, 25681450, 62000506, 22608295, 63185953, 19480675, 64219179, 16306124,
    65097695, 13092290, 65819386, 9846915,  66382512, 6577819,  66785716, 3292876,  67028028};

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void Ex_emath_cdct_q15Test(void);
static void Ex_emath_cdct_q31Test(void);
static void Ex_emath_idct_q15Test(void);
static void Ex_emath_idct_q31Test(void);
static void Ex_emath_rdct_q15Test(void);
static void Ex_emath_rdct_q31Test(void);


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
    printf("eMath dct example!\n");

    Ex_emath_cdct_q15Test();
    Ex_emath_cdct_q31Test();
    Ex_emath_idct_q15Test();
    Ex_emath_idct_q31Test();
    Ex_emath_rdct_q15Test();
    Ex_emath_rdct_q31Test();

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
 * @brief   Calc cdct for q15
 */
static void Ex_emath_cdct_q15Test(void)
{
    uint32_t  statusflag = 0;
    uint32_t cycle;

    int64_t acc0;
    int64_t acc1;
    int64_t acc2;

    const int32_t *twiddle_table = dct32_twiddle;
    int16_t input[DCT_INPUT_LEN*2]={4,0,3,0,5,0,10,0,0,0,0,0,0};
    int16_t output[DCT_INPUT_LEN*2];
    int16_t ref[DCT_INPUT_LEN*2] = {3,0,5,0,4,0,3,0,2,0,1,0,0,0,0,0,-1,0,-2,0,-2,0,
                                       -2,0,-2,0,-1,0,0,0,0,0,1,0,1,0,2,0,2,0,2,0,1,0,
                                       1,0,0,0,0,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,0,0};

    EMATH_setFormat(EMATH_CP_FFT, EMATH_16Bit, 5, 0);

    __disable_irq();
    ENABLE_DWT_CYCCNT();
    RESET_DWT_CYCCNT();

    EMATH_transformCDCT((void *)EDMA_getAbsAddrForMultiCore((uint32_t)input), DCT_INPUT_LEN, (void *)EDMA_getAbsAddrForMultiCore((uint32_t)output));
    EMATH_waitDone();
    cycle = DWT->CYCCNT;
    __enable_irq();


    for (uint32_t i=0; i<DCT_INPUT_LEN; i++)
    {
        acc0 = (int64_t)output[i*2]*twiddle_table[i*2];
        acc1 = (int64_t)output[(i*2)+1]*twiddle_table[(i*2)+1];
        acc2 = acc0 - acc1;
        output[i*2] = (uint32_t)(acc2/(1024*1024*16));
        output[(i*2)+1]= 0;
    }

    for (uint32_t i=0; i<DCT_INPUT_LEN*2U; i++)
    {
       if(((output[i] - ref[i])>10) || ((output[i] - ref[i])<-10))
       {
           printf("emath_cdct_q15 test wrong!\r\n");
           statusflag = 1;
           break;
       }
    }

    if (statusflag == 0)
    {
         printf("emath_cdct_q15 test ok, 32 points cdct calc used %d cycles.!\r\n", cycle);
    }
}

/**
 * @brief   Calc cdct for q31
 */
static void Ex_emath_cdct_q31Test(void)
{
    uint32_t  statusflag = 0;

    int64_t acc0;
    int64_t acc1;
    int64_t acc2;

    const int32_t *twiddle_table = dct32_twiddle;
    int32_t input[DCT_INPUT_LEN*2]={4,0,3,0,5,0,10,0,0,0,0,0,0};
    int32_t output[DCT_INPUT_LEN*2];
    int32_t ref[DCT_INPUT_LEN*2] = {3,0,5,0,4,0,3,0,2,0,1,0,0,0,0,0,-1,0,-2,0,-2,0,
                                       -2,0,-2,0,-1,0,0,0,0,0,1,0,1,0,2,0,2,0,2,0,1,0,
                                       1,0,0,0,0,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,0,0};

    EMATH_setFormat(EMATH_CP_FFT, EMATH_32Bit, 5, 0);
    EMATH_transformCDCT((void *)EDMA_getAbsAddrForMultiCore((uint32_t)input), DCT_INPUT_LEN, (void *)EDMA_getAbsAddrForMultiCore((uint32_t)output));
    EMATH_waitDone();

    for (uint32_t i=0; i<DCT_INPUT_LEN; i++)
    {
        acc0 = (int64_t)output[i*2]*twiddle_table[i*2];
        acc1 = (int64_t)output[(i*2)+1]*twiddle_table[(i*2)+1];
        acc2 = acc0 - acc1;
        output[i*2] = (uint32_t)(acc2/(1024*1024*16));
        output[(i*2)+1]= 0;
    }

    for (uint32_t i=0; i<DCT_INPUT_LEN*2U; i++)
    {
       if(((output[i] - ref[i])>10) || ((output[i] - ref[i])<-10))
       {
           printf("emath_cdct_q31 test wrong!\r\n");
           statusflag = 1;
           break;
       }
    }

    if (statusflag == 0)
    {
         printf("emath_cdct_q31 test ok!\r\n");
    }
}

/**
 * @brief   Calc idct for q15
 */
static void Ex_emath_idct_q15Test(void)
{
    uint32_t  statusflag = 0;

    int64_t acc0;
    int64_t acc1;
    int64_t acc2;

    int64_t tmp_re,tmp_im;
    const int32_t *twiddle_table = idct32_twiddle;
    int16_t tmp[DCT_INPUT_LEN*2];
    int16_t input[DCT_INPUT_LEN*2]={
        3,0,5,0,4,0,3,0,2,0,1,0,0,0,0,0,-1,0,-2,0,-2,0,-2,0,-2,0,-1,0,0,0,0,0,
        1,0,1,0,2,0,2,0,2,0,1,0,1,0,0,0,0,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,0,0};
    int16_t output[DCT_INPUT_LEN*2];
    int16_t ref[DCT_INPUT_LEN*2] = { 3,1,2,0,3,0,7,0,-1,0,0,-1,-1,0,0,0,
                                   -1,-1,0,0,-1,-1,-1,-1,-1,-1,0,-1,-1,0,-1,-1,
                                   0,-1,0,-1,0,-1,0,-1,0,-1,-1,-1,0,-1,0,-1,
                                   -1,-1,-1,-1,0,-1,-1,-1,0,-1,-1,-1,-1,-1,0,-1};

    for (uint32_t i=0; i<DCT_INPUT_LEN; i++)
    {
        if(i==0)
        {
            tmp_re = input[0];
            tmp_im = 0;
        }
        else {
            tmp_re = input[i*2];
            tmp_im = input[DCT_INPUT_LEN *2 - (i*2)]*(-1);
        }
        acc0 = tmp_re * twiddle_table[i*2];
        acc1 = tmp_im * twiddle_table[(i*2)+1];
        acc2 = acc0 - acc1;
        tmp[i*2] = (uint32_t)(acc2/(1024*1024*16));

        acc0 = tmp_re * twiddle_table[(i*2)+1];
        acc1 = tmp_im * twiddle_table[(i*2)];
        acc2 = acc0+ acc1;
        tmp[(i*2)+1] = (uint32_t)(acc2/(1024*1024*16));
    }

    EMATH_setFormat(EMATH_CP_FFT, EMATH_16Bit, 0, 0);
    EMATH_transformIDCT((void *)EDMA_getAbsAddrForMultiCore((uint32_t)tmp), DCT_INPUT_LEN, (void *)EDMA_getAbsAddrForMultiCore((uint32_t)output));
    EMATH_waitDone();

    for (uint32_t i=0; i<DCT_INPUT_LEN*2U; i++)
    {
       if(output[i] - ref[i] != 0)
       {
           printf("emath_idct_q15 test wrong!\r\n");
           statusflag = 1;
           break;
       }
    }

    if (statusflag == 0)
    {
         printf("emath_idct_q15 test ok!\r\n");
    }
}

/**
 * @brief   Calc idct for q31
 */
static void Ex_emath_idct_q31Test(void)
{
    uint32_t  statusflag = 0;

    int64_t acc0;
    int64_t acc1;
    int64_t acc2;

    int64_t tmp_re,tmp_im;
    const int32_t *twiddle_table = idct32_twiddle;
    int32_t tmp[DCT_INPUT_LEN*2];
    int32_t input[DCT_INPUT_LEN*2]={
        3,0,5,0,4,0,3,0,2,0,1,0,0,0,0,0,-1,0,-2,0,-2,0,-2,0,-2,0,-1,0,0,0,0,0,
        1,0,1,0,2,0,2,0,2,0,1,0,1,0,0,0,0,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,0,0};
    int32_t output[DCT_INPUT_LEN*2];
    int32_t ref[DCT_INPUT_LEN*2] = { 3,1,2,0,3,0,7,0,-1,0,0,-1,-1,0,0,0,
                                   -1,-1,0,0,-1,-1,-1,-1,-1,-1,0,-1,-1,0,-1,-1,
                                   0,-1,0,-1,0,-1,0,-1,0,-1,-1,-1,0,-1,0,-1,
                                   -1,-1,-1,-1,0,-1,-1,-1,0,-1,-1,-1,-1,-1,0,-1};

    for (uint32_t i=0; i<DCT_INPUT_LEN; i++)
    {
        if(i==0)
        {
            tmp_re = input[0];
            tmp_im = 0;
        }
        else {
            tmp_re = input[i*2];
            tmp_im = input[DCT_INPUT_LEN *2 - (i*2)]*(-1);
        }
        acc0 = tmp_re * twiddle_table[i*2];
        acc1 = tmp_im * twiddle_table[(i*2)+1];
        acc2 = acc0 - acc1;
        tmp[i*2] = (uint32_t)(acc2/(1024*1024*16));

        acc0 = tmp_re * twiddle_table[(i*2)+1];
        acc1 = tmp_im * twiddle_table[(i*2)];
        acc2 = acc0+ acc1;
        tmp[(i*2)+1] = (uint32_t)(acc2/(1024*1024*16));
    }

    EMATH_setFormat(EMATH_CP_FFT, EMATH_32Bit, 0, 0);
    EMATH_transformIDCT((void *)EDMA_getAbsAddrForMultiCore((uint32_t)tmp), DCT_INPUT_LEN, (void *)EDMA_getAbsAddrForMultiCore((uint32_t)output));
    EMATH_waitDone();

    for (uint32_t i=0; i<DCT_INPUT_LEN*2U; i++)
    {
       if(output[i] - ref[i] != 0)
       {
           printf("emath_idct_q31 test wrong!\r\n");
           statusflag = 1;
           break;
       }
    }

    if(statusflag == 0)
    {
         printf("emath_idct_q31 test ok!\r\n");
    }
}

/**
 * @brief   Calc rdct for q15
 */
static void Ex_emath_rdct_q15Test(void)
{
    uint32_t  statusflag = 0;

    int64_t acc0;
    int64_t acc1;
    int64_t acc2;

    const int32_t *twiddle_table = dct32_twiddle;
    int16_t input[DCT_INPUT_LEN*2]={4,3,5,10,0,0,0,0,0,0,0,0,0,0,0,0,
                                  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
    int16_t output[DCT_INPUT_LEN*2];
    int16_t ref[DCT_INPUT_LEN*2] = {3,0,5,0,4,0,3,0,2,0,1,0,0,0,0,0,-1,0,-2,0,-2,0,
                                       -2,0,-2,0,-1,0,0,0,0,0,1,0,1,0,2,0,2,0,2,0,1,0,
                                       1,0,0,0,0,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,0,0};

    EMATH_setFormat(EMATH_CP_FFT, EMATH_16Bit, 5, 0);
    EMATH_transformRDCT((void *)EDMA_getAbsAddrForMultiCore((uint32_t)input), DCT_INPUT_LEN, (void *)EDMA_getAbsAddrForMultiCore((uint32_t)output));
    EMATH_waitDone();

    for (uint32_t i=0; i<DCT_INPUT_LEN; i++)
    {
      acc0 = (int64_t)output[i*2]*twiddle_table[i*2];
      acc1 = (int64_t)output[(i*2)+1]*twiddle_table[(i*2)+1];
      acc2 = acc0 - acc1;
      output[i*2] = (uint32_t)(acc2/(1024*1024*16));
      output[(i*2)+1]= 0;
    }

    for (uint32_t i=0; i<DCT_INPUT_LEN*2U; i++)
    {
       if(((output[i] - ref[i]) > 10) || ((output[i] - ref[i]) < -10))
       {
           printf("emath_rdct_q15 test wrong!\r\n");
           statusflag = 1;
           break;
       }
    }

    if(statusflag == 0)
    {
        printf("emath_rdct_q15 test ok!\r\n");
    }
}

/**
 * @brief   Calc rdct for q31
 */
static void Ex_emath_rdct_q31Test(void)
{
    uint32_t  statusflag = 0;

    int64_t acc0;
    int64_t acc1;
    int64_t acc2;

    const int32_t *twiddle_table = dct32_twiddle;
    int32_t input[DCT_INPUT_LEN*2]={4,3,5,10,0,0,0,0,0,0,0,0,0,0,0,0,
                                  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
    int32_t output[DCT_INPUT_LEN*2];
    int32_t ref[DCT_INPUT_LEN*2] = {3,0,5,0,4,0,3,0,2,0,1,0,0,0,0,0,-1,0,-2,0,-2,0,
                                       -2,0,-2,0,-1,0,0,0,0,0,1,0,1,0,2,0,2,0,2,0,1,0,
                                       1,0,0,0,0,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,0,0};

    EMATH_setFormat(EMATH_CP_FFT, EMATH_32Bit, 5, 0);
    EMATH_transformRDCT((void *)EDMA_getAbsAddrForMultiCore((uint32_t)input), DCT_INPUT_LEN, (void *)EDMA_getAbsAddrForMultiCore((uint32_t)output));
    EMATH_waitDone();

    for (uint32_t i=0; i<DCT_INPUT_LEN; i++)
    {
      acc0 = (int64_t)output[i*2]*twiddle_table[i*2];
      acc1 = (int64_t)output[(i*2)+1]*twiddle_table[(i*2)+1];
      acc2 = acc0 - acc1;
      output[i*2] = (uint32_t)(acc2/(1024*1024*16));
      output[(i*2)+1]= 0;
    }

    for (uint32_t i=0; i<DCT_INPUT_LEN*2U; i++)
    {
       if(((output[i] - ref[i]) > 10) || ((output[i] - ref[i]) < -10))
       {
           printf("emath_rdct_q31 test wrong!\r\n");
           statusflag = 1;
           break;
       }
    }

    if (statusflag == 0)
    {
        printf("emath_rdct_q31 test ok!\r\n");
    }
}
