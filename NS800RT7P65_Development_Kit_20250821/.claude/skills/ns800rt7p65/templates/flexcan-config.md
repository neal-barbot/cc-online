# FlexCAN Communication Configuration Template

## CAN Bus Setup for Industrial Applications

### Configuration Parameters
```c
typedef struct {
    uint32_t baudRate;          // CAN bit rate (bps)
    uint8_t  rxBufferSize;      // RX buffer size
    uint8_t  txBufferSize;      // TX buffer size
    uint8_t  numberOfFilters;   // Number of acceptance filters
    bool     enableLoopback;    // Loopback test mode
    bool     enableBusOff;      // Bus-off recovery
} FlexCAN_Config;
```

### FlexCAN Initialization

```c
#include "ns800rt7p65.h"
#include "flexcan.h"

/**
 * @brief Initialize FlexCAN module
 * @param config: CAN configuration parameters
 * @return: 0 on success, error code on failure
 */
int FlexCAN_Init(const FlexCAN_Config* config) {
    // Enable FlexCAN clock
    RCC->APB1CLKCTRL |= RCC_APB1CLKCTRL_FLEXCANEN;

    // Reset FlexCAN module
    FLEXCAN->MCR |= FLEXCAN_MCR_SOFTRST;
    while (FLEXCAN->MCR & FLEXCAN_MCR_SOFTRST) {
        __NOP();
    }

    // Configure CAN control register
    FLEXCAN->MCR = FLEXCAN_MCR_MAXMB(16) |         // 16 message buffers
                   FLEXCAN_MCR_SUPV |               // Supervisory mode
                   FLEXCAN_MCR_WAKMSK |             // Wake-up interrupt
                   FLEXCAN_MCR_SRXDIS |             // Self-reception disabled
                   FLEXCAN_MCR_LPMACK;              // Low power acknowledge

    // Wait for freeze mode
    FLEXCAN->MCR |= FLEXCAN_MCR_FRZ;
    while ((FLEXCAN->MCR & FLEXCAN_MCR_FRZACK) == 0) {
        __NOP();
    }

    // Configure bit timing
    if (FlexCAN_SetBitTiming(config->baudRate) != 0) {
        return ERROR_INVALID_BAUD_RATE;
    }

    // Configure acceptance filters
    FlexCAN_ConfigureFilters(config->numberOfFilters);

    // Configure message buffers
    FlexCAN_ConfigureMessageBuffers(config);

    // Exit freeze mode
    FLEXCAN->MCR &= ~FLEXCAN_MCR_FRZ;
    while (FLEXCAN->MCR & FLEXCAN_MCR_FRZACK) {
        __NOP();
    }

    // Enable normal mode
    FLEXCAN->MCR &= ~FLEXCAN_MCR_SUPV;

    // Wait for synchronization
    while ((FLEXCAN->MCR & FLEXCAN_MCR_NOTRDY) == 0) {
        __NOP();
    }

    // Enable interrupts
    FLEXCAN->IMASK1 = FLEXCAN_IMASK1_BUF7M |        // RX buffer 7
                      FLEXCAN_IMASK1_BUF15M;        // TX buffer 15

    NVIC_SetPriority(FLEXCAN_IRQn, 3);
    NVIC_EnableIRQ(FLEXCAN_IRQn);

    return 0;
}

/**
 * @brief Configure CAN bit timing
 * @param baudRate: Desired baud rate
 * @return: 0 on success, error code on failure
 */
int FlexCAN_SetBitTiming(uint32_t baudRate) {
    uint32_t clkFreq = 200000000;  // 200MHz FlexCAN clock
    uint32_t timeQuanta;
    uint32_t prescaler;
    uint32_t propSeg, phaseSeg1, phaseSeg2;

    // Calculate time quanta and prescaler
    for (prescaler = 1; prescaler <= 256; prescaler++) {
        timeQuanta = clkFreq / (baudRate * prescaler);
        if (timeQuanta >= 8 && timeQuanta <= 25) {
            break;
        }
    }

    if (prescaler > 256) {
        return ERROR_INVALID_BAUD_RATE;
    }

    // Optimize sample point at 75-80%
    propSeg = 1;
    phaseSeg1 = (timeQuanta * 3) / 4 - 2;
    phaseSeg2 = timeQuanta - propSeg - phaseSeg1 - 1;

    // Configure bit timing register
    FLEXCAN->CTRL1 = FLEXCAN_CTRL1_PRESDIV(prescaler - 1) |
                     FLEXCAN_CTRL1_RJW(1) |
                     FLEXCAN_CTRL1_PSEG1(phaseSeg1 - 1) |
                     FLEXCAN_CTRL1_PSEG2(phaseSeg2 - 1) |
                     FLEXCAN_CTRL1_PROPSEG(propSeg - 1);

    // Enable 3 samples per bit for low speeds
    if (baudRate < 125000) {
        FLEXCAN->CTRL1 |= FLEXCAN_CTRL1_SMP;
    }

    return 0;
}

/**
 * @brief Configure acceptance filters
 * @param numFilters: Number of filters to configure
 */
void FlexCAN_ConfigureFilters(uint8_t numFilters) {
    // Configure individual mask for each message buffer
    for (uint8_t i = 0; i < numFilters; i++) {
        FLEXCAN->RXIMR[i] = 0x1FFFFFFF;  // Match all bits initially
    }

    // Global mask configuration
    FLEXCAN->RXGMASK = 0x1FFFFFFF;       // Standard 11-bit mask
    FLEXCAN->RX14MASK = 0x1FFFFFFF;      // Extended 29-bit mask
    FLEXCAN->RX15MASK = 0x1FFFFFFF;
}
```

