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
__IO uint32_t  FilterType = SDFM_FILTER_SINC_FAST;
__IO uint32_t  DataFormat = SDFM_DATA_FORMAT_16_BIT;
__IO uint32_t  datasize = SDFM_DATA_FORMAT_32_BIT;
__IO uint32_t  Databuffer[100] = {0};
__IO uint32_t  fifolevel = 0x10;
__IO uint32_t  errorflag = 0;
__IO uint32_t  clksel = 0;
__IO uint32_t  sdfmflag = 0;
__IO uint32_t  count = 100;
__IO uint32_t  countnumber = 0;

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static uint32_t SDFM_sdfm_fifo_init(void);
static void SDFM_FIFO_SDFM_DR_1_Handler(void);
static void SDFM_GPIO_Init(GPIO_TypeDef *port, GPIO_PinNum pin);

#if 0
static void SDFM_DR_1_Handler(void);
static void SDFM_DR_2_Handler(void);
static void SDFM_DR_3_Handler(void);
static void SDFM_DR_4_Handler(void);
static void SDFM_FIFO_SDFM_DR_2_Handler(void);
static void SDFM_FIFO_SDFM_DR_3_Handler(void);
static void SDFM_FIFO_SDFM_DR_4_Handler(void);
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
    printf("SDFM example 2 primary fifo data!\n");

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(SDFM1_DR_1_IRQn, &SDFM_FIFO_SDFM_DR_1_Handler);
    /* Enable the AWK interrupt signals. Enable global interrupts.*/
    Interrupt_enable(SDFM1_DR_1_IRQn);

    /*SDFM init*/
    SDFM_sdfm_fifo_init();

    /*GPIO init*/
    SDFM_GPIO_Init(GPIOA,GPIO_PIN_16);
    SDFM_GPIO_Init(GPIOA,GPIO_PIN_17);

    /* Loop indefinitely */
    sdfmflag = 1;

    while(sdfmflag == 1) {;}

    return 0;
}

/**
  * @brief   SDFM  Init function
  */
