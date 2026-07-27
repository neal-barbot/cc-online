#!/bin/bash
# NS800RT7P65 PMSM电机控制系统构建脚本

echo "=========================================="
echo "NS800RT7P65 PMSM电机控制系统构建工具"
echo "=========================================="

# 检查项目配置文件
if [ ! -f "pmsm_config.json" ]; then
    echo "❌ 错误: 找不到项目配置文件 pmsm_config.json"
    exit 1
fi

# 读取配置参数
PROJECT_NAME=$(jq -r '.project.name' pmsm_config.json)
MCU_TYPE=$(jq -r '.project.target_mcu' pmsm_config.json)
PWM_FREQ=$(jq -r '.system_config.pwm_frequency' pmsm_config.json)

echo "📋 项目信息:"
echo "   名称: $PROJECT_NAME"
echo "   目标MCU: $MCU_TYPE"
echo "   PWM频率: $PWM_FREQ Hz"
echo ""

# 创建项目目录结构
echo "📁 创建项目目录结构..."
mkdir -p src/cpu1
mkdir -p src/cpu2
mkdir -p inc
mkdir -p startup
mkdir -p linker
mkdir -p drivers
mkdir -p middleware
mkdir -p build

# 生成主控制文件
echo "🔧 生成主控制文件..."
cat > src/main.c << 'EOF'
/*
 * NS800RT7P65 PMSM电机控制系统主程序
 * 双核FOC控制架构
 */

#include "ns800rt7p65.h"
#include "system_config.h"
#include "motor_control.h"
#include "dual_core_comm.h"

int main(void)
{
    // CPU1 (主机) 主程序
    printf("NS800RT7P65 PMSM电机控制系统启动...\n");

    // 系统初始化
    if (System_Init() != 0) {
        printf("❌ 系统初始化失败!\n");
        return -1;
    }

    // 电机控制系统初始化
    if (MotorControl_Init() != 0) {
        printf("❌ 电机控制系统初始化失败!\n");
        return -1;
    }

    printf("✅ 系统初始化完成!\n");
    printf("🚀 启动FOC电机控制...\n");

    // 主循环
    while (1) {
        // 处理核间通信
        DualCore_ProcessMessages();

        // 系统状态监控
        SystemStatus_Monitor();

        // 进入低功耗模式等待中断
        __WFI();
    }

    return 0;
}
EOF

# 生成CPU1电流控制模块
echo "⚡ 生成CPU1电流控制模块..."
cat > src/cpu1/current_control.c << 'EOF'
/*
 * CPU1: 电流环控制模块 (10kHz)
 * 实现FOC电流控制和SVPWM调制
 */

#include "current_control.h"
#include "emath_dsp.h"
#include "sdfm_driver.h"
#include "epwm_driver.h"

static PI_Controller_t id_controller;
static PI_Controller_t iq_controller;

void CurrentControl_Init(void)
{
    // 初始化d轴电流控制器
    PI_Controller_Init(&id_controller, 3.0f, 800.0f, 27.7f);

    // 初始化q轴电流控制器
    PI_Controller_Init(&iq_controller, 3.0f, 800.0f, 27.7f);

    // 设置初始电流给定
    MotorControl_SetCurrentReference(0.0f, 0.0f);

    printf("⚡ 电流控制模块初始化完成\n");
}