### CANopen Protocol Stack

```c
// CANopen object dictionary entries
typedef struct {
    uint16_t index;          // Object index
    uint8_t  subIndex;       // Sub-index
    uint32_t data;           // Data value
    uint8_t  dataType;       // Data type
    uint8_t  access;         // Access rights
} CANopen_Object;

// CANopen NMT (Network Management) states
typedef enum {
    NMT_INITIALIZING = 0,
    NMT_PRE_OPERATIONAL,
    NMT_OPERATIONAL,
    NMT_STOPPED
} CANopen_NMTState;

// CANopen message structures
typedef struct {
    uint32_t cobId;          // CAN object identifier
    uint8_t  dlc;            // Data length code
    uint8_t  data[8];        // Data payload
    bool     rtr;            // Remote transmission request
} CANopen_Message;

/**
 * @brief Initialize CANopen stack
 */
void CANopen_Init(void) {
    // Configure CANopen heartbeat producer
    CANopen_HeartbeatConfig heartbeat = {
        .producerTime = 1000,    // 1 second heartbeat
        .nodeId = 0x01,          // Node ID 1
        .state = NMT_INITIALIZING
    };

    // Configure SDO (Service Data Object) server
    CANopen_SDOConfig sdo = {
        .cobIdRx = 0x600 + heartbeat.nodeId,    // SDO client to server
        .cobIdTx = 0x580 + heartbeat.nodeId,    // SDO server to client
        .timeout = 1000                         // 1 second timeout
    };

    // Configure PDO (Process Data Object) transmission
    CANopen_PDOConfig txPdo1 = {
        .cobId = 0x180 + heartbeat.nodeId,      // TPDO1
        .transmissionType = 0x01,               // Event-driven
        .inhibitTime = 10,                      // 10ms minimum interval
        .mapping[0] = {0x6000, 0x01, 0x10},     // Status word
        .mapping[1] = {0x6040, 0x00, 0x08},     // Control word
        .mappingCount = 2
    };

    CANopen_PDOConfig rxPdo1 = {
        .cobId = 0x200 + heartbeat.nodeId,      // RPDO1
        .transmissionType = 0xFF,               // Event-driven
        .mapping[0] = {0x607A, 0x00, 0x20},     // Position target
        .mapping[1] = {0x60FF, 0x00, 0x20},     // Target velocity
        .mappingCount = 2
    };

    // Initialize state machine
    g_CANopenState = NMT_INITIALIZING;
    g_HeartbeatTimer = 0;
}

/**
 * @brief Process incoming CANopen messages
 * @param msg: Received CAN message
 */
void CANopen_ProcessMessage(const CANopen_Message* msg) {
    uint8_t functionCode = (msg->cobId >> 7) & 0x0F;
    uint8_t nodeId = msg->cobId & 0x7F;

    switch (functionCode) {
        case 0x00:  // NMT (Network Management)
            CANopen_HandleNMT(msg);
            break;

        case 0x01:  // Emergency
            CANopen_HandleEmergency(msg);
            break;

        case 0x0B:  // SDO Client to Server
            CANopen_HandleSDORequest(msg);
            break;

        case 0x0C:  // SDO Server to Client
            CANopen_HandleSDOResponse(msg);
            break;

        case 0x03:  // PDO TX (Transmit PDO)
        case 0x04:  // PDO RX (Receive PDO)
            CANopen_HandlePDO(msg);
            break;

        case 0x0E:  // Heartbeat
            CANopen_HandleHeartbeat(msg);
            break;
    }
}

/**
 * @brief Send SDO read request
 * @param index: Object dictionary index
 * @param subIndex: Object dictionary sub-index
 * @param nodeId: Target node ID
 */
void CANopen_SDORead(uint16_t index, uint8_t subIndex, uint8_t nodeId) {
    CANopen_Message msg;

    msg.cobId = 0x600 + nodeId;
    msg.dlc = 8;
    msg.data[0] = 0x40;                     // Read request
    msg.data[1] = index & 0xFF;
    msg.data[2] = (index >> 8) & 0xFF;
    msg.data[3] = subIndex;
    msg.data[4] = 0;
    msg.data[5] = 0;
    msg.data[6] = 0;
    msg.data[7] = 0;

    FlexCAN_SendMessage(&msg);
}

/**
 * @brief Send PDO transmission
 * @param pdoNum: PDO number (1-4)
 * @param data: Data to transmit
 * @param length: Data length in bytes
 */
void CANopen_PDOTransmit(uint8_t pdoNum, const uint8_t* data, uint8_t length) {
    CANopen_Message msg;

    msg.cobId = 0x180 + (pdoNum - 1) + g_NodeId;
    msg.dlc = (length > 8) ? 8 : length;
    memcpy(msg.data, data, length);

    FlexCAN_SendMessage(&msg);
}
```

