/**
 * @file       main.c
 * @author     zhoukai
 * @version    v1.0.0
 * @date       2025/05/29
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|zhoukai|2025/05/29|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "cmpss_config.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/


/*******************************************************************************
 * Variables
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
    Device_init();
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Disable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, false);
    SYSCON_LOCK;
    /* Board Initialization */
    Board_init();
    /* Enable sync and clock to PWM */
    SYSCON_UNLOCK;
    SYSCON_setTbClkSync(SYSCON, true);
    SYSCON_LOCK;

      /* example pin configuration */
    CMPSS_initPin();

    /* xbaroutput configuration */
    OUTPUTXBAR_init();

    /* Set up ePWM7 to take CTRIPH as TRIP4 for its DC trip input */
    initEPWM();

        /* cmpss1 Initialization */
        SYSCON_UNLOCK;
    CMPSS_init();
    SYSCON_LOCK;

    /* Debug information printing */
    printf("cmpss ex1 \n");

    /* Loop indefinitely */
    while (1)
    {
        /* Trip flag is set when CTRIP signal is asserted */
        if((EPWM_getTripZoneFlagStatus(EPWM7) &
            EPWM_TZ_FLAG_OST) != 0U)
        {
            /* Wait for comparator CTRIP to de-assert */
            while((CMPSS_getStatus(CMPSS1) & CMPSS_COMPSTS_COMPHSTS) != 0U)
            {
                ;
            }

            /* Clear trip flags */
            EPWM_clearTripZoneFlag(EPWM7, EPWM_TZ_FLAG_OST);
        }

        Delay_ms(1000);
    }

}
