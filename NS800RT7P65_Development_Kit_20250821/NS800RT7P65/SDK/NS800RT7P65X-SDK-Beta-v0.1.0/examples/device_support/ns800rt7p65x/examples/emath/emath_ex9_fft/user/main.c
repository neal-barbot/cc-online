/**
 * @file       main.c
 * @author     yangjun
 * @version    v1.0.0
 * @date       2025/05/21
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2025/05/21|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define RFFT_INPUT_LEN     (32U)
#define CFFT_INPUT_LEN     (32U)
#define IFFT_INPUT_LEN     (32U)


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
static void Ex_emath_rfft_q15Test(void);
static void Ex_emath_rfft_q31Test(void);
static void Ex_emath_cfft_q15Test(void);
static void Ex_emath_cfft_q31Test(void);
static void Ex_emath_ifft_q15Test(void);
static void Ex_emath_ifft_q31Test(void);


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
    printf("EMATH fft example!\n");

    Ex_emath_rfft_q15Test();
    Ex_emath_rfft_q31Test();
    Ex_emath_cfft_q15Test();
    Ex_emath_cfft_q31Test();
    Ex_emath_ifft_q15Test();
    Ex_emath_ifft_q31Test();

    /* Loop indefinitely */
    while(1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(100);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(100);
    }
}

static void Ex_emath_rfft_q15Test(void)
{
    uint32_t  statusflag = 0;
    int16_t output[RFFT_INPUT_LEN * 2];
    int16_t input[RFFT_INPUT_LEN];
    int16_t ref[RFFT_INPUT_LEN * 2] = {
    100,0,76,-50,29,-62,-1,-34,10,-3,42,-8,51,-47,12,-84,-50,-70,
    -82,-4,-46,67,40,82,109,17,98,-86,5,-147,-110,-113,-160,0,-110,
    112,5,146,98,86,109,-17,40,-83,-46,-68,-82,4,-50,70,12,82,51,46,
    42,6,10,2,-1,33,29,61,77,49};
    uint32_t cycle;

    for (uint32_t i = 0; i < RFFT_INPUT_LEN; i++)
    {
        input[i] = 0;
    }
    for (uint32_t i = 0; i < RFFT_INPUT_LEN * 2; i++)
    {
        output[i] = 0;
    }

    input[0] = 10;
    input[1] = 30;
    input[2] = 10;
    input[3] = 30;
    input[4] = -50;
    input[5] = 70;

    EMATH_setFormat(EMATH_CP_FFT, EMATH_16Bit, 5, 0);

    __disable_irq();
    ENABLE_DWT_CYCCNT();
    RESET_DWT_CYCCNT();

    EMATH_transformRFFT((void *)EDMA_getAbsAddrForMultiCore((uint32_t)input), RFFT_INPUT_LEN, (void *)EDMA_getAbsAddrForMultiCore((uint32_t)output));
    EMATH_waitDone();
    cycle = DWT->CYCCNT;
    __enable_irq();


    for (uint32_t i=0; i<RFFT_INPUT_LEN*2U; i++)
    {
       if (((output[i] - ref[i])>20) || ((output[i] - ref[i])<-20))
       {
           printf("emath_rfft_q15 test wrong!\r\n");
           statusflag = 1;
           break;
       }
   }

   if(statusflag == 0)
   {
       printf("emath_rfft_q15 test ok, 32 points RFFT calc used %d cycles!\r\n", cycle);
   }
}

/**
 * @brief   rfft q31 test
 */
static void Ex_emath_rfft_q31Test(void)
{
    uint32_t  statusflag = 0;
    int32_t output[RFFT_INPUT_LEN * 2];
    int32_t input[RFFT_INPUT_LEN];
    int32_t ref[RFFT_INPUT_LEN * 2] = {
    100,0,76,-50,29,-62,-1,-34,10,-3,42,-8,51,-47,12,-84,-50,-70,
    -82,-4,-46,67,40,82,109,17,98,-86,5,-147,-110,-113,-160,0,-110,
    112,5,146,98,86,109,-17,40,-83,-46,-68,-82,4,-50,70,12,82,51,46,
    42,6,10,2,-1,33,29,61,77,49};

    for (uint32_t i = 0; i < RFFT_INPUT_LEN; i++)
    {
        input[i] = 0;
    }
    for (uint32_t i = 0; i < RFFT_INPUT_LEN * 2; i++)
    {
        output[i] = 0;
    }

    input[0] = 10;
    input[1] = 30;
    input[2] = 10;
    input[3] = 30;
    input[4] = -50;
    input[5] = 70;

    EMATH_setFormat(EMATH_CP_FFT, EMATH_32Bit, 5, 0);
    EMATH_transformRFFT((void *)EDMA_getAbsAddrForMultiCore((uint32_t)input), RFFT_INPUT_LEN, (void *)EDMA_getAbsAddrForMultiCore((uint32_t)output));
    EMATH_waitDone();

    for (uint32_t i=0; i<RFFT_INPUT_LEN*2U; i++)
    {
       if (((output[i] - ref[i])>20) || ((output[i] - ref[i])<-20))
       {
           printf("emath_rfft_q31 test wrong!\r\n");
           statusflag = 1;
           break;
       }
   }

   if(statusflag == 0)
   {
       printf("emath_rfft_q31 test ok!\r\n");
   }
}

