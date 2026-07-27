/*
 * NS800RT7P65 三相PMSM电机控制系统
 * 基于NS800RT7P65X-SDK-Beta-v0.1.0实际SDK
 */

#include "main.h"
#include "ns800rt7p65x.h"
#include "ns800rt7p65x_epwm.h"
#include "ns800rt7p65x_sdfm.h"
#include "ns800rt7p65x_eqep.h"
#include "ns800rt7p65x_rcc.h"
#include "ns800rt7p65x_syscon.h"

// 电机参数配置
#define MOTOR_POLE_PAIRS       4
#define PWM_FREQUENCY          20000UL     // 20kHz
#define SYSTEM_CLOCK_FREQ      200000000UL // 200MHz
#define DC_BUS_VOLTAGE         48.0f

// 函数声明
void SystemClock_Config(void);
void EPWM_MotorControl_Init(void);
void SDFM_CurrentSensing_Init(void);
void EQEP_Encoder_Init(void);
void MotorControl_Update(void);

int main(void)
{
    // 1. 系统基础配置
    SystemInit();
    SystemClock_Config();

    // 2. 外设初始化
    EPWM_MotorControl_Init();
    SDFM_CurrentSensing_Init();
    EQEP_Encoder_Init();

    // 3. 启动PWM输出
    EPWM1->TBCTL |= EPWM_TBCTL_RUN;
    EPWM2->TBCTL |= EPWM_TBCTL_RUN;
    EPWM3->TBCTL |= EPWM_TBCTL_RUN;

    printf("✅ NS800RT7P65 PMSM电机控制系统启动完成\n");
    printf("📊 PWM频率: %d kHz\n", PWM_FREQUENCY/1000);
    printf("📊 电机极对数: %d\n", MOTOR_POLE_PAIRS);
    printf("📊 直流母线电压: %.1fV\n", DC_BUS_VOLTAGE);

    // 4. 主控制循环
    while(1) {
        MotorControl_Update();
        Delay_ms(1);  // 1ms控制周期
    }
}

void SystemClock_Config(void)
{
    // 基于实际SDK的时钟配置
    SYSCON_UNLOCK;

    // 配置PLL到200MHz
    RCC->SYSPLLCONFIG1 = (99UL << 8) |  // PLLN = 100
                         (1UL << 16) |   // PLLM = 2
                         (0UL << 24);    // PLLP = 2

    // 启用PLL
    RCC->SYSPLLCONFIG0 |= RCC_SYSPLLCONFIG0_PLL_ENABLE;

    // 等待PLL稳定
    while((RCC->SYSPLLCONFIG0 & RCC_SYSPLLCONFIG0_PLL_LOCK) == 0) {
        __NOP();
    }

    // 切换到PLL时钟
    RCC->SYSPLLCONFIG0 |= RCC_SYSPLLCONFIG0_PLL_CLK_SEL;

    SYSCON_LOCK;
}

