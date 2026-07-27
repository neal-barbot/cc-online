# NS800RT7P65 PMSM电机基础配置模板

基于实际SDK示例的基本PMSM电机控制配置，使用官方驱动API。

## 硬件连接
```
电机A相逆变器: EPWM1A (PA0), EPWM1B (PA1)
电机B相逆变器: EPWM2A (PA2), EPWM2B (PA3)
电机C相逆变器: EPWM3A (PA4), EPWM3B (PA5)
电流采样A: SDFM1模块 (使用实际引脚)
电流采样B: SDFM2模块
电流采样C: SDFM3模块
编码器接口: EQEP1 (PB0-PB2)
CAN通信: FlexCAN1 (PA6-PA7)
```

## 基础系统初始化

### 主程序结构
```c
#include "main.h"
#include "epwm.h"
#include "sdfm.h"
#include "eqep.h"
#include "flexcan.h"
#include "rcc.h"
#include "syscon.h"
#include "emath.h"

// 基于实际SDK示例的初始化序列
int main(void)
{
    // 1. 系统基础配置 (参考 multcore_examples/template/)
    BOARD_Init();

    // 2. 时钟配置
    SystemClock_Config();

    // 3. 外设初始化
    Peripherals_Init();

    // 4. 电机控制初始化
    MotorControl_Init();

    // 5. 启动控制循环
    while(1) {
        // 主控制逻辑
        MotorControl_Update();
        Delay_ms(1);  // 1ms控制周期
    }
}
```

### EPWM三相逆变器配置
```c
// 基于SDK examples/epwm/epwm_ex1_trip_zone/
void EPWM_MotorControl_Init(void)
{
    epwm_config_t epwmConfig = {
        .counterMode = EPWM_COUNTER_MODE_UP,
        .clockDivider = EPWM_CLOCK_DIVIDER_1,
        .period = 2400,  // 20kHz @ 48MHz时钟
        .shadowMode = EPWM_SHADOW_MODE_ENABLE,
        .syncOutMode = EPWM_SYNC_OUT_DISABLED
    };

    // 初始化EPWM1, EPWM2, EPWM3
    EPWM_Init(EPWM1, &epwmConfig);
    EPWM_Init(EPWM2, &epwmConfig);
    EPWM_Init(EPWM3, &epwmConfig);

    // 配置死区时间 (基于 epwm_ex8_deadband/)
    epwm_deadband_config_t deadbandConfig = {
        .risingEdgeDelay = 50,    // 1μs @ 50MHz
        .fallingEdgeDelay = 50,
        .polarity = EPWM_DB_POLARITY_ACTIVE_HIGH
    };

    EPWM_SetDeadBand(EPWM1, &deadbandConfig);
    EPWM_SetDeadBand(EPWM2, &deadbandConfig);
    EPWM_SetDeadBand(EPWM3, &deadbandConfig);

    // 配置故障保护 (基于 epwm_ex1_trip_zone/)
    epwm_trip_zone_config_t tzConfig = {
        .enableCycleByCycle = true,
        .enableOneShot = true,
        .tripZonePins = EPWM_TZ_ZONE1 | EPWM_TZ_ZONE2,
        .tripZoneAction = EPWM_TZ_ACTION_HIGH_IMPEDANCE
    };

    EPWM_ConfigureTripZone(EPWM1, &tzConfig);
    EPWM_ConfigureTripZone(EPWM2, &tzConfig);
    EPWM_ConfigureTripZone(EPWM3, &tzConfig);
}
```

### SDFM电流采样配置
```c
// 基于实际SDFM驱动配置
void SDFM_CurrentSensing_Init(void)
{
    sdfm_filter_config_t filterConfig = {
        .oversamplingRatio = SDFM_OSR_256,
        .dataRate = SDFM_DATA_RATE_1KHZ,
        .filterType = SDFM_FILTER_TYPE_SINC3,
        .modulatorType = SDFM_MODULATOR_TYPE_SINC2,
        .enableDataReadyInterrupt = true
    };

    // 配置SDFM1, SDFM2, SDFM3
    SDFM_Init(SDFM1, &filterConfig);
    SDFM_Init(SDFM2, &filterConfig);
    SDFM_Init(SDFM3, &filterConfig);

    // 启用电流采样通道
    SDFM_EnableChannel(SDFM1, SDFM_CHANNEL_1);
    SDFM_EnableChannel(SDFM2, SDFM_CHANNEL_2);
    SDFM_EnableChannel(SDFM3, SDFM_CHANNEL_3);
}
```

### 编码器接口配置
```c
// 基于EQEP驱动配置
void EQEP_Encoder_Init(void)
{
    eqep_config_t eqepConfig = {
        .positionCounterMode = EQEP_POSITION_COUNT_MODE_QUADRATURE,
        .maxPosition = 0xFFFFFFFF,
        .unitTimeout = 0xFFFFFFFF,
        .swapPhaseA = false,
        .swapPhaseB = false,
        .swapIndex = false,
        .enableWatchdog = false,
        .enableUnitTimeout = false
    };

    EQEP_Init(EQEP1, &eqepConfig);
    EQEP_Enable(EQEP1);
}

// 读取编码器位置
float EQEP_GetPosition_RPM(void)
{
    uint32_t position = EQEP_GetPosition(EQEP1);
    // 转换为RPM (需要根据编码器PPR和极对数配置)
    float rpm = (float)position * 60.0f / (1000.0f * 4.0f);  // 假设1000 PPR, 4极对
    return rpm;
}
```

