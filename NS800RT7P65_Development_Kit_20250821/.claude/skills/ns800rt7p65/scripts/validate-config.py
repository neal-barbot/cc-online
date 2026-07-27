#!/usr/bin/env python3
"""
NS800RT7P65 Configuration Validator
Validates peripheral configurations and project settings
"""

import json
import sys
import argparse
from pathlib import Path
from typing import Dict, List, Any, Optional, Tuple

class ConfigValidator:
    """Validate NS800RT7P65 configurations"""

    def __init__(self):
        # NS800RT7P65 peripheral specifications
        self.mcu_specs = {
            "NS800RT7P65": {
                "max_clock": 400000000,  # 400 MHz
                "peripherals": {
                    "EPWM": {
                        "count": 18,
                        "max_freq": 200000000,  # 200 MHz
                        "features": ["dead_time", "fault_protection", "sync"]
                    },
                    "EQEP": {
                        "count": 4,
                        "max_freq": 400000000,
                        "features": ["quadrature", "index", "watchdog"]
                    },
                    "SDFM": {
                        "count": 4,
                        "resolution": 16,  # Effective bits
                        "features": ["oversampling", "digital_filter"]
                    },
                    "CMPSS": {
                        "count": 4,
                        "dac_bits": 10,
                        "features": ["hysteresis", "blanking"]
                    },
                    "FlexCAN": {
                        "count": 2,
                        "max_baud": 1000000,  # 1 Mbps
                        "features": ["fd_enable", "can_2.0b"]
                    },
                    "UART": {
                        "count": 6,
                        "max_baud": 6000000,  # 6 Mbps
                        "features": ["rs485", "hardware_flow"]
                    },
                    "SPI": {
                        "count": 4,
                        "max_freq": 50000000,  # 50 MHz
                        "features": ["dma", "quad_mode"]
                    },
                    "I2C": {
                        "count": 4,
                        "max_freq": 1000000,  # 1 MHz
                        "features": ["multi_master", "clock_stretching"]
                    },
                    "ADC": {
                        "count": 4,
                        "resolution": 12,
                        "max_freq": 40000000,  # 40 MHz
                        "features": ["dma", "scan_mode"]
                    },
                    "TIMER": {
                        "count": 16,
                        "max_freq": 400000000,
                        "features": ["pwm", "capture", "compare"]
                    }
                }
            }
        }

        # Pin assignment rules
        self.pin_constraints = {
            "max_per_pin": 1,  # Max 1 peripheral function per pin
            "conflicting_groups": [
                ["EPWM1A", "EPWM1B"],  # PWM pairs
                ["UART1_TX", "UART1_RX"],  # UART pairs
                ["CAN1_TX", "CAN1_RX"],  # CAN pairs
                ["SPI1_MOSI", "SPI1_MISO", "SPI1_SCK"]  # SPI groups
            ]
        }

        self.errors = []
        self.warnings = []

    def validate_project_config(self, config_file: str) -> bool:
        """Validate complete project configuration"""

        config_path = Path(config_file)
        if not config_path.exists():
            self.errors.append(f"Configuration file not found: {config_file}")
            return False

        try:
            with open(config_path, 'r') as f:
                config = json.load(f)
        except json.JSONDecodeError as e:
            self.errors.append(f"Invalid JSON in config file: {e}")
            return False

        # Validate MCU configuration
        if not self._validate_mcu_config(config):
            return False

        # Validate clock configuration
        if not self._validate_clock_config(config):
            return False

        # Validate peripheral configuration
        if not self._validate_peripheral_config(config):
            return False

        # Validate pin configuration
        if not self._validate_pin_config(config):
            return False

        # Validate memory configuration
        if not self._validate_memory_config(config):
            return False

        return len(self.errors) == 0

    def _validate_mcu_config(self, config: Dict) -> bool:
        """Validate MCU configuration"""

        if "mcu" not in config:
            self.errors.append("MCU not specified in configuration")
            return False

        mcu = config["mcu"]
        if mcu not in self.mcu_specs:
            self.errors.append(f"Unsupported MCU: {mcu}")
            return False

        return True

    def _validate_clock_config(self, config: Dict) -> bool:
        """Validate clock configuration"""

        if "clock" not in config:
            self.warnings.append("No clock configuration specified")
            return True

        clock = config["clock"]
        mcu = self.mcu_specs[config["mcu"]]
        max_freq = mcu["max_clock"]

        if "system_freq" in clock:
            if clock["system_freq"] > max_freq:
                self.errors.append(f"System clock {clock['system_freq']} Hz exceeds maximum {max_freq} Hz")
                return False

        if "peripheral_clocks" in clock:
            for periph, freq in clock["peripheral_clocks"].items():
                if periph in mcu["peripherals"]:
                    periph_max = mcu["peripherals"][periph].get("max_freq", max_freq)
                    if freq > periph_max:
                        self.errors.append(f"{periph} clock {freq} Hz exceeds maximum {periph_max} Hz")
                        return False

        return True

    def _validate_peripheral_config(self, config: Dict) -> bool:
        """Validate peripheral configuration"""

        if "peripherals" not in config:
            return True

        periph_config = config["peripherals"]
        mcu = self.mcu_specs[config["mcu"]]
        mcu_periphs = mcu["peripherals"]

        for periph_name, periph_settings in periph_config.items():
            # Check if peripheral exists
            if periph_name not in mcu_periphs:
                self.errors.append(f"Unknown peripheral: {periph_name}")
                continue

            periph_spec = mcu_periphs[periph_name]

            # Check instance count
            if "instances" in periph_settings:
                instance_count = len(periph_settings["instances"])
                max_instances = periph_spec["count"]
                if instance_count > max_instances:
                    self.errors.append(f"{periph_name} instances {instance_count} exceeds maximum {max_instances}")
                    continue

            # Validate specific peripheral settings
            self._validate_specific_peripheral(periph_name, periph_settings, periph_spec)

        return True

    def _validate_specific_peripheral(self, periph_name: str, settings: Dict, spec: Dict):
        """Validate specific peripheral settings"""

        if periph_name == "FlexCAN":
            self._validate_flexcan(settings, spec)
        elif periph_name == "EPWM":
            self._validate_epwm(settings, spec)
        elif periph_name == "SDFM":
            self._validate_sdfm(settings, spec)
        elif periph_name == "UART":
            self._validate_uart(settings, spec)
        elif periph_name == "SPI":
            self._validate_spi(settings, spec)

    def _validate_flexcan(self, settings: Dict, spec: Dict):
        """Validate FlexCAN configuration"""

        for instance in settings.get("instances", []):
            if "baud_rate" in instance:
                baud = instance["baud_rate"]
                max_baud = spec["max_baud"]
                if baud > max_baud:
                    self.errors.append(f"FlexCAN baud rate {baud} exceeds maximum {max_baud}")
                elif baud < 125000:
                    self.warnings.append(f"Low CAN baud rate {baud} may affect bus timing")

            if "sample_point" in instance:
                sp = instance["sample_point"]
                if sp < 50 or sp > 90:
                    self.warnings.append(f"CAN sample point {sp}% outside recommended 50-90%")

    def _validate_epwm(self, settings: Dict, spec: Dict):
        """Validate EPWM configuration"""

        for instance in settings.get("instances", []):
            if "switching_freq" in instance:
                freq = instance["switching_freq"]
                if freq > 200000:  # 200 kHz typical max for power electronics
                    self.warnings.append(f"High EPWM frequency {freq} Hz may affect efficiency")
                elif freq < 1000:  # 1 kHz minimum for motor control
                    self.warnings.append(f"Low EPWM frequency {freq} Hz may cause torque ripple")

            if "dead_time" in instance:
                dead_time = instance["dead_time"]
                if dead_time < 100:  # 100 ns minimum
                    self.errors.append("EPWM dead time too short, risk of shoot-through")
                elif dead_time > 5000:  # 5 μs maximum
                    self.warnings.append(f"Long dead time {dead_time} ns may limit duty cycle")

    def _validate_sdfm(self, settings: Dict, spec: Dict):
        """Validate SDFM configuration"""

        for instance in settings.get("instances", []):
            if "oversampling_ratio" in instance:
                osr = instance["oversampling_ratio"]
                if osr < 16:
                    self.warnings.append(f"Low SDFM OSR {osr} may reduce resolution")
                elif osr > 1024:
                    self.warnings.append(f"High SDFM OSR {osr} may increase latency")

            if "data_rate" in instance:
                data_rate = instance["data_rate"]
                if data_rate > 400000:  # 400 kHz maximum
                    self.errors.append(f"SDFM data rate {data_rate} exceeds maximum 400 kHz")

    def _validate_uart(self, settings: Dict, spec: Dict):
        """Validate UART configuration"""

        for instance in settings.get("instances", []):
            if "baud_rate" in instance:
                baud = instance["baud_rate"]
                max_baud = spec["max_baud"]
                if baud > max_baud:
                    self.errors.append(f"UART baud rate {baud} exceeds maximum {max_baud}")

            if "data_bits" in instance:
                data_bits = instance["data_bits"]
                if data_bits < 5 or data_bits > 9:
                    self.errors.append(f"Invalid UART data bits: {data_bits}")

    def _validate_spi(self, settings: Dict, spec: Dict):
        """Validate SPI configuration"""

        for instance in settings.get("instances", []):
            if "clock_freq" in instance:
                freq = instance["clock_freq"]
                max_freq = spec["max_freq"]
                if freq > max_freq:
                    self.errors.append(f"SPI clock frequency {freq} exceeds maximum {max_freq}")

            if "data_size" in instance:
                data_size = instance["data_size"]
                if data_size < 4 or data_size > 16:
                    self.errors.append(f"Invalid SPI data size: {data_size}")

    def _validate_pin_config(self, config: Dict) -> bool:
        """Validate pin configuration"""

        if "pins" not in config:
            self.warnings.append("No pin configuration specified")
            return True

        pins = config["pins"]
        pin_usage = {}

        # Check for pin conflicts
        for periph, pin_list in pins.items():
            if isinstance(pin_list, dict):
                for signal, pin in pin_list.items():
                    if pin in pin_usage:
                        self.errors.append(f"Pin conflict: {pin} used by {pin_usage[pin]} and {periph}.{signal}")
                    else:
                        pin_usage[pin] = f"{periph}.{signal}"

        # Validate pin names format
        for periph, pin_list in pins.items():
            if isinstance(pin_list, dict):
                for signal, pin in pin_list.items():
                    if not self._is_valid_pin_name(pin):
                        self.errors.append(f"Invalid pin name: {pin}")

        return True

    def _is_valid_pin_name(self, pin: str) -> bool:
        """Check if pin name follows NS800RT7P65 naming convention"""

        import re
        # PA0, PB15, PC0 format
        pattern = r'^[PA][0-9]|PB[0-9]|PC[0-9]$'
        return bool(re.match(pattern, pin))

    def _validate_memory_config(self, config: Dict) -> bool:
        """Validate memory configuration"""

        if "memory" not in config:
            return True

        memory = config["memory"]

        # Check total memory usage
        if "allocation" in memory:
            total_alloc = sum(memory["allocation"].values())
            max_memory = 1048576  # 1MB for NS800RT7P65

            if total_alloc > max_memory:
                self.errors.append(f"Total memory allocation {total_alloc} bytes exceeds available {max_memory} bytes")

        # Check shared memory alignment
        if "shared_memory" in memory:
            shared = memory["shared_memory"]
            if shared.get("size", 0) % 4 != 0:
                self.warnings.append("Shared memory size not aligned to 4 bytes")

        return True

    def validate_peripheral_file(self, periph_file: str) -> bool:
        """Validate individual peripheral configuration file"""

        file_path = Path(periph_file)
        if not file_path.exists():
            self.errors.append(f"Peripheral file not found: {periph_file}")
            return False

        try:
            with open(file_path, 'r') as f:
                periph_config = json.load(f)
        except json.JSONDecodeError as e:
            self.errors.append(f"Invalid JSON in peripheral file: {e}")
            return False

        # Determine peripheral type from filename
        periph_name = file_path.stem.upper()
        if periph_name in ["EPWM", "EQEP", "SDFM", "CMPSS", "FLEXCAN", "UART", "SPI", "I2C", "ADC"]:
            periph_config = {"peripherals": {periph_name: periph_config}}
            return self._validate_peripheral_config(periph_config)

        self.errors.append(f"Cannot determine peripheral type from filename: {periph_file}")
        return False

    def print_results(self):
        """Print validation results"""

        print("\n" + "="*60)
        print("CONFIGURATION VALIDATION RESULTS")
        print("="*60)

        if len(self.errors) == 0 and len(self.warnings) == 0:
            print("✅ Configuration is valid!")
        else:
            if len(self.errors) > 0:
                print(f"\n❌ ERRORS ({len(self.errors)}):")
                for i, error in enumerate(self.errors, 1):
                    print(f"   {i}. {error}")

            if len(self.warnings) > 0:
                print(f"\n⚠️  WARNINGS ({len(self.warnings)}):")
                for i, warning in enumerate(self.warnings, 1):
                    print(f"   {i}. {warning}")

        print("="*60)

def main():
    parser = argparse.ArgumentParser(description="NS800RT7P65 Configuration Validator")
    parser.add_argument("config", help="Configuration file to validate")
    parser.add_argument("--peripheral", action="store_true",
                       help="Validate as peripheral configuration file")
    parser.add_argument("--json", action="store_true",
                       help="Output results in JSON format")

    args = parser.parse_args()

    validator = ConfigValidator()

    if args.peripheral:
        success = validator.validate_peripheral_file(args.config)
    else:
        success = validator.validate_project_config(args.config)

    if args.json:
        result = {
            "valid": success,
            "errors": validator.errors,
            "warnings": validator.warnings
        }
        print(json.dumps(result, indent=2))
    else:
        validator.print_results()

    sys.exit(0 if success and len(validator.errors) == 0 else 1)

if __name__ == "__main__":
    main()