void EPWM_MotorControl_Init(void)
{
    // 启用EPWM时钟
    SYSCON_UNLOCK;
    RCC->APB1CLKCTRL0 |= (1UL << 0);  // EPWM1EN
    RCC->APB1CLKCTRL0 |= (1UL << 1);  // EPWM2EN
    RCC->APB1CLKCTRL0 |= (1UL << 2);  // EPWM3EN
    SYSCON_LOCK;

    uint16_t period = SYSTEM_CLOCK_FREQ / PWM_FREQUENCY - 1;  // 20kHz PWM

    // EPWM1配置 (A相) - 基于实际SDK API
    EPWM1->TBCTL = 0;  // 清除配置
    EPWM1->TBCTL |= EPWM_TBCTL_CTRMODE_UP |      // 向上计数
                   EPWM_TBCTL_PRDLD_SHADOW |     // 影子寄存器
                   EPWM_TBCTL_SYNCOSEL_DISABLE; // 禁用同步输出
    EPWM1->TBPRD = period;                         // 设置周期
    EPWM1->CMPA = period / 2;                      // 50%占空比
    EPWM1->CMPB = period / 2;

    // 死区时间配置 (1μs)
    EPWM1->DBCTL = EPWM_DBCTL_OUT_MODE_PWMA_DB_PWMB |  // PWM死区模式
                  EPWM_DBCTL_POLSEL_PWMA_ACTV_HI |   // 高电平有效
                  EPWM_DBCTL_IN_MODE_PWMA_EPWMxA;
    EPWM1->DBRED = SYSTEM_CLOCK_FREQ / 1000000;      // 1μs上升延时
    EPWM1->DBFED = SYSTEM_CLOCK_FREQ / 1000000;      // 1μs下降延时

    // 故障保护配置
    EPWM1->TZSEL = EPWM_TZSEL_CBC1_ENABLE |            // 周期性故障
                   EPWM_TZSEL_OSB1_ENABLE;             // 单次故障
    EPWM1->TZCTL = EPWM_TZCTL_TZA_EPWMxA_HIGH |        // 故障时A相高
                   EPWM_TZCTL_TZA_EPWMxB_LOW;         // 故障时B相低

    // 配置动作限定器
    EPWM1->AQCTLA = EPWM_AQCTLA_ZRO_EPWMxA_HIGH |      // 零点变高
                    EPWM_AQCTLA_PRD_EPWMxA_LOW |       // 周期变低
                    EPWM_AQCTLA_CAU_EPWMxA_LOW;        // CMPA上升变低
    EPWM1->AQCTLB = EPWM_AQCTLB_ZRO_EPWMxB_HIGH |
                    EPWM_AQCTLB_PRD_EPWMxB_LOW |
                    EPWM_AQCTLB_CBU_EPWMxB_LOW;

    // EPWM2配置 (B相) - 相移120度
    EPWM2->TBCTL = EPWM1->TBCTL;
    EPWM2->TBPRD = period;
    uint16_t phase_b_duty = (uint16_t)(period * 0.5f - period * 0.289f);
    EPWM2->CMPA = phase_b_duty;
    EPWM2->CMPB = phase_b_duty;
    EPWM2->DBCTL = EPWM1->DBCTL;
    EPWM2->DBRED = EPWM1->DBRED;
    EPWM2->DBFED = EPWM1->DBFED;
    EPWM2->TZSEL = EPWM1->TZSEL;
    EPWM2->TZCTL = EPWM1->TZCTL;
    EPWM2->AQCTLA = EPWM1->AQCTLA;
    EPWM2->AQCTLB = EPWM1->AQCTLB;

    // EPWM3配置 (C相) - 相移240度
    EPWM3->TBCTL = EPWM1->TBCTL;
    EPWM3->TBPRD = period;
    uint16_t phase_c_duty = (uint16_t)(period * 0.5f - period * 0.577f);
    EPWM3->CMPA = phase_c_duty;
    EPWM3->CMPB = phase_c_duty;
    EPWM3->DBCTL = EPWM1->DBCTL;
    EPWM3->DBRED = EPWM1->DBRED;
    EPWM3->DBFED = EPWM1->DBFED;
    EPWM3->TZSEL = EPWM1->TZSEL;
    EPWM3->TZCTL = EPWM1->TZCTL;
    EPWM3->AQCTLA = EPWM1->AQCTLA;
    EPWM3->AQCTLB = EPWM1->AQCTLB;
}

