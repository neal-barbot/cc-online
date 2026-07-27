#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
NS800RT7P65项目验证脚本
基于实际SDK结构和标准配置验证项目配置
"""

import os
import sys
import json
import re
from pathlib import Path
from typing import Dict, List, Any, Tuple

class ProjectValidator:
    """NS800RT7P65项目配置验证器"""

    def __init__(self):
        # 基于实际SDK的验证规则
        self.sdk_path = None
        self.errors = []
        self.warnings = []

        # NS800RT7P65已知外设
        self.valid_peripherals = [
            'EPWM', 'SDFM', 'EQEP', 'FlexCAN', 'ADC', 'UART',
            'SPI', 'I2C', 'GPIO', 'TIMER', 'EMATH', 'MMATH'
        ]

        # 有效引脚命名 (基于实际SDK)
        self.pin_pattern = re.compile(r'^[PA][0-9]+|[PB][0-9]+|[PC][0-9]+$')

    def find_sdk_path(self, current_dir=None):
        """查找SDK路径"""
        if current_dir is None:
            current_dir = os.getcwd()

        # 查找NS800RT7P65 SDK
        search_paths = [
            current_dir,
            os.path.join(current_dir, "NS800RT7P65"),
            os.path.dirname(current_dir),
        ]

        for path in search_paths:
            sdk_candidate = os.path.join(path, "SDK", "NS800RT7P65X-SDK-Beta-v0.1.0")
            if os.path.exists(sdk_candidate):
                self.sdk_path = sdk_candidate
                return sdk_candidate

        return None

    def validate_project_structure(self, project_dir):
        """验证项目结构"""
        required_dirs = ['src', 'inc']
        optional_dirs = ['drivers', 'examples', 'build']

        project_path = Path(project_dir)

        # 检查必需目录
        for dir_name in required_dirs:
            dir_path = project_path / dir_name
            if not dir_path.exists():
                self.errors.append(f"缺少必需目录: {dir_name}/")
            elif not any(dir_path.iterdir()):
                self.warnings.append(f"目录 {dir_name}/ 为空")

        # 检查主源文件
        main_c = project_path / "src" / "main.c"
        if not main_c.exists():
            self.errors.append("缺少主程序文件: src/main.c")

        return len(self.errors) == 0

    def validate_includes(self, file_path):
        """验证头文件包含"""
        if not os.path.exists(file_path):
            return [f"文件不存在: {file_path}"]

        issues = []

        with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
            content = f.read()

        # 查找所有 #include 语句
        include_pattern = r'#include\s*[<"]([^>"]+)[>"]'
        includes = re.findall(include_pattern, content)

        for include in includes:
            if include.startswith('ns800rt7p65') or include.startswith('NS800RT7'):
                # 检查是否是已知的外设头文件
                peripheral = include.split('_')[0].replace('ns800rt7p65x', '').upper()
                if peripheral not in self.valid_peripherals and peripheral != '':
                    issues.append(f"未知的外设头文件: {include}")

                # 检查TI头文件格式
                if 'TI_' in include:
                    base_name = include.split('_TI_')[1].replace('.h', '')
                    if base_name not in ['epwm', 'sdfm', 'eqep', 'flexcan', 'gpio', 'uart']:
                        issues.append(f"未知的TI头文件: {include}")

        return issues

    def validate_motor_control_config(self, config_file: str = None) -> bool:
        """验证电机控制配置"""
        if config_file and os.path.exists(config_file):
            try:
                with open(config_file, 'r') as f:
                    config = json.load(f)
            except json.JSONDecodeError as e:
                self.errors.append(f"配置文件JSON格式错误: {e}")
                return False

        # 检查常见的配置错误
        config_issues = []

        # 验证PWM频率 (典型值: 10-50kHz)
        # 这里可以添加更多验证逻辑

        return len(config_issues) == 0

    def validate_code_quality(self, file_path: str) -> List[str]:
        """基础代码质量检查"""
        issues = []

        if not os.path.exists(file_path):
            return [f"文件不存在: {file_path}"]

        with open(file_path, 'r', encoding='utf-8', errors='ignore') as f:
            lines = f.readlines()

        # 检查常见问题
        for i, line in enumerate(lines, 1):
            line = line.strip()

            # 检查硬编码的魔法数字
            if re.search(r'\b(400000000|200000000|4000|48000)\b', line):
                if not '//' in line and not '/*' in line:
                    issues.append(f"第{i}行: 发现硬编码的魔法数字，建议使用宏定义")

            # 检查缺少的错误处理
            if ('EPWM_Init(' in line or 'SDFM_Init(' in line) and
                'if' not in line and '==' not in line):
                issues.append(f"第{i}行: 外设初始化缺少错误检查")

            # 检查不安全的浮点比较
            if '==' in line and ('float' in line or 'double' in line):
                issues.append(f"第{i}行: 浮点数直接比较可能不安全")

        return issues

    def validate_against_sdk(self, file_path: str) -> List[str]:
        """与SDK示例对比验证"""
        if not self.sdk_path:
            return ["SDK路径未找到，无法与SDK示例对比"]

        issues = []

        # 查找相关SDK示例
        examples_dir = os.path.join(self.sdk_path, "examples", "device_support", "ns800rt7p65x")

        if not os.path.exists(examples_dir):
            return ["SDK示例目录不存在"]

        # 这里可以实现更复杂的对比逻辑
        # 例如检查函数调用是否符合SDK API

        return issues

    def validate_complete(self, project_dir: str, config_file: str = None) -> bool:
        """完整的项目验证"""
        print("🔍 NS800RT7P65项目验证")
        print("=" * 50)

        # 1. 查找SDK
        self.find_sdk_path(project_dir)
        if self.sdk_path:
            print(f"✅ 找到SDK路径: {self.sdk_path}")
        else:
            print("⚠️  未找到SDK路径")
            self.warnings.append("建议将项目放在SDK目录附近")

        # 2. 验证项目结构
        print("\n📁 验证项目结构...")
        self.validate_project_structure(project_dir)

        # 3. 验证主程序文件
        main_c = os.path.join(project_dir, "src", "main.c")
        if os.path.exists(main_c):
            print("\n📝 验证主程序...")
            include_issues = self.validate_includes(main_c)
            quality_issues = self.validate_code_quality(main_c)

            if include_issues:
                print("❌ 头文件包含问题:")
                for issue in include_issues:
                    print(f"   • {issue}")

            if quality_issues:
                print("⚠️  代码质量建议:")
                for issue in quality_issues:
                    print(f"   • {issue}")

        # 4. 验证配置文件
        if config_file and os.path.exists(config_file):
            print("\n⚙️  验证配置文件...")
            self.validate_motor_control_config(config_file)

        # 5. 与SDK对比
        if self.sdk_path and os.path.exists(main_c):
            print("\n📚 与SDK示例对比...")
            sdk_issues = self.validate_against_sdk(main_c)
            if sdk_issues:
                for issue in sdk_issues:
                    print(f"   • {issue}")

        # 6. 生成验证报告
        self.print_report()

        return len(self.errors) == 0

    def print_report(self):
        """打印验证报告"""
        print("\n" + "=" * 50)
        print("📋 验证报告")
        print("=" * 50)

        if len(self.errors) == 0 and len(self.warnings) == 0:
            print("✅ 项目配置验证通过！")
            return

        if len(self.errors) > 0:
            print(f"\n❌ 发现 {len(self.errors)} 个错误:")
            for i, error in enumerate(self.errors, 1):
                print(f"   {i}. {error}")

        if len(self.warnings) > 0:
            print(f"\n⚠️  {len(self.warnings)} 个警告:")
            for i, warning in enumerate(self.warnings, 1):
                print(f"   {i}. {warning}")

        if len(self.errors) > 0:
            print(f"\n❌ 验证失败，请修复上述错误后重试")
            return False
        else:
            print(f"\n✅ 验证通过，但建议处理警告")
            return True

def main():
    if len(sys.argv) < 2:
        print("用法: python validate-project.py <项目目录> [配置文件]")
        print("示例: python validate-project.py . motor_config.json")
        sys.exit(1)

    project_dir = sys.argv[1]
    config_file = sys.argv[2] if len(sys.argv) > 2 else None

    if not os.path.exists(project_dir):
        print(f"❌ 项目目录不存在: {project_dir}")
        sys.exit(1)

    validator = ProjectValidator()
    success = validator.validate_complete(project_dir, config_file)

    sys.exit(0 if success else 1)

if __name__ == "__main__":
    main()