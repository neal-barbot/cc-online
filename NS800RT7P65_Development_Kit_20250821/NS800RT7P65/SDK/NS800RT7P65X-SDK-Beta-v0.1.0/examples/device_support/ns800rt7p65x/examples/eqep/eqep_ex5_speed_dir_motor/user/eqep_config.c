/**
 * @file       eqep_config.c
 * @author     Alex-J
 * @version    v1.0.0
 * @date       2025/05/27
 * @brief      Function file for NS800RTxxx EQEP module configuration.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Alex-J|2025/05/27|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#include "eqep_config.h"
#include "device.h"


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
 * @brief  Board EQEP Initialization.
 * @note   Call this function in the application to initialize the EQEP
 *         on the board.
 */
void EQEP_init (void)
{
    /* Configure EQEP3 pins for 3A, 3B and 3I. */
    /* EQEP3A --- IO6 */
    GPIO_setPinConfig(GPIO_6_EQEP3_A);
    GPIO_setQualificationMode(GPIO_6, GPIO_QUAL_SYNC);
    GPIO_setAnalogMode(GPIO_6, GPIO_ANALOG_DISABLED);
    /* EQEP3B --- IO7 */
    GPIO_setPinConfig(GPIO_7_EQEP3_B);
    GPIO_setQualificationMode(GPIO_7, GPIO_QUAL_SYNC);
    GPIO_setAnalogMode(GPIO_7, GPIO_ANALOG_DISABLED);
    /* EQEP3I --- IO31 */
    GPIO_setPinConfig(GPIO_31_EQEP3_INDEX);
    GPIO_setQualificationMode(GPIO_31, GPIO_QUAL_SYNC);
    GPIO_setAnalogMode(GPIO_31, GPIO_ANALOG_DISABLED);

    // Disable, clear all flags and interrupts
    EQEP_disableInterrupt(myEQEP, (EQEP_INT_POS_CNT_ERROR | EQEP_INT_PHASE_ERROR | EQEP_INT_DIR_CHANGE |
                                  EQEP_INT_WATCHDOG | EQEP_INT_UNDERFLOW | EQEP_INT_OVERFLOW | EQEP_INT_POS_COMP_READY |
                                  EQEP_INT_POS_COMP_MATCH | EQEP_INT_STROBE_EVNT_LATCH | EQEP_INT_INDEX_EVNT_LATCH |
                                  EQEP_INT_UNIT_TIME_OUT | EQEP_INT_QMA_ERROR));
    EQEP_clearInterruptStatus(myEQEP, (EQEP_INT_POS_CNT_ERROR | EQEP_INT_PHASE_ERROR | EQEP_INT_DIR_CHANGE |
                                      EQEP_INT_WATCHDOG | EQEP_INT_UNDERFLOW | EQEP_INT_OVERFLOW |
                                      EQEP_INT_POS_COMP_READY | EQEP_INT_POS_COMP_MATCH | EQEP_INT_STROBE_EVNT_LATCH |
                                      EQEP_INT_INDEX_EVNT_LATCH | EQEP_INT_UNIT_TIME_OUT | EQEP_INT_QMA_ERROR));
    EQEP_SourceSelect source_myEQEP = {
        EQEP_SOURCE_DEVICE_PIN, // eQEPA source
        EQEP_SOURCE_DEVICE_PIN, // eQEPB source
        EQEP_SOURCE_DEVICE_PIN, // eQEP Index source
    };

    // Selects the source for eQEPA/B/I signals
    EQEP_selectSource(myEQEP, source_myEQEP);

    // Set the strobe input source of the eQEP module.
    EQEP_setStrobeSource(myEQEP, EQEP_STROBE_FROM_GPIO);

    // Sets the polarity of the eQEP module's input signals.
    EQEP_setInputPolarity(myEQEP, false, false, false, false);

    // Configures eQEP module's quadrature decoder unit.
    EQEP_setDecoderConfig(myEQEP, (EQEP_CONFIG_QUADRATURE | EQEP_CONFIG_1X_RESOLUTION | EQEP_CONFIG_NO_SWAP |
                                         EQEP_CONFIG_IGATE_DISABLE));

    // Set the emulation mode of the eQEP module.
    EQEP_setEmulationMode(myEQEP, EQEP_EMULATIONMODE_RUNFREE);

    // Configures eQEP module position counter unit.
    EQEP_setPositionCounterConfig(myEQEP, EQEP_POSITION_RESET_IDX, 4294967295U);

    // Sets the current encoder position.
    EQEP_setPosition(myEQEP, 0U);

    // Enables the eQEP module unit timer.
    EQEP_enableUnitTimer(myEQEP, (HCLKClock/100U));

    // Disables the eQEP module watchdog timer.
    EQEP_disableWatchdog(myEQEP);
//    EQEP_enableWatchdog(EQEP1, 2*(SystemCoreClock/100U));

    // Configures the quadrature modes in which the position count can be latched.
    EQEP_setLatchMode(myEQEP, (EQEP_LATCH_UNIT_TIME_OUT | EQEP_LATCH_RISING_STROBE | EQEP_LATCH_RISING_INDEX));

    // Set the quadrature mode adapter (QMA) module mode.
    EQEP_setQMAModuleMode(myEQEP, EQEP_QMA_MODE_BYPASS);

    // Disable Direction Change During Index
    EQEP_disableDirectionChangeDuringIndex(myEQEP);

    // Enables individual eQEP module interrupt sources.
    EQEP_enableInterrupt(myEQEP, (EQEP_INT_UNIT_TIME_OUT));

    // Configures the mode in which the position counter is initialized.
    EQEP_setPositionInitMode(myEQEP, (EQEP_INIT_DO_NOTHING));

    // Sets the software initialization of the encoder position counter.
    EQEP_setSWPositionInit(myEQEP, true);

    // Sets the init value for the encoder position counter.
    EQEP_setInitialPosition(myEQEP, 0U);

    // Enables the eQEP module.
    EQEP_enableModule(myEQEP);
}