void CurrentControl_Update(void)
{
    float ia, ib, ic;
    float i_alpha, i_beta;
    float id, iq;
    float vd, vq;
    float v_alpha, v_beta;
    float electrical_angle;

    // 1. 读取三相电流 (16位有效分辨率)
    ia = SDFM_ReadCurrent(1);
    ib = SDFM_ReadCurrent(2);
    ic = SDFM_ReadCurrent(3);

    // 2. 过流保护检查
    if (CurrentProtection_Check(ia, ib, ic) != 0) {
        EPWM_FaultTrip();
        MotorControl_SetFault(OVER_CURRENT_FAULT);
        return;
    }

    // 3. 获取转子电角度
    electrical_angle = Encoder_GetElectricalAngle();

    // 4. Clarke变换 (三相 → 两相静止)
    EMATH_ClarkeTransform(ia, ib, ic, &i_alpha, &i_beta);

    // 5. Park变换 (两相静止 → 两相旋转)
    EMATH_ParkTransform(i_alpha, i_beta, electrical_angle, &id, &iq);

    // 6. 更新反馈数据
    MotorControl_UpdateCurrentFeedback(id, iq);

    // 7. d轴电流控制 (通常为0，无弱磁控制)
    vd = PI_Controller_Update(&id_controller, g_motor_control.id_ref, id, 0.0001f);

    // 8. q轴电流控制 (控制转矩)
    vq = PI_Controller_Update(&iq_controller, g_motor_control.iq_ref, iq, 0.0001f);

    // 9. 更新电压输出
    MotorControl_UpdateVoltageOutput(vd, vq);

    // 10. 逆Park变换 (两相旋转 → 两相静止)
    EMATH_InverseParkTransform(vd, vq, electrical_angle, &v_alpha, &v_beta);

    // 11. 空间矢量PWM生成
    SVPWM_Generate(v_alpha, v_beta, g_system_params.dc_bus_voltage);
}

int CurrentProtection_Check(float ia, float ib, float ic)
{
    float max_current = fabsf(ia);
    if (fabsf(ib) > max_current) max_current = fabsf(ib);
    if (fabsf(ic) > max_current) max_current = fabsf(ic);

    // 过流保护阈值 (120%额定电流)
    if (max_current > g_motor_control.max_current * 1.2f) {
        printf("⚠️ 过流保护触发: %.2fA\n", max_current);
        return -1;
    }

    return 0;
}
EOF

# 生成CPU2速度控制模块
echo "🎯 生成CPU2速度控制模块..."
cat > src/cpu2/speed_control.c << 'EOF'
/*
 * CPU2: 速度环控制和通信模块 (1kHz)
 * 实现速度控制和CAN通信
 */

#include "speed_control.h"
#include "canopen_stack.h"
#include "user_interface.h"

static PI_Controller_t speed_controller;

void SpeedControl_Init(void)
{
    // 初始化速度控制器
    PI_Controller_Init(&speed_controller, 0.02f, 0.5f, g_motor_control.max_current);

    // 初始化CANopen协议栈
    CANopen_Init();

    // 初始化用户界面
    UserInterface_Init();

    printf("🎯 速度控制模块初始化完成\n");
}

void SpeedControl_Update(void)
{
    float speed_ref;
    float speed_fbk;
    float torque_current;

    // 1. 获取速度给定 (来自CAN或用户界面)
    speed_ref = GetSpeedReference();
    MotorControl_SetSpeedReference(speed_ref);

    // 2. 获取速度反馈
    speed_fbk = MotorControl_GetSpeedFeedback();

    // 3. 速度PI控制
    torque_current = PI_Controller_Update(&speed_controller, speed_ref, speed_fbk, 0.001f);

    // 4. 转矩电流限制
    if (torque_current > g_motor_control.max_current) {
        torque_current = g_motor_control.max_current;
    } else if (torque_current < -g_motor_control.max_current) {
        torque_current = -g_motor_control.max_current;
    }

    // 5. 设置q轴电流给定 (控制转矩)
    MotorControl_SetCurrentReference(0.0f, torque_current);

    // 6. 更新显示
    UserInterface_UpdateSpeed(speed_ref, speed_fbk);
}

float GetSpeedReference(void)
{
    // 优先级: CAN命令 > 用户界面设置 > 默认值
    float speed_ref = UserInterface_GetSpeedSetpoint();

    if (CANopen_HasSpeedCommand()) {
        speed_ref = CANopen_GetSpeedCommand();
    }

    return speed_ref;
}
EOF

# 生成Makefile
echo "🛠️  生成Makefile..."
cat > Makefile << EOF
# NS800RT7P65 PMSM电机控制系统 Makefile
PROJECT = $(shell jq -r '.project.name' pmsm_config.json)
MCU = cortex-m7
ARCH = armv7e-m
FPU = fpv5-sp-d16

# 工具链
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump
SIZE = arm-none-eabi-size
GDB = arm-none-eabi-gdb

# 目录
SRC_DIR = src
INC_DIR = inc
BUILD_DIR = build
DRIVER_DIR = drivers
MIDDLEWARE_DIR = middleware

