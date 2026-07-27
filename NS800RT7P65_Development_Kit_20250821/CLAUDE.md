# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

# NS800RT7P65 Development Kit

This is the NS800RT7P65 SDK (Software Development Kit) for developing firmware on the NS800RT7P65 dual-core microcontroller from NOVOSENSE. The MCU features dual Cortex-M7 cores running in asymmetric master-slave configuration, with extensive peripheral support for motor control and industrial applications.

## Key Information

- **MCU**: NS800RT7P65 - Dual Cortex-M7 cores (symmetric cores, asymmetric operation)
- **SDK Version**: v0.1.0 Beta (released 2025.07.29)
- **Examples**: 223 single-core examples + 12 dual-core examples
- **Peripheral Drivers**: 51 peripherals including EPWM, ADC, EMATH, FlexCAN, QSPI, etc.
- **Documentation Language**: Primarily Chinese

## Development Commands

### Building Examples with IAR EWARM

```bash
# Open IAR workspace for single-core examples
cd NS800RT7P65/SDK/NS800RT7P65X-SDK-Beta-v0.1.0/examples/device_support/ns800rt7p65x/examples
# Open WorkSpace-IAR.eww in IAR EWARM v9.50.2 or later

# For dual-core examples
cd NS800RT7P65/SDK/NS800RT7P65X-SDK-Beta-v0.1.0/examples/device_support/ns800rt7p65x/multicore_examples
# Open WorkSpace-IAR.eww
```

### Building Examples with Keil MDK-ARM

```bash
# Open Keil workspace for single-core examples
cd NS800RT7P65/SDK/NS800RT7P65X-SDK-Beta-v0.1.0/examples/device_support/ns800rt7p65x/examples
# Open WorkSpace-Keil.uvmpw in Keil MDK-ARM v5.40 or later

# For dual-core examples
cd NS800RT7P65/SDK/NS800RT7P65X-SDK-Beta-v0.1.0/examples/device_support/ns800rt7p65x/multicore_examples
# Open WorkSpace-Keil.uvmpw

# Use "Batch Build" feature to compile both CPU1 and CPU2 projects simultaneously
```

### Installing CMSIS Packs

```bash
# Install device support pack first (required before building)
cd NS800RT7P65/SDK/NS800RT7P65X-SDK-Beta-v0.1.0/utilities/pack/MDK
# Double-click NOVOSENSE.NS800RT7XXX.x.x.x.pack to install in Keil

cd NS800RT7P65/SDK/NS800RT7P65X-SDK-Beta-v0.1.0/utilities/pack/IAR
# Install the IAR pack according to IAR documentation
```

## SDK Architecture

### Directory Structure

```
NS800RT7P65/
├── SDK/NS800RT7P65X-SDK-Beta-v0.1.0/
│   ├── boards/ns800rt7p65x/        # Board support files
│   ├── cmsis/core/                 # CMSIS-Core headers
│   ├── drivers/ns800rt7p65x/       # 51 peripheral HAL drivers
│   │   ├── inc/                    # Driver headers
│   │   └── src/                    # Driver implementations
│   ├── examples/device_support/ns800rt7p65x/
│   │   ├── examples/               # 223 single-core examples
│   │   ├── multicore_examples/     # 12 dual-core examples
│   │   └── common/                 # Shared startup and system files
│   ├── third_party/
│   │   ├── FreeRTOS/              # FreeRTOS RTOS
│   │   └── coremark/              # CoreMark benchmark
│   ├── utilities/
│   │   ├── pack/                   # CMSIS-Pack files for IDE integration
│   │   └── svd/                    # System View Description files
│   └── doc/                        # Example descriptions (Chinese)
├── datasheet&user_manual/          # MCU datasheets and manuals
├── application/                    # Application notes
├── hardware/PCB_package/           # PCB footprints and schematics
├── NSSinePad/                      # Development board schematics
└── tools/                          # NovoPinmux and DAPLink tools
```

### Example Project Structure

Each example follows this structure:

