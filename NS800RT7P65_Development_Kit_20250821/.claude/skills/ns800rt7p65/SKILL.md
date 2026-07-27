---
name: ns800rt7p65-mcu
description: NS800RT7P65 dual-core Cortex-M7 development assistant for industrial motor control and DSP applications. Configure EPWM motor control, SDFM current sensing, EQEP encoder interfaces, eMATH acceleration, FlexCAN communication, and dual-core architecture. Use when working with NS800RT7P65 SDK examples, setting up three-phase motor control, implementing FOC algorithms, configuring industrial peripherals, or developing dual-core applications.
allowed-tools: Read, Grep, Glob, Write, Edit
---

# NS800RT7P65 Development Assistant

## 🚀 Chip Overview

The NS800RT7P65 is a high-performance dual-core Cortex-M7 microcontroller optimized for industrial and motor control applications:

### Core Features
- **Dual Cortex-M7 cores**: Symmetric 400MHz CPUs with FPU and DSP instruction sets
- **eMATH Accelerator**: 4 single-precision floating-point multiply-accumulate units for FFT/matrix operations
- **MMATH Units**: Individual math units per core for trigonometric functions
- **Memory System**: 1MB Flash, 512KB SRAM with ECC support
- **Industrial Peripherals**: EPWM, EQEP, SDFM, CMPSS, FlexCAN, LIN, PMBUS
- **Communication**: SPI, I2C, UART, QSPI, EMIF interfaces

## 🎯 Key Capabilities

### 1. Dual-Core Architecture Support
- Configure asymmetric master-slave operation (CPU1 master, CPU2 slave)
- Set up inter-core communication via MU (Messaging Unit)
- Manage resource sharing with SEMA (Semaphore) blocks
- Optimize memory allocation for dual-core execution

### 2. Hardware Acceleration
- **eMATH**: FFT/iFFT transforms, matrix operations, convolution, FIR filtering
- **MMATH**: Hardware-accelerated trigonometric and logarithmic functions
- Performance optimization for DSP algorithms and motor control

### 3. Industrial Control Peripherals
- **EPWM**: Advanced PWM generation with dead-time control and fault protection
- **EQEP**: Quadrature encoder interface for position/velocity feedback
- **SDFM**: Sigma-delta filter for high-resolution current sensing
- **CMPSS**: Comparator subsystem with configurable hysteresis

### 4. Communication Interfaces
- **FlexCAN**: CAN 2.0B protocol for automotive/industrial networks
- **PMBUS**: Power management bus for power supply communication
- **LIN**: Local Interconnect Network for low-cost automotive links
- **QSPI**: Quad SPI for high-speed external flash access

## 🛠️ Development Workflow

### Quick Start
```
"I need to configure a three-phase inverter using NS800RT7P65"
→ Automatically generates EPWM configuration, dead-time settings, fault protection

"Set up dual-core motor control with FOC algorithm"
→ Configures both cores, inter-core communication, eMATH acceleration

"Implement CAN communication for industrial automation"
→ Generates FlexCAN configuration with CANopen protocol stack
```

### Configuration Templates Available
- **Motor Control**: PMSM/BLDC FOC, sensorless control, encoder feedback
- **Power Conversion**: DC-DC converters, inverters, PFC circuits
- **Communication**: CANopen, J1939, Modbus, PMBUS stacks
- **Signal Processing**: FFT analysis, FIR filters, PID controllers
- **Safety**: Fault detection, redundant systems, secure boot

### Example Applications
1. **Electric Vehicle Motor Control**: FOC algorithm with eMATH acceleration
2. **Industrial Inverter**: Three-phase inverter with SVPWM modulation
3. **Power Supply**: Digital control with PMBUS communication
4. **Automation Controller**: Multi-axis motion control with CANopen network

## 📚 Usage Examples

### Motor Control Configuration
```
Generate code for PMSM motor control:
- Dual FOC current loops on CPU1
- Speed control on CPU2
- eMATH-optimized Clarke/Park transforms
- SVPWM generation with EPWM modules
```

### Communication Setup
```
Configure FlexCAN for industrial network:
- 500 kbps baud rate
- Extended identifier support
- CANopen protocol stack
- DMA-based message handling
```

### DSP Algorithm Implementation
```
Implement real-time FFT analysis:
- 1024-point FFT using eMATH accelerator
- Overlap-save processing for continuous analysis
- Hardware-triggered ADC sampling
- Results transmitted via CAN
```

## 🔧 Template Categories

### System Configuration
- [Clock tree configuration](templates/clock-config.md)
- [Power management setup](templates/power-config.md)
- [Dual-core initialization](templates/dual-core-init.md)
- [Memory map configuration](templates/memory-map.md)

### Peripheral Drivers
- [EPWM motor control](templates/epwm-motor.md)
- [EQEP encoder interface](templates/eqep-config.md)
- [SDFM current sensing](templates/sdfm-config.md)
- [FlexCAN communication](templates/flexcan-config.md)

### Algorithm Libraries
- [FOC motor control](examples/foc-algorithm.md)
- [FFT signal processing](examples/fft-processing.md)
- [PID controllers](examples/pid-control.md)
- [SMO sensorless observers](examples/smo-observer.md)

## 🎯 Best Practices

### Development Guidelines
1. **Always initialize clocks** before configuring peripherals
2. **Use eMATH acceleration** for computationally intensive algorithms
3. **Implement proper synchronization** between dual cores
4. **Enable hardware protection** for power electronics applications
5. **Follow safety standards** for industrial control systems

### Performance Optimization
- Leverage eMATH's 4 parallel processing units
- Use DMA for data transfers to reduce CPU load
- Optimize memory access patterns for cache efficiency
- Balance workload between dual cores

### Safety Considerations
- Implement redundant safety mechanisms
- Use hardware fault protection features
- Add watchdog timers and brownout detection
- Validate all configurations before deployment

## 📖 Reference Materials

- [NS800RT7P65 Datasheet](docs/datasheet.md)
- [Peripheral Register Reference](docs/register-reference.md)
- [Application Notes](docs/application-notes.md)
- [Example Projects](examples/README.md)

## 🤖 Automation Scripts

### Available Scripts
- [`generate-project.py`](scripts/generate-project.py): Generate complete project structure
- [`validate-config.py`](scripts/validate-config.py): Validate peripheral configurations
- [`optimize-code.py`](scripts/optimize-code.py): Optimize generated code for performance
- [`build-flash.py`](scripts/build-flash.py): Build and flash to target hardware

### Script Usage
```bash
# Generate motor control project
python scripts/generate-project.py --template motor-control --mcu ns800rt7p65

# Validate EPWM configuration
python scripts/validate-config.py --peripheral EPWM --config epwm_config.json

# Build and flash example
python scripts/build-flash.py --project examples/motor-control --target nsinepad
```

This skill provides comprehensive support for NS800RT7P65 development, from basic peripheral configuration to complex dual-core motor control systems. Use it whenever you need to:

- Configure NS800RT7P65 peripherals and system architecture
- Implement motor control or power electronics algorithms
- Set up communication protocols for industrial applications
- Optimize performance using hardware accelerators
- Debug complex dual-core interactions
- Generate production-ready firmware templates

The skill automatically applies industry best practices and safety standards for industrial control applications.