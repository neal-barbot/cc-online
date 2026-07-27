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
    printf("crc_ex1_crc16!\r\n");

    uint16_t pData[] = {0x0000U, 0x1111U, 0x2222U, 0x3333U};
    uint16_t result = 0U;

    // CRC16/IBM
    result = CRC_calcCrc16Algorithm(CRC1, (uint16_t)0x0000U, (uint16_t)0x8005U, pData, 4U,
                                    CRC_XORTYPE_DISABLE,
                                    CRC_READINGTRANSTYPE_FULL_BITS,
                                    CRC_WRITINGTRANSTYPE_FULL_BITS);
    printf("CRC16/IBM Result: 0x%04X.\r\n", result);

    // CRC16/MAXIM
    result = CRC_calcCrc16Algorithm(CRC1, (uint16_t)0xFFFFU, (uint16_t)0x8005U, pData, 4U,
                                    CRC_XORTYPE_ENABLE,
                                    CRC_READINGTRANSTYPE_FULL_BITS,
                                    CRC_WRITINGTRANSTYPE_FULL_BITS);
    printf("CRC16/MAXIM Result: 0x%04X.\r\n", result);

    // CRC16/USB
    result = CRC_calcCrc16Algorithm(CRC1, (uint16_t)0xFFFFU, (uint16_t)0x8005U, pData, 4U,
                                    CRC_XORTYPE_ENABLE,
                                    CRC_READINGTRANSTYPE_FULL_BITS,
                                    CRC_WRITINGTRANSTYPE_FULL_BITS);
    printf("CRC16/USB Result: 0x%04X.\r\n", result);

    // CRC16/Modbus
    result = CRC_calcCrc16Algorithm(CRC1, (uint16_t)0xFFFFU, (uint16_t)0x8005U, pData, 4U,
                                    CRC_XORTYPE_DISABLE,
                                    CRC_READINGTRANSTYPE_FULL_BITS,
                                    CRC_WRITINGTRANSTYPE_FULL_BITS);
    printf("CRC16/Modbus Result: 0x%04X.\r\n", result);

    /* Loop indefinitely */
    while (1)
    {
        GPIO_clearPin(BOARD_LED1_PIN);
        Delay_ms(1000);
        GPIO_setPin(BOARD_LED1_PIN);
        Delay_ms(1000);
    }
}
