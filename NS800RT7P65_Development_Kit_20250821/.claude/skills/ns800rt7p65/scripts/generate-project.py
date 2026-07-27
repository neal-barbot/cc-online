#!/usr/bin/env python3
"""
NS800RT7P65 Project Generator
Generates complete project structures for NS800RT7P65 development
"""

import os
import sys
import json
import argparse
from pathlib import Path
from typing import Dict, List, Any

class ProjectGenerator:
    """Generate NS800RT7P65 firmware projects"""

    def __init__(self):
        self.templates_dir = Path(__file__).parent.parent / "templates"
        self.examples_dir = Path(__file__).parent.parent / "examples"

        # Project templates
        self.templates = {
            "motor-control": {
                "description": "Three-phase motor control with FOC algorithm",
                "files": ["dual-core-init.md", "epwm-motor.md", "eqep-config.md"],
                "examples": ["foc-motor-control.md"]
            },
            "dsp-processing": {
                "description": "Digital signal processing with eMATH acceleration",
                "files": ["clock-config.md"],
                "examples": ["emath-dsp.md"]
            },
            "industrial-comm": {
                "description": "Industrial communication with CAN and fieldbuses",
                "files": ["flexcan-config.md", "power-config.md"],
                "examples": []
            },
            "power-converter": {
                "description": "DC-DC converter and power electronics control",
                "files": ["epwm-motor.md", "sdfm-config.md", "cmpss-config.md"],
                "examples": []
            }
        }

        # MCU configuration database
        self.mcu_config = {
            "NS800RT7P65": {
                "cores": 2,
                "max_freq": 400000000,
                "flash_size": 1048576,
                "sram_size": 524288,
                "peripherals": {
                    "EPWM": 18,
                    "EQEP": 4,
                    "SDFM": 4,
                    "CMPSS": 4,
                    "FlexCAN": 2,
                    "UART": 6,
                    "SPI": 4,
                    "I2C": 4,
                    "ADC": 4,
                    "TIMER": 16
                }
            }
        }

    def generate_project(self, project_type: str, project_name: str,
                        output_dir: str = None) -> bool:
        """Generate a complete project structure"""

        if project_type not in self.templates:
            print(f"Error: Unknown project type '{project_type}'")
            print(f"Available types: {', '.join(self.templates.keys())}")
            return False

        if output_dir is None:
            output_dir = os.getcwd()

        project_dir = Path(output_dir) / project_name
        template_info = self.templates[project_type]

        print(f"Generating {project_type} project: {project_name}")
        print(f"Output directory: {project_dir}")

        # Create project directory structure
        self._create_directory_structure(project_dir, project_type)

        # Generate configuration files
        self._generate_config_files(project_dir, project_type)

        # Generate source files from templates
        self._generate_source_files(project_dir, template_info)

        # Generate build files
        self._generate_build_files(project_dir, project_type)

        # Copy documentation
        self._generate_documentation(project_dir, template_info)

        print(f"✅ Project '{project_name}' generated successfully!")
        self._print_project_summary(project_dir)

        return True

    def _create_directory_structure(self, project_dir: Path, project_type: str):
        """Create standard directory structure"""

        directories = [
            "src",
            "inc",
            "src/cpu1",
            "src/cpu2",
            "startup",
            "linker",
            "drivers",
            "middleware",
            "examples",
            "docs",
            "tests",
            "build"
        ]

        for dir_name in directories:
            (project_dir / dir_name).mkdir(parents=True, exist_ok=True)

        # Create special directories for specific project types
        if project_type == "motor-control":
            (project_dir / "algorithms").mkdir(exist_ok=True)
            (project_dir / "parameters").mkdir(exist_ok=True)
        elif project_type == "dsp-processing":
            (project_dir / "signal-processing").mkdir(exist_ok=True)
            (project_dir / "filter-designs").mkdir(exist_ok=True)

    def _generate_config_files(self, project_dir: Path, project_type: str):
        """Generate configuration files"""

        # MCU configuration
        mcu_config = {
            "mcu": "NS800RT7P65",
            "clock_freq": 400000000,
            "project_type": project_type,
            "features": self._get_project_features(project_type)
        }

        with open(project_dir / "config.json", "w") as f:
            json.dump(mcu_config, f, indent=2)

        # Pin configuration
        self._generate_pin_config(project_dir, project_type)

        # Memory configuration
        self._generate_memory_config(project_dir)

    def _get_project_features(self, project_type: str) -> List[str]:
        """Get features required for project type"""
        feature_map = {
            "motor-control": ["dual-core", "epwm", "eqep", "sdfm", "emath", "flexcan"],
            "dsp-processing": ["emath", "mmath", "high-speed-adc", "dma"],
            "industrial-comm": ["flexcan", "uart", "spi", "i2c", "pmbus"],
            "power-converter": ["epwm", "sdfm", "cmpss", "adc", "protection"]
        }
        return feature_map.get(project_type, [])

    def _generate_pin_config(self, project_dir: Path, project_type: str):
        """Generate pin configuration file"""

        pin_configs = {
            "motor-control": {
                "EPWM1A": "PA0", "EPWM1B": "PA1",
                "EPWM2A": "PA2", "EPWM2B": "PA3",
                "EPWM3A": "PA4", "EPWM3B": "PA5",
                "EQEP1A": "PB0", "EQEP1B": "PB1", "EQEP1I": "PB2",
                "SDFM1": "PC0", "SDFM2": "PC1", "SDFM3": "PC2"
            },
            "dsp-processing": {
                "ADC1": "PA0", "ADC2": "PA1",
                "DAC1": "PA2", "DAC2": "PA3",
                "TIMER1": "PB0", "TIMER2": "PB1"
            },
            "industrial-comm": {
                "CAN1_TX": "PA0", "CAN1_RX": "PA1",
                "UART1_TX": "PA2", "UART1_RX": "PA3",
                "SPI1_MOSI": "PB0", "SPI1_MISO": "PB1", "SPI1_SCK": "PB2",
                "I2C1_SDA": "PC0", "I2C1_SCL": "PC1"
            }
        }

        pins = pin_configs.get(project_type, {})

        with open(project_dir / "pins.json", "w") as f:
            json.dump(pins, f, indent=2)

    def _generate_memory_config(self, project_dir: Path):
        """Generate memory configuration for linker scripts"""

        memory_config = {
            "flash": {
                "origin": "0x00000000",
                "length": "1024K",
                "cpu1_region": "0x00000000-0x0007FFFF",
                "cpu2_region": "0x00080000-0x000FFFFF"
            },
            "sram": {
                "origin": "0x20000000",
                "length": "512K",
                "cpu1_private": "0x20000000-0x0001FFFF",
                "shared": "0x20020000-0x0002FFFF",
                "cpu2_private": "0x20030000-0x0004FFFF"
            },
            "peripherals": {
                "origin": "0x40000000",
                "length": "64K"
            }
        }

        with open(project_dir / "memory.json", "w") as f:
            json.dump(memory_config, f, indent=2)

    def _generate_source_files(self, project_dir: Path, template_info: Dict):
        """Generate source files from templates"""

        # Generate main.c
        main_c_content = self._generate_main_c(template_info["description"])
        with open(project_dir / "src" / "main.c", "w") as f:
            f.write(main_c_content)

        # Generate system files
        self._generate_system_files(project_dir)

        # Generate peripheral drivers based on project type
        self._generate_drivers(project_dir, template_info["files"])

    def _generate_main_c(self, description: str) -> str:
        """Generate main.c file"""

        return f'''/*
 * NS800RT7P65 Main Application
 * {description}
 * Generated by NS800RT7P65 Project Generator
 */

#include "ns800rt7p65.h"
#include "system_config.h"
#include "peripheral_config.h"
#include "cpu1_main.h"
#include "cpu2_main.h"

int main(void)
{{
    // System initialization
    System_Init();
    Clock_Config();
    GPIO_Config();

    // Peripheral initialization
    Peripherals_Init();

    // Dual-core initialization
    DualCore_Init();

    // Start application
    Application_Start();

    // Should never reach here
    while (1) {{
        __WFI();
    }}

    return 0;
}}
'''

    def _generate_system_files(self, project_dir: Path):
        """Generate system initialization files"""

        # System configuration header
        system_h = '''/*
 * System Configuration for NS800RT7P65
 */

#ifndef SYSTEM_CONFIG_H
#define SYSTEM_CONFIG_H

#include "ns800rt7p65.h"

// System clock configuration
#define SYSTEM_CLOCK_FREQ     400000000UL  // 400 MHz
#define APB1_CLOCK_FREQ       200000000UL  // 200 MHz
#define APB2_CLOCK_FREQ       200000000UL  // 200 MHz

// Memory configuration
#define CPU1_FLASH_START      0x00000000UL
#define CPU2_FLASH_START      0x00080000UL
#define SHARED_RAM_START      0x20020000UL
#define CPU1_SRAM_START       0x20000000UL
#define CPU2_SRAM_START       0x20030000UL

// Function prototypes
void System_Init(void);
void Clock_Config(void);
void GPIO_Config(void);
void Peripherals_Init(void);
void DualCore_Init(void);
void Application_Start(void);

#endif /* SYSTEM_CONFIG_H */
'''

        with open(project_dir / "inc" / "system_config.h", "w") as f:
            f.write(system_h)

    def _generate_drivers(self, project_dir: Path, template_files: List[str]):
        """Generate peripheral driver files"""

        drivers_dir = project_dir / "drivers"

        for template_file in template_files:
            template_path = self.templates_dir / template_file
            if template_path.exists():
                # Generate driver based on template
                driver_name = template_file.replace(".md", ".c")
                self._generate_driver_from_template(drivers_dir, template_path, driver_name)

    def _generate_driver_from_template(self, drivers_dir: Path, template_path: Path, driver_name: str):
        """Generate a driver file from template"""

        # This would parse the template and generate appropriate C code
        # For now, create a placeholder
        with open(drivers_dir / driver_name, "w") as f:
            f.write(f'''/*
 * Driver generated from template: {template_path.name}
 */

#include "ns800rt7p65.h"
#include "{driver_name.replace('.c', '.h')}"

// TODO: Implement driver functions based on template
''')

    def _generate_build_files(self, project_dir: Path, project_type: str):
        """Generate build configuration files"""

        # Generate Makefile
        makefile_content = self._generate_makefile(project_type)
        with open(project_dir / "Makefile", "w") as f:
            f.write(makefile_content)

        # Generate CMakeLists.txt
        cmake_content = self._generate_cmake(project_type)
        with open(project_dir / "CMakeLists.txt", "w") as f:
            f.write(cmake_content)

        # Generate IAR project files
        self._generate_iar_files(project_dir, project_type)

    def _generate_makefile(self, project_type: str) -> str:
        """Generate Makefile for GNU ARM toolchain"""

        return f'''# NS800RT7P65 {project_type} project Makefile

# Toolchain
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump
SIZE = arm-none-eabi-size

# MCU settings
MCU = cortex-m7
ARCH = armv7e-m
FPU = fpv5-sp-d16

# Project settings
PROJECT = $(shell basename $(CURDIR))
TARGET = $(PROJECT).elf

# Directories
SRC_DIR = src
INC_DIR = inc
BUILD_DIR = build

# Sources
SOURCES = \\
    $(SRC_DIR)/main.c \\
    $(SRC_DIR)/system.c \\
    $(SRC_DIR)/cpu1_main.c \\
    $(SRC_DIR)/cpu2_main.c \\
    $(wildcard $(SRC_DIR)/*.c) \\
    $(wildcard drivers/*.c)

# Include directories
INCLUDES = \\
    -I$(INC_DIR) \\
    -Istartup \\
    -Idrivers

# CFLAGS
CFLAGS = \\
    -mcpu=$(MCU) \\
    -mthumb \\
    -mfloat-abi=hard \\
    -mfpu=$(FPU) \\
    -Wall \\
    -Wextra \\
    -O2 \\
    -g3 \\
    $(INCLUDES)

# LDFLAGS
LDFLAGS = \\
    -mcpu=$(MCU) \\
    -mthumb \\
    -mfloat-abi=hard \\
    -mfpu=$(FPU) \\
    -Tlinker/linker_script.ld \\
    -specs=nano.specs \\
    -specs=nosys.specs \\
    -Wl,--gc-sections

# Rules
all: $(TARGET)

$(TARGET): $(SOURCES)
    $(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@
    $(SIZE) $@

clean:
    rm -f $(TARGET) *.hex *.bin *.map

.PHONY: all clean
'''

    def _generate_cmake(self, project_type: str) -> str:
        """Generate CMakeLists.txt"""

        return f'''cmake_minimum_required(VERSION 3.15)
project(NS800RT7P65_{project_type.upper()} C ASM)

# MCU settings
set(MCU cortex-m7)
set(ARCH armv7e-m)
set(FPU fpv5-sp-d16)

# Compiler flags
add_compile_options(
    -mcpu=${{MCU}}
    -mthumb
    -mfloat-abi=hard
    -mfpu=${{FPU}}
    -Wall
    -Wextra
    -O2
    -g3
)

# Include directories
include_directories(inc)
include_directories(startup)
include_directories(drivers)

# Source files
file(GLOB_RECURSE SOURCES
    "src/*.c"
    "drivers/*.c"
)

# Create executable
add_executable(${{PROJECT_NAME}}.elf ${{SOURCES}})

# Linker settings
target_link_options(${{PROJECT_NAME}}.elf PRIVATE
    -mcpu=${{MCU}}
    -mthumb
    -mfloat-abi=hard
    -mfpu=${{FPU}}
    -T${{CMAKE_SOURCE_DIR}}/linker/linker_script.ld
    -specs=nano.specs
    -specs=nosys.specs
    -Wl,--gc-sections
)

# Post-build actions
add_custom_command(TARGET ${{PROJECT_NAME}}.elf POST_BUILD
    COMMAND ${{CMAKE_OBJCOPY}} -O ihex ${{PROJECT_NAME}}.elf ${{PROJECT_NAME}}.hex
    COMMAND ${{CMAKE_OBJCOPY}} -O binary ${{PROJECT_NAME}}.elf ${{PROJECT_NAME}}.bin
    COMMAND ${{CMAKE_OBJDUMP}} -d ${{PROJECT_NAME}}.elf > ${{PROJECT_NAME}}.dis
)
'''

    def _generate_iar_files(self, project_dir: Path, project_type: str):
        """Generate IAR EWARM project files"""

        # Create IAR project directory
        iar_dir = project_dir / "iar"
        iar_dir.mkdir(exist_ok=True)

        # Generate .ewp file (project)
        ewp_content = f'''<?xml version="1.0" encoding="UTF-8"?>
<project>
    <name>{project_dir.name}</name>
    <configuration>
        <name>CPU1</name>
        <toolchain>
            <name>ARM</name>
        </toolchain>
        <debug>
            <target>
                <name>NS800RT7P65</name>
            </target>
        </debug>
        <build>
            <c>
                <optimizations>
                    <level>High</level>
                </optimizations>
            </c>
        </build>
    </configuration>
    <configuration>
        <name>CPU2</name>
        <toolchain>
            <name>ARM</name>
        </toolchain>
        <debug>
            <target>
                <name>NS800RT7P65</name>
                <access_port>2</access_port>
            </target>
        </debug>
    </configuration>
</project>
'''

        with open(iar_dir / f"{project_dir.name}.ewp", "w") as f:
            f.write(ewp_content)

    def _generate_documentation(self, project_dir: Path, template_info: Dict):
        """Generate documentation files"""

        # README.md
        readme_content = f'''# {project_dir.name}

{template_info["description"]}

Generated using NS800RT7P65 Project Generator

## Hardware Requirements

- NS800RT7P65 development board
- Power supply (24V for motor control projects)
- Programming/debugging probe (J-Link, ST-Link, etc.)

## Build Instructions

### Using Make
```bash
make all
```

### Using CMake
```bash
mkdir build && cd build
cmake ..
make
```

### Using IAR EWARM
1. Open the project file: `iar/{project_dir.name}.eww`
2. Select CPU1 or CPU2 configuration
3. Build and debug

## Flash and Debug

### Flash using ST-Link
```bash
st-flash write build/{project_dir.name}.bin 0x08000000
```

### Debug with GDB
```bash
arm-none-eabi-gdb build/{project_dir.name}.elf
```

## Project Structure

```
{project_dir.name}/
├── src/           # Source files
├── inc/           # Header files
├── drivers/       # Peripheral drivers
├── startup/       # Startup code
├── linker/        # Linker scripts
├── iar/           # IAR project files
├── docs/          # Documentation
└── examples/      # Example code
```

## Notes

This project was generated for NS800RT7P65 microcontroller with dual-core
Cortex-M7 architecture. Refer to the NS800RT7P65 datasheet and SDK documentation
for detailed peripheral information.
'''

        with open(project_dir / "README.md", "w") as f:
            f.write(readme_content)

        # Copy example files if available
        for example in template_info.get("examples", []):
            example_path = self.examples_dir / example
            if example_path.exists():
                with open(example_path, "r") as src:
                    with open(project_dir / "docs" / example, "w") as dst:
                        dst.write(src.read())

    def _print_project_summary(self, project_dir: Path):
        """Print project generation summary"""

        print(f"\n📁 Project Structure:")
        print(f"   {project_dir}/")
        print(f"   ├── src/           # Source files")
        print(f"   ├── inc/           # Header files")
        print(f"   ├── drivers/       # Peripheral drivers")
        print(f"   ├── startup/       # Startup code")
        print(f"   ├── linker/        # Linker scripts")
        print(f"   ├── build/         # Build output")
        print(f"   ├── docs/          # Documentation")
        print(f"   └── iar/           # IAR project files")

        print(f"\n🔧 Build Commands:")
        print(f"   make all          # Build with Make")
        print(f"   mkdir build && cd build && cmake .. && make  # Build with CMake")
        print(f"   # Open iar/*.eww in IAR EWARM")

        print(f"\n📖 Next Steps:")
        print(f"   1. Review generated configuration files")
        print(f"   2. Customize pin configurations if needed")
        print(f"   3. Implement application-specific code")
        print(f"   4. Build and flash to target hardware")

def main():
    parser = argparse.ArgumentParser(description="NS800RT7P65 Project Generator")
    parser.add_argument("type", choices=["motor-control", "dsp-processing", "industrial-comm", "power-converter"],
                       help="Type of project to generate")
    parser.add_argument("name", help="Name of the project")
    parser.add_argument("-o", "--output", help="Output directory (default: current directory)")
    parser.add_argument("--list-templates", action="store_true", help="List available project templates")

    args = parser.parse_args()

    if args.list_templates:
        generator = ProjectGenerator()
        print("Available project templates:")
        for template_type, info in generator.templates.items():
            print(f"  {template_type:15} - {info['description']}")
        return

    generator = ProjectGenerator()
    success = generator.generate_project(args.type, args.name, args.output)

    if not success:
        sys.exit(1)

if __name__ == "__main__":
    main()