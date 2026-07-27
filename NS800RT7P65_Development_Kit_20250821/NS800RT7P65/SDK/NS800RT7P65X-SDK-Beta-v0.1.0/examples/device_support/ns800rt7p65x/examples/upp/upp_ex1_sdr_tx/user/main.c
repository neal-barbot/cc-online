/**
 * @file       main.c
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/07/08
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/07/08|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)

#define LINE_CNT             8U
#define BYTE_CNT             64U
#define WIN_CNT              4U
#define WIN_BYTE_CNT         512U
#define WIN_WORD_CNT         128U
#define UPP_TX_MSGRAM_SIZE   512U

#define SDR_INTERLEAVE_ENABLE    0U


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t eowCount         = 0;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void setupUPPPinmux(void);
void UPP_Handler (void);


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
    /*
     * Board Initialization
     * Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(UPP_IRQn, UPP_Handler);
    /* Enable the interrupt signals. Enable global interrupts. */
    Interrupt_enable(UPP_IRQn);

    /* Setup UPP Pinmux. */
    setupUPPPinmux();
    /* Issue Soft Reset(internal) to uPP. */
    UPP_performSoftReset(UPP);

    /* Initialize Tx MSG RAM. */
    for(uint32_t i = 0; i < UPP_TX_MSGRAM_SIZE; i+=4)
    {
        TYPE32(UPP_CPU_TX_MSGRAM_STARTADDR + i) = 0xAAAAAAAA;
    }

    /* Configure uPP for Transmission. */
    UPP_setTxClockDivider(UPP, 0x1);
    UPP_setClockPolarity(UPP, UPP_CLK_NOT_INVERTED);
    UPP_setOperationMode(UPP, UPP_TRANSMIT_MODE);
    UPP_setDataRate(UPP, UPP_DATA_RATE_SDR);
#if (SDR_INTERLEAVE_ENABLE == 1U)
    UPP_setTxSDRInterleaveMode(UPP, UPP_TX_SDR_INTERLEAVE_ENABLE);
#endif
    UPP_setTxIdleValue(UPP, 0x0000);

    /* Enable EOW Interrupts. */
    UPP_enableInterrupt(UPP, UPP_INT_CHI_END_OF_WINDOW);
    UPP_enableGlobalInterrupt(UPP);
    /* Enable uPP Module. */
    UPP_enableModule(UPP);
    /* Setup DMA Channel. */
    UPP_DMADescriptor dmaDesc;
#if (SDR_INTERLEAVE_ENABLE == 0U)
    dmaDesc.addr       = UPP_DMA_TX_MSGRAM_STARTADDR;
    dmaDesc.lineCount  = LINE_CNT;
    dmaDesc.byteCount  = BYTE_CNT;
    dmaDesc.lineOffset = BYTE_CNT;
    UPP_setDMADescriptor(UPP, UPP_DMA_CHANNEL_I, &dmaDesc);
#else
    dmaDesc.addr       = UPP_DMA_TX_MSGRAM_STARTADDR;
    dmaDesc.lineCount  = LINE_CNT/2;
    dmaDesc.byteCount  = BYTE_CNT;
    dmaDesc.lineOffset = BYTE_CNT;
    UPP_setDMADescriptor(UPP, UPP_DMA_CHANNEL_I, &dmaDesc);

    dmaDesc.addr       = UPP_DMA_TX_MSGRAM_STARTADDR+WIN_BYTE_CNT;
    dmaDesc.lineCount  = LINE_CNT/2;
    dmaDesc.byteCount  = BYTE_CNT;
    dmaDesc.lineOffset = BYTE_CNT;
    UPP_setDMADescriptor(UPP, UPP_DMA_CHANNEL_Q, &dmaDesc);
#endif
    /* Debug information printing */
    printf("UPP example 1 sdr tx start!\n");

    while(eowCount < WIN_CNT);

    /* Disable uPP to stop transmission after expected window count is reached. */
    UPP_disableModule(UPP);

    printf("UPP example 1 sdr tx over!\n");

    /* Loop indefinitely */
    while (1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(1000);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(1000);
    }
}

