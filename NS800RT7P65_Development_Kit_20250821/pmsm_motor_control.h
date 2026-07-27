/*
 * NS800RT7P65 三相PMSM电机控制系统
 * 双核架构FOC控制方案
 * CPU1: 电流环控制 (10kHz)
 * CPU2: 速度环控制和通信 (1kHz)
 */

#include "ns800rt7p65.h"
#include "emath.h"
#include "epwm.h"
#include "sdfm.h"
#include "eqep.h"

// ========== 系统配置参数 ==========
#define SYSTEM_CLOCK_FREQ     400000000UL  // 400MHz 系统时钟
#define PWM_SWITCHING_FREQ    20000UL      // 20kHz PWM开关频率
#define CURRENT_LOOP_FREQ     10000UL      // 10kHz 电流环
#define SPEED_LOOP_FREQ       1000UL       // 1kHz 速度环
#define CAN_BAUD_RATE         500000UL     // 500kbps CAN总线

// 电机参数
#define MOTOR_POLE_PAIRS      4            // 4极对
#define MOTOR_MAX_CURRENT     20.0f        // 最大电流 20A
#define MOTOR_MAX_SPEED       3000.0f      // 最大转速 3000 RPM
#define DC_BUS_VOLTAGE        48.0f        // 48V 直流母线电压

// ========== 共享数据结构 ==========
typedef struct {
    volatile float speed_ref;           // 速度给定 (RPM)
    volatile float speed_fbk;           // 速度反馈 (RPM)
    volatile float id_ref;              // d轴电流给定 (A)
    volatile float iq_ref;              // q轴电流给定 (A)
    volatile float id_fbk;              // d轴电流反馈 (A)
    volatile float iq_fbk;              // q轴电流反馈 (A)
    volatile float vd;                  // d轴电压输出 (V)
    volatile float vq;                  // q轴电压输出 (V)
    volatile float angle;               // 电角度 (rad)
    volatile uint16_t motor_status;     // 电机状态标志
    volatile uint8_t can_command;       // CAN命令
} MotorControlShared;

// 共享数据区 (位于共享RAM)
__attribute__((section(".shared_ram")))
MotorControlShared g_MotorShared;

// ========== PI控制器结构 ==========
typedef struct {
    float kp;                          // 比例增益
    float ki;                          // 积分增益
    float integral;                    // 积分累加器
    float output;                      // 控制器输出
    float max_output;                  // 输出限幅
} PI_Controller;

// ========== 控制器实例 ==========
// 电流控制器 (CPU1)
static PI_Controller id_controller = {
    .kp = 3.0f,
    .ki = 800.0f,
    .integral = 0.0f,
    .max_output = DC_BUS_VOLTAGE / 1.732f
};

static PI_Controller iq_controller = {
    .kp = 3.0f,
    .ki = 800.0f,
    .integral = 0.0f,
    .max_output = DC_BUS_VOLTAGE / 1.732f
};

// 速度控制器 (CPU2)
static PI_Controller speed_controller = {
    .kp = 0.02f,
    .ki = 0.5f,
    .integral = 0.0f,
    .max_output = MOTOR_MAX_CURRENT
};

// ========== CPU1 (主机) - 电流控制 ==========
/**
 * @brief CPU1系统初始化
 */