### High-Level Communication Functions

```c
/**
 * @brief Send CAN message using specific message buffer
 * @param msg: Message to send
 * @param buffer: Message buffer number
 * @return: 0 on success, error code on failure
 */
int FlexCAN_SendMessage(const CANopen_Message* msg, uint8_t buffer) {
    // Check buffer availability
    if ((FLEXCAN->TIMER >> (24 + buffer)) & 0x01) {
        return ERROR_BUFFER_BUSY;
    }

    // Configure message buffer
    volatile uint32_t* mbBase = (volatile uint32_t*)(FLEXCAN_BASE + 0x80 + buffer * 0x10);

    // Clear code, mask, and control fields
    mbBase[0] = 0;
    mbBase[1] = 0;

    // Set identifier and control
    mbBase[0] = FLEXCAN_MB_ID(msg->cobId) |
               (msg->rtr ? FLEXCAN_MB_RTR : 0) |
               FLEXCAN_MB_CODE(0x0C);         // Data frame

    mbBase[1] = FLEXCAN_MB_LENGTH(msg->dlc) |
               FLEXCAN_MB_EDL;               // Extended data length

    // Copy data
    volatile uint32_t* dataReg = (volatile uint32_t*)(mbBase + 2);
    memcpy((void*)dataReg, msg->data, msg->dlc);

    // Activate transmission
    mbBase[0] |= FLEXCAN_MB_CODE(0x08);       // Transmit data frame

    return 0;
}

/**
 * @brief Receive CAN message from buffer
 * @param msg: Received message structure
 * @param buffer: Message buffer number
 * @return: 0 on success, error code on failure
 */
int FlexCAN_ReceiveMessage(CANopen_Message* msg, uint8_t buffer) {
    volatile uint32_t* mbBase = (volatile uint32_t*)(FLEXCAN_BASE + 0x80 + buffer * 0x10);

    // Check if buffer contains a new message
    uint8_t code = (mbBase[0] >> 24) & 0x0F;
    if (code != 0x02 && code != 0x06) {
        return ERROR_NO_MESSAGE;
    }

    // Extract message data
    msg->cobId = mbBase[0] & 0x1FFFFFFF;
    msg->rtr = (mbBase[0] & FLEXCAN_MB_RTR) != 0;
    msg->dlc = (mbBase[1] >> 16) & 0x0F;

    // Copy data
    volatile uint32_t* dataReg = (volatile uint32_t*)(mbBase + 2);
    memcpy(msg->data, (void*)dataReg, msg->dlc);

    // Mark buffer as inactive
    mbBase[0] = FLEXCAN_MB_CODE(0x04);

    return 0;
}

/**
 * @brief FlexCAN interrupt handler
 */
void FLEXCAN_IRQHandler(void) {
    uint32_t flags = FLEXCAN->IFLAG1;

    // Process receive interrupts
    for (uint8_t i = 0; i < 16; i++) {
        if (flags & (1 << i)) {
            CANopen_Message msg;
            if (FlexCAN_ReceiveMessage(&msg, i) == 0) {
                CANopen_ProcessMessage(&msg);
            }
        }
    }

    // Clear interrupt flags
    FLEXCAN->IFLAG1 = flags;
}
```