```
example_name/
├── IAR/                    # IAR EWARM project files
│   ├── *.ewp              # IAR project file
│   └── *.icf              # IAR linker script
├── MDK/                    # Keil MDK-ARM project files
│   ├── *.uvprojx          # Keil project file
│   └── *.sct              # Keil scatter file
├── user/                   # Shared source code
│   ├── *.c                # Application source
│   └── *.h                # Application headers
└── README.md               # Example description
```

## Dual-Core Development

### Architecture Overview

The NS800RT7P65 uses **asymmetric dual-core** architecture:

- **CPU1 (Master)**: Boots first, controls CPU2 lifecycle, uses Access Port (AP) 0x00
- **CPU2 (Slave)**: Held in reset until released by CPU1, uses Access Port (AP) 0x02

### Boot Sequence

1. System powers on, CPU1 starts executing from flash
2. CPU2 remains in reset (held state)
3. CPU1 initializes peripherals and shared resources
4. CPU1 calls `CPU1_releaseCpu2Proc()` to release CPU2 reset
5. CPU2 begins executing from its configured entry point

### Dual-Core Project Structure

Multicore projects contain separate CPU1 and CPU2 workspaces:

```
multicore_example/
├── IAR/
│   ├── cpu1/               # CPU1 project
│   │   ├── *.ewd
│   │   ├── *.ewp
│   │   └── multicore_setup.xml
│   ├── cpu2/               # CPU2 project
│   └── *.eww               # Workspace file (opens both)
├── MDK/
│   ├── cpu1/               # CPU1 project
│   ├── cpu2/               # CPU2 project
│   └── *.uvmpw             # Multi-project workspace
└── user/
    ├── cpu1/               # CPU1 application code
    └── cpu2/               # CPU2 application code
```

### Debugging Dual-Core Applications

**Important Debugger Configuration:**

- **CPU1**: Configure debugger Access Port to **0x00**
- **CPU2**: Configure debugger Access Port to **0x02**
- Use **NSSinePad DAPLink v2** debugger

**Debug Workflow (MDK/IAR):**

1. Open the multi-project workspace (.uvmpw or .eww)
2. Use "Batch Build" to compile both CPU1 and CPU2 projects
3. Set CPU1 project as active, configure debugger AP to 0x00
4. Start debugging CPU1, let it run (this releases CPU2 reset)
5. Switch to CPU2 project, configure debugger AP to 0x02
6. Start debugging CPU2 (requires CPU1 to have released reset)
7. Both cores can now be debugged simultaneously in separate IDE windows

**Critical Notes:**
- Resetting CPU1 will reset both cores
- Resetting CPU2 only resets CPU2
- Never attempt to debug CPU2 while CPU1 has not released its reset
- Exit CPU2 debug session before exiting CPU1 session

### Inter-Core Communication

The SDK provides these mechanisms for CPU1-CPU2 communication:

- **MU (Messaging Unit)**: Message passing between cores (see `mu_message_transmission` example)
- **SEMA (Semaphore)**: Resource locking for shared peripherals (see `sema_shared_peripheral` example)
- **Shared Memory**: Direct memory access between cores (configure in linker scripts)

## Peripheral Categories

The SDK includes drivers and examples for these peripheral groups:

**Motor Control:**
- EPWM (Enhanced PWM) - 18 examples
- EQEP (Enhanced Quadrature Encoder) - 7 examples
- SDFM (Sigma-Delta Filter Module) - 5 examples
- ECAP (Enhanced Capture) - 8 examples
- CMPSS (Comparator Subsystem) - 4 examples

**Math Accelerators:**
- EMATH - 19 examples for trigonometric and math functions
- MMATH - 12 examples for hardware math operations

**Communication:**
- FlexCAN - 13 examples
- LIN/UART - 16 examples
- I2C - 8 examples
- SPI - 8 examples
- PMBUS - 6 examples

**Memory & Storage:**
- QSPI (Quad SPI) - 4 examples for external flash
- Flash Controller (FMU) - 2 examples

**Timing & Power:**
- BTIM (Basic Timer) - 3 examples
- LPTIM (Low-Power Timer) - 10 examples
- PWR (Power Management) - 5 examples
- IWDG (Independent Watchdog) - multiple variants

**Security:**
- AES/HASH - cryptographic functions
- TRNG (True Random Number Generator)
- CRC/BGCRC - checksum calculators