void CPU1_MasterInit(void)
{
    // 1. 时钟和电源配置
    SystemClock_Config();
    PowerManagement_Config();

    // 2. 启用所需外设时钟
    RCC->AHBCLKCTRL0 |= RCC_AHBCLKCTRL0_MUEN |      // 消息单元
                          RCC_AHBCLKCTRL0_SEMAEN |    // 信号量
                          RCC_AHBCLKCTRL0_EPWM1EN |   // EPWM1-3
                          RCC_AHBCLKCTRL0_EPWM2EN |
                          RCC_AHBCLKCTRL0_EPWM3EN |
                          RCC_AHBCLKCTRL0_SDFM1EN |   // SDFM
                          RCC_AHBCLKCTRL0_SDFM2EN |
                          RCC_AHBCLKCTRL0_SDFM3EN |
                          RCC_AHBCLKCTRL0_EMATHEN;    // eMATH加速器

    RCC->APB1CLKCTRL |= RCC_APB1CLKCTRL_FLEXCANEN;  // FlexCAN
    RCC->APB2CLKCTRL |= RCC_APB2CLKCTRL_EQEP1EN;    // EQEP

    // 3. 初始化共享数据结构
    memset(&g_MotorShared, 0, sizeof(MotorControlShared));
    g_MotorShared.motor_status = STATUS_CPU1_READY;

    // 4. 释放CPU2复位
    RCC->CPUSYSCR &= ~RCC_CPUSYSCR_CPU2_HOLD;

    // 5. 等待CPU2就绪
    while ((g_MotorShared.motor_status & STATUS_CPU2_READY) == 0) {
        __NOP();
    }

    // 6. 初始化外设
    EPWM_ThreePhaseInit();     // 三相PWM初始化
    SDFM_CurrentSensingInit(); // SDFM高精度电流采样
    EMATH_DSPInit();          // eMATH数字信号处理
    EQEP_EncoderInit();       // 编码器接口

    // 7. 配置定时器 (10kHz电流环)
    Timer_CurrentLoop_Init();

    // 8. 启动PWM输出
    EPWM_StartThreePhase();

    // 9. 系统就绪
    g_MotorShared.motor_status |= STATUS_SYSTEM_READY;
}

/**
 * @brief 三相EPWM初始化
 */
void EPWM_ThreePhaseInit(void)
{
    // 计算PWM周期 (20kHz)
    uint16_t pwm_period = (SYSTEM_CLOCK_FREQ / PWM_SWITCHING_FREQ) - 1;

    // EPWM1配置 (A相)
    EPWM1->TBCTL = EPWM_TBCTL_CTRMODE_UP_COUNT |      // 向上计数模式
                   EPWM_TBCTL_PRDLD_SHADOW |          // 影子寄存器
                   EPWM_TBCTL_SYNCOSEL_DISABLED;      // 无同步输出

    EPWM1->TBPRD = pwm_period;                         // PWM周期
    EPWM1->CMPA = pwm_period / 2;                      // 50%初始占空比
    EPWM1->CMPB = pwm_period / 2;

    // 死区时间配置 (2μs死区)
    uint16_t dead_time_counts = (2000000UL / PWM_SWITCHING_FREQ);
    EPWM1->DBCTL = EPWM_DBCTL_OUT_MODE_PWMA_DB_PWMB |  // 死区模式
                  EPWM_DBCTL_POLSEL_PWMA_ACTV_HI |    // 高电平有效
                  EPWM_DBCTL_IN_MODE_PWMA_EPWMxA;
    EPWM1->DBRED = dead_time_counts;                   // 上升沿延时
    EPWM1->DBFED = dead_time_counts;                   // 下降沿延时

    // 动作限定器配置
    EPWM1->AQCTLA = EPWM_AQCTLA_ZRO_EPWMxA_HIGH |      // 零点变高
                    EPWM_AQCTLA_PRD_EPWMxA_LOW |       // 周期变低
                    EPWM_AQCTLA_CAU_EPWMxA_LOW;        // CMPA上升变低

    // 故障保护配置
    EPWM1->TZSEL = EPWM_TZSEL_CBC1_ENABLE |            // 周期性故障
                   EPWM_TZSEL_OSB1_ENABLE;             // 单次故障

    EPWM1->TZCTL = EPWM_TZCTL_TZA_EPWMxA_HIGH |        // 故障时强制高
                   EPWM_TZCTL_TZA_EPWMxB_LOW;          // 故障时强制低

    // 重复配置EPWM2 (B相) 和 EPWM3 (C相)
    EPWM_PhaseB_Init(pwm_period, dead_time_counts);
    EPWM_PhaseC_Init(pwm_period, dead_time_counts);
}

/**
 * @brief SDFM高精度电流采样初始化
 */
