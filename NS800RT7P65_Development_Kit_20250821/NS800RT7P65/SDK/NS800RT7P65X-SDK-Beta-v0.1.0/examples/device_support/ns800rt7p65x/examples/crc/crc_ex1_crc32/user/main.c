/**
 * @file       main.c
 * @author     yutai.meng
 * @version    v1.0
 * @date       2025/07/11
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0|yutai.meng|2025/05/20|create this file.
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


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/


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
    RCC_setClock(RCC_SYSCLKSOURCE_MIRC1);

    RCC_configClockDiv(SYSCLOCK_CFGR_DIV_CONFIG,SYSCLOCK_CFGR2_DIV_CONFIG);
    /* update the system core clock value */
    SystemCoreClockUpdate();
    /* initialize systick(base time) */
    SysTick_Config(SystemCoreClock / SYSTICK_TIME_UNIT);
    /* systick interrupt control */
    Systick_setInterrupt(DISABLE);
#if (DUAL_CORE_ENABLE == 0)
    Device_enableAllPeripheralsInCpu1();
#endif
    Device_enableAllPeripherals();

    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();

    /* Debug information printing */
    printf("crc_ex1_crc32!\r\n");

    uint32_t pData[] = {0x00000000U, 0x11111111U, 0x22222222U, 0x33333333U};
    uint32_t result = 0U;

    // CRC32
    result = CRC_calcCrc32Algorithm(CRC1, 0xFFFFFFFFU, 0x04C11DB7U, pData, 4U,
                                    CRC_XORTYPE_ENABLE,
                                    CRC_READINGTRANSTYPE_FULL_BITS,
                                    CRC_WRITINGTRANSTYPE_FULL_BITS);
    printf("CRC32 Result: 0x%08X.\r\n", result);

    // CRC32/MPEG-2
    result = CRC_calcCrc32Algorithm(CRC1, 0xFFFFFFFFU, 0x04C11DB7U, pData, 4U,
                                    CRC_XORTYPE_DISABLE,
                                    CRC_READINGTRANSTYPE_DISABLE,
                                    CRC_WRITINGTRANSTYPE_DISABLE);
    printf("CRC32/MPEG-2 Result: 0x%08X.\r\n", result);

    // CRC32C
    result = CRC_calcCrc32Algorithm(CRC1, 0xFFFFFFFFU, 0x1EDC6F41U, pData, 4U,
                                    CRC_XORTYPE_ENABLE,
                                    CRC_READINGTRANSTYPE_FULL_BITS,
                                    CRC_WRITINGTRANSTYPE_FULL_BITS);
    printf("CRC32C Result: 0x%08X.\r\n", result);

    /* Loop indefinitely */
    while (1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(1000);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(1000);
    }
}
