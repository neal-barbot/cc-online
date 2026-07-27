/**
 * @file       main.c
 * @author     Pearce
 * @version    v1.0.0
 * @date       2025/06/09
 * @brief      This example configures ePWM1 and DMA as follows:
 *              - ePWM1 is set up to generate PWM waveforms
 *              - DMA1 channel 0 is set up to update TBPRD every period with the
 *                next value in the configuration array. This allows the user to
 *                create a DMA enabled fifo for TBPRD register to generate
 *                unconventional PWM waveforms.
 *              - DMA1 channel 1 is set up to update CMPA every period with the
 *                next value in the configuration array.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Pearce|2025/06/09|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Variables
 ******************************************************************************/
uint16_t PeriodConfigBuffer[8] = {
    1000U, 2000U, 3000U, 4000U, 5000U, 4000U, 3000U, 2000U
};
uint16_t CompareConfigBuffer[8] = {
    500U, 1000U, 1500U, 2000U, 2500U, 2000U, 1500U, 1000U
};

/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
void DMA_BufferToEpwm(void);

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
    *(uint32_t *)0xE000ED08 = 0x8000000;
    Device_init();
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Disable sync(Freeze clock to PWM as well) */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, false);
    SYSCON_LOCK;
    /* Board Initialization */
    Board_init();
    /* Peripheral Initialization */
    peripheral_init();
    /* DMA1 Initialization */
    EDMA_initialize(EDMA1);
    DMA_BufferToEpwm();
    /* Enable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, true);
    SYSCON_LOCK;
    while(1)
    {
    }
}

/**
 * @brief  DMA1 Configurations
 */
void DMA_BufferToEpwm(void)
{
    EDMA_CommonConfig edma_config = {.enableContinuousLinkMode = 0,
                                    .enableHaltOnError = 1,
                                    .enableRoundRobinChnArbitration = 1,
                                    .enableRoundRobinGrpArbitration = 0,
                                    .enableDebugMode = 0,
                                    .enableEmlm = 0
                                   };

    EDMA_TransferConfig edmaTransToTBPRD_config = {.channel = EDMA_CHANNEL_0,
                                                  .srcAddr = EDMA_getAbsAddrForMultiCore((uint32_t)PeriodConfigBuffer),
                                                  .destAddr = EDMA_getAbsAddrForMultiCore(EPWM1_BASE + EPWM_O_TBPRD),
                                                  .srcTransferSize  = EDMA_TRANSFERSIZE2BYTES,
                                                  .destTransferSize = EDMA_TRANSFERSIZE2BYTES,
                                                  .srcOffset = 2,
                                                  .destOffset = 0,
                                                  .minorLoopBytes = 2,
                                                  .majorLoopCounts = 8,
                                                  .slast = -16,
                                                  .dlast = 0,
                                                  .enMajorInt = 0,
                                                  .enDreq = 0,
                                                  .enTrigger = 0,
                                                  .enErrInt = 0,
                                                  .startMode = 1
                                                 };

    EDMA_TransferConfig edmaTransToCMPA_config  = {.channel = EDMA_CHANNEL_1,
                                                  .srcAddr = EDMA_getAbsAddrForMultiCore((uint32_t)CompareConfigBuffer),
                                                  .destAddr = (uint32_t)EDMA_getAbsAddrForMultiCore(EPWM1_BASE + EPWM_O_CMPA),
                                                  .srcTransferSize  = EDMA_TRANSFERSIZE2BYTES,
                                                  .destTransferSize = EDMA_TRANSFERSIZE2BYTES,
                                                  .srcOffset = 2,
                                                  .destOffset = 0,
                                                  .minorLoopBytes = 2,
                                                  .majorLoopCounts = 8,
                                                  .slast = -16,
                                                  .dlast = 0,
                                                  .enMajorInt = 0,
                                                  .enDreq = 0,
                                                  .enTrigger = 0,
                                                  .enErrInt = 0,
                                                  .startMode = 1
                                                  };

    DMAMUX_configModule(DMAMUX1);
    DMAMUX_setSource(DMAMUX1, EDMA_CHANNEL_0, DMAMUX1_EPWM1_SOCA_REQ);
    DMAMUX_enableChannel(DMAMUX1, EDMA_CHANNEL_0);
    DMAMUX_setSource(DMAMUX1, EDMA_CHANNEL_1, DMAMUX1_EPWM1_SOCA_REQ);
    DMAMUX_enableChannel(DMAMUX1, EDMA_CHANNEL_1);

    EDMA_configModule(EDMA1, &edma_config);
    EDMA_configChannel(EDMA1, &edmaTransToTBPRD_config);
    EDMA_startTransfer(EDMA1, EDMA_CHANNEL_0);
    EDMA_configChannel(EDMA1, &edmaTransToCMPA_config);
    EDMA_startTransfer(EDMA1, EDMA_CHANNEL_1);
}