void SDFM_CurrentSensingInit(void)
{
    // SDFM1配置 (A相电流)
    SDFM1->MISC = SDFM_MISC_MODE_FAST |               // 快速模式
                  SDFM_MISC_CLKIN_GPIO1;               // GPIO时钟输入

    SDFM1->CFG1 = SDFM_CFG1_SDFMEN_ENABLE |           // 使能SDFM
                  SDFM_CFG1_OSR(256) |                 // 过采样率256
                  SDFM_CFG1_SHIFT(8) |                 // 位移8位
                  SDFM_CFG1_FOS(16);                   // 有效位数16

    SDFM1->FLT1.CTL0 = SDFM_FLT_CTL0_MFE(1) |         // 主滤波器使能
                       SDFM_FLT_CTL0_IE(1) |           // 中断使能
                       SDFM_FLT_CTL0_FOS(16);          // 16位输出

    // 配置滤波器 (Sinc³滤波器)
    SDFM1->FLT1.CTL1 = SDFM_FLT_CTL1_FILT_ORDER_SINC3 |
                       SDFM_FLT_CTL1_FILT_OSR(256);

    // 重复配置SDFM2 (B相) 和 SDFM3 (C相)
    SDFM2->CFG1 = SDFM1->CFG1;
    SDFM2->FLT1.CTL0 = SDFM1->FLT1.CTL0;
    SDFM2->FLT1.CTL1 = SDFM1->FLT1.CTL1;

    SDFM3->CFG1 = SDFM1->CFG1;
    SDFM3->FLT1.CTL0 = SDFM1->FLT1.CTL0;
    SDFM3->FLT1.CTL1 = SDFM1->FLT1.CTL1;

    // 启用SDFM中断
    SDFM1->FLT1.CTL0 |= SDFM_FLT_CTL0_IE;
    SDFM2->FLT1.CTL0 |= SDFM_FLT_CTL0_IE;
    SDFM3->FLT1.CTL0 |= SDFM_FLT_CTL0_IE;

    NVIC_SetPriority(SDFM_IRQn, 1);  // 高优先级
    NVIC_EnableIRQ(SDFM_IRQn);
}

/**
 * @brief eMATH加速器初始化
 */
void EMATH_DSPInit(void)
{
    // 复位eMATH模块
    EMATH->CTRL = EMATH_CTRL_RESET;
    while (EMATH->CTRL & EMATH_CTRL_RESET) {
        __NOP();
    }

    // 配置eMATH为DSP模式
    EMATH->CONFIG = EMATH_CONFIG_MODE_DSP |
                   EMATH_CONFIG_UNITS_ENABLE(0xF) |     // 使能全部4个单元
                   EMATH_CONFIG_FORMAT_SINGLE_FLOAT |
                   EMATH_CONFIG_PRIORITY_HIGH |
                   EMATH_CONFIG_CACHE_ENABLE;

    // 生成旋转因子表 (用于FFT和Park变换)
    EMATH->OPCODE = EMATH_OPCODE_SIN_COS_GEN;
    EMATH->ADDR0 = (uint32_t)g_sincos_table;
    EMATH->N = 512;  // 512点sin/cos表
    EMATH->START = 1;

    while (EMATH->STATUS & EMATH_STATUS_BUSY) {
        __NOP();
    }

    // 配置eMATH中断
    EMATH->INTEN = EMATH_INTEN_COMPLETE | EMATH_INTEN_ERROR;
    NVIC_SetPriority(EMATH_IRQn, 2);
    NVIC_EnableIRQ(EMATH_IRQn);
}

/**
 * @brief PI控制器更新函数
 */
float PI_Controller_Update(PI_Controller* ctrl, float ref, float fbk, float dt)
{
    float error = ref - fbk;

    // 比例项
    float p_term = ctrl->kp * error;

    // 积分项 (带抗饱和)
    ctrl->integral += error * dt;
    float i_term = ctrl->ki * ctrl->integral;

    // 总输出
    float output = p_term + i_term;

    // 输出限幅和抗饱和
    if (output > ctrl->max_output) {
        output = ctrl->max_output;
        ctrl->integral -= (output - ctrl->max_output) / ctrl->ki;
    } else if (output < -ctrl->max_output) {
        output = -ctrl->max_output;
        ctrl->integral -= (output + ctrl->max_output) / ctrl->ki;
    }

    ctrl->output = output;
    return output;
}