/**
 * @brief   cfft q15 test
 */
static void Ex_emath_cfft_q15Test(void)
{
    uint32_t  statusflag = 0;
    int16_t output[CFFT_INPUT_LEN * 2]={0};
    int16_t input[CFFT_INPUT_LEN*2]= {0};
    int16_t ref[CFFT_INPUT_LEN*2] = {
    100,0,76,-50,29,-62,-1,-34,10,-3,42,-8,51,-47,12,-84,-50,-70,
    -82,-4,-46,67,40,82,109,17,98,-86,5,-147,-110,-113,-160,0,-110,
    112,5,146,98,86,109,-17,40,-83,-46,-68,-82,4,-50,70,12,82,51,46,
    42,6,10,2,-1,33,29,61,77,49};

    for (uint32_t i = 0; i < CFFT_INPUT_LEN * 2; i++)
    {
        output[i] = 0;
    }

    input[0] = 10;
    input[2] = 30;
    input[4] = 10;
    input[6] = 30;
    input[8] = -50;
    input[10] = 70;

    EMATH_setFormat(EMATH_CP_FFT, EMATH_16Bit, 5, 0);
    EMATH_transformCFFT((void *)EDMA_getAbsAddrForMultiCore((uint32_t)input), CFFT_INPUT_LEN, (void *)EDMA_getAbsAddrForMultiCore((uint32_t)output));
    EMATH_waitDone();

    for(uint32_t i=0; i<CFFT_INPUT_LEN*2U; i++)
    {
       if(((output[i] - ref[i])>20) || ((output[i] - ref[i])<-20))
       {
           printf("emath_cfft_q15 test wrong!\r\n");
           statusflag = 1;
           break;
       }
   }

   if(statusflag == 0)
   {
       printf("emath_cfft_q15 test ok!\r\n");
   }
}

/**
 * @brief   cfft q31 test
 */
static void Ex_emath_cfft_q31Test(void)
{
    uint32_t  statusflag = 0;
    int32_t output[CFFT_INPUT_LEN * 2]={0};
    int32_t input[CFFT_INPUT_LEN*2]={0};
    int32_t ref[CFFT_INPUT_LEN * 2] = {
    100,0,76,-50,29,-62,-1,-34,10,-3,42,-8,51,-47,12,-84,-50,-70,
    -82,-4,-46,67,40,82,109,17,98,-86,5,-147,-110,-113,-160,0,-110,
    112,5,146,98,86,109,-17,40,-83,-46,-68,-82,4,-50,70,12,82,51,46,
    42,6,10,2,-1,33,29,61,77,49};

    for (uint32_t i = 0; i < CFFT_INPUT_LEN; i++)
    {
        input[i] = 0;
    }
    for (uint32_t i = 0; i < CFFT_INPUT_LEN * 2; i++)
    {
        output[i] = 0;
    }

    input[0] = 10;
    input[2] = 30;
    input[4] = 10;
    input[6] = 30;
    input[8] = -50;
    input[10] = 70;

    EMATH_setFormat(EMATH_CP_FFT, EMATH_32Bit, 5, 0);
    EMATH_transformCFFT((void *)EDMA_getAbsAddrForMultiCore((uint32_t)input), RFFT_INPUT_LEN, (void *)EDMA_getAbsAddrForMultiCore((uint32_t)output));
    EMATH_waitDone();

    for (uint32_t i=0; i<CFFT_INPUT_LEN*2U; i++)
    {
       if(((output[i] - ref[i])>20) || ((output[i] - ref[i])<-20))
       {
           printf("emath_cfft_q31 test wrong!\r\n");
           statusflag = 1;
           break;
       }
    }

    if(statusflag == 0)
    {
         printf("emath_cfft_q31 test ok!\r\n");
    }
}