void UPP_Handler (void)
{
    UPP_DMADescriptor txDesc;

    if (UPP_isInterruptGenerated(UPP) == true)
    {
        /* Check for EOW Interrupt Flag. */
        if ((UPP_getInterruptStatus(UPP) & UPP_INT_CHI_END_OF_WINDOW) != 0x0000)
        {
            eowCount++;

            if(eowCount < WIN_CNT)
            {
                for(uint32_t i = 0; i < UPP_TX_MSGRAM_SIZE; i+=4)
                {
#if (SDR_INTERLEAVE_ENABLE == 0U)
                    if(eowCount == 1)
                        TYPE32(UPP_CPU_TX_MSGRAM_STARTADDR + i) = 0x55555555;
                    else if(eowCount == 2)
                        TYPE32(UPP_CPU_TX_MSGRAM_STARTADDR + i) = 0x11223344;
                    else if(eowCount == 3)
                        TYPE32(UPP_CPU_TX_MSGRAM_STARTADDR + i) = 0x55667788;
#else
                    if(eowCount == 1)
                        TYPE32(UPP_CPU_TX_MSGRAM_STARTADDR + i) = 0x55555555;
                    else if(eowCount == 2)
                    {
                        if(i<256)
                            TYPE32(UPP_CPU_TX_MSGRAM_STARTADDR + i) = 0x22442244;
                        else
                            TYPE32(UPP_CPU_TX_MSGRAM_STARTADDR + i) = 0x11331133;
                    }
                    else if(eowCount == 3)
                    {
                        if(i<256)
                            TYPE32(UPP_CPU_TX_MSGRAM_STARTADDR + i) = 0x66886688;
                        else
                            TYPE32(UPP_CPU_TX_MSGRAM_STARTADDR + i) = 0x55775577;
                    }
#endif
                }
                /* Wait UPP Receiver Processing Completed. */
                Delay_us(20);
#if (SDR_INTERLEAVE_ENABLE == 0U)
                txDesc.addr       = UPP_DMA_TX_MSGRAM_STARTADDR;
                txDesc.lineCount  = LINE_CNT;
                txDesc.byteCount  = BYTE_CNT;
                txDesc.lineOffset = BYTE_CNT;
                UPP_setDMADescriptor(UPP, UPP_DMA_CHANNEL_I, &txDesc);
#else
                txDesc.addr       = UPP_DMA_TX_MSGRAM_STARTADDR;
                txDesc.lineCount  = LINE_CNT/2;
                txDesc.byteCount  = BYTE_CNT;
                txDesc.lineOffset = BYTE_CNT;
                UPP_setDMADescriptor(UPP, UPP_DMA_CHANNEL_I, &txDesc);

                txDesc.addr       = UPP_DMA_TX_MSGRAM_STARTADDR+WIN_BYTE_CNT;
                txDesc.lineCount  = LINE_CNT/2;
                txDesc.byteCount  = BYTE_CNT;
                txDesc.lineOffset = BYTE_CNT;
                UPP_setDMADescriptor(UPP, UPP_DMA_CHANNEL_Q, &txDesc);
#endif
            }

            /* Clear the status of EOW Interrupt. */
            UPP_clearInterruptStatus(UPP, UPP_INT_CHI_END_OF_WINDOW);
        }
    }
    /* Clear Global Interrupt. */
    UPP_clearGlobalInterruptStatus(UPP);
}

/**
 * @brief   UPP Pinmux Setup
 */
void setupUPPPinmux (void)
{
    /* Disable analog mode for uPP pins. */
    GPIO_setAnalogMode(GPIO_10, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_11, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_12, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_13, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_14, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_15, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_16, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_17, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_18, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_19, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_20, GPIO_ANALOG_DISABLED);
    GPIO_setAnalogMode(GPIO_21, GPIO_ANALOG_DISABLED);
    /* Disable pull up for uPP pins. */
    GPIO_setPadConfig(GPIO_10, GPIO_PIN_TYPE_STD);
    GPIO_setPadConfig(GPIO_11, GPIO_PIN_TYPE_STD);
    GPIO_setPadConfig(GPIO_12, GPIO_PIN_TYPE_STD);
    GPIO_setPadConfig(GPIO_13, GPIO_PIN_TYPE_STD);
    GPIO_setPadConfig(GPIO_14, GPIO_PIN_TYPE_STD);
    GPIO_setPadConfig(GPIO_15, GPIO_PIN_TYPE_STD);
    GPIO_setPadConfig(GPIO_16, GPIO_PIN_TYPE_STD);
    GPIO_setPadConfig(GPIO_17, GPIO_PIN_TYPE_STD);
    GPIO_setPadConfig(GPIO_18, GPIO_PIN_TYPE_STD);
    GPIO_setPadConfig(GPIO_19, GPIO_PIN_TYPE_STD);
    GPIO_setPadConfig(GPIO_20, GPIO_PIN_TYPE_STD);
    GPIO_setPadConfig(GPIO_21, GPIO_PIN_TYPE_STD);
    /* Setup async mode for uPP pins. */
    GPIO_setQualificationMode(GPIO_10, GPIO_QUAL_ASYNC);
    GPIO_setQualificationMode(GPIO_11, GPIO_QUAL_ASYNC);
    GPIO_setQualificationMode(GPIO_12, GPIO_QUAL_ASYNC);
    GPIO_setQualificationMode(GPIO_13, GPIO_QUAL_ASYNC);
    GPIO_setQualificationMode(GPIO_14, GPIO_QUAL_ASYNC);
    GPIO_setQualificationMode(GPIO_15, GPIO_QUAL_ASYNC);
    GPIO_setQualificationMode(GPIO_16, GPIO_QUAL_ASYNC);
    GPIO_setQualificationMode(GPIO_17, GPIO_QUAL_ASYNC);
    GPIO_setQualificationMode(GPIO_18, GPIO_QUAL_ASYNC);
    GPIO_setQualificationMode(GPIO_19, GPIO_QUAL_ASYNC);
    GPIO_setQualificationMode(GPIO_20, GPIO_QUAL_ASYNC);
    GPIO_setQualificationMode(GPIO_21, GPIO_QUAL_ASYNC);
    /* Configure uPP pins. */
    GPIO_setPinConfig(GPIO_10_UPP_WAIT);
    GPIO_setPinConfig(GPIO_11_UPP_START);
    GPIO_setPinConfig(GPIO_12_UPP_ENA);
    GPIO_setPinConfig(GPIO_13_UPP_D7);
    GPIO_setPinConfig(GPIO_14_UPP_D6);
    GPIO_setPinConfig(GPIO_15_UPP_D5);
    GPIO_setPinConfig(GPIO_16_UPP_D4);
    GPIO_setPinConfig(GPIO_17_UPP_D3);
    GPIO_setPinConfig(GPIO_18_UPP_D2);
    GPIO_setPinConfig(GPIO_19_UPP_D1);
    GPIO_setPinConfig(GPIO_20_UPP_D0);
    GPIO_setPinConfig(GPIO_21_UPP_CLK);
}