# 包含目录
INCLUDES = \\
    -I$(INC_DIR) \\
    -I$(SRC_DIR) \\
    -I$(DRIVER_DIR) \\
    -I$(MIDDLEWARE_DIR)

# 源文件
SOURCES = \\
    $(SRC_DIR)/main.c \\
    $(SRC_DIR)/cpu1/current_control.c \\
    $(SRC_DIR)/cpu2/speed_control.c \\
    $(SRC_DIR)/system_init.c \\
    $(SRC_DIR)/motor_control.c \\
    $(SRC_DIR)/dual_core_comm.c \\
    $(wildcard $(DRIVER_DIR)/*.c) \\
    $(wildcard $(MIDDLEWARE_DIR)/*.c)

# 编译选项
CFLAGS = \\
    -mcpu=\$(MCU) \\
    -mthumb \\
    -mfloat-abi=hard \\
    -mfpu=\$(FPU) \\
    -Wall \\
    -Wextra \\
    -O2 \\
    -g3 \\
    -ffunction-sections \\
    -fdata-sections \\
    \$(INCLUDES) \\
    -DSTM32F767xx

# 链接选项
LDFLAGS = \\
    -mcpu=\$(MCU) \\
    -mthumb \\
    -mfloat-abi=hard \\
    -mfpu=\$(FPU) \\
    -Tlinker/linker_script.ld \\
    -specs=nano.specs \\
    -specs=nosys.specs \\
    -Wl,--gc-sections

# 目标
TARGET_ELF = \$(BUILD_DIR)/\$(PROJECT).elf
TARGET_HEX = \$(BUILD_DIR)/\$(PROJECT).hex
TARGET_BIN = \$(BUILD_DIR)/\$(PROJECT).bin

# 规则
all: \$(BUILD_DIR) \$(TARGET_ELF) \$(TARGET_HEX) \$(TARGET_BIN)

\$(BUILD_DIR):
	mkdir -p \$(BUILD_DIR)

\$(TARGET_ELF): \$(SOURCES)
	\$(CC) \$(CFLAGS) \$(LDFLAGS) \$^ -o \$@
	\$(SIZE) \$@

\$(TARGET_HEX): \$(TARGET_ELF)
	\$(OBJCOPY) -O ihex \$< \$@

\$(TARGET_BIN): \$(TARGET_ELF)
	\$(OBJCOPY) -O binary \$< \$@

clean:
	rm -rf \$(BUILD_DIR)

flash: \$(TARGET_HEX)
	st-flash write \$< 0x08000000

debug: \$(TARGET_ELF)
	\$(GDB) \$<

# CPU1专用目标
cpu1: CFLAGS += -DCPU1_MASTER
cpu1: all

# CPU2专用目标
cpu2: CFLAGS += -DCPU2_SLAVE
cpu2: all

.PHONY: all clean flash debug cpu1 cpu2
EOF

# 生成链接脚本
echo "🔗 生成链接脚本..."
cat > linker/linker_script.ld << 'EOF'
/*
 * NS800RT7P65 双核链接脚本
 * CPU1 (主机) 链接配置
 */

MEMORY
{
    /* Flash存储器 */
    FLASH (rx)      : ORIGIN = 0x00000000, LENGTH = 512K    /* CPU1 Flash */

    /* SRAM存储器 */
    SRAM1 (rwx)     : ORIGIN = 0x20000000, LENGTH = 128K    /* CPU1私有SRAM */
    SHARED_RAM (rwx): ORIGIN = 0x20020000, LENGTH = 64K     /* 共享SRAM */
}

/* 堆栈配置 */
_Min_Heap_Size = 0x400;      /* 最小堆大小 1KB */
_Min_Stack_Size = 0x800;     /* 最小栈大小 2KB */

/* 程序入口点 */
ENTRY(Reset_Handler)

/* 段定义 */
SECTIONS
{
    /* 代码段 */
    .text :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))     /* 中断向量表 */
        *(.text)                 /* 代码 */
        *(.text*)                /* 代码 */
        *(.glue_7)               /* ARM-Thumb胶合代码 */
        *(.glue_7t)              /* Thumb-ARM胶合代码 */
        *(.eh_frame)             /* 异常处理帧 */
        KEEP (*(.init))          /* 初始化代码 */
        KEEP (*(.fini))          /* 终止代码 */
        . = ALIGN(4);
        _etext = .;              /* 代码段结束地址 */
    } > FLASH

    /* 只读数据段 */
    .rodata :
    {
        . = ALIGN(4);
        *(.rodata)               /* 常量 */
        *(.rodata*)              /* 常量 */
        . = ALIGN(4);
    } > FLASH

    /* 初始化数据段 */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;              /* 数据段开始地址 */
        *(.data)                 /* 数据 */
        *(.data*)                /* 数据 */
        . = ALIGN(4);
        _edata = .;              /* 数据段结束地址 */
    } > SRAM1 AT > FLASH

    /* 零初始化数据段 */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;               /* BSS段开始地址 */
        *(.bss)                  /* 零初始化数据 */
        *(.bss*)                 /* 零初始化数据 */
        *(COMMON)                /* 公共符号 */
        . = ALIGN(4);
        _ebss = .;               /* BSS段结束地址 */
    } > SRAM1

    /* 共享数据段 */
    .shared (NOLOAD) :
    {
        . = ALIGN(4);
        *(.shared)               /* 共享数据 */
        *(.shared*)              /* 共享数据 */
        . = ALIGN(4);
    } > SHARED_RAM

    /* 堆栈段 */
    ._user_heap_stack :
    {
        . = ALIGN(8);
        . = . + _Min_Heap_Size;
        . = . + _Min_Stack_Size;
        . = ALIGN(8);
    } > SRAM1

    /* 移除不需要的段 */
    /DISCARD/ :
    {
        libc.a ( * )          /* C库 */
        libm.a ( * )          /* 数学库 */
        libgcc.a ( * )        /* GCC支持库 */
    }
}
EOF

