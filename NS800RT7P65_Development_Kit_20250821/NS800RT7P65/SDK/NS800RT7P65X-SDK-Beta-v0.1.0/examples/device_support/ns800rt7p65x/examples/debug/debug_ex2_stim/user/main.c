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

    /* Debug information printing */
    printf("DEBUG example 2 to show how stim counts in debug mode!\n");

    /* enable STIM */
    STIM_setLoadValue(STIM1,STIM_CHN1,0x7ffff);
    STIM_enableModule(STIM1);
    STIM_enableChannel(STIM1,STIM_CHN1);
    STIM_disableRunInDebug(STIM1);

//    TYPE32(0xE000EDF0)=0xA05F0003;
    DEBUG_core1SetApbStop(DBG,DEBUG_CORE1_STIM1);
    printf("Stop here to check stim status in debug mode!\n");
//    TYPE32(0xE000EDF0)=0xA05F0001;
    DEBUG_core1SetApbRun(DBG,DEBUG_CORE1_STIM1);

    /* Loop indefinitely */
    while (1)
    {
       ;
    }

}