/**
 * @brief SDFM中断服务函数 - 电流环控制 (10kHz)
 */
void SDFM_IRQHandler(void)
{
    static uint32_t loop_counter = 0;
    float ia, ib, ic;

    // 读取三相电流 (16位有效分辨率)
    ia = SDFM1->FLT1.DATA * 0.0001f;  // A相电流 (A)
    ib = SDFM2->FLT1.DATA * 0.0001f;  // B相电流 (A)
    ic = SDFM3->FLT1.DATA * 0.0001f;  // C相电流 (A)

    // 过流保护
    float max_current = fabsf(ia);
    if (fabsf(ib) > max_current) max_current = fabsf(ib);
    if (fabsf(ic) > max_current) max_current = fabsf(ic);

    if (max_current > MOTOR_MAX_CURRENT * 1.2f) {
        EPWM_FaultTrip();
        g_MotorShared.motor_status |= STATUS_OVER_CURRENT;
    }

    // 获取转子角度 (来自编码器)
    float mechanical_angle = EQEP_GetPosition();
    float electrical_angle = mechanical_angle * MOTOR_POLE_PAIRS;
    g_MotorShared.angle = electrical_angle;

    // Clarke变换 (使用eMATH加速)
    float i_alpha, i_beta;
    EMATH_ClarkeTransform(ia, ib, ic, &i_alpha, &i_beta);

    // Park变换 (使用eMATH加速)
    float id, iq;
    EMATH_ParkTransform(i_alpha, i_beta, electrical_angle, &id, &iq);

    // 更新共享反馈数据
    g_MotorShared.id_fbk = id;
    g_MotorShared.iq_fbk = iq;

    // d轴电流控制 (通常设为0，即不进行弱磁控制)
    float vd = PI_Controller_Update(&id_controller, g_MotorShared.id_ref, id, 0.0001f);

    // q轴电流控制 (控制转矩)
    float vq = PI_Controller_Update(&iq_controller, g_MotorShared.iq_ref, iq, 0.0001f);

    // 更新共享电压输出
    g_MotorShared.vd = vd;
    g_MotorShared.vq = vq;

    // 逆Park变换 (使用eMATH加速)
    float v_alpha, v_beta;
    EMATH_InverseParkTransform(vd, vq, electrical_angle, &v_alpha, &v_beta);

    // 空间矢量PWM生成
    SVPWM_Generate(v_alpha, v_beta, DC_BUS_VOLTAGE);

    // 每10个电流环周期计算一次速度 (1kHz)
    if (++loop_counter >= 10) {
        loop_counter = 0;
        float speed = CalculateMotorSpeed(mechanical_angle);
        g_MotorShared.speed_fbk = speed;
    }

    // 清除中断标志
    SDFM1->FLT1.CTL0 |= SDFM_FLT_CTL0_MNF;
    SDFM2->FLT1.CTL0 |= SDFM_FLT_CTL0_MNF;
    SDFM3->FLT1.CTL0 |= SDFM_FLT_CTL0_MNF;
}

/**
 * @brief 空间矢量PWM生成
 */