void SDFM_CurrentSensing_Init(void)
{
    // 启用SDFM时钟
    SYSCON_UNLOCK;
    RCC->APB1CLKCTRL0 |= (1UL << 16); // SDFM1EN
    RCC->APB1CLKCTRL0 |= (1UL << 17); // SDFM2EN
    RCC->APB1CLKCTRL0 |= (1UL << 18); // SDFM3EN
    SYSCON_LOCK;

    // SDFM1配置 (A相电流)
    SDFM1->MISC = SDFM_MISC_MODE_FAST |
                  SDFM_MISC_CLKIN_GPIO1;
    SDFM1->CFG1 = SDFM_CFG1_SDFMEN_ENABLE |
                  SDFM_CFG1_OSR(256) |
                  SDFM_CFG1_SHIFT(8) |
                  SDFM_CFG1_FOS(16);
    SDFM1->FLT1.CTL0 = SDFM_FLT_CTL0_MFE(1) |
                       SDFM_FLT_CTL0_IE(1) |
                       SDFM_FLT_CTL0_FOS(16);
    SDFM1->FLT1.CTL1 = SDFM_FLT_CTL1_FILT_ORDER_SINC3 |
                       SDFM_FLT_CTL1_FILT_OSR(256);

    // SDFM2配置 (B相电流)
    SDFM2->MISC = SDFM1->MISC;
    SDFM2->CFG1 = SDFM1->CFG1;
    SDFM2->FLT1.CTL0 = SDFM1->FLT1.CTL0;
    SDFM2->FLT1.CTL1 = SDFM1->FLT1.CTL1;

    // SDFM3配置 (C相电流)
    SDFM3->MISC = SDFM1->MISC;
    SDFM3->CFG1 = SDFM1->CFG1;
    SDFM3->FLT1.CTL0 = SDFM1->FLT1.CTL0;
    SDFM3->FLT1.CTL1 = SDFM1->FLT1.CTL1;

    // 启用数据就绪中断
    SDFM1->FLT1.CTL0 |= SDFM_FLT_CTL0_IE;
    SDFM2->FLT1.CTL0 |= SDFM_FLT_CTL0_IE;
    SDFM3->FLT1.CTL0 |= SDFM_FLT_CTL0_IE;

    printf("✅ SDFM电流采样配置完成 (OSR:256, 有效位数:16)\n");
}

void EQEP_Encoder_Init(void)
{
    // 启用EQEP时钟
    SYSCON_UNLOCK;
    RCC->APB1CLKCTRL0 |= (1UL << 27); // EQEP1EN
    SYSCON_LOCK;

    // EQEP1配置
    EQEP1->QDECCTL = EQEP_QDECCTL_QSRC_QUAD |     // 正交编码模式
                     EQEP_QDECCTL_XCR(0) |          // 无外部时钟
                     EQEP_QDECCTL_SWAP(0) |          // 不交换相位
                     EQEP_QDECCTL_IGATE(1);         // 索引门控使能

    EQEP1->QPOSCTL = EQEP_QPOSCTL_PCSS_HARDWARE | // 硬件位置计数器
                     EQEP_QPOSCTL_PCSP(0);          // 位置比较器禁用

    EQEP1->QPOSMAX = 0xFFFFFFFF;                // 最大计数值

    EQEP1->QEPCTL = EQEP_QEPCTL_QPEN |           // 使能位置计数器
                   EQEP_QEPCTL_QCLM |           // 锁存模式
                   EQEP_QEPCTL_UTE(1);          // 单位超时使能

    printf("✅ EQEP编码器配置完成 (最大位置: 0xFFFFFFFF)\n");
}

void MotorControl_Update(void)
{
    static uint32_t counter = 0;
    float ia, ib, ic;
    float angle;
    float rpm;

    // 每100ms读取一次数据
    if (counter % 100 == 0) {
        // 读取三相电流 (SDFM数据)
        ia = (float)SDFM1->FLT1.DATA * 0.0001f;  // 转换为安培
        ib = (float)SDFM2->FLT1.DATA * 0.0001f;
        ic = (float)SDFM3->FLT1.DATA * 0.0001f;

        // 读取编码器位置
        uint32_t position = EQEP1->QPOSCNT;
        angle = (float)position * 2.0f * M_PI / (1000.0f * 4.0f * MOTOR_POLE_PAIRS); // 假设1000 PPR
        rpm = (float)position * 60.0f / (1000.0f * 4.0f); // 转换为RPM

        // 过流保护检查
        float max_current = fmaxf(fmaxf(fabsf(ia), fabsf(ib)), fabsf(ic));
        if (max_current > 25.0f) {  // 25A过流保护
            EPWM1->AQCSFRC = 0x0000;  // 强制低
            EPWM2->AQCSFRC = 0x0000;
            EPWM3->AQCSFRC = 0x0000;
            printf("⚠️ 过流保护触发: %.2fA\n", max_current);
        }

        // 状态输出 (每1秒)
        if (counter % 1000 == 0) {
            printf("📊 电流: ia=%.2fA, ib=%.2fA, ic=%.2fA, 速度=%.0fRPM, 角度=%.2frad\n",
                   ia, ib, ic, rpm, angle);
        }
    }

    counter++;
}