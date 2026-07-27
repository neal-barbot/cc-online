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


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint8_t edma_memsrc[512] __attribute__((aligned(512)));
uint8_t edma_memdst[512] __attribute__((aligned(512)));


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void EDMA_sramtosram (DMAMUX_TypeDef *dmamux, EDMA_TypeDef *edma);
static void EDMA1_CH0_handler(void);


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
    printf("EDMA example 1!\n");
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration.  */
    Interrupt_register(EDMA1_CH0_IRQn, &EDMA1_CH0_handler);
    /* Enable the LIN1 interrupt signals. Enable global interrupts. */
    Interrupt_enable(EDMA1_CH0_IRQn);
    /* DMA initialize. */
    EDMA_initialize(EDMA1);
    /* DMA sram to sram transfer. */
    EDMA_sramtosram(DMAMUX1, EDMA1);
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
  * @brief   EDMA sram to sram transfer function
  */
static void EDMA_sramtosram (DMAMUX_TypeDef *dmamux, EDMA_TypeDef *edma)
{
    uint8_t channel = 0;

    EDMA_CommonConfig edma_config = {.enableContinuousLinkMode = 0,
                                     .enableHaltOnError = 1,
                                     .enableRoundRobinChnArbitration = 0,
                                     .enableRoundRobinGrpArbitration = 0,
                                     .enableDebugMode = 0,
                                     .enableEmlm = 0
                                    };

    EDMA_TransferConfig edma_trans_config = {.channel = channel,
                                             .srcAddr = EDMA_getAbsAddrForMultiCore((uint32_t)edma_memsrc),
                                             .destAddr = EDMA_getAbsAddrForMultiCore((uint32_t)edma_memdst),
                                             .srcTransferSize  = EDMA_TRANSFERSIZE4BYTES,
                                             .destTransferSize = EDMA_TRANSFERSIZE4BYTES,
                                             .srcOffset = 4,
                                             .destOffset = 4,
                                             .minorLoopBytes = 256,
                                             .majorLoopCounts = 1,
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
    DMAMUX_setSource(dmamux, channel, DMAMUX1_ADCA1_REQ);
    DMAMUX_enableAlwaysOn(dmamux, channel);
    DMAMUX_enableChannel(dmamux, channel);

    EDMA_configModule(edma, &edma_config);
    EDMA_configChannel(edma, &edma_trans_config);
    if (edma_trans_config.startMode)
    {
        EDMA_startTransfer(edma, channel);
    }
    else
    {
        EDMA_startTransfersoft(edma, channel);
    }
}

/**
  * @brief   EDMA1 channel 0 interrupt callback
  */
static void EDMA1_CH0_handler(void)
{
    EDMA_clearChannelStatusDoneFlags(EDMA1, 0);
    EDMA_clearChannelStatusIntFlags(EDMA1, 0);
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
