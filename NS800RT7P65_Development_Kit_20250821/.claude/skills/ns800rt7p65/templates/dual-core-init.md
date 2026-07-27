# NS800RT7P65 Dual-Core Initialization Template

## Master-Slave Configuration (CPU1 Master, CPU2 Slave)

### System Architecture
- **CPU1 (Master)**: Controls system initialization, motor control loops
- **CPU2 (Slave)**: Handles communication, monitoring, auxiliary tasks
- **MU (Messaging Unit)**: Inter-core communication channel
- **SEMA (Semaphores)**: Resource sharing between cores
- **Shared Memory**: Common data exchange area

### Memory Map Configuration

```c
// Linker script - CPU1 (Master)
MEMORY {
    /* Flash memory */
    FLASH (rx) : ORIGIN = 0x00000000, LENGTH = 512K   /* CPU1 Flash */

    /* SRAM partitions */
    SRAM1 (rwx) : ORIGIN = 0x20000000, LENGTH = 128K  /* CPU1 private */
    SHARED_RAM (rwx) : ORIGIN = 0x20020000, LENGTH = 64K /* Shared */
    SRAM2 (rwx) : ORIGIN = 0x20030000, LENGTH = 128K  /* CPU2 private */
}

// Shared data structure
typedef struct {
    volatile float motorSpeed;       // Motor speed (RPM)
    volatile float motorCurrent[3];  // Three-phase currents
    volatile uint32_t systemStatus;  // System status flags
    volatile uint16_t controlParams; // Control parameters
    volatile uint8_t commands[16];   // Command queue
    volatile uint8_t responses[16];  // Response queue
} SharedData;

__attribute__((section(".shared_ram")))
SharedData g_SharedData;
```

### CPU1 Master Initialization

```c
#include "ns800rt7p65.h"
#include "mu.h"
#include "sema.h"

/**
 * @brief CPU1 (Master) initialization sequence
 */
void CPU1_MasterInit(void) {
    // 1. System clock and power initialization
    SystemClock_Config();
    PowerManagement_Config();

    // 2. Enable peripheral clocks
    RCC->AHBCLKCTRL0 |= RCC_AHBCLKCTRL0_MUEN |      // Messaging Unit
                         RCC_AHBCLKCTRL0_SEMAEN;    // Semaphores

    // 3. Configure MU (Messaging Unit)
    MU->GCR = MU_GCR_NMI_M2EN;                      // Enable NMI from CPU2
    MU->BCR = MU_BCR_BRDYIE_M1 |                    // RX ready interrupt
             MU_BCR_BTIE_M1;                       // TX complete interrupt

    // 4. Initialize shared data structures
    memset(&g_SharedData, 0, sizeof(SharedData));
    g_SharedData.systemStatus = STATUS_CPU1_READY;

    // 5. Release CPU2 from reset
    RCC->CPUSYSCR &= ~RCC_CPUSYSCR_CPU2_HOLD;       // Release CPU2 reset

    // 6. Wait for CPU2 ready signal
    while ((g_SharedData.systemStatus & STATUS_CPU2_READY) == 0) {
        __NOP();
    }

    // 7. Enable inter-core communication
    MU->TCR = MU_TCR_TE0 |                          // Enable TX channel 0
              MU_TCR_TE1;                           // Enable TX channel 1
    MU->RCR = MU_RCR_RE0 |                          // Enable RX channel 0
              MU_RCR_RE1;                           // Enable RX channel 1

    // 8. Configure NVIC for MU interrupts
    NVIC_SetPriority(MU_IRQn, 2);
    NVIC_EnableIRQ(MU_IRQn);

    // 9. System is ready - start main application
    g_SharedData.systemStatus |= STATUS_SYSTEM_READY;
}

/**
 * @brief Send message to CPU2
 * @param message: Message to send
 * @return: 0 on success, error code on failure
 */
int CPU1_SendMessage(uint32_t message) {
    // Wait for TX register to be ready
    while ((MU->TSR & MU_TSR_TE0) == 0) {
        __NOP();
    }

    // Send message
    MU->TR[0] = message;

    return 0;
}

/**
 * @brief Receive message from CPU2
 * @return: Received message (0 if no message)
 */
uint32_t CPU1_ReceiveMessage(void) {
    if (MU->RSR & MU_RSR_RF0) {
        return MU->RR[0];
    }
    return 0;
}

/**
 * @brief MU interrupt handler for CPU1
 */
void MU_IRQHandler(void) {
    uint32_t status = MU->SR;

    // Check for received message
    if (status & MU_SR_RF0) {
        uint32_t message = MU->RR[0];
        HandleCPU2Message(message);
    }

    // Check for transmission complete
    if (status & MU_SR_TC0) {
        TransmissionComplete();
    }

    // Clear interrupt flags
    MU->FCR = MU_FCR_RF0 | MU_FCR_TC0;
}
```

### CPU2 Slave Initialization

