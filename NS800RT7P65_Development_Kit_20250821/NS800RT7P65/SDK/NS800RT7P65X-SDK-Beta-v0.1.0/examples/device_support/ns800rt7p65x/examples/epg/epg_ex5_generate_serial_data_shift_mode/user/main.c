/**
 * @file       main.c
 * @author     yangjun, Alex-J
 * @version    v1.0.1
 * @date       2025/05/27
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|yangjun|2024/09/29|create this file.
 * v1.0.0|Alex-J|2025/05/27|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"
#include "epg_config.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S           (1000UL)


/*******************************************************************************
 * Variables
 ******************************************************************************/
volatile uint32_t epg1_gintsts = 0;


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
    Device_init();
    /* Disable peripheral register locks */
    Device_unlockPeriphReg();
    /* Board Initialization
       Setup LED pins, Key pins and Serial Communication Interface pins
     */
    Board_init();
    /* Board Initialization */
    EPG_init();
    /* Debug information printing */
    printf("Epg example 5 generate serial data shift mode start!\n");

    /* Loop indefinitely */
    while (1)
    {
        epg1_gintsts = EPG_getInterruptStatus(EPG);
        if (epg1_gintsts & EPG_INT_SIGGEN0_DONE){
            EPG_clearInterruptFlag(EPG, epg1_gintsts);
            EPG_setData0Word(EPG, EPG_SIGGEN0, (SIG_GEN_DATA0_0_15 | (uint32_t)SIG_GEN_DATA0_16_31 << 16));
            EPG_setData1Word(EPG, EPG_SIGGEN0, (SIG_GEN_DATA1_0));
            EPG_enableSignalGen(EPG, EPG_SIGGEN0);
        }

        Delay_us(10);
    }
}