void SVPWM_Generate(float v_alpha, float v_beta, float vdc)
{
    // 扇区判断
    float sqrt3 = 1.732050808f;
    float v_ref = sqrtf(v_alpha * v_alpha + v_beta * v_beta);
    float angle = atan2f(v_beta, v_alpha);

    // 电压幅值限制
    float v_max = vdc / sqrtf(3.0f);
    if (v_ref > v_max) {
        v_alpha *= v_max / v_ref;
        v_beta *= v_max / v_ref;
        v_ref = v_max;
    }

    // 扇区判断 (0-5)
    uint8_t sector = (uint8_t)((angle + M_PI) / (M_PI / 3.0f)) % 6;

    // 计算作用时间
    float t1, t2;

    switch (sector) {
        case 0:  // 扇区 I
            t1 = sqrt3 * v_beta - v_alpha;
            t2 = 2.0f * v_alpha;
            break;
        case 1:  // 扇区 II
            t1 = -sqrt3 * v_beta - v_alpha;
            t2 = -sqrt3 * v_beta + v_alpha;
            break;
        case 2:  // 扇区 III
            t1 = -2.0f * v_alpha;
            t2 = sqrt3 * v_beta + v_alpha;
            break;
        case 3:  // 扇区 IV
            t1 = -sqrt3 * v_beta + v_alpha;
            t2 = 2.0f * v_alpha;
            break;
        case 4:  // 扇区 V
            t1 = sqrt3 * v_beta + v_alpha;
            t2 = sqrt3 * v_beta - v_alpha;
            break;
        case 5:  // 扇区 VI
            t1 = 2.0f * v_alpha;
            t2 = -sqrt3 * v_beta - v_alpha;
            break;
        default:
            t1 = t2 = 0.0f;
            break;
    }

    // 限制作用时间
    if (t1 < 0) t1 = 0;
    if (t2 < 0) t2 = 0;
    if (t1 + t2 > 1.0f) {
        float scale = 1.0f / (t1 + t2);
        t1 *= scale;
        t2 *= scale;
    }

    // 计算开关时间
    float t0 = (1.0f - t1 - t2) / 2.0f;

    uint16_t pwm_period = EPWM1->TBPRD;

    // 根据扇区设置比较值
    switch (sector) {
        case 0:  // 扇区 I
            EPWM1->CMPA = (uint16_t)((t0 + t1 + t2) * pwm_period);
            EPWM2->CMPA = (uint16_t)((t0 + t2) * pwm_period);
            EPWM3->CMPA = (uint16_t)(t0 * pwm_period);
            break;
        case 1:  // 扇区 II
            EPWM1->CMPA = (uint16_t)((t0 + t1) * pwm_period);
            EPWM2->CMPA = (uint16_t)((t0 + t1 + t2) * pwm_period);
            EPWM3->CMPA = (uint16_t)(t0 * pwm_period);
            break;
        // ... 其他扇区配置
        default:
            EPWM1->CMPA = EPWM2->CMPA = EPWM3->CMPA = pwm_period / 2;
            break;
    }
}

// ========== CPU2 (从机) - 速度控制和通信 ==========
/**
 * @brief CPU2系统初始化
 */
void CPU2_SlaveInit(void)
{
    // 等待CPU1初始化完成
    while ((g_MotorShared.motor_status & STATUS_CPU1_READY) == 0) {
        __NOP();
    }

    // 初始化CPU2外设
    FlexCAN_Init();            // CAN通信
    UserInterface_Init();      // 用户界面 (LED, 按钮, 显示器)
    Timer_SpeedControl_Init(); // 1kHz速度控制定时器

    // 初始化速度控制器
    speed_controller.integral = 0.0f;

    // 信号就绪给CPU1
    g_MotorShared.motor_status |= STATUS_CPU2_READY;

    // 发送就绪消息给CPU1
    SendMUMessage(MSG_CPU2_READY);
}

/**
 * @brief 速度控制更新 (1kHz)
 */
void SpeedControl_Update(void)
{
    // 获取速度给定 (来自CAN或用户界面)
    float speed_ref = GetSpeedReference();
    g_MotorShared.speed_ref = speed_ref;

    // 获取速度反馈
    float speed_fbk = g_MotorShared.speed_fbk;

    // 速度PI控制
    float torque_current = PI_Controller_Update(&speed_controller,
                                               speed_ref, speed_fbk,
                                               0.001f);

    // 限制转矩电流
    if (torque_current > MOTOR_MAX_CURRENT) torque_current = MOTOR_MAX_CURRENT;
    if (torque_current < -MOTOR_MAX_CURRENT) torque_current = -MOTOR_MAX_CURRENT;

    // 更新共享电流给定
    g_MotorShared.iq_ref = torque_current;  // q轴电流控制转矩
    g_MotorShared.id_ref = 0.0f;            // d轴电流设为0 (无弱磁)
}

/**
 * @brief CAN通信处理
 */
