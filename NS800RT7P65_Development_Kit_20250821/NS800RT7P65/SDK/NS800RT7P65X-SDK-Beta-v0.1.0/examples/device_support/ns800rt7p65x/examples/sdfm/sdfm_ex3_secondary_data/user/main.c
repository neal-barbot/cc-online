/**
 * @file       main.c
 * @author     bilang.xiong
 * @version    v1.0
 * @date       2025/05/20
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0|bilang.xiong|2025/05/20|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)


/*******************************************************************************
 * Variables
 ******************************************************************************/
SDFM_TypeDef* sdfm = SDFM1;
__IO uint32_t  FilterChannel = SDFM_FILTER_1;
__IO uint32_t  FilterFlagCevt = SDFM_FLT1_FLG_CEVT1;
__IO uint32_t  FilterType = SDFM_FILTER_SINC_FAST;
__IO uint32_t  DataFormat = SDFM_DATA_FORMAT_16_BIT;
__IO uint32_t  datasize = SDFM_DATA_FORMAT_32_BIT;
__IO uint32_t  Databuffer[100] = {0};
__IO uint32_t  fifolevel = 0;
__IO uint32_t  errorflag = 0;
__IO uint32_t  clksel = 0;
__IO uint32_t  sdfmflag = 0;
__IO uint32_t  count = 100;
__IO uint32_t  countnumber = 0;
__IO uint32_t  seltestmode = 0;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static uint32_t SDFM_sdfm_init(void);
static void SDFM_FLT_FLG_CEVT_ERR_Handler(void);
static void SDFM_GPIO_Init(GPIO_TypeDef *port, GPIO_PinNum pin);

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

    /*GPIO init*/
    SDFM_GPIO_Init(GPIOA,GPIO_PIN_16);
    SDFM_GPIO_Init(GPIOA,GPIO_PIN_17);
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    /* Debug information printing */
    printf("SDFM example 3 secondary data!\n");

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(SDFM1_ERR_IRQn, &SDFM_FLT_FLG_CEVT_ERR_Handler);
    /* Enable the AWK interrupt signals. Enable global interrupts.*/
    Interrupt_enable(SDFM1_ERR_IRQn);

    countnumber = 0;
    /* Loop indefinitely */
    sdfmflag = 1;

    /*SDFM init*/
    SDFM_sdfm_init();




    while(sdfmflag == 1) {;}
    sdfmflag = 1;

    return 0;
}

/**
  * @brief   SDFM  Init function
  */
static uint32_t SDFM_sdfm_init(void)
{
    /* config primary filter */
    SDFM_setFilterType(sdfm,(SDFM_FilterNumber)FilterChannel,(SDFM_Filter)FilterType);
    SDFM_setFilterOverSamplingRatio(sdfm,(SDFM_FilterNumber)FilterChannel,31);
    SDFM_setOutputDataFormat(sdfm,(SDFM_FilterNumber)FilterChannel,(SDFM_OutputDataFormat)DataFormat);
    SDFM_selectClockSource(sdfm,(SDFM_FilterNumber)FilterChannel,SDFM_CLK_SOURCE_CHANNEL_CLK);

    /* config secondary filter */
    SDFM_setupModulatorClock(sdfm,(SDFM_FilterNumber)FilterChannel,0x00);
    SDFM_setComparatorFilterType(sdfm,(SDFM_FilterNumber)FilterChannel,SDFM_FILTER_SINC_FAST);
    SDFM_setCompFilterOverSamplingRatio(sdfm,(SDFM_FilterNumber)FilterChannel,31);
    SDFM_selectCompEventSource(sdfm,(SDFM_FilterNumber)FilterChannel,SDFM_COMP_EVENT_1,SDFM_COMP_EVENT_SRC_COMPH1_L1);


      /* enable fliter interrupt */
    SDFM_enableInterrupt(sdfm,(SDFM_FilterNumber)FilterChannel,SDFM_LOW_LEVEL_THRESHOLD_INTERRUPT);

    /* set throd value*/
    SDFM_setCompFilterHighThreshold(sdfm,(SDFM_FilterNumber)FilterChannel,0x10);
    SDFM_setCompFilterLowThreshold(sdfm,(SDFM_FilterNumber)FilterChannel,0x5);

    /* config fliter interrupt */
    SDFM_enableComparator(sdfm,(SDFM_FilterNumber)FilterChannel);
    SDFM_enableFilter(sdfm,(SDFM_FilterNumber)FilterChannel);
    SDFM_enableFIFOBuffer(sdfm,(SDFM_FilterNumber)FilterChannel);
    SDFM_enableMainFilter(sdfm);


        /* enable MIE*/
    SET_BIT(sdfm->SDCTL.WORDVAL,1<<13);



    return 0;
}

/**
  * @brief   SDFM GPIO Init function
  */
static void SDFM_GPIO_Init(GPIO_TypeDef *port, GPIO_PinNum pin)
{
    GPIO_setAnalogMode(port,pin, GPIO_ANALOG_DISABLED);
    GPIO_setPadConfig(port,pin, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(port,pin, GPIO_QUAL_SYNC);
    GPIO_setQualificationPeriod(port,pin, GPIO_SMP_SYSCLK_DIV_1);
    GPIO_setDirectionMode(port,pin, GPIO_DIR_MODE_IN);
}

/**
  * @brief   SDFM DR 1  Handler function
  */
static void SDFM_FLT_FLG_CEVT_ERR_Handler(void)
{
    if (countnumber <= count)
    {
           Databuffer[countnumber] = SDFM_getComparatorSincData(sdfm,(SDFM_FilterNumber)FilterChannel);
           countnumber = countnumber + 1;
           Delay_us(50);
    }else{
           countnumber = 0;
           sdfmflag  = 0;
           SDFM_disableInterrupt(sdfm,(SDFM_FilterNumber)FilterChannel,SDFM_LOW_LEVEL_THRESHOLD_INTERRUPT);
           SDFM_clearInterruptFlag(sdfm,(SDFM_IntClrNum)FilterFlagCevt);
    }

}
