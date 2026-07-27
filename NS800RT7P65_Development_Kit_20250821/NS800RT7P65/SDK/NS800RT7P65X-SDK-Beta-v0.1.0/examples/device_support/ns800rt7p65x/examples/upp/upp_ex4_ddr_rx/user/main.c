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
#define WIN_BYTE_CNT         256U
#define WIN_DWORD_CNT        128U
#define UPP_RX_MSGRAM_SIZE   512U

#define ESTOP0             __asm("BKPT #0")

#ifndef MPU_INVALIDATE_DCACHE
#define MPU_INVALIDATE_DCACHE   1U
#endif

#if (MPU_INVALIDATE_DCACHE == 1U)
#define DMA_BUF_BASE            UPP_DMA_RX_MSGRAM_STARTADDR
#define DMA_BUF_SIZE            ARM_MPU_REGION_SIZE_512B
#define REGION_NUM              2U
#endif


/*******************************************************************************
 * Variables
 ******************************************************************************/
uint32_t errCountGlobal   = 0;
uint32_t errPrintFlag     = 0;
volatile uint32_t eowCount         = 0;

uint32_t recvBuffer[UPP_RX_MSGRAM_SIZE]  = { 0 };
volatile uint32_t recvBufferIdx    = 0;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void setupUPPPinmux(void);
void UPP_Handler (void);


/*******************************************************************************
 * Functions
 ******************************************************************************/

#if (MPU_INVALIDATE_DCACHE == 1U)
/**
 * @brief   MPU invalidate DCache
 */
void MPU_closeDcacheForDMABuffer (void)
{
    ARM_MPU_Disable();
    ARM_MPU_SetRegionEx(REGION_NUM, DMA_BUF_BASE, ARM_MPU_RASR(DISABLE, ARM_MPU_AP_FULL, 1, 1, 0, 0, 0, DMA_BUF_SIZE));
    ARM_MPU_Enable(MPU_CTRL_PRIVDEFENA_Msk);
}
#endif

/**
 * @brief   UPP MSG RAM Refresh
 */
void refreshUPPMsgRam (void)
{
    for (volatile uint32_t n = 0; n <= UPP_RX_MSGRAM_SIZE; n += 4)
    {
        TYPE32(UPP_DMA_RX_MSGRAM_STARTADDR + n) = 0x00000000;
    }
    __DSB();
}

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

#if (MPU_INVALIDATE_DCACHE == 1U)
    /* MPU invalidate DCache. */
    MPU_closeDcacheForDMABuffer();