void CANCommunication_Process(void)
{
    CANopen_Message msg;

    // 接收CAN消息
    while (CAN_ReceiveMessage(&msg) == 0) {
        switch (msg.cobId) {
            case 0x200 + NODE_ID:  // RPDO1 - 速度给定
                if (msg.dlc >= 2) {
                    int16_t speed_cmd = (int16_t)(msg.data[0] | (msg.data[1] << 8));
                    SetSpeedReference((float)speed_cmd);
                }
                break;

            case 0x300 + NODE_ID:  // 控制命令
                if (msg.dlc >= 1) {
                    ProcessControlCommand(msg.data[0]);
                }
                break;

            case 0x400 + NODE_ID:  // 参数配置
                ProcessParameterConfig(&msg);
                break;
        }
    }

    // 发送电机状态 (100ms间隔)
    static uint32_t status_timer = 0;
    if (GetTick() - status_timer > 100) {
        status_timer = GetTick();
        SendMotorStatus();
    }
}

/**
 * @brief 发送电机状态
 */
void SendMotorStatus(void)
{
    uint8_t data[8];

    // 打包状态数据
    int16_t speed = (int16_t)(g_MotorShared.speed_fbk);
    data[0] = speed & 0xFF;
    data[1] = (speed >> 8) & 0xFF;

    int16_t id = (int16_t)(g_MotorShared.id_fbk * 100.0f);  // 放大100倍
    data[2] = id & 0xFF;
    data[3] = (id >> 8) & 0xFF;

    int16_t iq = (int16_t)(g_MotorShared.iq_fbk * 100.0f);  // 放大100倍
    data[4] = iq & 0xFF;
    data[5] = (iq >> 8) & 0xFF;

    data[6] = g_MotorShared.motor_status;
    data[7] = 0;

    // 通过TPDO1发送
    CAN_SendMessage(0x180 + NODE_ID, data, 7);
}

// ========== 主函数 ==========
int main(void)
{
    // CPU1主程序
    CPU1_MasterInit();

    // 主循环
    while (1) {
        // 处理来自CPU2的消息
        uint32_t mu_msg = CheckMUMessage();
        if (mu_msg != 0) {
            ProcessCPU2Message(mu_msg);
        }

        // 系统状态监控
        SystemStatusMonitor();

        // 低功耗模式等待中断
        __WFI();
    }

    return 0;
}

// CPU2主程序 (在CPU2上运行)
void CPU2_Main(void)
{
    CPU2_SlaveInit();

    // 主循环
    while (1) {
        // 处理CAN通信
        CANCommunication_Process();

        // 用户界面处理
        UserInterface_Process();

        // 系统监控
        SystemMonitor();

        // 低功耗模式等待中断
        __WFI();
    }
}

// ========== 故障处理 ==========
/**
 * @brief PWM故障保护
 */
void EPWM_FaultTrip(void)
{
    // 立即停止所有PWM输出
    EPWM1->AQCSFRC = 0x0000;  // 强制低
    EPWM2->AQCSFRC = 0x0000;
    EPWM3->AQCSFRC = 0x0000;

    // 禁用PWM输出
    EPWM1->AQSFRC = 0x0000;
    EPWM2->AQSFRC = 0x0000;
    EPWM3->AQSFRC = 0x0000;

    // 设置故障状态
    g_MotorShared.motor_status |= STATUS_FAULT_SHUTDOWN;
}

/**
 * @brief 系统监控任务
 */
void SystemStatusMonitor(void)
{
    // 监控直流母线电压
    float vdc = GetDCBusVoltage();
    if (vdc > 60.0f || vdc < 30.0f) {
        EPWM_FaultTrip();
        g_MotorShared.motor_status |= STATUS_VOLTAGE_FAULT;
    }

    // 监控温度
    float temperature = GetSystemTemperature();
    if (temperature > 85.0f) {
        EPWM_FaultTrip();
        g_MotorShared.motor_status |= STATUS_OVER_TEMPERATURE;
    }

    // 监控CAN通信
    if (GetCANTimerout() > 1000) {  // 1秒无通信
        g_MotorShared.motor_status |= STATUS_COMM_TIMEOUT;
    }
}