/**
 * @brief   ifft q15 test
 */
static void Ex_emath_ifft_q15Test(void)
{
    uint32_t  statusflag = 0;
    int16_t output[IFFT_INPUT_LEN*2]     = {0};
    int16_t input[IFFT_INPUT_LEN*2] = {
    100,0,76,-50,29,-62,-1,-34,10,-3,42,-8,51,-47,12,-84,-50,-70,-82,-4,-46,67,
    40,82,109,17,98,-86,5,-147,-110,-113,-160,0,-110,113,5,147,98,86,109,-17,40,-83,
    -46,-67,-82,4,-50,70,12,84,51,47,42,8,10,3,-1,34,29,62,76,50};
    int16_t ref[IFFT_INPUT_LEN * 2] ={
     9,0,29,0,9,0,29,0,-51,-1,69,-1,-1,0,-1,0,
     0,-1,0,-1,0,-1,0,-1, 0,-1,0,-1,0,-1,0,-1,
     0,-1,0,-1,0,-1,0,-1, 0,-1,0,-1,0,-1,0,-1,
     0,-1,0,-1,0,-1,0,0,0,-1,0,0,-1,0,-1,0};

    for (uint32_t i = 0; i < IFFT_INPUT_LEN * 2; i++)
    {
        output[i] = 0;
    }

    EMATH_setFormat(EMATH_CP_FFT, EMATH_16Bit, 0, 0);
    EMATH_transformIFFT((void *)EDMA_getAbsAddrForMultiCore((uint32_t)input), IFFT_INPUT_LEN, (void *)EDMA_getAbsAddrForMultiCore((uint32_t)output));
    EMATH_waitDone();

    for(uint32_t i=0; i<IFFT_INPUT_LEN*2U; i++)
    {
       if(((output[i] - ref[i])>10) ||((output[i] - ref[i])<-10))
       {
           printf("emath_ifft_q15 test wrong!\r\n");
           statusflag = 1;
           break;
       }
    }

    if(statusflag == 0)
    {
         printf("emath_ifft_q15 test ok!\r\n");
    }
}

/**
 * @brief   ifft q31 test
 */
static void Ex_emath_ifft_q31Test(void)
{
    uint32_t  statusflag = 0;
    int32_t output[IFFT_INPUT_LEN*2]     = {0};
    int32_t input[IFFT_INPUT_LEN*2] = {
    100,0,76,-50,29,-62,-1,-34,10,-3,42,-8,51,-47,12,-84,-50,-70,-82,-4,-46,67,
    40,82,109,17,98,-86,5,-147,-110,-113,-160,0,-110,113,5,147,98,86,109,-17,40,-83,
    -46,-67,-82,4,-50,70,12,84,51,47,42,8,10,3,-1,34,29,62,76,50};
    int32_t ref[IFFT_INPUT_LEN * 2] ={
     9,0,29,0,9,0,29,0,-51,-1,69,-1,-1,0,-1,0,
     0,-1,0,-1,0,-1,0,-1, 0,-1,0,-1,0,-1,0,-1,
     0,-1,0,-1,0,-1,0,-1, 0,-1,0,-1,0,-1,0,-1,
     0,-1,0,-1,0,-1,0,0,0,-1,0,0,-1,0,-1,0};

    for (uint32_t i = 0; i < IFFT_INPUT_LEN * 2; i++)
    {
        output[i] = 0;
    }

    EMATH_setFormat(EMATH_CP_FFT, EMATH_32Bit, 0, 0);
    EMATH_transformIFFT((void *)EDMA_getAbsAddrForMultiCore((uint32_t)input), IFFT_INPUT_LEN, (void *)EDMA_getAbsAddrForMultiCore((uint32_t)output));
    EMATH_waitDone();

    for(uint32_t i=0; i<IFFT_INPUT_LEN*2U; i++)
    {
       if(((output[i] - ref[i])>10) || ((output[i] - ref[i])<-10))
       {
           printf("emath_ifft_q31 test wrong!\r\n");
           statusflag = 1;
           break;
       }
    }

    if(statusflag == 0)
    {
         printf("emath_ifft_q31 test ok!\r\n");
    }
}