## Usage Examples

### Basic CAN Communication
```c
int main(void) {
    // System initialization
    SystemInit();

    // CAN configuration
    FlexCAN_Config canConfig = {
        .baudRate = 500000,          // 500 kbps
        .rxBufferSize = 8,
        .txBufferSize = 8,
        .numberOfFilters = 4,
        .enableLoopback = false,
        .enableBusOff = true
    };

    // Initialize CAN
    FlexCAN_Init(&canConfig);

    // Initialize CANopen
    CANopen_Init();

    // Main loop
    while (1) {
        // Handle CANopen protocol
        CANopen_Process();

        // Send heartbeat every second
        if (GetTick() - g_HeartbeatTimer > 1000) {
            CANopen_SendHeartbeat();
            g_HeartbeatTimer = GetTick();
        }

        Delay_us(1000);
    }
}
```

### Motor Control CAN Communication
```c
void SendMotorStatus(void) {
    uint8_t data[8];

    // Pack motor status data
    data[0] = (uint16_t)(g_MotorSpeed) & 0xFF;
    data[1] = ((uint16_t)(g_MotorSpeed) >> 8) & 0xFF;
    data[2] = (uint8_t)(g_MotorCurrent * 100.0f);
    data[3] = (uint8_t)(g_MotorTemperature);
    data[4] = g_MotorStatus;
    data[5] = g_FaultStatus;
    data[6] = 0;
    data[7] = 0;

    // Send via PDO
    CANopen_PDOTransmit(1, data, 6);
}

void ProcessMotorCommand(const CANopen_Message* msg) {
    if (msg->dlc >= 2) {
        // Extract speed command (RPM)
        uint16_t speedCmd = msg->data[0] | (msg->data[1] << 8);
        g_MotorSpeedRef = (float)speedCmd;

        // Extract other commands if available
        if (msg->dlc >= 4) {
            uint16_t currentLimit = msg->data[2] | (msg->data[3] << 8);
            g_CurrentLimit = (float)currentLimit / 100.0f;
        }
    }
}
```

## Configuration Notes

### Hardware Requirements
- CAN transceiver (e.g., TJA1040, SN65HVD230)
- 120Ω termination resistors at bus ends
- Proper signal integrity for high-speed CAN

### Network Design
- Maximum 1Mbit/s at 40m bus length
- Longer distances require lower baud rates
- Consider network topology and termination

### Error Handling
- Automatic bus-off recovery
- Error frame generation and handling
- Network monitoring and diagnostics

This template provides comprehensive CAN communication setup for industrial control applications using NS800RT7P65's FlexCAN module.