# 生成编译说明文档
echo "📖 生成编译说明文档..."
cat > README.md << EOF
# NS800RT7P65 PMSM电机控制系统

## 🎯 项目概述
基于NS800RT7P65双核Cortex-M7微控制器的三相永磁同步电机FOC控制系统。

### 核心特性
- **双核架构**: CPU1处理10kHz电流环，CPU2处理1kHz速度环
- **硬件加速**: eMATH实现Clarke/Park变换和SVPWM调制
- **高精度采样**: SDFM实现16位有效分辨率电流检测
- **工业通信**: FlexCAN + CANopen协议栈
- **安全保护**: 过流、过温、过压、通信超时等全面保护

## 🔧 系统参数
- **MCU**: NS800RT7P65 (双核Cortex-M7@400MHz)
- **电机**: PMSM, 4极对, 2kW, 20A最大电流
- **PWM**: 三相逆变器, 20kHz开关频率
- **控制环**: 10kHz电流环, 1kHz速度环
- **电源**: 48V直流母线

## 📋 引脚配置
| 功能 | 引脚 | 说明 |
|------|------|------|
| PWM A相 | PA0/PA1 | EPWM1A/B |
| PWM B相 | PA2/PA3 | EPWM2A/B |
| PWM C相 | PA4/PA5 | EPWM3A/B |
| 电流A | PC0 | SDFM1输入 |
| 电流B | PC1 | SDFM2输入 |
| 电流C | PC2 | SDFM3输入 |
| 编码器A | PB0 | EQEP1A |
| 编码器B | PB1 | EQEP1B |
| 编码器I | PB2 | EQEP1I |
| CAN TX | PA6 | FlexCAN1_TX |
| CAN RX | PA7 | FlexCAN1_RX |

## 🚀 编译和下载