static uint32_t SDFM_sdfm_fifo_init(void)
{
    /* config filter */
    SDFM_setFilterType(sdfm,(SDFM_FilterNumber)FilterChannel,(SDFM_Filter)FilterType);
    SDFM_setFilterOverSamplingRatio(sdfm,(SDFM_FilterNumber)FilterChannel,31);
    SDFM_setOutputDataFormat(sdfm,(SDFM_FilterNumber)FilterChannel,(SDFM_OutputDataFormat)DataFormat);
    SDFM_setFIFOInterruptLevel(sdfm,(SDFM_FilterNumber)FilterChannel,fifolevel);
    SDFM_setDataReadyInterruptSource(sdfm,(SDFM_FilterNumber)FilterChannel,SDFM_DATA_READY_SOURCE_FIFO);

    SDFM_selectClockSource(sdfm,(SDFM_FilterNumber)FilterChannel,SDFM_CLK_SOURCE_CHANNEL_CLK);
    SDFM_enableInterrupt(sdfm,(SDFM_FilterNumber)FilterChannel,SDFM_FIFO_INTERRUPT);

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

#if 0
/**
  * @brief   SDFM DR 1  Handler function
  */
static void SDFM_DR_1_Handler(void)
{
  uint32_t data;
  SDFM_clearInterruptFlag(sdfm,SDFM_AF1);
  if(countnumber<=count)
  {
     if(datasize == SDFM_DATA_FORMAT_32_BIT)
     {
         data = SDFM_getFilterData(sdfm,SDFM_FILTER_1);
         Databuffer[countnumber] = data;
         countnumber = countnumber +1;
     }else{
         data = SDFM_getFilterData(sdfm,SDFM_FILTER_1);
         Databuffer[countnumber] = data;
         countnumber = countnumber +1;
     }
  }
  else {
     countnumber = 0;
     sdfmflag  = 0;
     Interrupt_enable(SDFM1_DR_1_IRQn);
     Interrupt_enable(SDFM2_DR_1_IRQn);
     SDFM_disableInterrupt(sdfm,SDFM_FILTER_1,SDFM_DATA_FILTER_ACKNOWLEDGE_INTERRUPT);
  }
}

/**
  * @brief   SDFM DR 2 Handler function
  */
static void SDFM_DR_2_Handler(void)
{
  uint32_t data;
  uint32_t countnumber = 0;
  SDFM_clearInterruptFlag(sdfm,SDFM_AF2);
  if(countnumber<=count)
  {

     if(datasize == SDFM_DATA_FORMAT_32_BIT)
     {
         data = SDFM_getFilterData(sdfm,SDFM_FILTER_2);
         Databuffer[countnumber] = data;
         countnumber = countnumber +1;
     }else{

         data = SDFM_getFilterData(sdfm,SDFM_FILTER_2);
         Databuffer[countnumber] = data;
         countnumber = countnumber +1;
     }
  }
  else {
     countnumber = 0;
     sdfmflag  = 0;
     Interrupt_enable(SDFM1_DR_2_IRQn);
     Interrupt_enable(SDFM2_DR_2_IRQn);
     SDFM_disableInterrupt(sdfm,SDFM_FILTER_2,SDFM_DATA_FILTER_ACKNOWLEDGE_INTERRUPT);
  }
}


/**
  * @brief   SDFM DR 3 Handler function
  */
static void SDFM_DR_3_Handler(void)
{
  uint32_t data;
  uint32_t countnumber = 0;
  SDFM_clearInterruptFlag(sdfm,SDFM_AF3);

  if(countnumber<=count)
  {
      if(datasize == SDFM_DATA_FORMAT_32_BIT)
     {
         data = SDFM_getFilterData(sdfm,SDFM_FILTER_3);
         Databuffer[countnumber] = data;
         countnumber = countnumber +1;
     }else{

         data = SDFM_getFilterData(sdfm,SDFM_FILTER_3);
         Databuffer[countnumber] = data;
         countnumber = countnumber +1;
     }
  }
  else {
    countnumber = 0;
    sdfmflag  = 0;
    Interrupt_enable(SDFM1_DR_3_IRQn);
    Interrupt_enable(SDFM2_DR_3_IRQn);
    SDFM_disableInterrupt(sdfm,SDFM_FILTER_3,SDFM_DATA_FILTER_ACKNOWLEDGE_INTERRUPT);
  }
}

/**
  * @brief   SDFM DR 4 Handler function
  */
static void SDFM_DR_4_Handler(void)
{
  uint32_t data;
  uint32_t countnumber = 0;
  SDFM_clearInterruptFlag(sdfm,SDFM_AF4);

  if(countnumber<=count)
  {
      if(datasize == SDFM_DATA_FORMAT_32_BIT)
     {
         data = SDFM_getFilterData(sdfm,SDFM_FILTER_4);
         Databuffer[countnumber] = data;
         countnumber = countnumber +1;
     }else{

         data = SDFM_getFilterData(sdfm,SDFM_FILTER_4);
         Databuffer[countnumber] = data;
         countnumber = countnumber +1;
     }
  }
  else {
    countnumber = 0;
    sdfmflag  = 0;
    Interrupt_enable(SDFM1_DR_4_IRQn);
    Interrupt_enable(SDFM2_DR_4_IRQn);
    SDFM_disableInterrupt(sdfm,SDFM_FILTER_4,SDFM_DATA_FILTER_ACKNOWLEDGE_INTERRUPT);
  }
}

#endif
/**
  * @brief   SDFM FIFO DR 1 function
  */
static void SDFM_FIFO_SDFM_DR_1_Handler(void)
{
  uint32_t data;
  uint32_t fifolevel1 = 0;

  SDFM_clearInterruptFlag(sdfm,SDFM_SDFFINT1);

  fifolevel1 = (READ_REG(sdfm->SDFIFOCTL1.WORDVAL)>>6)&0x1f;
  if(fifolevel1 == fifolevel)
  {
      errorflag = 0;
  }else{
      errorflag = 1;
  }

  if(countnumber<=count)
  {

      if(datasize == SDFM_DATA_FORMAT_32_BIT)
     {
         for(uint32_t i =0;i<fifolevel;i++)
         {
             data = SDFM_getFIFOData(sdfm,SDFM_FILTER_1);
             Databuffer[countnumber] = data;
             countnumber = countnumber +1;
         }

     }else{
         for(uint32_t i =0;i<fifolevel;i++)
          {
             data = SDFM_getFIFOData(sdfm,SDFM_FILTER_1);
             Databuffer[countnumber] = data;
             countnumber = countnumber +1;
          }
     }
  }
  else {
     countnumber = 0;
     sdfmflag  = 0;
     Interrupt_enable(SDFM1_DR_1_IRQn);
     Interrupt_enable(SDFM2_DR_1_IRQn);
     SDFM_disableInterrupt(sdfm,SDFM_FILTER_1,SDFM_FIFO_INTERRUPT);
  }
}

#if 0
/**
  * @brief    SDFM FIFO DR 2 function
  */
static void SDFM_FIFO_SDFM_DR_2_Handler(void)
{
  uint32_t data;
  uint32_t fifolevel1 = 0;
  uint32_t countnumber = 0;

  fifolevel1 = (READ_REG(sdfm->SDFIFOCTL2.WORDVAL)>>6)&0x1f;
  if(fifolevel1 == fifolevel)
  {
      errorflag = 0;
  }else{
      errorflag = 1;
  }

  SDFM_clearInterruptFlag(sdfm,SDFM_SDFFINT2);

  if(countnumber<=count)
  {
     if(datasize == SDFM_DATA_FORMAT_32_BIT)
     {
         for(int i =0;i<fifolevel;i++)
          {
             data = SDFM_getFIFOData(sdfm,SDFM_FILTER_2);
             Databuffer[countnumber] = data;
             countnumber = countnumber +1;
          }
     }else{
          for(int i =0;i<fifolevel;i++)
          {
             data = SDFM_getFIFOData(sdfm,SDFM_FILTER_2);
             Databuffer[countnumber] = data;
             countnumber = countnumber +1;
          }
     }
  }
  else {
     countnumber = 0;
     sdfmflag  = 0;
     Interrupt_enable(SDFM1_DR_2_IRQn);
     Interrupt_enable(SDFM2_DR_2_IRQn);
     SDFM_disableInterrupt(sdfm,SDFM_FILTER_2,SDFM_FIFO_INTERRUPT);
  }
}

/**
  * @brief   SDFM FIFO DR 3 function
  */
static void SDFM_FIFO_SDFM_DR_3_Handler(void)
{
  uint32_t data;
  uint32_t fifolevel1 = 0;
  uint32_t countnumber = 0;

  fifolevel1 = (READ_REG(sdfm->SDFIFOCTL3.WORDVAL)>>6)&0x1f;
  if(fifolevel1 == fifolevel)
  {
      errorflag = 0;
  }else{
      errorflag = 1;
  }

  SDFM_clearInterruptFlag(sdfm,SDFM_SDFFINT3);

  if(countnumber<=count)
  {
      if(datasize == SDFM_DATA_FORMAT_32_BIT)
     {
          for(int i =0;i<fifolevel;i++)
          {
             data = SDFM_getFIFOData(sdfm,SDFM_FILTER_3);
             Databuffer[countnumber] = data;
             countnumber = countnumber +1;
          }
     }else{
          for(int i =0;i<fifolevel;i++)
          {
             data = SDFM_getFIFOData(sdfm,SDFM_FILTER_3);
             Databuffer[countnumber] = data;
             countnumber = countnumber +1;
          }
     }
  }
  else {
    countnumber = 0;
    sdfmflag  = 0;
    Interrupt_enable(SDFM1_DR_3_IRQn);
    Interrupt_enable(SDFM2_DR_3_IRQn);
    SDFM_disableInterrupt(sdfm,SDFM_FILTER_3,SDFM_FIFO_INTERRUPT);
  }
}

/**
  * @brief   SDFM FIFO DR 4 function
  */
static void SDFM_FIFO_SDFM_DR_4_Handler(void)
{
  uint32_t data;
  uint32_t fifolevel1 = 0;
  uint32_t countnumber = 0;

  fifolevel1 = (READ_REG(sdfm->SDFIFOCTL4.WORDVAL)>>6)&0x1f;
  if(fifolevel1 == fifolevel)
  {
      errorflag = 0;
  }else{
      errorflag = 1;
  }

  SDFM_clearInterruptFlag(sdfm,SDFM_SDFFINT4);

  if(countnumber<=count)
  {
      if(datasize == SDFM_DATA_FORMAT_32_BIT)
     {
          for(int i =0;i<fifolevel;i++)
          {
             data = SDFM_getFIFOData(sdfm,SDFM_FILTER_4);
             Databuffer[countnumber] = data;
             countnumber = countnumber +1;
          }
     }else{
          for(int i =0;i<fifolevel;i++)
          {
             data = SDFM_getFIFOData(sdfm,SDFM_FILTER_4);
             Databuffer[countnumber] = data;
             countnumber = countnumber +1;
          }
     }
  }
  else {
    countnumber = 0;
    sdfmflag  = 0;
    Interrupt_enable(SDFM1_DR_4_IRQn);
    Interrupt_enable(SDFM2_DR_4_IRQn);
    SDFM_disableInterrupt(sdfm,SDFM_FILTER_4,SDFM_FIFO_INTERRUPT);
  }
}

/**
  * @brief   SDFM FIFO ERR function
  */
static void SDFM_FIFO_SDFM_ERR_Handler(SDFM_TypeDef* sdfm)
{
   uint32_t data;
   for(int countnumber1=0;countnumber1<10;countnumber1++)
   {
     for(int i =0;i<16;i++)
      {
         data = SDFM_getFIFOData(sdfm,SDFM_FILTER_1);
         Databuffer[countnumber1] = data;
         countnumber1 = countnumber1 +1;
      }
   }
   SDFM_clearInterruptFlag(sdfm,SDFM_SDFFOVF1);
   SDFM_clearInterruptFlag(sdfm,SDFM_SDFFOVF2);
   SDFM_clearInterruptFlag(sdfm,SDFM_SDFFOVF3);
   SDFM_clearInterruptFlag(sdfm,SDFM_SDFFOVF4);
}
#endif


