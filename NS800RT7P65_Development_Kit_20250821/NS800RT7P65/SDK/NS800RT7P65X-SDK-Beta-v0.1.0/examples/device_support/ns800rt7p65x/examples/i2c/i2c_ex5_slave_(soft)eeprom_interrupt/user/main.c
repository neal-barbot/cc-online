/**
 * @file       main.c
 * @author     Haven-X
 * @version    v1.0.0
 * @date       2025/05/22
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
 * Version|Auther|Date|Describe
 * ------|----|------|--------
 * v1.0.0|Haven-X|2025/05/22|Modify this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */

#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S                       (1000UL)

#define SOFT_EEPROM_DEVICE_ADDRESS0    (0x80UL)                 /*!< Slave self address0 */
#define SOFT_EEPROM_DEVICE_ADDRESS1    (0xA0UL)                 /*!< Slave self address1 */
#define SOFT_EEPROM_SIZE               (256UL)                  /*!< Soft EEPROM 256 Byte (Max 256 Byte) */
#define SOFT_EEPROM_PAGE_SIZE          (8U)                     /*!< Each page contains 8 bytes */
#define SOFT_EEPROM_CACHE_SIZE         SOFT_EEPROM_PAGE_SIZE    /*!< The cache size is equal to the PAGE size */

/*!< Software EEPROM structure */
typedef struct __softEEPROMTypeDef
{
    uint8_t eeCache[SOFT_EEPROM_CACHE_SIZE];    /*!< The Cache space of the software EEPROM */
    uint8_t eeCachePointer;                     /*!< The current location of the Cache operation */

    uint8_t eeMemory[SOFT_EEPROM_SIZE];         /*!< The area where the software EEPROM stores data */
    uint8_t eeMemoryPointer;                    /*!< The current location of Memory operation */

    uint8_t eeProgCount;                        /*!< The quantity of data written in */
    void (*eeProgram)(struct __softEEPROMTypeDef*);
} SoftEEPROMTypeDef;


/*******************************************************************************
 * Variables
 ******************************************************************************/
I2C_TypeDef *hi2c = I2C1;
SoftEEPROMTypeDef hSoftEEPROM;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void I2C_init (I2C_TypeDef *i2c);
static void soft_eeprom_program(SoftEEPROMTypeDef *softEE);
static void soft_eeprom_init(SoftEEPROMTypeDef *softEE);
static void I2C_SLV_handler(void);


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
    /* I2C Initialization */
    I2C_init(hi2c);
    /* Initialize Soft EEPROM */
    soft_eeprom_init(&hSoftEEPROM);

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(I2C1_SLV_IRQn, &I2C_SLV_handler);
    /* Enable the I2C1 Master interrupt signals. Enable global interrupts.*/
    Interrupt_enable(I2C1_SLV_IRQn);

    /* Debug information printing */
    printf("I2C ex5 slave soft eeprom by interrupt mode!\n");

    /* The address of this slave unit is 0x80.
       It is necessary to use example1 or example2 as the Master,
       and the device address needs to be modified in the Master.
       You need to run the slave machine first, then run the master machine. */

    /* Loop indefinitely */
    while (1)
    {
        ;
    }

}

/**
  * @brief Soft EEPROM programming
  */
static void soft_eeprom_program(SoftEEPROMTypeDef *softEE)
{
    for (__IO uint32_t i = 0; i < softEE->eeProgCount; i++)
    {
        softEE->eeMemory[softEE->eeMemoryPointer++] = softEE->eeCache[i];
        if ((softEE->eeMemoryPointer % SOFT_EEPROM_PAGE_SIZE) == 0U)
        {
            softEE->eeMemoryPointer -= SOFT_EEPROM_PAGE_SIZE;
        }
    }
}

/**
  * @brief Soft EEPROM Initialization Function
  */
static void soft_eeprom_init(SoftEEPROMTypeDef *softEE)
{
    softEE->eeCachePointer  = 0U;
    softEE->eeMemoryPointer = 0U;

    softEE->eeProgCount     = 0U;
    softEE->eeProgram       = soft_eeprom_program;
}

/**
 * @brief   Initialize I2C function
 */