### 1. 编译项目
\`\`\`bash
# 编译CPU1程序
make cpu1

# 编译CPU2程序
make cpu2

# 清理编译文件
make clean
\`\`\`

### 2. 下载到目标板
\`\`\`bash
# 使用ST-Link下载
make flash

# 或使用J-Link
JLinkExe -device NS800RT7P65 -if SWD -speed 4000 -autoconnect 1
\`\`\`

### 3. 调试配置
\`\`\`bash
# 启动GDB调试
make debug

# CPU1调试 (AP 0x00)
# CPU2调试 (AP 0x02) - 需要在调试器中配置访问端口
\`\`\`

## 📡 CANopen通信

### PDO对象字典
- **TPDO1 (0x180)**: 电机状态 (速度、电流、状态)
- **RPDO1 (0x200)**: 速度给定命令
- **RPDO2 (0x300)**: 控制命令 (启动、停止、复位)

### SDO服务
- **读取速度**: 0x6041.00
- **写入速度**: 0x6042.00
- **读取状态**: 0x6041.00
- **写入参数**: 0x6200.00

## 🛡️ 安全保护

### 硬件保护
- **过流保护**: Cycle-by-cycle电流限制
- **过温保护**: 温度传感器监控
- **过压/欠压**: 直流母线电压监控
- **硬件关断**: 硬件故障立即关断PWM

### 软件保护
- **通信超时**: CAN通信丢失检测
- **速度超限**: 电机速度超限保护
- **位置超限**: 编码器位置超限
- **参数范围**: 参数合法性检查

## 🔍 调试工具

### 实时监控
\`\`\`c
// 通过CANopen实时监控电机状态
void SendMotorStatus(void)
{
    // 打包: 速度(RPM), 电流(d,q轴), 状态标志
    // TPDO1发送, 100ms间隔
}
\`\`\`

### 故障诊断
\`\`\`c
// 故障状态查询
typedef enum {
    STATUS_NORMAL = 0x0000,
    STATUS_OVER_CURRENT = 0x0001,
    STATUS_OVER_TEMPERATURE = 0x0002,
    STATUS_VOLTAGE_FAULT = 0x0004,
    STATUS_COMM_TIMEOUT = 0x0008,
    POSITION_FAULT = 0x0010,
    SPEED_FAULT = 0x0020
} MotorStatus;
\`\`\`

## ⚙️ 参数调优

### 电流环调优
\`\`\`c
// 默认参数
id_controller.kp = 3.0f;    // 比例增益
id_controller.ki = 800.0f;   // 积分增益

// 调优建议:
// - 增大Kp: 提高响应速度，但可能超调
// - 增大Ki: 消除稳态误差，但可能振荡
// - 带宽建议: 1-2kHz (电流环)
\`\`\`

### 速度环调优
\`\`\`c
// 默认参数
speed_controller.kp = 0.02f;  // 比例增益
speed_controller.ki = 0.5f;    // 积分增益

// 调优建议:
// - 速度环带宽: 100-200Hz
// - 避免与机械共振频率重合
// - 考虑负载惯量影响
\`\`\`

## 📞 技术支持
- **芯片文档**: 参考NS800RT7P65数据手册和用户手册
- **SDK支持**: 使用官方SDK中的外设驱动
- **技术论坛**: NovoSense官方技术支持

---
*生成时间: $(date)*
*版本: 1.0.0*
EOF

# 赋予执行权限
chmod +x build_project.sh

echo ""
echo "✅ NS800RT7P65 PMSM电机控制系统项目构建完成!"
echo ""
echo "📁 项目文件结构:"
echo "   📂 $(pwd)/"
echo "   ├── 📄 main.c              # 主程序"
echo "   ├── 📄 pmsm_config.json    # 项目配置"
echo "   ├── 📄 pmsm_motor_control.h # 控制系统头文件"
echo "   ├── 📄 build_project.sh    # 构建脚本"
echo "   ├── 📄 Makefile            # 编译配置"
echo "   ├── 📂 src/                # 源代码"
echo "   │   ├── 📄 cpu1/           # CPU1模块"
echo "   │   └── 📄 cpu2/           # CPU2模块"
echo "   ├── 📂 inc/                # 头文件"
echo "   ├── 📂 drivers/            # 驱动程序"
echo "   ├── 📂 linker/             # 链接脚本"
echo "   └── 📄 README.md           # 项目说明"
echo ""
echo "🚀 下一步操作:"
echo "   1. 运行构建脚本: ./build_project.sh"
echo "   2. 编译项目: make cpu1 && make cpu2"
echo "   3. 下载到开发板: make flash"
echo "   4. 启动调试: make debug"
echo ""
echo "📖 详细说明请查看: README.md"
echo ""