```c
/**
 * @brief CPU2 (Slave) initialization sequence
 */
void CPU2_SlaveInit(void) {
    // 1. Wait for system initialization by CPU1
    while ((g_SharedData.systemStatus & STATUS_CPU1_READY) == 0) {
        __NOP();
    }

    // 2. Initialize CPU2 peripherals
    Communication_Init();         // CAN, UART, etc.
    Monitoring_Init();            // Temperature, voltage monitoring
    UserInterface_Init();         // LEDs, buttons, display

    // 3. Configure MU (Messaging Unit)
    MU->GCR = MU_GCR_NMI_M1EN;                      // Enable NMI from CPU1
    MU->BCR = MU_BCR_BRDYIE_M2 |                    // RX ready interrupt
             MU_BCR_BTIE_M2;                       // TX complete interrupt

    // 4. Enable MU channels
    MU->TCR = MU_TCR_TE0 |                          // Enable TX channel 0
              MU_TCR_TE1;                           // Enable TX channel 1
    MU->RCR = MU_RCR_RE0 |                          // Enable RX channel 0
              MU_RCR_RE1;                           // Enable RX channel 1

    // 5. Configure NVIC for MU interrupts
    NVIC_SetPriority(MU_IRQn, 3);
    NVIC_EnableIRQ(MU_IRQn);

    // 6. Signal ready to CPU1
    g_SharedData.systemStatus |= STATUS_CPU2_READY;

    // 7. Send ready message to CPU1
    MU->TR[0] = MSG_CPU2_READY;
}

/**
 * @brief MU interrupt handler for CPU2
 */
void MU_IRQHandler(void) {
    uint32_t status = MU->SR;

    // Check for received message from CPU1
    if (status & MU_SR_RF0) {
        uint32_t message = MU->RR[0];
        HandleCPU1Message(message);
    }

    // Clear interrupt flags
    MU->FCR = MU_FCR_RF0 | MU_FCR_TC0;
}
```

### Resource Sharing with Semaphores

```c
// Semaphore IDs for resource sharing
#define SEMAPHORE_ADC        0    // ADC access
#define SEMAPHORE_SPI        1    // SPI access
#define SEMAPHORE_CAN        2    // CAN access
#define SEMAPHORE_GPIO       3    // GPIO access

/**
 * @brief Acquire semaphore for resource access
 * @param semId: Semaphore ID
 * @param timeout: Timeout in milliseconds
 * @return: 0 on success, error code on timeout
 */
int Semaphore_Acquire(uint8_t semId, uint32_t timeout) {
    uint32_t startTime = GetTick();

    while ((SEMA->R[semId] & SEMA_R_LOCK) == 0) {
        if (timeout != 0 && (GetTick() - startTime) > timeout) {
            return ERROR_TIMEOUT;
        }
        __NOP();
    }

    // Acquire semaphore
    SEMA->R[semId] = 0;
    return 0;
}

/**
 * @brief Release semaphore
 * @param semId: Semaphore ID
 */
void Semaphore_Release(uint8_t semId) {
    SEMA->R[semId] = SEMA_R_LOCK;
}

/**
 * @brief Example: Shared ADC access
 */
float ReadSharedVoltage(uint8_t channel) {
    float voltage;

    // Acquire ADC semaphore
    if (Semaphore_Acquire(SEMAPHORE_ADC, 100) == 0) {
        // Configure ADC channel
        ADC->CHSELR = (1 << channel);

        // Start conversion
        ADC->CR |= ADC_CR_ADSTART;

        // Wait for completion
        while ((ADC->ISR & ADC_ISR_EOC) == 0) {
            __NOP();
        }

        // Read result
        uint16_t adcValue = ADC->DR;
        voltage = (float)adcValue * 3.3f / 4096.0f;

        // Release semaphore
        Semaphore_Release(SEMAPHORE_ADC);
    } else {
        voltage = -1.0f;  // Error indicator
    }

    return voltage;
}
```

### Application Example: Motor Control System

```c
// CPU1 (Master) - Main motor control
void CPU1_MainLoop(void) {
    while (1) {
        // Read motor currents (shared resource)
        float ia = g_SharedData.motorCurrent[0];
        float ib = g_SharedData.motorCurrent[1];
        float ic = g_SharedData.motorCurrent[2];

        // Clarke and Park transforms (eMATH accelerated)
        float i_alpha, i_beta;
        EMATH_ClarkeTransform(ia, ib, ic, &i_alpha, &i_beta);

        float i_d, i_q;
        EMATH_ParkTransform(i_alpha, i_beta, angle, &i_d, &i_q);

        // Current control loops
        float v_d = PID_Control_d(i_d_ref, i_d);
        float v_q = PID_Control_q(i_q_ref, i_q);

        // Inverse Park transform
        float v_alpha, v_beta;
        EMATH_InverseParkTransform(v_d, v_q, angle, &v_alpha, &v_beta);

        // Generate SVPWM
        SVPWM_Generate(v_alpha, v_beta, Vbus);

        // Update speed to shared memory
        g_SharedData.motorSpeed = estimatedSpeed;

        // 10 kHz control loop
        Delay_us(100);
    }
}

// CPU2 (Slave) - Communication and monitoring
void CPU2_MainLoop(void) {
    while (1) {
        // Read actual currents from ADC
        g_SharedData.motorCurrent[0] = ReadCurrent(0);
        g_SharedData.motorCurrent[1] = ReadCurrent(1);
        g_SharedData.motorCurrent[2] = ReadCurrent(2);

        // Handle CAN communication
        ProcessCANMessages();

        // Update system status
        g_SharedData.systemStatus = GetSystemStatus();

        // Check for commands from CPU1
        uint32_t message = CPU2_ReceiveMessage();
        if (message != 0) {
            HandleCPU1Command(message);
        }

        // 1 kHz monitoring loop
        Delay_us(1000);
    }
}
```

## Configuration Notes

### Boot Sequence
1. CPU1 starts first, initializes system
2. CPU1 releases CPU2 from reset
3. CPU2 initializes its peripherals
4. Both cores signal ready
5. System becomes operational

### Communication Strategies
- **MU**: Fast inter-core messaging (32-bit words)
- **Shared Memory**: High-bandwidth data exchange
- **Semaphores**: Resource synchronization
- **Interrupts**: Event-driven communication

### Performance Optimization
- Balance workload between cores
- Minimize shared resource contention
- Use DMA for high-speed data transfers
- Optimize interrupt frequencies

This template provides a complete foundation for dual-core applications using NS800RT7P65's asymmetric multiprocessing capabilities.