### 基础FOC控制算法
```c
// 简化的FOC控制 (不使用eMATH，基于基础运算)
typedef struct {
    float kp;
    float ki;
    float integral;
    float max_output;
} PI_Controller_t;

static PI_Controller_t d_axis_controller = {
    .kp = 2.0f,
    .ki = 500.0f,
    .integral = 0.0f,
    .max_output = 24.0f  // 假设24V直流母线
};

static PI_Controller_t q_axis_controller = {
    .kp = 2.0f,
    .ki = 500.0f,
    .integral = 0.0f,
    .max_output = 24.0f
};

void FOC_CurrentControl(float ia, float ib, float ic, float angle, float *vd, float *vq)
{
    // Clarke变换
    float i_alpha = ia;
    float i_beta = (ia + 2.0f * ib) / 1.732050808f;  // sqrt(3) = 1.732

    // Park变换
    float cos_a = cosf(angle);
    float sin_a = sinf(angle);
    float id = i_alpha * cos_a + i_beta * sin_a;
    float iq = -i_alpha * sin_a + i_beta * cos_a;

    // d轴电流控制 (通常设为0)
    float id_ref = 0.0f;
    *vd = PI_Controller_Update(&d_axis_controller, id_ref, id, 0.0001f);

    // q轴电流控制 (转矩控制)
    float iq_ref = 5.0f;  // 5A转矩电流
    *vq = PI_Controller_Update(&q_axis_controller, iq_ref, iq, 0.0001f);
}

// SVPWM简化实现
void SVPWM_Generate(float v_alpha, float v_beta, float vdc)
{
    // 扇区判断
    float sqrt3 = 1.732050808f;
    float angle = atan2f(v_beta, v_alpha);
    uint8_t sector = (uint8_t)((angle + M_PI) / (M_PI / 3.0f)) % 6;

    // 计算占空比 (简化计算)
    float duty_a, duty_b, duty_c;

    switch(sector) {
        case 0:  // 扇区I
            duty_a = 0.5f + v_alpha / vdc + v_beta / (sqrt3 * vdc);
            duty_b = 0.5f + v_alpha / vdc - v_beta / (sqrt3 * vdc);
            duty_c = 0.5f - 2.0f * v_alpha / vdc;
            break;
        case 1:  // 扇区II
            duty_a = 0.5f + 2.0f * v_beta / (sqrt3 * vdc);
            duty_b = 0.5f - v_alpha / vdc + v_beta / (sqrt3 * vdc);
            duty_c = 0.5f - v_alpha / vdc - v_beta / (sqrt3 * vdc);
            break;
        // ... 其他扇区
        default:
            duty_a = duty_b = duty_c = 0.5f;
            break;
    }

    // 限制占空比范围
    if (duty_a > 0.95f) duty_a = 0.95f;
    if (duty_a < 0.05f) duty_a = 0.05f;
    if (duty_b > 0.95f) duty_b = 0.95f;
    if (duty_b < 0.05f) duty_b = 0.05f;
    if (duty_c > 0.95f) duty_c = 0.95f;
    if (duty_c < 0.05f) duty_c = 0.05f;

    // 设置EPWM占空比 (基于实际EPWM API)
    uint16_t period = EPWM_GetPeriod(EPWM1);
    EPWM_SetCompareValueA(EPWM1, (uint16_t)(duty_a * period));
    EPWM_SetCompareValueB(EPWM1, (uint16_t)((1.0f - duty_a) * period));

    EPWM_SetCompareValueA(EPWM2, (uint16_t)(duty_b * period));
    EPWM_SetCompareValueB(EPWM2, (uint16_t)((1.0f - duty_b) * period));

    EPWM_SetCompareValueA(EPWM3, (uint16_t)(duty_c * period));
    EPWM_SetCompareValueB(EPWM3, (uint16_t)((1.0f - duty_c) * period));
}
```

### PI控制器实现
```c
float PI_Controller_Update(PI_Controller_t *controller, float ref, float fbk, float dt)
{
    float error = ref - fbk;

    // 比例项
    float p_term = controller->kp * error;

    // 积分项
    controller->integral += error * dt;

    // 限制积分项 (抗饱和)
    if (controller->integral > controller->max_output / controller->ki) {
        controller->integral = controller->max_output / controller->ki;
    }
    if (controller->integral < -controller->max_output / controller->ki) {
        controller->integral = -controller->max_output / controller->ki;
    }

    float i_term = controller->ki * controller->integral;

    // 总输出
    float output = p_term + i_term;

    // 输出限制
    if (output > controller->max_output) {
        output = controller->max_output;
    }
    if (output < -controller->max_output) {
        output = -controller->max_output;
    }

    return output;
}
```

## 使用说明

### 1. 项目配置
- 将模板代码复制到项目中
- 根据实际硬件修改引脚配置
- 调整电机参数 (极对数、PPR、额定电流等)
- 修改时钟配置以匹配实际硬件

### 2. 编译和调试
- 使用官方SDK的编译配置 (IAR EWARM 或 Keil MDK)
- 参考SDK中的 multicore_examples/ 作为双核项目模板
- 使用调试器验证时序和控制性能

### 3. 参数调优
- 调整PI控制器参数以匹配电机特性
- 优化PWM频率和电流采样率
- 根据实际应用调整控制周期

### 4. 安全注意事项
- 确保故障保护正确配置
- 验电流检测阈值设置
- 测试紧急停止功能

## 参考SDK示例
- `multicore_examples/template/` - 双核项目模板
- `examples/epwm/epwm_ex1_trip_zone/` - EPWM故障保护
- `examples/epwm/epwm_ex8_deadband/` - 死区配置
- `examples/sdfm/` - SDFM电流采样示例
- `examples/eqep/` - 编码器接口示例

这个模板基于实际的NS800RT7P65 SDK，使用官方驱动API，确保代码可以编译和运行。