static void I2C_init (I2C_TypeDef *i2c)
{
    /* I2C1 SCL pinmux control */
    GPIO_setPinConfig(GPIO_1_I2CA_SCL);
    GPIO_setAnalogMode(GPIO_1, GPIO_ANALOG_DISABLED);
    //GPIO_setPadConfig(GPIO_1, GPIO_PIN_TYPE_OD);
    GPIO_setPadConfig(GPIO_1, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_1, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_1, GPIO_DIR_MODE_IN);
    /* I2C1 SDA pinmux control */
    GPIO_setPinConfig(GPIO_0_I2CA_SDA);
    GPIO_setAnalogMode(GPIO_0, GPIO_ANALOG_DISABLED);
    //GPIO_setPadConfig(GPIO_0, GPIO_PIN_TYPE_OD);
    GPIO_setPadConfig(GPIO_0, GPIO_PIN_TYPE_PULLUP);
    GPIO_setQualificationMode(GPIO_0, GPIO_QUAL_ASYNC);
    GPIO_setDirectionMode(GPIO_0, GPIO_DIR_MODE_IN);

    /* Reset module before configuring it. */
    I2C_resetSlave(i2c);

    /* Configure slave own address and match mode. */
    I2C_configSlaveAddressMatch(i2c, I2C_SLAVE_MATCHMODE_ADDR0_7B, SOFT_EEPROM_DEVICE_ADDRESS0, SOFT_EEPROM_DEVICE_ADDRESS1);

    /* Disable slave General Call address match */
    /* Disable slave SMBus Alert match */
    I2C_setSlaveGeneralCall(i2c, I2C_SLAVE_GENERALCALL_DISABLE);
    I2C_setSlaveSMBusAlert(i2c, I2C_SLAVE_SMBUSALERT_DISABLE);

    /* Set slave Tx Rx expand config */
    I2C_setSlaveTxRxExpand(i2c, I2C_SLAVE_TXFLAGCFG_NEED2SEND, I2C_SLAVE_RXDATACFG_DATA);

    /* Disable ignore nack */
    I2C_setSlaveIgnoreNack(i2c, I2C_SLAVE_IGNORENACK_DISABLE);

    /* Configure slave ack_stall/tx_stall/rx_stall/address_stall. */
    I2C_setSlaveStall(i2c, I2C_SLAVE_ACKSTALL_DISABLE, I2C_SLAVE_TXSTALL_ENABLE,
                           I2C_SLAVE_RXSTALL_ENABLE, I2C_SLAVE_ADRSTALL_ENABLE);

    /* Configure SCL and SDA filter. The width is equal to FILTSDA+3 cycles of functional clock.
       And set FILTSCL/FILTSDA to 0 disables the fileter, so the min value is 4. */
    I2C_setSalveGlitchFilter(i2c, I2C_SLAVE_FILTER_PCLK4, I2C_SLAVE_FILTER_PCLK4, I2C_SLAVE_FLTDOZEOFF_ENABLE);

    /* Configure data valid clk. The clk is equal to FILTSCL+DATAVD+3 cycles of functional clock.
       So the min value is FILTSCL+3. */
    I2C_setSlaveDataValid(i2c, 0U);

    /* Configure clock hold clk. The clk is equal to CLKHOLD+3 cycles of functional clock.
       So the min value is 3. */
    I2C_setSlaveClkHold(i2c, I2C_SLAVE_CLKHOLD_PCLK3);

    /* Ack by default. */
    I2C_sendSlaveResponse(i2c, I2C_SLAVE_RESPONSE_ACK);

    /* Clear all flags. */
    I2C_clearSlaveStatusFlags(i2c, (uint32_t)I2C_SLAVE_FLAG_CLEAR);
    /* Enable I2C internal IRQ sources. */
    I2C_enableSlaveInterrupts(i2c, (uint32_t)I2C_SLAVE_FLAG_IRQ);

    /* enable slave module */
    I2C_enableSlaveModule(i2c);
}

/**
 * @brief   I2C interrupt service routine
 */
static void I2C_SLV_handler(void)
{
    /* Get status flags. */
    __IO uint32_t flags = I2C_getSlaveStatusFlags(hi2c);

    if (flags & ((uint32_t)I2C_SLAVE_FLAG_BITERR | (uint32_t)I2C_SLAVE_FLAG_FIFOERR))
    {
        I2C_checkAndClearSlaveError(hi2c, flags);
        I2C_disableSlaveInterrupts(hi2c, (uint32_t)I2C_SLAVE_FLAG_TXREADY);
    }
    else
    {
        if (flags & (((uint32_t)I2C_SLAVE_FLAG_RESTART) | ((uint32_t)I2C_SLAVE_FLAG_STOP)))
        {
            /* Clear STOP and RESTART flag */
            I2C_clearSlaveStatusFlags(hi2c, ((uint32_t)I2C_SLAVE_FLAG_RESTART) | ((uint32_t)I2C_SLAVE_FLAG_STOP));

            /* Copy cache to soft EEPROM */
            I2C_sendSlaveResponse(hi2c, I2C_SLAVE_RESPONSE_NACK);
            hSoftEEPROM.eeProgram(&hSoftEEPROM);
            I2C_sendSlaveResponse(hi2c, I2C_SLAVE_RESPONSE_ACK);
        }
        /* Address match */
        if (flags & (uint32_t)I2C_SLAVE_FLAG_ADDRESSVALID)
        {
            /* Clear address valid */
            READ_REG(hi2c->SASR.WORDVAL);

            /* Reset status */
            hSoftEEPROM.eeCachePointer = 0U;
            hSoftEEPROM.eeProgCount = 0U;
        }
        /* Receive data */
        else if (flags & (uint32_t)I2C_SLAVE_FLAG_RXREADY)
        {
            uint32_t tmpSrdr = READ_REG(hi2c->SRDR.WORDVAL);

            /* Memory address(sub address) */
            if (tmpSrdr & I2C_SRDR_SOF)
            {
                hSoftEEPROM.eeMemoryPointer = (uint8_t)(tmpSrdr & I2C_SRDR_DATA);
            }
            /* Data */
            else
            {
                hSoftEEPROM.eeCache[hSoftEEPROM.eeCachePointer++] = (uint8_t)(tmpSrdr & I2C_SRDR_DATA);
                if (hSoftEEPROM.eeProgCount < SOFT_EEPROM_PAGE_SIZE)
                {
                    hSoftEEPROM.eeProgCount++;
                }
                if (hSoftEEPROM.eeCachePointer == SOFT_EEPROM_PAGE_SIZE)
                {
                    hSoftEEPROM.eeCachePointer = 0U;
                }
            }
        }
        /* Send data */
        if (flags & (uint32_t)I2C_SLAVE_FLAG_TXREADY)
        {
            /* The eepromPointer is of type uint8_t. After an overflow, it becomes 0. */
            WRITE_REG(hi2c->STDR.WORDVAL, hSoftEEPROM.eeMemory[hSoftEEPROM.eeMemoryPointer++]);

            /* Toggle Led, After reading the entire Soft EEPROM space, flip the LED once. */
            if (hSoftEEPROM.eeMemoryPointer == (SOFT_EEPROM_SIZE - 1U))
            {
                GPIO_togglePin(BOARD_LED1_PIN);
            }
        }
    }
    __DSB();
}
