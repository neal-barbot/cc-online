/**
 * @file       main.c
 * @author     Favian
 * @version    v1.0.0
 * @date       2025/06/03
 * @brief      main function file for NS800RT7xxx.
 *
 * @htmlonly
 * <span style="font-weight: bold">History</span>
 * @endhtmlonly
  * Version|Auther |Date      |Describe
  * -------|-------|----------|-----------------
  * v1.0.0 |Favian |2025/06/03|create this file.
 * <h2><center>&copy; Copyright (c) 2025 Novosense Limited.
 * All rights reserved.</center></h2>
 */
#include "main.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define DELAY_1S                       (1000UL)

#define SOFT_EEPROM_DEVICE_ADDRESS     (0x80UL)                 /*!< Slave self address */
#define SOFT_EEPROM_SIZE               (256UL)                  /*!< Soft EEPROM 256 Byte (Max 256 Byte) */
#define SOFT_EEPROM_PAGE_SIZE          (8U)                     /*!< Each page contains 8 bytes */
#define SOFT_EEPROM_CACHE_SIZE         SOFT_EEPROM_PAGE_SIZE    /*!< The cache size is equal to the PAGE size */

#define myPMBUS                        PMBUS

/*!< Software EEPROM structure */
typedef struct __softEEPROMTypeDef
{
    PMBUS_TypeDef *hi2c;
    uint16_t eePageSize;
    uint8_t eeSize;
    uint32_t err_code;
    uint8_t state;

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
SoftEEPROMTypeDef hSoftEEPROM;


/*******************************************************************************
 * Functions Declaration
 ******************************************************************************/
static void PMBUS_init (void);
static void soft_eeprom_init (SoftEEPROMTypeDef *softEE, uint8_t pageSize, uint16_t size);
static void soft_eeprom_program (SoftEEPROMTypeDef *softEE);
static void PMBUS_softEE_isr (void);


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
    /* PMBUS Initialization */
    PMBUS_init();
    /* Initialize Soft EEPROM */
    soft_eeprom_init(&hSoftEEPROM, SOFT_EEPROM_PAGE_SIZE, SOFT_EEPROM_SIZE);

    /* Interrupt initialization. Disable global interrupts. */
    Interrupt_initModule();
    /* Interrupt vector table initialization. Vector table remapping. */
    Interrupt_initVectorTable();
    /* Interrupt handler function registration. */
    Interrupt_register(PMBUS_IRQn, &PMBUS_softEE_isr);
    /* Enable the I2C1 Master interrupt signals. Enable global interrupts.*/
    Interrupt_enable(PMBUS_IRQn);

    /* Debug information printing */
    printf("PMBUS ex4 slave soft eeprom by interrupt mode!\n");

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
  * @brief  Soft EEPROM programming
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
static void soft_eeprom_init(SoftEEPROMTypeDef *softEE, uint8_t pageSize, uint16_t size)
{
    softEE->hi2c = myPMBUS;
    softEE->eePageSize = pageSize;
    softEE->eeSize = size;

    softEE->eeCachePointer  = 0U;
    softEE->eeMemoryPointer = 0U;

    softEE->eeProgCount     = 0U;
    softEE->eeProgram       = soft_eeprom_program;
}

/**
  * @brief   Initialize PMBUS function
  */
static void PMBUS_init (void)
{
    /* GPIO Configuration */
    GPIO_setPinConfig(GPIO_92_PMB_SDA);
    GPIO_setDirectionMode(GPIO_92, GPIO_DIR_MODE_OUT);
    GPIO_setPadConfig(GPIO_92, GPIO_PIN_TYPE_OD | GPIO_PIN_TYPE_PULLUP);
    GPIO_setAnalogMode(GPIO_92, GPIO_ANALOG_DISABLED);

    GPIO_setPinConfig(GPIO_14_PMB_SCL);
    GPIO_setDirectionMode(GPIO_14, GPIO_DIR_MODE_OUT);
    GPIO_setPadConfig(GPIO_14, GPIO_PIN_TYPE_OD | GPIO_PIN_TYPE_PULLUP);
    GPIO_setAnalogMode(GPIO_14, GPIO_ANALOG_DISABLED);

    /* PMBUS Configuration */
    PMBUS_disable(myPMBUS);
    PMBUS_disableInterrupt(myPMBUS, PMBUS_INT_ALL);
    PMBUS_setSlaveAddressMode(myPMBUS, PMBUS_ADDRESS_7BIT);
    PMBUS_setSlaveAddress(myPMBUS, SOFT_EEPROM_DEVICE_ADDRESS >> 1);
    PMBUS_setSlaveStopIntMode(myPMBUS, PMBUS_SLAVESTOP_ADDRONLY);
    PMBUS_setTxThreshold(myPMBUS, 0);
    PMBUS_setRxThreshold(myPMBUS, 0);
    PMBUS_setWorkMode(myPMBUS, PMBUS_WORK_SLAVE);
    PMBUS_enable(myPMBUS);
    PMBUS_enableInterrupt(myPMBUS, PMBUS_INT_RD_REQ | PMBUS_INT_RX_FULL |
        PMBUS_INT_TX_ABRT | PMBUS_INT_RX_UNDER |
        PMBUS_INT_TX_OVER | PMBUS_INT_SCL_LOW |
        PMBUS_INT_STOP_DET | PMBUS_INT_START_DET);
}

/**
  * @brief  PMBUS interrupt service routine
  */
static void PMBUS_softEE_isr(void)
{
    /* Get status flags. */
    uint32_t interrupt = PMBUS_getMaskedInterruptStatus(hSoftEEPROM.hi2c);
    uint32_t clearInterrupts = 0;

    /* Check error */
    if (interrupt & (uint32_t)(PMBUS_INT_TX_ABRT | PMBUS_INT_RX_OVER | PMBUS_INT_RX_UNDER |
                    PMBUS_INT_TX_OVER | PMBUS_INT_SCL_LOW))
    {
        if (interrupt & PMBUS_INT_TX_ABRT)
        {
            hSoftEEPROM.err_code = PMBUS_INT_TX_ABRT;
            clearInterrupts = PMBUS_INT_TX_ABRT;
        }
        else if (interrupt & PMBUS_INT_RX_OVER)
        {
            hSoftEEPROM.err_code = PMBUS_INT_RX_OVER;
            clearInterrupts = PMBUS_INT_RX_OVER;
        }
        else if (interrupt & PMBUS_INT_RX_UNDER)
        {
            hSoftEEPROM.err_code = PMBUS_INT_RX_UNDER;
            clearInterrupts = PMBUS_INT_RX_UNDER;
        }
        else if (interrupt & PMBUS_INT_TX_OVER)
        {
            hSoftEEPROM.err_code = PMBUS_INT_TX_OVER;
            clearInterrupts = PMBUS_INT_TX_OVER;
        }
        else if (interrupt & PMBUS_INT_SCL_LOW)
        {
            hSoftEEPROM.err_code = PMBUS_INT_SCL_LOW;
            clearInterrupts = PMBUS_INT_SCL_LOW;
        }
    }
    /* Stop Flag or Start Flag Detected */
    else if (interrupt & (uint32_t)(PMBUS_INT_STOP_DET | PMBUS_INT_START_DET))
    {
        clearInterrupts |= PMBUS_INT_STOP_DET | PMBUS_INT_START_DET;

        /* If eeProgCount > 0, PMBUS Interface could shut down to tell Nack, while it is programing */
        if (hSoftEEPROM.eeProgCount > 0)
        {
            PMBUS_disable(hSoftEEPROM.hi2c);
            hSoftEEPROM.eeProgram(&hSoftEEPROM);
            hSoftEEPROM.eeProgCount = 0;
            PMBUS_enable(hSoftEEPROM.hi2c);
        }

        /* Reset status */
        hSoftEEPROM.eeCachePointer = 0U;
        hSoftEEPROM.eeProgCount = 0U;
    }
    else if (interrupt & (uint32_t)PMBUS_INT_RX_FULL)
    {
        uint16_t tmp = hSoftEEPROM.hi2c->DATA_CMD.WORDVAL;

        if (tmp & PMBUS_DATA_CMD_FIRST_DATA_Msk)
        {
            hSoftEEPROM.eeMemoryPointer = tmp & 0xFFU;
        }
        else
        {
            hSoftEEPROM.eeCache[hSoftEEPROM.eeCachePointer++] = tmp;
            if (hSoftEEPROM.eeProgCount < SOFT_EEPROM_PAGE_SIZE)
            {
                hSoftEEPROM.eeProgCount++;
            }
            if (hSoftEEPROM.eeCachePointer == SOFT_EEPROM_PAGE_SIZE)
            {
                hSoftEEPROM.eeCachePointer = 0U;
            }

            uint32_t rxcount = PMBUS_getRxFifoLevel(hSoftEEPROM.hi2c);

            for (uint32_t i = 0; i < rxcount; i++)
            {
                hSoftEEPROM.eeCache[hSoftEEPROM.eeCachePointer++] = PMBUS_read(hSoftEEPROM.hi2c);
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
    }
    /* Read Request */
    else if (interrupt & (uint32_t)PMBUS_INT_RD_REQ)
    {
        clearInterrupts |= PMBUS_INT_RD_REQ;

        PMBUS_write(hSoftEEPROM.hi2c, hSoftEEPROM.eeMemory[hSoftEEPROM.eeMemoryPointer++]);

        /* Toggle Led, After reading the entire Soft EEPROM space, flip the LED once. */
        if (hSoftEEPROM.eeMemoryPointer == SOFT_EEPROM_SIZE - 1)
        {
            GPIO_togglePin(BOARD_LED1_PIN);
        }
    }
    PMBUS_clearInterruptStatus(hSoftEEPROM.hi2c, clearInterrupts);
    __DSB();
}