#endif
    /* UPP MSG RAM cleared to 0. */
    refreshUPPMsgRam();
    /* Setup UPP Pinmux. */
    setupUPPPinmux();
    /* Issue Soft Reset(internal) to uPP. */
    UPP_performSoftReset(UPP);

    /* Configure uPP for Receiving. */
    UPP_setRxControlSignalMode(UPP, UPP_SIGNAL_ENABLE, UPP_SIGNAL_ENABLE);
    UPP_setOperationMode(UPP, UPP_RECEIVE_MODE);
    UPP_setDataRate(UPP, UPP_DATA_RATE_DDR);
    UPP_setDDRDemuxMode(UPP, UPP_DDR_DEMUX_ENABLE);
    /* If you are using Dupont cables,
       enable delay to ensure correct data transmission. */
    UPP_enableInputDelay(UPP);
    UPP_setInputDelay(UPP, UPP_INPUT_DLY_4);

    /* Enable EOW Interrupts. */
    UPP_enableInterrupt(UPP, UPP_INT_CHI_END_OF_WINDOW);
    UPP_enableGlobalInterrupt(UPP);
    /* Enable uPP Module. */
    UPP_enableModule(UPP);

    /* Setup DMA channel descriptors. */
    UPP_DMADescriptor dmaDesc;
    dmaDesc.addr = UPP_DMA_RX_MSGRAM_STARTADDR;
    dmaDesc.lineCount = LINE_CNT/2;
    dmaDesc.byteCount = BYTE_CNT;
    dmaDesc.lineOffset = BYTE_CNT;
    UPP_setDMADescriptor(UPP, UPP_DMA_CHANNEL_I, &dmaDesc);

    dmaDesc.addr       = UPP_DMA_RX_MSGRAM_STARTADDR+WIN_BYTE_CNT;
    dmaDesc.lineCount  = LINE_CNT/2;
    dmaDesc.byteCount  = BYTE_CNT;
    dmaDesc.lineOffset = BYTE_CNT;
    UPP_setDMADescriptor(UPP, UPP_DMA_CHANNEL_Q, &dmaDesc);

    /* Debug information printing */
    printf("UPP example 4 ddr rx start!\n");

    /* Loop indefinitely */
    while (1)
    {
        if (eowCount == WIN_CNT)
        {
            printf("UPP DDR Receive Data: ");
            for(uint32_t n=0; n<UPP_RX_MSGRAM_SIZE; n++)
            {
//                printf("0x%08X ", recvBuffer[n]);
                if(n < 128)
                {
                    if(recvBuffer[n] != 0xAAAAAAAA)
                    {
                        errCountGlobal++;
                        errPrintFlag = 1;
                    }
                }
                else if((n >= 128) && (n < 256))
                {
                    if(recvBuffer[n] != 0x55555555)
                    {
                        errCountGlobal++;
                        errPrintFlag = 1;
                    }
                }
                else if((n >= 256) && (n < 384))
                {
                    if(recvBuffer[n] != 0x11223344)
                    {
                        errCountGlobal++;
                        errPrintFlag = 1;
                    }
                }
                else
                {
                    if(recvBuffer[n] != 0x55667788)
                    {
                        errCountGlobal++;
                        errPrintFlag = 1;
                    }
                }

                if(errPrintFlag == 1)
                {
                    printf("\n err[%d]= 0x%08X", n, recvBuffer[n]);
                    errPrintFlag = 0;
                }
            }
//            printf("\n");
            if(errCountGlobal == 0)
                printf("All right!\n");
            else
                printf("\nHad errors! Error Count: %d\n", errCountGlobal);

            eowCount = 0;
        }
        // GPIO_clearPin(BOARD_LED3_PIN);
        // Delay_ms(1000);
        // GPIO_setPin(BOARD_LED3_PIN);
        // Delay_ms(1000);
        //GPIO_clearPin(BOARD_LED4_PIN);
        //GPIO_setPin(BOARD_LED5_PIN);
        //Delay_ms(100);
        //GPIO_setPin(BOARD_LED4_PIN);
        //GPIO_clearPin(BOARD_LED5_PIN);
        //Delay_ms(100);
    }
}

void UPP_Handler (void)
{
    UPP_DMADescriptor rxDesc;

    if (UPP_isInterruptGenerated(UPP) == true)
    {
        /* Check for EOW Interrupt Flag. */
        if ((UPP_getInterruptStatus(UPP) & UPP_INT_CHI_END_OF_WINDOW) != 0x0000)
        {
            eowCount++;

            for(uint32_t n=0; n<WIN_DWORD_CNT; n++)
            {
                recvBuffer[n+recvBufferIdx] = TYPE32(UPP_DMA_RX_MSGRAM_STARTADDR + (n << 2));
            }
            recvBufferIdx += WIN_DWORD_CNT;
#if (MPU_INVALIDATE_DCACHE == 0U)
            SCB_InvalidateDCache_by_Addr((uint32_t *)UPP_DMA_RX_MSGRAM_STARTADDR, UPP_RX_MSGRAM_SIZE);
#endif
            rxDesc.addr       = UPP_DMA_RX_MSGRAM_STARTADDR;
            rxDesc.lineCount  = LINE_CNT / 2;
            rxDesc.byteCount  = BYTE_CNT;
            rxDesc.lineOffset = BYTE_CNT;
            UPP_setDMADescriptor(UPP, UPP_DMA_CHANNEL_I, &rxDesc);

            rxDesc.addr       = UPP_DMA_RX_MSGRAM_STARTADDR+WIN_BYTE_CNT;
            rxDesc.lineCount  = LINE_CNT/2;
            rxDesc.byteCount  = BYTE_CNT;
            rxDesc.lineOffset = BYTE_CNT;
            UPP_setDMADescriptor(UPP, UPP_DMA_CHANNEL_Q, &rxDesc);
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
