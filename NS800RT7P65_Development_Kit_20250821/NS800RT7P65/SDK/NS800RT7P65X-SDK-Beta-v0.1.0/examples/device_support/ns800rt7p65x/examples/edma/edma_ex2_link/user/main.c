/**
 * @file       main.c
 * @author     yangjun
 * @version    v1.0.0
 * @date       2025/05/20
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2025/05/20|create this file.
 * <h2><center>&copy; Copyright (c) 2024 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)
#define EDMA_LINK_END_CHN  (7UL)


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint8_t edma_memsrc[512] __attribute__((aligned(512)));
uint8_t edma_memdst[512] __attribute__((aligned(512)));


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void EDMA_linkrise (DMAMUX_TypeDef *dmamux, EDMA_TypeDef *edma);
static void EDMA1_CH7_handler(void);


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
    printf("EDMA example 2!\n");
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration.  */
    Interrupt_register(EDMA1_CH7_IRQn, &EDMA1_CH7_handler);
    /* Enable the LIN1 interrupt signals. Enable global interrupts. */
    Interrupt_enable(EDMA1_CH7_IRQn);
    /* DMA initialize. */
    EDMA_initialize(EDMA1);
    /* DMA link transfer. */
    EDMA_linkrise(DMAMUX1, EDMA1);
    /* Loop indefinitely */
    while (1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(100);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(100);
    }
}

/**
  * @brief   EDMA link function
  */
static void EDMA_linkrise (DMAMUX_TypeDef *dmamux, EDMA_TypeDef *edma)
{
    uint8_t endChn = EDMA_LINK_END_CHN;
    uint8_t startChn = 0;

    EDMA_CommonConfig edma_config = {.enableContinuousLinkMode = 0,
                                     .enableHaltOnError = 1,
                                     .enableRoundRobinChnArbitration = 0,
                                     .enableRoundRobinGrpArbitration = 0,
                                     .enableDebugMode = 0,
                                     .enableEmlm = 0
                                    };

    EDMA_TransferConfig edma_trans_config = {.channel = startChn,
                                             .srcAddr = EDMA_getAbsAddrForMultiCore((uint32_t)edma_memsrc),
                                             .destAddr = EDMA_getAbsAddrForMultiCore((uint32_t)edma_memdst),
                                             .srcTransferSize  = EDMA_TRANSFERSIZE4BYTES,
                                             .destTransferSize = EDMA_TRANSFERSIZE4BYTES,
                                             .srcOffset = 4,
                                             .destOffset = 4,
                                             .minorLoopBytes = 4,
                                             .majorLoopCounts = 8,
                                             .slast = 0,
                                             .dlast = 0,
                                             .enMajorInt = 1,
                                             .enDreq = 1,
                                             .enTrigger = 0,
                                             .enErrInt = 1,
                                             .startMode = 1
                                            };

    for (uint16_t i = 0; i < 256; i ++)
    {
        edma_memsrc[i] = i;
    }

    for (uint16_t i = 0; i < 256; i ++)
    {
        edma_memdst[i] = 0;
    }

    DMAMUX_configModule(dmamux);
    /* In this example: select request source is anyone, but must be set always-on function */
    DMAMUX_setSource(dmamux, startChn, DMAMUX1_ADCA1_REQ);
    EDMA_configModule(edma, &edma_config);


    for(unsigned int i = startChn; i <= endChn; i ++)
    {
        edma_trans_config.channel = i;
        DMAMUX_enableAlwaysOn(dmamux, i);
        DMAMUX_enableChannel(dmamux, i);
        EDMA_configChannel(edma, &edma_trans_config);
        edma_trans_config.srcAddr  += 32;
        edma_trans_config.destAddr += 32;
    }

    for (uint8_t i = startChn; i < endChn; i ++)
    {
        EDMA_setChannelLink(edma, i, EDMA_MINORLINK, i + 1);
    }

    for (uint8_t i = startChn; i < endChn; i++)
    {
        EDMA_setChannelLink(edma, i, EDMA_MAJORLINK, i + 1);
    }
    if (edma_trans_config.startMode)
    {
        EDMA_startTransfer(edma, startChn);
    }
    else
    {
        EDMA_startTransfersoft(edma, startChn);
    }
}

/**
  * @brief   EDMA1 channel 7 interrupt callback
  */
static void EDMA1_CH7_handler(void)
{
    EDMA_clearChannelStatusDoneFlags(EDMA1, 7);
    EDMA_clearChannelStatusIntFlags(EDMA1, 7);
    /* To ensure data consistency */
    SCB_InvalidateDCache_by_Addr(edma_memdst, 256);
    if (memcmp(edma_memsrc, edma_memdst, 256))
    {
        printf("EDMA verify data error!\n");
    }
    else
    {
        printf("EDMA verify data success!\n");
    }
}
