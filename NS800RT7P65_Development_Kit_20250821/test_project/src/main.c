/*
 * NS800RT7P65 PMSM电机控制系统 - 测试项目
 * 基于官方SDK示例的实现
 */

#include "main.h"
#include "epwm.h"
#include "sdfm.h"
#include "eqep.h"
#include "rcc.h"
#include "syscon.h"

// 电机参数
#define MOTOR_POLE_PAIRS     4
#define PWM_FREQUENCY        20000    // 20kHz
#define SYSTEM_CLOCK_FREQ    200000000  // 200MHz

// 函数声明
void SystemClock_Config(void);
void EPWM_MotorControl_Init(void);
void SDFM_CurrentSensing_Init(void);
void EQEP_Encoder_Init(void);

int main(void)
{
    // 1. 系统初始化
    BOARD_Init();
    SystemClock_Config();

    // 2. 外设初始化
    EPWM_MotorControl_Init();
    SDFM_CurrentSensing_Init();
    EQEP_Encoder_Init();

    // 3. 启动控制
    EPWM_StartAll();

    // 4. 主控制循环
    while(1) {
        // 基础控制逻辑
        Delay_ms(1);
    }

    return 0;
}

void SystemClock_Config(void)
{
    // 基于SDK的时钟配置
    rcc_config_t rccConfig = {
        .systemClockSource = RCC_SYSTEM_CLOCK_SOURCE_PLL,
        .pllSource = RCC_PLL_SOURCE_HXTL,
        .pllM = 1,
        .pllN = 100,
        .pllP = 2,
        .ahbDivider = RCC_AHB_DIVIDER_1,
        .apb1Divider = RCC_APB1_DIVIDER_2,
        .apb2Divider = RCC_APB2_DIVIDER_2
    };

    RCC_Init(&rccConfig);
}

void EPWM_MotorControl_Init(void)
{
    // 三相逆变器PWM配置 - 基于实际SDK
    uint16_t period = SYSTEM_CLOCK_FREQ / PWM_FREQUENCY - 1;  // 20kHz PWM

    // EPWM1配置 (A相)
    EPWM_setTimeBaseCounter(EPWM1, 0);  // Clear counter
    EPWM_setCountModeAfterSync(EPWM1, EPWM_SYNC_COUNT_UP);  // Up count mode
    EPWM_setClockPrescaler(EPWM1, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_1);
    EPWM_setPeriodLoad(EPWM1, EPWM_PERIOD_SHADOW_LOAD);
    EPWM_setTimeBasePeriod(EPWM1, period);  // Set period
    EPWM_setTimeBaseCounter(EPWM1, period / 2);  // Set 50% duty

    // EPWM2配置 (B相)
    EPWM_setTimeBaseCounter(EPWM2, 0);
    EPWM_setCountModeAfterSync(EPWM2, EPWM_SYNC_COUNT_UP);
    EPWM_setClockPrescaler(EPWM2, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_1);
    EPWM_setPeriodLoad(EPWM2, EPWM_PERIOD_SHADOW_LOAD);
    EPWM_setTimeBasePeriod(EPWM2, period);
    EPWM_setTimeBaseCounter(EPWM2, period / 2);

    // EPWM3配置 (C相)
    EPWM_setTimeBaseCounter(EPWM3, 0);
    EPWM_setCountModeAfterSync(EPWM3, EPWM_SYNC_COUNT_UP);
    EPWM_setClockPrescaler(EPWM3, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_1);
    EPWM_setPeriodLoad(EPWM3, EPWM_PERIOD_SHADOW_LOAD);
    EPWM_setTimeBasePeriod(EPWM3, period);
    EPWM_setTimeBaseCounter(EPWM3, period / 2);
}

void SDFM_CurrentSensing_Init(void)
{
    // SDFM电流采样配置 - 基于实际SDK
    // 启用SDFM模块时钟 (基于RCC配置)
    SDFM_enableModule(SDFM1, true);
    SDFM_enableModule(SDFM2, true);
    SDFM_enableModule(SDFM3, true);

    // 配置滤波器参数 (OSR 256)
    SDFM_setFilter1OversamplingRatio(SDFM1, SDFM_OSR_256);
    SDFM_setFilter1OversamplingRatio(SDFM2, SDFM_OSR_256);
    SDFM_setFilter1OversamplingRatio(SDFM3, SDFM_OSR_256);

    // 启用数据就绪中断
    SDFM_enableFilter1Interrupt(SDFM1, true);
    SDFM_enableFilter1Interrupt(SDFM2, true);
    SDFM_enableFilter1Interrupt(SDFM3, true);
}

void EQEP_Encoder_Init(void)
{
    // 编码器接口配置 - 基于实际SDK
    // 设置位置计数器模式为正交解码
    EQEP_setPositionCounterMode(EQEP1, EQEP_POSITION_COUNT_MODE_QUADRATURE);

    // 配置最大计数值
    EQEP_setMaxPosition(EQEP1, 0xFFFFFFFF);

    // 禁用相位交换
    EQEP_swapPhaseA(EQEP1, false);
    EQEP_swapPhaseB(EQEP1, false);
    EQEP_swapIndex(EQEP1, false);

    // 启用EQEP模块
    EQEP_enableModule(EQEP1, true);
}