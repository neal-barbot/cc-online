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
    // /* Configure EQEP1 pins for 1A, 1B and 1I. */
    /* EQEP1A --- IO40 */
//    GPIO_setPinConfig(GPIO_20_EQEP1_A);
//    GPIO_setQualificationMode(GPIO_20, GPIO_QUAL_6SAMPLE);
//    GPIO_setAnalogMode(GPIO_20, GPIO_ANALOG_DISABLED);
//    /* EQEP1B --- IO41 */
//    GPIO_setPinConfig(GPIO_21_EQEP1_B);
//    GPIO_setQualificationMode(GPIO_21, GPIO_QUAL_SYNC);
//    GPIO_setAnalogMode(GPIO_21, GPIO_ANALOG_DISABLED);
//    /* EQEP1I --- IO59 */
//    GPIO_setPinConfig(GPIO_23_EQEP1_INDEX);
//    GPIO_setQualificationMode(GPIO_23, GPIO_QUAL_SYNC);
//    GPIO_setAnalogMode(GPIO_23, GPIO_ANALOG_DISABLED);

    /* Configure EQEP3 pins for 3A, 3B and 3I. */
    /* EQEP3A --- IO6 */
    GPIO_setPinConfig(GPIO_6_EQEP3_A);
    GPIO_setQualificationMode(GPIO_6, GPIO_QUAL_SYNC);
    GPIO_setAnalogMode(GPIO_6, GPIO_ANALOG_DISABLED);
    // /* EQEP3B --- IO7 */
    // GPIO_setPinConfig(GPIO_7_EQEP3_B);
    // GPIO_setQualificationMode(GPIO_7, GPIO_QUAL_SYNC);
    // GPIO_setAnalogMode(GPIO_7, GPIO_ANALOG_DISABLED);
    // /* EQEP3I --- IO9 */
    // GPIO_setPinConfig(GPIO_9_EQEP3_INDEX);
    // GPIO_setQualificationMode(GPIO_9, GPIO_QUAL_SYNC);
    // GPIO_setAnalogMode(GPIO_9, GPIO_ANALOG_DISABLED);

    EQEP_SourceSelect source_EQEP = {
        EQEP_SOURCE_DEVICE_PIN, // eQEPA source
        EQEP_SOURCE_DEVICE_PIN, // eQEPB source
        EQEP_SOURCE_DEVICE_PIN, // eQEP Index source
    };

    // Selects the source for eQEPA/B/I signals
    EQEP_selectSource(myEQEP, source_EQEP);

    // Set the strobe input source of the eQEP module.
    EQEP_setStrobeSource(myEQEP, EQEP_STROBE_FROM_GPIO);

    // Sets the polarity of the eQEP module's input signals.
    EQEP_setInputPolarity(myEQEP, false, false, false, false);

    // Configures eQEP module's quadrature decoder unit.
    EQEP_setDecoderConfig(
        myEQEP, (EQEP_CONFIG_UP_COUNT | EQEP_CONFIG_2X_RESOLUTION | EQEP_CONFIG_NO_SWAP | EQEP_CONFIG_IGATE_DISABLE));

    // Set the emulation mode of the eQEP module.
    EQEP_setEmulationMode(myEQEP, EQEP_EMULATIONMODE_STOPIMMEDIATELY);

    // Configures eQEP module position counter unit.
    EQEP_setPositionCounterConfig(myEQEP, EQEP_POSITION_RESET_IDX, 4294967295U);

    // Sets the current encoder position.
    EQEP_setPosition(myEQEP, 0U);

    // Enables the eQEP module unit timer.
    EQEP_enableUnitTimer(myEQEP, (SystemCoreClock/200U));

    // Disables the eQEP module watchdog timer.
    EQEP_disableWatchdog(myEQEP);

    // Configures the quadrature modes in which the position count can be latched.
    EQEP_setLatchMode(myEQEP, (EQEP_LATCH_UNIT_TIME_OUT | EQEP_LATCH_RISING_STROBE | EQEP_LATCH_RISING_INDEX));

    // Set the quadrature mode adapter (QMA) module mode.
    EQEP_setQMAModuleMode(myEQEP, EQEP_QMA_MODE_BYPASS);

    // Disable Direction Change During Index
    EQEP_disableDirectionChangeDuringIndex(myEQEP);

    // Enables individual eQEP module interrupt sources.
    EQEP_enableInterrupt(myEQEP, (EQEP_INT_UNIT_TIME_OUT));

    // Configures the mode in which the position counter is initialized.
    // EQEP_setPositionInitMode(EQEP1, (EQEP_INIT_DO_NOTHING));

    // Sets the software initialization of the encoder position counter.
    EQEP_setSWPositionInit(myEQEP, true);

    // Sets the init value for the encoder position counter.
    EQEP_setInitialPosition(myEQEP, 0U);

    // Enables the eQEP module.
    EQEP_enableModule(myEQEP);

    // Configures eQEP module edge-capture unit.
    EQEP_setCaptureConfig(myEQEP, EQEP_CAPTURE_CLK_DIV_128, EQEP_UNIT_POS_EVNT_DIV_8);

    // Enable the eQEP module edge-capture unit.
    EQEP_enableCapture(myEQEP);
}