**System:**
- RCC (Reset and Clock Control) - 7 examples
- DCC (Dual Clock Comparator) - 2 examples for clock monitoring
- GPIO - 6 examples
- DMA/DMAMUX/EDMA

## Common Development Patterns

### Peripheral Initialization Pattern

All peripheral examples follow this pattern:

```c
// 1. Enable peripheral clock
RCC_peripheralClockEnable();

// 2. Configure GPIO pins (if needed)
GPIO_setupPinMux();

// 3. Initialize peripheral
PERIPHERAL_init();

// 4. Configure peripheral-specific features
PERIPHERAL_configure();

// 5. Enable interrupts (if needed)
NVIC_enableIRQ();

// 6. Start peripheral
PERIPHERAL_enable();
```

### Dual-Core Resource Management

When sharing peripherals between cores:

```c
// CPU1 (Master)
SEMA_lock(SEMA_PERIPHERAL_ID);
// Use peripheral
SEMA_unlock(SEMA_PERIPHERAL_ID);

// CPU2 (Slave)
SEMA_lock(SEMA_PERIPHERAL_ID);
// Use peripheral
SEMA_unlock(SEMA_PERIPHERAL_ID);
```

## Memory Map

Key memory regions (see linker scripts in `common/startup_system/`):

- **Flash**: Separate regions for CPU1 and CPU2 code
- **SRAM**: Partitioned between CPU1, CPU2, and shared memory
- **Peripherals**: Memory-mapped peripheral registers
- **QSPI**: External flash memory interface

Linker scripts are located at:
- IAR: `examples/device_support/ns800rt7p65x/common/startup_system/IAR/icf/`
- MDK: `examples/device_support/ns800rt7p65x/common/startup_system/MDK/sct/`

## Tools and Utilities

### NovoPinmux

Pin multiplexing configuration tool for the NS800RT7P65.

```bash
# Extract and run the tool
cd NS800RT7P65/tools/
unzip NovoPinmux_V1.1.0.zip
# Run NovoPinmux application to generate pin configuration code
```

### NSSinePad DAPLink

Debug adapter firmware for the NSSinePad development board.

```bash
# Extract DAPLink firmware
cd NS800RT7P65/tools/
unzip daplink.zip
# Flash to debug adapter following instructions
```

## Documentation References

All documentation is in Chinese. Key documents:

1. **NS800RT7P65 数据手册 (Datasheet)**: `datasheet&user_manual/NS800RT7P65 数据手册_Preliminary_Rev0.61.pdf`
   - Pin descriptions, electrical characteristics, peripheral specifications

2. **NS800RT7P65 用户手册 (User Manual)**: `datasheet&user_manual/NS800RT7P65D(S) 用户手册_Preliminary_Rev0.1.pdf`
   - Register descriptions, peripheral programming

3. **NS800RT7xxx 双核工程使用手册 (Dual-Core Manual)**: `application/NS800RT7xxx 双核工程使用手册 V1.0.pdf`
   - Dual-core debugging procedures for IAR and MDK

4. **NS800RTx eMATH应用笔记 (eMATH Application Note)**: `application/NS800RTx eMATH应用笔记V1.0.pdf`
   - Hardware math accelerator usage

5. **NS800RT7XXX系列样例说明 (Example Descriptions)**: `SDK/NS800RT7P65X-SDK-Beta-v0.1.0/doc/NS800RT7XXX系列样例说明_Rev1.0.0.pdf`
   - Descriptions of all 235 example projects

6. **NSSinePad应用笔记 (NSSinePad Application Note)**: `NSSinePad/NSSinePad与示例程序应用笔记V1.0(P65).pdf`
   - Development board usage and example programs

## Important Notes

- Always install the CMSIS device pack from `utilities/pack/` before building projects
- For dual-core projects, CPU1 must be running before attempting to debug CPU2
- The SDK uses version numbering where even numbers are non-GCC, odd numbers are GCC versions
- Many examples have dependencies on specific GPIO configurations - refer to the README.md in each example
- Hardware math accelerators (EMATH/MMATH) provide significant performance benefits for control algorithms
- When using FreeRTOS, refer to third-party documentation as it's a standard component
