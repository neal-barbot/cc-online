# NS800RT7P65

# 实时微控制器

# Preliminary Datasheet(CN) 0.61 Subject to change without notice

# 1特性

2个或1个32位Arm@Cortex@-M7高性能内核

最高工作频率为 $4 0 0 M H z$ （当前核对应的TCM ECC校验禁止时）， $3 0 0 M H z$ （当前核对应的TCM ECC校验使能)每个核均独占32KB L1-Cache，支持16KB 数据和16KB 指令缓存，均支持 ECC 校验一 IEEE754双精度FPU支持 DSP指令集，单周期MAC、单周期乘法、硬件除法、SIMD 指令等支持内存保护 MPU

增强型数学运算加速器 (EMATH)

# 1个增强型运算加速器 (EMATH)

4个单精度浮点数乘加器 (MATH)支持 FFT/iFFT/DCT/iDCT 硬件加速支持矩阵操作：Add，Sub，Dot，Prod,Mult，Inverse，Transpose，Scale支持 Convolution/Correlation/FIR

2个硬件数字处理单元（MMATH），每个CPU子系统均占一个

支持 sin(x)、cos(x)、In(x)、e^(x)、e^(-x)、1/(x)、1/sqrt(x)、sqrt(x)、biquad(x)支持Arctan/Arctanh （或者其他符合 CORDIC 计算特性的函数)

# 存储

最高支持1024KB片上闪存，支持 ECC 校验每个CPU子系统配有128KBITCM和128KBDTCM，支持 ECC校验  
128KB SRAM1 (支持 ECC 校验)

128KB SRAM2 (支持 ECC校验)  
4KB 的备份 SRAM (BKSRAM，支持奇偶校验)

# 时钟

2个内部 10MHz振荡器 (MIRC1/2)  
1个内部 128KHz振荡器 (LIRC)  
晶体振荡器或外部时钟输入 (HXTL)  
1个PLL，支持最高倍频输出为400MHz  
硬件时钟停止检测电路 (LFD)  
时钟丢失检测电路 (MCD)  
3个双时钟比较器 (DCC)

3.3VI/0单电源设计

内建VREG生成电路，允许单电源设计  
上电复位（POR）电路  
欠压复位（BOR）电路  
低电压检出（LVD）电路

# 系统外设

1个支持 ASRAM和 SDRAM 的外部存储器接口(EMIF)  
1 2个32通道直接存储器存取控制器 (eDMA)最多108个独立可编程多路复用通用输入/输出引脚 (GPIO)  
一 最多14路支持数字输入功能的模拟引脚 (AIO)最多22路支持数字输入/输出功能的模拟引脚(AGPIO)扩展中断及事件控制器 (EXTI)128位唯一标识号 (UID)

# NS800RT7P65

# 通信外设

1路upp接口2路I2C标准通信接□1路 PMBUS标准通信接口1路 CAN2.0B控制器2路 CAN-FD 控制器4路 SPI标准通信接口4路UART标准通信接□  
一 2 路 LINFlexD控制器（兼容 UART，支持小数波特率  
－1个具有 XIP 功能的四线式串行外设接口 (QSPI)

# 模拟系统

：3个12位模数转换器 (ADC)

最高支持4.375M采样率  
最多36个外部输入通道  
每个ADC 具有四个集成后处理块 (PPB)

# 11组窗口比较器 (CMPSS)

每组有2个比较器每组比较器内置两个独立的8位参考 DAC内置数字滤波器2个12位数模转换器 (DAC)+1个温度传感器 (TS)

增强型控制外设

最多36个PWM通道，包含具有高分辨率功能的  
32个通道 (ePWM/HRPWM)集成 Dead Band和 Trip Zone 功能  
7个增强型捕获模块 (eCAP)  
6个支持CW/CCW运行模式的增强型正交编码器脉  
冲模块 (eQEP)  
16个∑-△滤波器输入通道 (每个通道两个并联滤波  
器）(SDFM)标准SDFM数据滤波

# Preliminary Datasheet(CN) 0.61 Subject to change without notice

■ 用于高阈值或低阈值快速比较的滤波器14个高级控制定时器通道 (TIM)1个嵌入式向量生成器 (EPG)

6个可配置逻辑块 (CLB)一 增强现有外设功能支持位置管理器解决方案丰富的定时器外设

2个独立看门狗1（IWDG1），每个CPU子系统均独占1个1个独立看门狗2 (IWDG2)2个NMI看门狗 (NMIWDG)个窗口化看门狗（WWDG），每个CPU子系统均独占1个  
2个基础定时器（BTIM)  
6个系统定时器（STIM），每个CPU子系统均独占3个1个低功耗定时器 (LPTIM)1个自唤醒定时器 (AWK)

信息安全与功能安全模块

－2个16/32位CRC计算单元（CRC)  
1 2个支持总线监控的CRC计算单元 (BGCRC)1个高级数据加密模块 (HASH-AES)■ 支持128/192/256位AES加解密■ 支持 SHA-1（160），SHA-2（256）的 HASH算法  
1 1个真随机数产生器 (TRNG)  
1 1个故障管理单元FMU

# NS800RT7P65

可靠性与功能安全认证

符合AEC-Q100，Grade1检测认证标准（认证进行中)  
硬件功能符合 ISO 26262ASIL-B 与 IEC 61508 SIL2等级要求 (认证进行中)

工作环境温度一 $\mathtt { T a } = - 4 0 { \sim } 1 0 5 ^ { \circ } \mathsf { C }$ $, \mathsf { T j } = - 4 0 \sim 1 2 5 ^ { \circ } { \mathsf C } .$ ） (工规级产品)$T a = - 4 0 { \sim } 1 2 5 ^ { \circ } C$ $( 7 ) = - 4 0 - 1 3 5 ^ { \circ } C$ ） (车规级产品)

封装HLQFP 176/100 (带散热 PAD 的封装)

# 2应用

电器空调室外机  
楼宇自动化一 电梯门自动启闭装置驱动控制  
工业机械和机床一 自动分拣设备一 纺织机

# 交流逆变器和变频驱动器

交流驱动器控制模块一 交流驱动器位置反馈一 交流驱动器功率级模块

# 线性电机运输系统

/ 线性电机功率级单轴及多轴伺服驱动器伺服驱动器位置反馈伺服驱动器功率级模块

# 速度控制BLDC驱动器

交流输入BLDC 电机驱动器直流输入BLDC 电机驱动器

# 工厂自动化

机器人伺服驱动器移动机器人电机控制位置传感器

工业电源工业交流-直流  
UPS三相UPS单相在线式UPS

电信和服务器电源商用直流/直流商用网络和服务器PSU商用通信电源整流器

# 混合动力、电动和动力总成系统

直流/直流转换器  
逆变器和电机控制  
车载充电器（OBC）和无线充电器  
虚拟引擎声浪系统 (VESS)  
电子涡轮/增压器 发动机风扇 ntial  
泵  
电动助力转向 (EPS)

信息娱乐系统和仪表组抬头显示（ 汽车外部放大器

# 车身电子装置与照明

汽车 HVAC 压缩机模块一 直流/交流逆变器1 前灯  
ADAS机械扫描激光雷达  
HEV/EV电池管理系统 (BMS)100V 电池包被动均衡12V和 24V 电池包被动均衡1 400V 电池包被动均衡48V 电池包被动均衡

# 电动汽车充电基础设施

1 交流充电（桩）站直流充电（桩）站  
1 电动汽车充电站电源模块无线电动汽车充电站

# 可再生能源存储

能量存储电源转换系统 (PCS)太阳能一 中央逆变器微型逆变器一 太阳能电源优化器一 太阳能电弧保护一 快速关断串式逆变器

# 3说明

NS800RT7P65D(s)系列是纳芯微NSSineTM实时微控制器系列中的一款高性能产品，其基于成熟、可靠的32位 $\mathsf { A r m } ^ { \circledast } \mathsf { C o r t e x } ^ { \circledast } \mathsf { - M } 7$ 高性能内核开发，支持指令分支预测、DSP指令集、双精度FPU、内存保护MPU，同时搭载EMATH数学运算加速器，集成高性能模拟外设和实时控制单元，可提供最佳的实时信号链性能。该系列产品符合ISO 26262ASIL-B与IEC61508SIL2功能安全标准，集成AES、HASH、TRNG 等信息安全外设。

该系列产品专为电力电子领域的高能效应用设计，其应用范围包括但不限于：高功率密度、高开关频率产品，支持使用 IGBT、GaN 和 SiC的技术，常见的应用类型如下：

： 电机驱动器  
. 电器混合动力、电动和动力总成系统太阳能和电动汽车充电数字电源、储能及逆变车身电子装置与照明  
. 测试与测量

本器件支持主频高达400MHz（工规/ $\mathsf { T a } { = } { - } 4 0 { \sim } 1 0 5 ^ { \circ } { \mathsf C } .$ 或 $3 0 0 M H z$ （车规 $/ 7 \mathsf { a } = - 4 0 { \sim } 1 2 5 ^ { \circ } \mathsf C ,$ ），可支持从片上Flash，TCM 或片上SRAM中运行浮点或定点代码。紧耦合内存TCM（最高128KB的ITCM和128KB的DTCM），可实现关键代码在TCM中的运行零等待，从而最大限度实现CPU的高算力。除此之外，关键代码也可以在SRAM中运行，芯片提供最高256KB的 SRAM。当软件代码在Flash 中运行时，通过32KB的 L1-cache（指令和数据）加速，可以显著提升CPU的执行效率。

EMATH和MMATH（数学运算加速器）进一步增强了系统的数学运算性能，支持硬件执行三角函数、指数、对数、FFT、矩阵运算、FIR 滤波、单精度浮点乘加(MAC)等运算。

本器件包含高达1024KB且支持 ECC校验的嵌入式双区闪存，128KB的SRAM1和128KB的SRAM2均支持 ECC校验。同时每个内核均包含独立的128KBITCM和128KB DTCM，系统如果运行在ITCM或者DTCM上可以实现代码的零等待运行（所有TCM均支持ECC 校验）。

本产品每个内核均带有16KB 的ICACHE和16KB的 DCACHE，从而提高程序的执行效率。

高性能模拟子系统、实时控制外设、CPU、存储紧密耦合，从而提供更好的实时信号链性能。模拟子系统包含3个独立的12位ADC，可同时采集三路模拟信号，也可以同时对同一通道进行高速采样（过采样实现更高精度）；11组窗口模拟比较器(CMPSS），可在功率器件过压/过流时使ePWM快速关断，保护系统安全。最多支持36路ePWM通道，其中32路支持与频率无关的高分辨率模式，可控制多级功率拓扑；内置16通道 Sigma-Delta 滤波器模块 SDFM；支持各种业界通用通信接口(如 SPIUART、I2C/SMBus、I2C/PMBuS、LIN、CAN/CAN-FD、EMIF）连接，还提供了多个引脚复用选项，可实现灵活、高效的信号管脚布局；

支持丰富的片外存储器扩展接口（QSPI-FLASH）；

支持多达176管脚的封装形式，以满足对GPIO 管脚的更多需求。

本产品配合成熟的 Keil，IAR 和 NovoStudio等调试开发软件，可以支持 $\complement / \complement + +$ 语言及汇编语言的在线快速开发与调试。

# 4订购信息

# 封装信息

<table><tr><td>器件型号</td><td>封装</td><td>封装尺寸</td><td>等级</td></tr><tr><td>NS800RT7P65D-DHQFOY2 NS800RT7P65S-DHQFOY2</td><td>HLQFP176</td><td>26mm×26mm</td><td rowspan="3">工业级封装</td></tr><tr><td>NS800RT7P65D-DHQFBY2 NS800RT7P65S-DHQFBY2</td><td>HLQFP100</td><td>16mm x 16mm</td></tr><tr><td>NS800RT7P65D-Q1HQFOY NS800RT7P65S-Q1HQFOY</td><td>HLQFP176</td><td>26mm x26mm</td></tr><tr><td>NS800RT7P65D-Q1HQFBY NS800RT7P65S-Q1HQFBY</td><td>HLQFP100</td><td>16mm x 16mm</td><td>车规级封装 ent</td></tr></table>

# 器件信息

<table><tr><td>器件型号</td><td>闪存大小</td></tr><tr><td>NS800RT7P65D NS800RT7P65S</td><td>1024KB</td></tr></table>

# 5功能框图

![](images/5e55e8157fe5baccb8eb8018fe88a6d1877ad6514b59b1ebc0c2a714542bec00.jpg)

# 目录

特性...  
2 应用.. 4  
3 说明... ....6  
4 订购信息.. ..8  
5 功能框图. ..... .9  
目录.. .10  
5 器件标识.. .14  
6.1说明. 14  
6.2格式... 14  
6.3字段... .15  
7 器件比较.. ..... ...16  
8 引脚配置和功能 .......... .20  
8.1器件引脚图... .. .20  
8.1.1 176 引脚 HLQFP 封装(NS800RT7P65DS.).. .20  
8.1.2100 引脚 HLQFP 封装 (NS800RT7P65D) 21  
8.2信号说明... .... .22  
8.2.1 电源和地.. .65  
8.2.2 测试、JTAG和复位 .66  
8.3带有内的引脚 .67  
8.4引脚复用.. .67  
8.4.1 GPIO 多路复用引.… ..68  
8.4.2 输入 X-BAR.... .73  
8.4.3 输出 X-BAR 和 ePWM X-BAR. .75  
8.5未使用引脚的连接. ...77  
8.6典型应用电路图.. ...78  
9 规格．.. .79  
9.1绝对最大额定值.. .79  
9.2 ESD 等级... .80  
9.2.1 ESD 等级-工规... ..80  
9.2.2 ESD 等级-车规.. ..80  
9.3 建议运行条件... ..81  
9.4功耗摘要... ..82  
9.4.1系统电流消耗... 82  
9.4.2系统电流消耗-禁用VREG-外部电源.. 85  
9.4.3 工作模式测试说明. .89  
9.4.4 减少电流消耗.. .90  
9.5电气特性.. .91  
9.6热阻特性.. .92  
9.6.1 HLQFP-176 PIN 封装的热阻特性.. ..92  
9.6.2 HLQFP-100 PIN 封装的热阻特性.. ..33  
9.6.3 散热设计注意事项.. .. ...94  
9.7系统. .95  
9.7.1 电源管理模块 (PMU) 95  
9.7.2 复位时序... ..... .107  
9.7.3 时钟规．.... ........... .112  
9.7.4 闪存参数... .129  
9.7.5 RAM 参数.. 130  
9.7.6 JTAG... 130  
9.7.7 GPIO 电气数据和时序... .132  
136  
9.7.9 低功耗模式.. 138  
.143  
9.8 模拟外设... .152  
9.8.1 模数转换器 (ADC) 159  
9.8.2 温度传感器(TS) 173  
9.8.3 比较器子系统 (CMPSS) 174  
9.8.4 模数转换器 DAC. .183  
1.9 控制外．. ....186  
9.9.1增强型脉宽调制器 (ePWM) ..186  
9.9.2 高分辨率脉宽调制器 (HRPWM) .... ..190  
9.9.3增强型捕获 (eCAP) ...192  
9.9.4增强型正交编码器脉冲 (eQEP) .195  
9.9.5 £-△ 滤波器模块 (SDFM) ...197  
9.9.6 嵌入式向量生成器 (EPG) ...202  
9.9.7 高级控制定时器 (TIM) ..2303  
9.10 通信外... ....206  
9.10.1 灵活控制器局域网 (FlexCAN) .206  
9.10.2集成电路总线（I2C1、I2C2.. .208  
9.10.3集成电路总线（PMBUS.. ..212  
9.10.4通用异步收发器 (UART) ..216  
9.10.5 串行外设接口 (SPI) ....... .. 219  
9.10.6 本地互连网络 (LIN) ..227  
9.11 扩展外设. .23(  
9.11.1 四线式串行外设接口(QSPI.. 230  
详细说明... 233  
10.1概述 .233  
10.2内存 .235  
10.3总线结构... .235  
10.4 CPU 内核 （ARM M7) ...... ..... ..235  
10.4.1 特性.... .235  
10.4.2接口. .236  
10.4.3功能说明.. .... .236  
10.5增强型运算加速器 (EMATH) ....237  
....238  
10.7 循环冗余校验（CRC.… ...239  
10.8循环冗余校验计算单元(BGCRC). .240  
10.9 增强型直接存储器访问模块 (eDMA) .241  
$\setminus$   
10.10 直接存储器访问多路复用器模块 (DMAMUX) .243  
10.10.1 功能特点... ..243  
10.11 器件引导模式... .. 244  
10.11.1引导模式的通信方式的配置 244  
10.11.2 引导模式的通信端口的配置. ..245  
10.12可配置逻辑块 (CLB) ..246  
10.13 看门狗(Watchdog) ....247  
10.13.1 系统窗口看门狗 (WWDG) 247  
10.13.2 独立看门狗 (IWDG1) 248  
10.13.3 独立看门狗 (IWDG2) 249  
10.13.4 NMIWDG .. 250  
10.14 双路时钟比较器 (DCC) ........ ..25:  
10.14.1 主要特性... ..........·· 251  
0.15 故障管理模块 (FMU) ..25  
10.15.1 特性.... 253  
10.16 真随机数生成器 (TRNG) 254  
10.17 高级加密标准模块 (HASH-AES) ed& Contidenta 255  
10.17.1 AES 功能.. 255  
10.17.2 HASH功能.. .255  
封装信息.. .. ........ ...256  
11.1 HLQFP176 封装信息.. 256  
11.2 HLQFP100 封装信息. 258  
11.3 订购信息一览表.. . .260  
2 修订记录.. ..61

# 6器件标识

# 6.1说明

芯片器件型号包含可识别具体器件的字段。您可以使用这些字段的值来区分收到的具体器件。

# 6.2格式

格式说明如表6-1所示器件编号示例为：NS 800 RT7P65D-D QFO Y2 (工规级产品)

产品系列：High performance MCU产品类别：Real-Time control产品等级：7 High Class产品型名：P65暂无附加信息：C/E/S/D温度范围:Ta=-40\~105℃(Tj=-40\~125℃)封装类型：176pin HLQFP包装类型：托盘器件编号示例为：NS 800 RT7P65D-Q1HQFOY (车规级产品)

![](images/261a2623cdfdcb6289efcc5da43c54f62957eb5bd6fde42af312e1f2dc0e76f1.jpg)

![](images/696d36f3c7522827f36d25414c9231814340a2ffb84c964a342f628669767a86.jpg)

产品系列：High performance MCU产品类别：Real-Time control产品等级：7 High Class产品型名：P65暂无附加信息：C/E/S/D温度范围： $\scriptstyle { \mathsf { T a } } = - 4 0 - 1 2 5 ^ { \circ } \mathrm { C } ( { \mathsf { T j } } = - 4 0 { \mathsf { - } } 1 3 5 ^ { \circ } \mathrm { C } )$ 封装类型：176pin HLQFP包装类型：托盘

# 6.3字段

下表列出器件编号中每个字段的可能值（并非所有组合都有效）。

表 6-1器件编号字段说明  

<table><tr><td>字段</td><td>说明</td><td></td></tr><tr><td>NS800</td><td>产品系列</td><td>高性能MCU</td></tr><tr><td>RT</td><td>类型</td><td>实时控制器</td></tr><tr><td>7</td><td>Series/Family</td><td>1: Value Class 3:Fundamental Class 5: Main Stream Class 7: High Class 9: Super Class oentia</td></tr><tr><td>P65</td><td>产品型名</td><td>P65</td></tr><tr><td></td><td>版本编号</td><td>暂无</td></tr><tr><td>S</td><td>附加信息</td><td>D:双核版本 S:单核版本</td></tr><tr><td>Q1</td><td>Ta 温度范围 (C)</td><td>D_2=-40~105C (工业级封装) Q1=-40~125°℃ (车规级封装)</td></tr><tr><td>QFO</td><td>封装类型</td><td>HQFO=176 pin -LQFP (带散热底板) HQFB=100 pin-LQFP (带散热底板)</td></tr><tr><td>Y</td><td>包装</td><td>Y:托盘</td></tr></table>

# 7器件比较

表7-1列出了 NS800RT7P65D(S)器件的特性_176pin 产品  

<table><tr><td colspan="2">功能</td><td colspan="4">产品型号</td></tr><tr><td colspan="2"></td><td>NS800RT7P65D -DHQF0Y2</td><td>NS800RT7P65S -DHQFOY2</td><td>NS800RT7P65D -Q1HQF0Y</td><td>NS800RT7P65S -Q1HQF0Y</td></tr><tr><td colspan="2">引脚数</td><td colspan="2">176</td><td colspan="2"></td></tr><tr><td colspan="2">GPIO数</td><td colspan="2">108</td><td colspan="2"></td></tr><tr><td colspan="2">AIO 数 (具有数字输入的模拟引脚)</td><td colspan="2">14</td><td colspan="2"></td></tr><tr><td colspan="2">AGPIO 数 (具有数字输入输出的模拟引脚)</td><td colspan="2">22</td><td colspan="2"></td></tr><tr><td colspan="4">封装类型 HLQFP</td><td colspan="2"></td></tr><tr><td colspan="2">温度范围 核心数</td><td colspan="2">Ta=-40°C~105°C (Tj=-40C~125C)</td><td colspan="2">Ta=-40°℃~125°C(Tj=-40°C~135℃C) 1</td></tr><tr><td rowspan="3">CPU</td><td>最高主频</td><td colspan="2">2 1 400MHz注2</td><td colspan="2">2 1 300MHz 注1</td></tr><tr><td colspan="2">浮点单元</td><td colspan="3">双精度浮点</td></tr><tr><td>ARM MPU 16单元*2</td><td></td><td>16单元</td><td>16单元*2</td><td>16单元</td></tr><tr><td rowspan="2">核间通信</td><td>MU SEMA</td><td>1 1</td><td></td><td>1 1</td><td></td></tr><tr><td>EMATH（单元）</td><td></td><td></td><td>1</td><td></td></tr><tr><td>算法外设</td><td colspan="6">MMATH（单元） 2 1 2 支持</td></tr><tr><td rowspan="2">功能安全 SMPU FMU FLASH容量</td><td colspan="5">1</td></tr><tr><td colspan="2"></td><td colspan="3">1024KB</td></tr><tr><td rowspan="8">存储器 可配置逻辑块 (CLB)</td><td colspan="5">是否支持双区 是</td></tr><tr><td colspan="5">Data Flash容量 13KB</td></tr><tr><td colspan="5">1KB(双区备份)</td></tr><tr><td>ITCM容量 128KB*2</td><td colspan="2">128KB 128KB</td><td>128KB*2 128KB*2</td><td>128KB 128KB</td></tr><tr><td colspan="5">DTCM容量 128KB*2 SRAM1容量</td></tr><tr><td colspan="5">128KB 128KB</td></tr><tr><td colspan="5">SRAM2容量 BKSRAM容量 4KB</td></tr><tr><td colspan="5">6</td></tr><tr><td colspan="5">外部端口中断 所有GPIO端口</td></tr><tr><td colspan="2"></td><td colspan="2"></td><td colspan="2"></td></tr><tr><td colspan="2">EXTI 1*2 (每个核一组) 1</td><td colspan="2">1</td><td colspan="2">1*2 (每个核一组)</td></tr><tr><td colspan="2">eDMA</td><td colspan="2">32ch*2</td><td colspan="2"></td></tr><tr><td colspan="2">CRC 信息安全模块 BGCRC</td><td colspan="2"></td><td colspan="2">2</td></tr></table>

<table><tr><td colspan="2" rowspan="2">功能</td><td colspan="4">产品型号</td></tr><tr><td>NS800RT7P65D</td><td>NS800RT7P65S</td><td>NS800RT7P65D</td><td>NS800RT7P65S</td></tr><tr><td rowspan="2">TRNG</td><td>-DHQF0Y2</td><td>-DHQFOY2</td><td>-Q1HQF0Y</td><td>-Q1HQFOY</td><td></td></tr><tr><td></td><td colspan="3">1</td><td></td><td></td></tr><tr><td rowspan="11">通信外设 扩展外设</td><td>HASH-AES</td><td colspan="5">1</td></tr><tr><td>CAN</td><td colspan="5">1</td></tr><tr><td>CANFD</td><td colspan="5">2</td></tr><tr><td>SPI</td><td colspan="5">4</td></tr><tr><td>UART</td><td colspan="5">4</td></tr><tr><td>LIN</td><td colspan="5">2</td></tr><tr><td>12C</td><td colspan="5">2</td></tr><tr><td>PMBUS</td><td colspan="5">1</td></tr><tr><td>EMIF</td><td colspan="5">1</td></tr><tr><td>QSPI</td><td colspan="5">1</td></tr><tr><td>EPG</td><td colspan="5">00 1</td></tr><tr><td>ePWM (ch)</td><td colspan="5">36</td></tr><tr><td>HRPWM (ch) 控制外设</td><td colspan="5">32</td></tr><tr><td>eCAP (unit)</td><td colspan="5">2</td></tr><tr><td>eQEP (unit)</td><td colspan="5">6</td></tr><tr><td>SDFM (ch)</td><td colspan="5">16</td></tr><tr><td>TIM (ch)</td><td colspan="5">14 2 一</td></tr><tr><td colspan="5">BTIM</td></tr><tr><td>LPTIM</td><td colspan="2"></td><td colspan="3">1</td></tr><tr><td>STIM</td><td>3*2（每个核3个</td><td>3</td><td colspan="2">3*2(每个核3个)</td><td>3</td></tr><tr><td>WG1</td><td>2（每个核1个）</td><td></td><td colspan="2">1</td><td></td></tr><tr><td></td><td></td><td>1</td><td colspan="3">2(每个核1个) 1</td></tr><tr><td>IWDG2</td><td colspan="5">1</td></tr><tr><td>NMIWDG</td><td>2（每个核1个）</td><td>1</td><td></td><td>2(每个核1个）</td><td>1</td></tr><tr><td>WWDG</td><td>2(每个核1个）</td><td>1</td><td></td><td>2(每个核1个)</td><td>1</td></tr><tr><td rowspan="6">模拟功能</td><td>ADC (unit)</td><td colspan="5">? 3</td></tr><tr><td>ADC转换率 (MSPS)</td><td colspan="5">4.375</td></tr><tr><td>ADC转换时间（ns） ADC （ch）</td><td colspan="5">186 36 (此外还包含一个内部 TS输入通道，没有输入IO口)</td></tr><tr><td>CMPSS</td><td colspan="5">11</td></tr><tr><td>DAC TS</td><td colspan="5">2</td></tr><tr><td></td><td colspan="5">1</td></tr></table>

注1：当使用内置 LDO 供电时，该产品最高工作频率是 $3 0 0 M H z$ ，且需控制结温 ${ < } 1 3 5 ^ { \circ } \mathsf C _ { \circ }$

注2：当使用内置LDO供电时，该产品最高工作频率是 $3 0 0 M H z$ ，当使用外部供电时，该产品最高工作频率是 $4 0 0 M H z$ ，且需控制结温 ${ < } 1 2 5 ^ { \circ } \mathsf { C } _ { \circ }$

表7-2列出了 NS800RT7P65D(S)器件的特性_100pin 产品

<table><tr><td rowspan="2">功能</td><td colspan="4">产品型号</td></tr><tr><td>NS800RT7P65D -DHQFBY2</td><td>NS800RT7P65S -DHQFBY2</td><td>NS800RT7P65D -Q1HQFBY</td><td>NS800RT7P65D</td></tr><tr><td colspan="2">引脚数</td><td></td><td>100</td><td>-Q1HQFBY</td></tr><tr><td colspan="2">GPIO数</td><td colspan="3">50</td></tr><tr><td colspan="2">AIO 数 (具有数字输入的模拟引脚)</td><td colspan="3">13</td></tr><tr><td colspan="2">AGPIO数（具有数字输入输出的模拟引 脚）</td><td colspan="3">11</td></tr><tr><td colspan="2">封装类型 温度范围</td><td>HLQFP Ta=-40°C~105°C (Tj=-40°℃~125C)</td><td>Ta=-40°C~125C(Tj=-40°C~135°C)</td><td></td></tr><tr><td rowspan="4">CPU</td><td>核心数</td><td>2 1</td><td>2</td><td>1</td></tr><tr><td>最高主频</td><td>400MHz注2</td><td></td><td></td></tr><tr><td>浮点单元</td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td></tr><tr><td rowspan="2">核间通信</td><td>ARM MPU MU</td><td>16单元*2 16单元 1</td><td></td><td>16单元</td></tr><tr><td>SEMA</td><td>1</td><td>1 1</td><td>-</td></tr><tr><td>算法外设</td><td>EMATH (单元) MMATH（单元）</td><td></td><td>2</td><td>1</td></tr><tr><td>功能安全 SMPU FMU</td><td>2 FLASH容量</td><td colspan="3">支持 1 1024KB</td></tr><tr><td rowspan="9">存储器 可配置逻辑块 (CLB)</td><td>是否支持双区</td><td colspan="3">是</td></tr><tr><td>Data Flash容量 用户选项字节容量</td><td>13KB</td><td></td><td></td></tr><tr><td>ITCM容量</td><td>128KB</td><td>1KB(双区备份) 128KB*2</td><td>128KB</td></tr><tr><td>DTCM容量</td><td>128KB*2 128KB</td><td>128KB*2</td><td>128KB</td></tr><tr><td>SRAM1容量</td><td></td><td>128KB</td><td></td></tr><tr><td>SRAM2容量</td><td></td><td>128KB</td><td></td></tr><tr><td>BKSRAM容量</td><td colspan="3">4KB</td></tr><tr><td></td><td colspan="3">6</td></tr><tr><td colspan="2">外部端口中断</td><td colspan="2">所有GPIO端口</td><td></td></tr><tr><td colspan="2">EXTI</td><td colspan="2">2 (每个核一组) 1 2 (每个核一组)</td><td>1</td></tr><tr><td rowspan="4">eDMA CRC 信息安全模 BGCRC 块</td><td></td><td colspan="2">32ch*2</td><td></td></tr><tr><td></td><td colspan="2">2</td><td></td></tr><tr><td></td><td colspan="2">2</td><td></td></tr><tr><td></td><td colspan="2">1</td><td></td></tr><tr><td>TRNG HASH-AES</td><td colspan="5">1</td></tr></table>

<table><tr><td colspan="2" rowspan="2">功能</td><td colspan="4">产品型号</td></tr><tr><td>NS800RT7P65D -DHQFBY2</td><td>NS800RT7P65S -DHQFBY2</td><td>NS800RT7P65D -Q1HQFBY</td><td>NS800RT7P65D -Q1HQFBY</td></tr><tr><td rowspan="11">通信外设 扩展外设 控制外设</td><td>CAN</td><td colspan="5">1</td></tr><tr><td>CANFD</td><td colspan="5">2</td></tr><tr><td>SPI</td><td colspan="5">4</td></tr><tr><td>UART</td><td colspan="5">4</td></tr><tr><td>LIN</td><td colspan="5">2</td></tr><tr><td>12C</td><td colspan="5">2</td></tr><tr><td>PMBUS</td><td colspan="5">1</td></tr><tr><td>uPP</td><td colspan="5">1</td></tr><tr><td>EMIF</td><td colspan="5">1</td></tr><tr><td>QSPI</td><td colspan="5">1</td></tr><tr><td>EPG</td><td colspan="5">1</td></tr><tr><td colspan="5">ePWM (ch)</td></tr><tr><td>HRPWM (ch)</td><td colspan="5">32</td></tr><tr><td>eCAP (unit)</td><td colspan="5"></td></tr><tr><td>eQEP (unit)</td><td colspan="5">6</td></tr><tr><td>SDFM (ch)</td><td colspan="5">16 14</td></tr><tr><td colspan="5">TIM (ch) BTIM</td></tr><tr><td>LPTIM</td><td colspan="5">2</td></tr><tr><td></td><td colspan="5">1</td></tr><tr><td>STIM</td><td colspan="2">3*2(每个核3个） 3</td><td colspan="3">3*2(每个核3个)</td></tr><tr><td>定时器 AWK</td><td>2（每个核1个）</td><td>1</td><td>1 2(每个核1个)</td><td></td><td>3 1</td></tr><tr><td>IWDG1</td><td colspan="5"></td></tr><tr><td>IWDG2</td><td colspan="5">1</td></tr><tr><td>NMIWDG</td><td>2(每个核1个)</td><td>1</td><td>2(每个核1个)</td><td></td><td>1</td></tr><tr><td>WWDG</td><td>2（每个核1个）</td><td colspan="2">1</td><td>2(每个核1个)</td><td>1</td></tr><tr><td rowspan="7">模拟功能</td><td>ADC (unit) L</td><td colspan="5">3</td></tr><tr><td>ADC转换率（MSPS)</td><td colspan="5">4.375</td></tr><tr><td>ADC转换时间（ns）</td><td colspan="5">186 24 (此外还包含一个内部 TS输入通道，没有输入IO 口)</td></tr><tr><td>ADC （ch)</td><td colspan="5"></td></tr><tr><td>CMPSS</td><td colspan="5">11</td></tr><tr><td>DAC</td><td colspan="5">2</td></tr><tr><td rowspan="2">TS</td><td colspan="5">1</td></tr><tr><td colspan="5"></td></tr></table>

注1：当使用内置LDO供电时，该产品最高工作频率是 $3 0 0 M H z$ ，且需控制结温 ${ < } 1 3 5 ^ { \circ } \mathsf { C } _ { \circ }$

注2：当使用内置LDO供电时，该产品最高工作频率是 $3 0 0 M H z$ ，当使用外部供电时，该产品最高工作频率是 $4 0 0 M H z$ ，且需控制结温 ${ < } 1 2 5 ^ { \circ } \mathsf { C } _ { \circ }$

# 8引脚配置和功能

# 8.1器件引脚图

# 8.1.1176 引脚 HLQFP 封装(NS800RT7P65)

![](images/3dba548445889da0b1d1369b240e494aa3bec91985663ac31856be9f96033c03.jpg)  
图 8-1176 引脚 HLQFP封装 (NS800RT7P65D(S))

![](images/9dd574b8e5073a8b57aa481e6c0c5d1cd5eb2a5c3a6f159472f328d51253ac95.jpg)  
8.1.2100 引脚 HLQFP 封装 (NS800RT7P65D)  
图 8-2100 引脚 LQFP封装 (NS800RT7P65D(S))

# 8.2信号说明

<table><tr><td colspan="6">8.2信号说明</td></tr><tr><td>名称 ADC、DAC和比较器信号</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td colspan="6"></td></tr><tr><td>VREFHIA</td><td></td><td>37</td><td>19</td><td></td><td>ADC-A高基准电压。在此引脚上放置至少一个1uF 电容器。 此电容器应放置在VREFHIA 和VREFLOA引脚之间且尽可能 靠近器件</td></tr><tr><td>VREFHIB</td><td></td><td>53</td><td>34</td><td></td><td>ADC-B 高基准电压。在此引脚上放置至少一个1uF 电容 器，此电容器应放置在VREFHIB和VREFLOB引脚之间且尽 可能靠近器件</td></tr><tr><td>VREFHIC</td><td></td><td>35</td><td>19</td><td></td><td>ADC-C 高基准电压。在此引脚上放置至少一个1uF电容 器，此电容器应放置在VREFHIC和VREFLOC引脚之间且尽 可能靠近器件</td></tr><tr><td>VREFLOA</td><td></td><td>33</td><td>16</td><td></td><td>ADC-A低基准电压</td></tr><tr><td>VREFLOB</td><td></td><td>50</td><td>32</td><td></td><td>ADC-B低基准电压</td></tr><tr><td>VREFLOC</td><td></td><td>32</td><td>16</td><td></td><td>ADC-C低基准电压</td></tr><tr><td>A14/B14/C14/D14</td><td></td><td>44</td><td>26</td><td></td><td>到所有ADC的输入14。此引脚可用作通用ADCIN引脚（无 论是单端输入还是差分输入)</td></tr><tr><td>CMP4_HP0 CMP4_LP0</td><td></td><td></td><td></td><td></td><td>比较器4高电平比较器正输入0 比较器4低电平比较器正输入0</td></tr><tr><td></td><td rowspan="4"></td><td rowspan="4">WotFnalze01</td><td rowspan="4"></td><td rowspan="4"></td><td>到所有ADC的输入15。此引脚可用作通用ADCIN引脚（无</td></tr><tr><td>A15/B15/C15/D15</td><td>论是单端输入还是差分输入)</td></tr><tr><td>45</td><td>比较器4高电平比较器正输入3</td></tr><tr><td>CMP4_HNO</td><td>比较器4高电平比较器负输入0</td></tr><tr><td>CMP4_LN0</td><td></td><td rowspan="11"></td><td rowspan="4"></td><td rowspan="4"></td><td>比较器4低电平比较器负输入0</td></tr><tr><td>A0</td><td>ADC-A输入0</td><td></td></tr><tr><td>DAC1_OUT</td><td>0</td><td>缓冲DAC1输出</td></tr><tr><td>CMP1_HP1</td><td></td><td>比较器1高电平比较器正输入1</td></tr><tr><td>CMP1_LP1</td><td>43</td><td>25</td><td></td><td>比较器1低电平比较器正输入1</td></tr><tr><td>CMP9_HNO</td><td></td><td></td><td></td><td>比较器9高电平比较器负输入0</td></tr><tr><td></td><td></td><td></td><td></td><td>比较器9低电平比较器负输入0</td></tr><tr><td>CMP9_LN0</td><td></td><td></td><td></td><td></td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>A1</td><td rowspan="5"></td><td rowspan="5"></td><td rowspan="5">24</td><td></td><td>ADC-A输入1</td></tr><tr><td>CMP1_HP2</td><td></td><td>比较器1高电平比较器正输入2</td></tr><tr><td>CMP1_HN1</td><td></td><td>比较器1高电平比较器负输入1</td></tr><tr><td>CMP1_LP2</td><td></td><td>比较器1低电平比较器正输入2</td></tr><tr><td>CMP1_LN1</td><td></td><td>比较器1低电平比较器负输入1</td></tr><tr><td>A2</td><td rowspan="6"></td><td rowspan="6">41</td><td rowspan="6">23</td><td></td><td>ADC-A输入2</td></tr><tr><td>CMP1_HP0</td><td></td><td>比较器1高电平比较器正输入0</td></tr><tr><td>CMP2_HN1</td><td></td><td>比较器2高电平比较器负输入1</td></tr><tr><td>CMP1_LP0</td><td></td><td></td></tr><tr><td>CMP2_LN1</td><td></td><td></td></tr><tr><td>A3</td><td></td><td>ADC-A输入3</td></tr><tr><td>CMP1_HP3</td><td rowspan="4"></td><td rowspan="4">40</td><td rowspan="4">22</td><td></td><td>比较器1高电平比较器正输入3</td></tr><tr><td>CMP1_HNO</td><td></td><td>比较器1高电平比较器负输入0</td></tr><tr><td>CMP1_LNO</td><td></td><td>比较器1低电平比较器负输入0</td></tr><tr><td></td><td></td><td></td></tr><tr><td>A4 CMP2_HP0</td><td rowspan="9"></td><td rowspan="9">39</td><td rowspan="9">21</td><td></td><td>ADC-A输入4</td></tr><tr><td>CMP2_LP0</td><td>N0DX1X2e</td><td>比较器2高电平比较器正输入0 比较器2低电平比较器正输入0</td></tr><tr><td>A5</td><td>ADC-A输入5</td><td></td></tr><tr><td>CMP2_HP3</td><td></td><td>比较器2高电平比较器正输入3</td></tr><tr><td>CMP9_LP2</td><td></td><td>比较器9低电平比较器正输入2</td></tr><tr><td></td><td></td><td>比较器2高电平比较器负输入0</td></tr><tr><td>CMP2_HN0</td><td></td><td>比较器2低电平比较器负输入0</td></tr><tr><td>CMP2_LN0</td><td></td><td></td></tr><tr><td>A6</td><td>38</td><td>ADC-A输入6 比较器7高电平比较器正输入0</td></tr><tr><td>CMP7_HP0</td><td rowspan="3"></td><td rowspan="3"></td><td></td><td>比较器7低电平比较器正输入0</td></tr><tr><td>CMP7_LP0</td><td></td><td>ADC-A输入7</td></tr><tr><td>A7</td><td></td><td></td></tr><tr><td>CMP9_HP2</td><td rowspan="4"></td><td rowspan="4">58</td><td rowspan="4"></td><td></td><td>比较器9高电平比较器正输入3</td></tr><tr><td>CMP7_HNO</td><td></td><td>比较器7高电平比较器负输入2</td></tr><tr><td>CMP4_LP3</td><td></td><td>比较器4低电平比较器正输入0</td></tr><tr><td>CMP7_LN0</td><td></td><td>比较器7低电平比较器负输入0</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>A8</td><td></td><td></td><td></td><td>一</td><td>ADC-A输入8</td></tr><tr><td>CMP8_HP0</td><td></td><td>59</td><td></td><td>一</td><td>比较器8高电平比较器正输入0</td></tr><tr><td>CMP8_LP0</td><td></td><td></td><td></td><td>1</td><td>比较器8低电平比较器正输入0</td></tr><tr><td>A9</td><td></td><td>60</td><td></td><td></td><td>ADC-A输入9</td></tr><tr><td>CMP8_HNO</td><td></td><td></td><td>22</td><td></td><td>比较器8高电平比较器负输入0</td></tr><tr><td>CMP5_LP3</td><td></td><td></td><td></td><td></td><td>比较器5低电平比较器正输入3</td></tr><tr><td>CMP8_LN0</td><td></td><td></td><td></td><td>一</td><td>比较器8低电平比较器负输入0</td></tr><tr><td>A10</td><td></td><td>62</td><td></td><td></td><td>ADC-A输入10</td></tr><tr><td>CMP8_HP1</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>CMP8_HN1</td><td></td><td></td><td>20</td><td></td><td></td></tr><tr><td>CMP8_LP1</td><td></td><td></td><td></td><td></td><td>比较器8低电平比较器正输入1</td></tr><tr><td>CMP8_LN1</td><td></td><td></td><td></td><td>1</td><td>比较器8低电平比较器负输入1</td></tr><tr><td>A11</td><td></td><td>63</td><td>21</td><td></td><td>ADC-A输入11</td></tr><tr><td>CMP8_HP2</td><td></td><td>NotFinXze</td><td></td><td></td><td>比较器8高电平比较器正输入2</td></tr><tr><td>CMP8_LP2</td><td></td><td></td><td></td><td></td><td>比较器8低电平比较器正输入2</td></tr><tr><td>B0</td><td></td><td></td><td></td><td></td><td>ADC-B输入0</td></tr><tr><td>VDAC</td><td></td><td></td><td></td><td></td><td>片上DAC的可选外部基准电压。如果将此引脚用作片上</td></tr><tr><td>CMP3_HP1</td><td></td><td>46</td><td>28</td><td></td><td>DAC 的基准，请在此引脚上放置至少一个1uF 电容器。 比较器3高电平比较器正输入1</td></tr><tr><td>CMP3_LP1</td><td></td><td></td><td></td><td></td><td>比较器3低电平比较器正输入1</td></tr><tr><td>CMP11_HN0</td><td></td><td></td><td></td><td></td><td>比较器11高电平比较器负输入0</td></tr><tr><td>CMP11_LN0</td><td></td><td></td><td></td><td></td><td>比较器11低电平比较器负输入0</td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>B1</td><td></td><td></td><td></td><td></td><td>ADC-B输入1</td></tr><tr><td>DAC3_OUT</td><td></td><td></td><td>29</td><td>0</td><td>缓冲DAC3输出</td></tr><tr><td>CMP3_HP2</td><td></td><td></td><td></td><td></td><td>比较器3高电平比较器正输入2</td></tr><tr><td>CMP3_LP2</td><td></td><td></td><td></td><td>1</td><td>比较器3低电平比较器正输入2</td></tr><tr><td>B2</td><td></td><td></td><td></td><td></td><td>ADC-B输入2</td></tr><tr><td>CMP3_HP0</td><td></td><td>48</td><td>30</td><td></td><td>比较器3高电平比较器正输入0</td></tr><tr><td>CMP3_LP0</td><td></td><td></td><td></td><td></td><td>比较器3低电平比较器正输入0</td></tr><tr><td>B3</td><td></td><td></td><td></td><td></td><td>ADC-B输入3</td></tr><tr><td>CMP3_HNO</td><td></td><td>49</td><td>31</td><td></td><td>比较器3高电平比较器负输入0</td></tr><tr><td>CMP1_LP3</td><td></td><td></td><td></td><td></td><td>比较器1低电平比较器正输入3</td></tr><tr><td>CMP3_LN0</td><td></td><td></td><td></td><td>一</td><td>比较器3低电平比较器负输入0</td></tr><tr><td>B4</td><td></td><td></td><td></td><td></td><td>ADC-B输入4</td></tr><tr><td>CMP5_HP1</td><td></td><td>64</td><td></td><td></td><td>比较器5高电平比较器正输入1</td></tr><tr><td>CMP5_HN1</td><td></td><td></td><td></td><td></td><td>比较器5高电平比较器负输入1</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>CMP5_LP1</td><td rowspan="2"></td><td rowspan="2"></td><td></td><td>比较器5低电平比较器正输入1</td><td></td></tr><tr><td>CMP5_LN1</td><td></td><td></td><td>比较器5低电平比较器负输入1</td></tr><tr><td>B5</td><td rowspan="2"></td><td rowspan="2">65</td><td rowspan="2"></td><td></td><td>ADC-B输入5</td></tr><tr><td>CMP5_HP2</td><td></td><td>比较器5高电平比较器正输入2</td></tr><tr><td>CMP5_LP2</td><td rowspan="6"></td><td rowspan="6">55</td><td rowspan="6"></td><td></td><td>比较器5低电平比较器正输入2</td></tr><tr><td>B6</td><td></td><td>ADC-B输入6</td></tr><tr><td>CMP7_HP1</td><td></td><td>比较器7高电平比较器正输入1</td></tr><tr><td>CMP7_HN1</td><td></td><td>比较器7高电平比较器负输入1</td></tr><tr><td>CMP7_LP1</td><td></td><td></td></tr><tr><td>CMP7_LN1</td><td></td><td></td></tr><tr><td>B7</td><td rowspan="6"></td><td rowspan="6">56</td><td rowspan="6">37</td><td></td><td>ADC-B输入7</td></tr><tr><td>CMP3_LN1</td><td></td><td>比较器3低电平比较器负输入1</td></tr><tr><td>CMP3_HN1</td><td></td><td>比较器3高电平比较器负输入1</td></tr><tr><td>CMP7_HP2</td><td></td><td>比较器7高电平比较器正输入2</td></tr><tr><td>CMP7_LP2</td><td></td><td>比较器7低电平比较器正输入2</td></tr><tr><td>B8</td><td></td><td>ADC-B输入8</td></tr><tr><td>CMP2_HP1</td><td rowspan="6">66</td><td rowspan="6">N0DXna28</td><td></td><td></td><td>比较器2高电平比较器正输入1</td></tr><tr><td></td><td></td><td>比较器2低电平比较器正输入1</td></tr><tr><td>CMP2_LP1</td><td></td><td>比较器10高电平比较器负输入0</td></tr><tr><td>CMP10_HN0 CMP10_LN0</td><td></td><td></td></tr><tr><td></td><td></td><td>比较器10低电平比较器负输入0</td></tr><tr><td>B9</td><td></td><td></td><td>ADC-B输入9</td></tr><tr><td>CMP2_HP2</td><td rowspan="4"></td><td rowspan="4"></td><td></td><td>比较器2高电平比较器正输入2</td></tr><tr><td>CMP2_LP2</td><td></td><td>比较器2低电平比较器正输入2</td></tr><tr><td>CMP9_HN1</td><td></td><td>比较器9高电平比较器负输入1</td></tr><tr><td></td><td></td><td>比较器9低电平比较器负输入1</td></tr><tr><td>CMP9_LN1 B10</td><td rowspan="6"></td><td rowspan="6">61</td><td></td><td>ADC-B输入10</td><td></td></tr><tr><td>CMP4_HP1</td><td></td><td>比较器4高电平比较器正输入1</td><td></td></tr><tr><td>CMP4_HN1</td><td></td><td>比较器4高电平比较器负输入1</td><td></td></tr><tr><td>CMP4_LP1</td><td></td><td>比较器4低电平比较器正输入1</td><td></td></tr><tr><td></td><td></td><td>比较器4低电平比较器负输入1</td><td></td></tr><tr><td>CMP4_LN1</td><td></td><td></td><td></td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>B11</td><td></td><td></td><td></td><td>1</td><td>ADC-B输入11</td></tr><tr><td>CMP4_HP2</td><td></td><td>51</td><td></td><td>一</td><td>比较器4高电平比较器正输入2</td></tr><tr><td>CMP4_LP2</td><td></td><td></td><td></td><td>1</td><td>比较器4低电平比较器正输入2</td></tr><tr><td>Co</td><td></td><td></td><td></td><td></td><td>ADC-C 输入0</td></tr><tr><td>CMP6_HP1</td><td></td><td></td><td></td><td></td><td>比较器6高电平比较器正输入1</td></tr><tr><td>CMP6_HN1</td><td>22</td><td></td><td></td><td></td><td>比较器6高电平比较器负输入1</td></tr><tr><td>CMP6_LP1</td><td></td><td></td><td></td><td></td><td>比较器6低电平比较器正输入1</td></tr><tr><td>CMP6_LN1</td><td></td><td></td><td>1</td><td></td><td>比较器6低电平比较器负输入1</td></tr><tr><td>C1</td><td></td><td></td><td></td><td></td><td>ADC-C 输入1</td></tr><tr><td>CMP6_HP2</td><td></td><td>23</td><td></td><td></td><td></td></tr><tr><td>CMP6_LP2</td><td></td><td></td><td>一</td><td></td><td>比较器6低电平比较器正输入2</td></tr><tr><td>C2</td><td></td><td></td><td>一</td><td></td><td>ADC-C输入2</td></tr><tr><td>CMP6_HP0</td><td>31</td><td></td><td></td><td></td><td>比较器6高电平比较器正输入0</td></tr><tr><td>CMP6_LP0</td><td></td><td></td><td></td><td></td><td>比较器6低电平比较器正输入0</td></tr><tr><td>C3</td><td>30</td><td></td><td></td><td></td><td>ADC-C输入3</td></tr><tr><td>CMP6_HNO</td><td></td><td></td><td></td><td></td><td>比较器6高电平比较器负输入0</td></tr><tr><td>CMP3_LP3</td><td></td><td></td><td></td><td></td><td>比较器3低电平比较器正输入3</td></tr><tr><td>CMP6_LNO</td><td></td><td></td><td></td><td></td><td>比较器6低电平比较器负输入0</td></tr><tr><td>C4</td><td></td><td></td><td></td><td>ADC-C输入4</td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>CMP5_HP0</td><td>29</td><td></td><td></td><td></td><td>比较器5高电平比较器正输入0</td></tr><tr><td>CMP5_LP0</td><td></td><td></td><td></td><td></td><td>比较器5低电平比较器正输入0</td></tr><tr><td>CMP10_HN1</td><td></td><td></td><td></td><td></td><td>比较器10高电平比较器负输入1</td></tr><tr><td>CMP10_LN1</td><td></td><td></td><td></td><td></td><td>比较器10低电平比较器负输入1</td></tr><tr><td>C5</td><td></td><td></td><td></td><td></td><td>ADC-C输入5</td></tr><tr><td>CMP5_HN0</td><td></td><td></td><td></td><td></td><td>比较器5高电平比较器负输入0</td></tr><tr><td>CMP5_LN0</td><td></td><td></td><td>1</td><td></td><td>比较器5低电平比较器负输入0</td></tr><tr><td>CMP2_LP3</td><td></td><td></td><td>一</td><td></td><td>比较器2低电平比较器正输入3</td></tr><tr><td>C6</td><td></td><td></td><td></td><td></td><td>ADC-C 输入6</td></tr><tr><td>CMP10_HP1</td><td>27</td><td></td><td></td><td></td><td>比较器10高电平比较器正输入1</td></tr><tr><td>CMP10_LP1</td><td></td><td></td><td>一</td><td></td><td>比较器10低电平比较器正输入1</td></tr><tr><td>C7</td><td></td><td></td><td></td><td></td><td>ADC-C输入7</td></tr><tr><td>CMP11_HP1</td><td>26</td><td></td><td></td><td></td><td>比较器11高电平比较器正输入1</td></tr><tr><td>CMP11_LP1</td><td></td><td></td><td>1</td><td></td><td>比较器11低电平比较器正输入1</td></tr><tr><td>C8</td><td></td><td></td><td></td><td></td><td>ADC-C输入8</td></tr><tr><td>CMP10_HP2</td><td></td><td>25</td><td></td><td></td><td>比较器10高电平比较器正输入2</td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>CMP10_LP2</td><td></td><td></td><td></td><td></td><td>比较器10低电平比较器正输入2</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>C9</td><td></td><td></td><td></td><td></td><td>ADC-C输入9</td></tr><tr><td>CMP11_HP2</td><td></td><td>24</td><td></td><td></td><td>比较器11高电平比较器正输入2</td></tr><tr><td>CMP11_LP2</td><td></td><td></td><td></td><td></td><td>比较器11低电平比较器正输入2</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td colspan="6">GPIO 和外设信号</td></tr><tr><td>GPIO0</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出0</td></tr><tr><td>EPWM1_A</td><td>1</td><td></td><td></td><td>0</td><td>ePWM-1输出A</td></tr><tr><td>CLB_OUTPUTXBAR1</td><td>5</td><td>160</td><td>89</td><td>0</td><td>CLB 输出X-BAR 输出1</td></tr><tr><td>I2C1_SDA</td><td>6</td><td></td><td></td><td>1/0</td><td>I2C-1开漏双向数据</td></tr><tr><td>EMIF1_A13</td><td>9</td><td></td><td></td><td>0</td><td>外部存储器接口1地址线13</td></tr><tr><td>GPI01</td><td>0、4、8、12</td><td>161</td><td></td><td>1/0</td><td>通用输入/输出1</td></tr><tr><td>EPWM1_B</td><td>1 5</td><td rowspan="4"></td><td rowspan="4"></td><td>0</td><td>ePWM-1输出 B</td></tr><tr><td>CLB_OUTPUTXBAR2</td><td>90</td><td>0</td><td>CLB 输出X-BAR 输出2</td></tr><tr><td>I2C1_SCL</td><td></td><td>1/0</td><td>I2C-1开漏双向时钟</td></tr><tr><td>EMIF1_A14</td><td></td><td>0</td><td></td></tr><tr><td>GPI02</td><td>9 0、4、8、12 1</td><td rowspan="6">162</td><td rowspan="6">91</td><td>1/0</td><td>通用输入/输出2</td></tr><tr><td>EPWM2_A</td><td></td><td>0 ePWM-2输出A</td><td></td></tr><tr><td>OUTPUTXBAR1</td><td>5</td><td>0</td><td>输出 X-BAR输出1</td></tr><tr><td>I2C2_SDA</td><td>6 7</td><td>1/0</td><td>12C-2开漏双向数据</td></tr><tr><td>UART3_TX</td><td></td><td>0</td><td>UART3发送数据</td></tr><tr><td>EMIF1_A15</td><td></td><td></td><td>外部存储器接口1地址线15</td></tr><tr><td>GPI03</td><td rowspan="6">9 0、4、8、12</td><td rowspan="6">163 Otkinahze</td><td rowspan="6"></td><td rowspan="2"></td><td>通用输入/输出3</td></tr><tr><td>EPWM2_B 1</td><td>ePWM-2输出B</td></tr><tr><td>OUTPUTXBAR2 2</td><td>输出 X-BAR 输出2</td><td></td></tr><tr><td>OUTPUTXBAR2</td><td>0</td><td>输出 X-BAR 输出2</td></tr><tr><td>I2C2_SCL</td><td>1/0</td><td>I2C-2开漏双向时钟</td></tr><tr><td></td><td></td><td>UART3接受数据</td></tr><tr><td>UART3_RX GPI04</td><td>7 0、4、8、12 1</td><td rowspan="5"></td><td rowspan="5">93</td><td>1/0</td><td>通用输入/输出4</td><td></td></tr><tr><td>EPWM3_A</td><td></td><td>0</td><td>ePWM-3输出A</td></tr><tr><td>OUTPUTXBAR3</td><td></td><td>0</td><td>输出X-BAR 输出3</td></tr><tr><td></td><td></td><td>0</td><td>CAN1发送</td></tr><tr><td>CAN1_TX CANFD1_TX</td><td></td><td>0</td><td>CAN2发送</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI05</td><td rowspan="6">0、4、8、12</td><td rowspan="6">165 166</td><td rowspan="6"></td><td>1/0</td><td>通用输入/输出5</td></tr><tr><td>EPWM3_B 1</td><td>0</td><td>ePWM-3 输出B</td></tr><tr><td>OUTPUTXBAR3 3</td><td>0</td><td>输出X-BAR输出3</td></tr><tr><td>CLB_OUTPUTXBAR3</td><td>0</td><td>CLB 输出X-BAR输出3</td></tr><tr><td>CAN1_RX</td><td></td><td>CAN1接收</td></tr><tr><td>CANFD1_RX</td><td>1</td><td>CAN2接收</td></tr><tr><td>9 GPI06</td><td rowspan="6">0、4、8、12 1 3 5 6</td><td rowspan="6">N0tlze</td><td rowspan="6"></td><td>1/0 0</td><td>通用输入/输出6</td></tr><tr><td>EPWM4_A</td><td>ePWM-4输出A</td><td>Iidential</td></tr><tr><td>OUTPUTXBAR4 2</td><td></td><td>0 输出 X-BAR 输出4 0</td></tr><tr><td>EXTSYNCOUT</td><td></td><td>外部ePWM同步脉冲</td></tr><tr><td>EQEP3_A</td><td>0</td><td>eQEP-3输入A</td></tr><tr><td>CANFD2_TX</td><td></td><td>CAN3发送</td></tr><tr><td>LIN1_TX</td><td rowspan="6">7 9</td><td rowspan="6">0、4、8、12</td><td rowspan="6"></td><td>0</td><td>LIN-1发送</td></tr><tr><td>EMIF1_DQM0</td><td>0</td><td>外部存储器接口1字节0输入/输出掩码0</td></tr><tr><td>CANFD1_TX 11</td><td>0</td><td>CAN2发送</td></tr><tr><td>GPI07</td><td></td><td>1/0 通用输入/输出7 ePWM-4输出B</td></tr><tr><td>EPWM4_B</td><td></td><td>输出X-BAR输出5</td></tr><tr><td>OUTPUTXBAR5 3</td><td rowspan="5"></td><td rowspan="5"></td><td></td></tr><tr><td>EQEP3_B</td><td>167</td><td>eQEP-3输入B</td></tr><tr><td>CANFD2_RX</td><td></td><td>CAN3接收</td></tr><tr><td>LIN1_RX</td><td></td><td>LIN-1接收</td></tr><tr><td>EMIF1_DQM1</td><td rowspan="2">O</td><td rowspan="2">外部存储器接口1字节1输入/输出掩码1</td></tr><tr><td></td><td>9 11</td></tr><tr><td>CANFD1_RX</td><td>0、4、8、1</td><td rowspan="8">18</td><td rowspan="8"></td><td rowspan="8"></td><td>CAN2接收 通用输入/输出8</td><td></td></tr><tr><td>GPI08</td><td>/0</td><td></td></tr><tr><td>EPWM5_A 1</td><td>0 0</td><td>ePWM-5输出A</td></tr><tr><td>CANFD1_TX 2</td><td>0</td><td>CAN2发送</td></tr><tr><td>ADCSOCAO</td><td></td><td>外部 ADC的ADC 转换启动A输出</td></tr><tr><td>EQEP3_STROBE</td><td>1/0</td><td>eQEP-3 Strobe</td></tr><tr><td>UART1_TX</td><td>0</td><td>UART1发送数据</td></tr><tr><td>CLB_OUTPUTXBAR4</td><td>0</td><td>CLB输出X-BAR输出4</td></tr><tr><td>EMIF1_RAS 9 1</td><td></td><td>0</td><td>外部存储器接口1行地址选通信号</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>GPI09</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出9</td></tr><tr><td>EPWM5_B</td><td>1</td><td></td><td></td><td></td><td>ePWM-5输出B</td></tr><tr><td>UART2_TX</td><td>2</td><td>19</td><td></td><td>0</td><td>UART2发送数据</td></tr><tr><td>OUTPUTXBAR6</td><td>3</td><td></td><td></td><td></td><td>输出X-BAR 输出6</td></tr><tr><td>EQEP3_INDEX</td><td>5</td><td></td><td></td><td></td><td>eQEP-3索引</td></tr><tr><td>UART1_RX</td><td>6</td><td></td><td></td><td>一</td><td>UART1接收数据</td></tr><tr><td>GPI010</td><td>0、4、8、12</td><td></td><td></td><td>1/0 0</td><td>通用输入/输出10 ePWM-6输出A</td></tr><tr><td>EPWM6_A</td><td>1</td><td></td><td></td><td></td><td></td></tr><tr><td>EMIF1_CAS</td><td>2</td><td></td><td></td><td></td><td></td></tr><tr><td>ADCSOCBO</td><td>3</td><td></td><td></td><td></td><td></td></tr><tr><td>EQEP1_A</td><td>5</td><td>1</td><td></td><td></td><td>eQEP-1输入A</td></tr><tr><td>UART2_TX</td><td>6</td><td></td><td>100</td><td>0</td><td>UART2发送数据</td></tr><tr><td>SD4_C1</td><td>7</td><td></td><td></td><td></td><td>SDFM-4通道1时钟输入</td></tr><tr><td>CANFD1_RX</td><td>9</td><td></td><td></td><td></td><td>CAN2接收</td></tr><tr><td>CLB_OUTPUTXBAR5</td><td>10</td><td></td><td></td><td>0</td><td>CLB输出X-BAR输出5</td></tr><tr><td>UPP_WAIT</td><td>15</td><td></td><td></td><td>1/0</td><td>UPP等待信号</td></tr><tr><td>GPI011</td><td></td><td></td><td></td><td>1/0</td><td>通用输入/输出11</td></tr><tr><td></td><td>0、4、8、12</td><td></td><td>lizee</td><td></td><td></td></tr><tr><td>EPWM6_B</td><td>1</td><td></td><td></td><td></td><td>ePWM-6输出B</td></tr><tr><td>OUTPUTXBAR7</td><td>3</td><td></td><td></td><td></td><td>输出X-BAR输出7</td></tr><tr><td>EQEP1_B</td><td>5</td><td>2</td><td></td><td></td><td>eQEP-1输入B</td></tr><tr><td>UART2_RX</td><td>6</td><td></td><td></td><td></td><td>UART2接收数据</td></tr><tr><td>SD4_D1</td><td>&gt;</td><td></td><td></td><td></td><td>SDFM-4通道1数据输入</td></tr><tr><td>PMBUS_ALERT</td><td>9</td><td></td><td></td><td>/0</td><td>PMBUS开漏双向警报信号</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>GPI012</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出12</td></tr><tr><td>EPWM7_A</td><td>1</td><td></td><td></td><td>0</td><td>ePWM-7输出A</td></tr><tr><td>CLB_OUTPUTXBAR6</td><td>2</td><td></td><td></td><td>0</td><td>CLB 输出 X-BAR 输出6</td></tr><tr><td>ADCSOCAO</td><td>3</td><td></td><td></td><td>0</td><td>外部 ADC的ADC转换启动A输出</td></tr><tr><td>EQEP1_STROBE</td><td>5</td><td></td><td></td><td>1/0</td><td>eQEP-1 Strobe</td></tr><tr><td>UART1_TX</td><td>6</td><td></td><td></td><td>0</td><td>UART1发送数据</td></tr><tr><td>SD4_C2</td><td>7</td><td>4</td><td>3</td><td>0</td><td>SDFM-4通道2时钟输入</td></tr><tr><td>EMIF1_A1</td><td>9</td><td></td><td></td><td>0</td><td>外部存储器接口1地址线1</td></tr><tr><td>CANFD1_TX</td><td>10</td><td></td><td></td><td>0</td><td>CAN2发送</td></tr><tr><td>UART3_TX</td><td>11</td><td></td><td></td><td>0</td><td>UART3发送数据</td></tr><tr><td>PMBUS_CTL</td><td>13</td><td></td><td></td><td>1/0</td><td></td></tr><tr><td>UPP_ENA</td><td>15</td><td></td><td></td><td>1/0</td><td>UPP 使能信号</td></tr><tr><td>GPI013</td><td>0、4、8、12</td><td></td><td></td><td>/0</td><td>通用输入/输出13</td></tr><tr><td>EPWM7_B</td><td>1</td><td></td><td>4</td><td>0</td><td>ePWM-7输出B</td></tr><tr><td>CLB_OUTPUTXBAR7</td><td>2</td><td></td><td></td><td>0</td><td>CLB 输出 X-BAR 输出7</td></tr><tr><td>EQEP5_STROBE</td><td></td><td></td><td></td><td>1/0</td><td>eQEP-5 Strobe</td></tr><tr><td>EQEP1_INDEX</td><td>3</td><td></td><td></td><td></td><td>eQEP-1索引</td></tr><tr><td></td><td>5</td><td></td><td></td><td></td><td>UART1接收数据</td></tr><tr><td>UART1_RX</td><td>6</td><td>5</td><td></td><td></td><td></td></tr><tr><td>SD4_D2</td><td>7</td><td></td><td></td><td></td><td>SDFM-4通道2数据输入</td></tr><tr><td>EMIF1_CS0n</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1芯片选择0(Chip Select 0)</td></tr><tr><td>CANFD1_RX</td><td>10</td><td></td><td></td><td></td><td>CAN2接收</td></tr><tr><td>UART3_RX</td><td>11</td><td></td><td></td><td></td><td>UART3接收数据 PMBUS开漏双向数据</td></tr><tr><td>PMBUS_SDA</td><td>13</td><td></td><td></td><td>1/0 1/0</td><td>UPP数据7</td></tr><tr><td>UPP_D7</td><td>15</td><td></td><td></td><td>1/0</td><td>通用输入/输出14</td></tr><tr><td>GPI014</td><td>0、4、8、</td><td>N0tPalzed&amp;</td><td></td><td>0</td><td>ePWM-8输出A</td></tr><tr><td>EPWM8_A</td><td>1</td><td></td><td></td><td>0</td><td></td></tr><tr><td>UART2_TX</td><td></td><td>5</td><td></td><td></td><td>UART2发送数据</td></tr><tr><td>EQEP5_INDEX</td><td></td><td></td><td></td><td></td><td>eQEP-5索引</td></tr><tr><td>LIN1_TX</td><td></td><td></td><td></td><td>0</td><td>LIN-1发送</td></tr><tr><td>OUTPUTXBAR3</td><td></td><td></td><td></td><td>0</td><td>输出 X-BAR 输出3</td></tr><tr><td>OUTPUTXBAR8</td><td>7</td><td></td><td></td><td>0</td><td>输出X-BAR 输出8</td></tr><tr><td>PMBUS_SCL</td><td>13</td><td></td><td></td><td>1/0</td><td>PMBUS开漏双向时钟</td></tr><tr><td>UPP_D6</td><td>15</td><td></td><td></td><td>1/0</td><td>UPP数据6</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>GPI015</td><td>0、4、8、12</td><td rowspan="9"></td><td rowspan="9">6</td><td rowspan="9">1/0</td><td>通用输入/输出15</td><td></td></tr><tr><td>EPWM8_B 1</td><td></td><td>0</td><td>ePWM-8输出B</td></tr><tr><td>UART2_RX 2</td><td></td><td></td><td>UART2接收数据</td></tr><tr><td>LIN1_RX 5</td><td></td><td>一</td><td>LIN-1接收</td></tr><tr><td>OUTPUTXBAR4 6</td><td>7</td><td>0</td><td>输出 X-BAR输出4</td></tr><tr><td>CLB_OUTPUTXBAR8</td><td>7</td><td>0</td><td>CLB 输出 X-BAR输出8</td></tr><tr><td>QSPI_NCS</td><td></td><td>1/0</td><td>QSPI片选</td></tr><tr><td>9 EQEP5_A 11</td><td></td><td>1</td><td>eQEP-5输入A</td></tr><tr><td>15</td><td></td><td>1/0</td><td>UPP数据5</td></tr><tr><td>UPP_D5 GPI016</td><td>0、4、8、12</td><td rowspan="9">8</td><td rowspan="9"></td><td rowspan="9"></td><td>1/0</td><td>通用输入/输出16 nial</td></tr><tr><td>SPI1_SIMO</td><td></td><td>1/0</td><td></td></tr><tr><td>1 CANFD1_TX 2</td><td></td><td>0</td><td>CAN2发送</td></tr><tr><td>3</td><td></td><td></td><td>输出X-BAR输出7</td></tr><tr><td>OUTPUTXBAR7 EPWM9_A</td><td>5</td><td>0</td><td>ePWM-9 输出A</td></tr><tr><td>SD1_D1</td><td>7</td><td></td><td>SDFM-1通道1数据输入</td></tr><tr><td>QSPI_D0</td><td>9</td><td>1/0</td><td>QSPI数据0</td></tr><tr><td>EQEP5_B</td><td>11</td><td></td><td>eQEP-5输入B</td></tr><tr><td></td><td></td><td></td><td></td></tr><tr><td>UPP_D4</td><td>15 0、4、8、12</td><td>Fnalizes</td><td></td><td></td><td>通用输入/输出17</td></tr><tr><td>GPI017</td><td></td><td></td><td></td><td></td><td>SPI1外设输出，控制器输入</td></tr><tr><td>SPI1_SOMI</td><td>1</td><td></td><td></td><td></td><td></td></tr><tr><td>CANFD1_RX</td><td>2</td><td></td><td></td><td>。</td><td>CAN2接收</td></tr><tr><td>OUTPUTXBAR8</td><td>3</td><td></td><td></td><td></td><td>输出X-BAR 输出8</td></tr><tr><td>EPWM9_B</td><td>5</td><td>9</td><td></td><td>1</td><td>ePWM-9输出B</td></tr><tr><td>SD1_C1</td><td>7</td><td></td><td></td><td></td><td>SDFM-1通道1时钟输入</td></tr><tr><td>QSPI_D1</td><td>9</td><td></td><td></td><td>1/0</td><td>QSPI数据1</td></tr><tr><td>EQEP5_STROBE</td><td>11</td><td></td><td></td><td>1/0</td><td>eQEP-5 Strobe</td></tr><tr><td>UPP_D3</td><td>15</td><td></td><td></td><td>1/0</td><td>UPP数据3</td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr></table>

NC

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>GPI018</td><td>0、4、8、12</td><td></td><td></td><td>1/0 1/0</td><td>通用输入/输出18</td></tr><tr><td>SPI1_CLK</td><td>1</td><td></td><td></td><td></td><td>SPI1时钟</td></tr><tr><td>UART2_TX</td><td>2</td><td></td><td></td><td>0</td><td>UART2发送数据</td></tr><tr><td>CAN1_RX</td><td>3</td><td></td><td></td><td></td><td>CAN1接收</td></tr><tr><td>EPWM10_A</td><td>5</td><td></td><td></td><td>0</td><td>ePWM-10输出A</td></tr><tr><td>XCLKOUT2</td><td>6</td><td>10</td><td></td><td>0</td><td>外部时钟输出。此引脚输出设备内部选定时钟信号的分频版 本</td></tr><tr><td>SD1_D2</td><td>7</td><td></td><td></td><td></td><td>SDFM-1通道2数据输入</td></tr><tr><td>CANFD1_RX</td><td>9</td><td></td><td></td><td></td><td>CAN2接收</td></tr><tr><td>EMIF1_CS2n</td><td>10</td><td></td><td></td><td>0</td><td></td></tr><tr><td>EQEP5_INDEX</td><td>11</td><td></td><td></td><td></td><td>eQEP-5索引</td></tr><tr><td>QSPI_D2</td><td>13</td><td></td><td></td><td>1/0</td><td>QSPI数据2</td></tr><tr><td>UPP_D2</td><td>15</td><td></td><td></td><td>1/0</td><td>UPP数据2</td></tr><tr><td>GPI019</td><td>0、4、8、12</td><td>lized</td><td></td><td>1/0 1/0</td><td>通用输入/输出19</td></tr><tr><td>SPI1_NCS</td><td>1</td><td></td><td></td><td></td><td>SPI1外设发送使能</td></tr><tr><td>UART2_RX</td><td>2</td><td></td><td></td><td></td><td>UART2接收数据</td></tr><tr><td>CAN1_TX</td><td>3</td><td></td><td></td><td></td><td>CAN1发送</td></tr><tr><td>EPWM10_B</td><td>5</td><td></td><td></td><td></td><td>ePWM-10输出B</td></tr><tr><td></td><td></td><td>12</td><td></td><td></td><td></td></tr><tr><td>SD1_C2</td><td>7</td><td></td><td></td><td></td><td>SDFM-1通道2时钟输入</td></tr><tr><td>CANFD1_TX</td><td>9</td><td></td><td></td><td></td><td>CAN2发送</td></tr><tr><td>EMIF1_CS3n</td><td>10</td><td></td><td></td><td></td><td>外部存储器接口1芯片选择3(Chip Select 3) TRACE数据0</td></tr><tr><td>TRACEDO</td><td>11</td><td></td><td></td><td></td><td></td></tr><tr><td>UPP_D1</td><td>15</td><td></td><td></td><td>1/0</td><td>UPP数据1</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/Z 说明</td><td></td></tr><tr><td>GPI020</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出20</td></tr><tr><td>EQEP1_A</td><td>1</td><td></td><td></td><td>1</td><td>eQEP-1输入A</td></tr><tr><td>CANFD1_TX</td><td>3</td><td></td><td></td><td>0</td><td>CAN2发送 ePWM-11输出A</td></tr><tr><td>EPWM11_A</td><td>5</td><td></td><td></td><td>0</td><td>QSPI数据3</td></tr><tr><td>QSPI_D3</td><td>6</td><td></td><td></td><td>1/0</td><td></td></tr><tr><td>SD1_D3</td><td>7</td><td>13</td><td></td><td>一</td><td>SDFM-1通道3数据输入</td></tr><tr><td>CANFD2_TX</td><td>9</td><td></td><td></td><td>0</td><td>CAN3发送</td></tr><tr><td>EMIF1_BA0</td><td>10</td><td></td><td></td><td>0</td><td>外部存储器接口1bank address</td></tr><tr><td>TRACED1</td><td>11</td><td></td><td></td><td>0</td><td>TRACE数据1</td></tr><tr><td>SPI3_SIMO</td><td>14</td><td></td><td></td><td>1/0</td><td></td></tr><tr><td>UPP_D0</td><td>15</td><td></td><td></td><td>1/0 1/0</td><td>UPP 数据0</td></tr><tr><td>GPI021</td><td>0、4、8、12</td><td></td><td></td><td></td><td></td></tr><tr><td>EQEP1_B</td><td>1</td><td></td><td></td><td></td><td></td></tr><tr><td>CANFD1_RX</td><td>3</td><td></td><td></td><td></td><td>CAN2接收</td></tr><tr><td>EPWM11_B</td><td>5</td><td></td><td></td><td>0</td><td>ePWM-11输出B</td></tr><tr><td>QSPI_SCLK</td><td>6</td><td>14</td><td></td><td>1/0</td><td>QSPI时钟</td></tr><tr><td>SD1_C3</td><td>7</td><td></td><td></td><td></td><td>SDFM-1通道3时钟输入</td></tr><tr><td></td><td>9</td><td></td><td></td><td></td><td>CAN3接收</td></tr><tr><td>CANFD2_RX</td><td>10</td><td></td><td></td><td></td><td>外部存储器接口1bank address1</td></tr><tr><td>EMIF1_BA1</td><td>14</td><td></td><td></td><td>1/0</td><td>SPI3 外设输出，控制器输入</td></tr><tr><td>SPI3_SOMI</td><td>15</td><td></td><td></td><td>1/0</td><td>UPP时钟</td></tr><tr><td>UPP_CLK</td><td>0、4、8、12</td><td></td><td>0tFnaXze</td><td>1/0</td><td>通用输入/输出23</td></tr><tr><td>GPI023</td><td>1</td><td></td><td></td><td></td><td>eQEP-1索引</td></tr><tr><td>EQEP1_INDEX</td><td>3</td><td></td><td></td><td></td><td>UART2接收数据</td></tr><tr><td>UART2_RX</td><td>5</td><td></td><td></td><td>0</td><td>ePWM-12输出B</td></tr><tr><td>EPWM12_B</td><td>6</td><td></td><td></td><td>1/0</td><td>SPI2外设发送使能</td></tr><tr><td>SPI2_NCS</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>SD1_C4</td><td></td><td></td><td></td><td></td><td>SDFM-1通道4时钟输入</td></tr><tr><td>CANFD1_RX</td><td></td><td></td><td></td><td>0</td><td>CAN2接收</td></tr><tr><td>EMIF1_CAS</td><td></td><td></td><td></td><td>0</td><td>外部存储器接口1列地址选通信号</td></tr><tr><td>TRACED3</td><td>11</td><td></td><td></td><td></td><td>TRACE数据3</td></tr><tr><td>SPI3_NCS</td><td>14</td><td></td><td></td><td>1/0</td><td>SPI3 外设发送使能</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI028</td><td>0、4、8、12 1 2</td><td rowspan="6"></td><td rowspan="6"></td><td>1/0 一</td><td>通用输入/输出28</td></tr><tr><td>UART1_RX</td><td></td><td>UART1接收数据</td></tr><tr><td>EMIF1_CS4n</td><td>0</td><td>外部存储器接口1芯片选择4(Chip Select 4)</td></tr><tr><td>CAN1_RX</td><td>一</td><td>CAN1接收</td></tr><tr><td>3 OUTPUTXBAR5 5</td><td>0</td><td>输出 X-BAR 输出5</td></tr><tr><td></td><td></td><td>eQEP-3输入A</td></tr><tr><td>EQEP3_A</td><td>6 7 64</td><td></td><td>一 一</td><td>SDFM-2通道3数据输入</td></tr><tr><td>SD2_D3</td><td>9</td><td></td><td>0</td><td></td></tr><tr><td>EMIF1_CS2n</td><td>10</td><td></td><td>1/0</td><td>I2C-2开漏双向数据</td></tr><tr><td>I2C2_SDA</td><td>11</td><td></td><td>1/0</td><td></td></tr><tr><td>SPI3_SOMI</td><td>13</td><td></td><td>0</td><td></td></tr><tr><td>EPWM15_A</td><td></td><td></td><td></td><td>ePWM-15输出A LIN-1发送</td><td></td></tr><tr><td>LIN1_TX</td><td>14 15</td><td></td><td></td><td>0 0</td><td></td></tr><tr><td>UART3_TX</td><td>0、4、8、12</td><td>65</td><td></td><td>1/0 0</td><td>通用输入/输出29 UART1发送数据</td></tr><tr><td>GPI029 UART1_TX</td><td>1 2 3</td><td rowspan="9">63</td><td rowspan="9"></td><td rowspan="9"></td><td>NotPinalize</td></tr><tr><td>EMIF1_SDCKE</td><td>0</td><td>外部存储器接口1SDRAM时钟使能</td></tr><tr><td>SPI4_CLK</td><td>SPI4时钟</td><td></td></tr><tr><td>OUTPUTXBAR6</td><td></td><td>输出X-BAR输出6</td></tr><tr><td>EQEP3_B</td><td></td><td>eQEP-3输入 B</td></tr><tr><td></td><td>SDFM-2通道3时钟输入</td><td></td></tr><tr><td>SD2_C3</td><td>0</td><td>外部存储器接口1芯片选择3(Chip Select 3)</td></tr><tr><td>EMIF1_CS3n</td><td>0 ePWM-15输出B</td><td></td></tr><tr><td>EPWM15_B</td><td>0</td><td>外部存储器接口1数据线13</td></tr><tr><td>EMIF1_D13</td><td>14 15</td><td></td><td></td><td></td></tr><tr><td>UART3_RX</td><td></td><td></td><td>1 1/0</td><td>UART3接收数据</td></tr><tr><td>GPI030</td><td>0、4、</td><td></td><td>一</td><td>通用输入/输出30</td></tr><tr><td>CAN1_RX</td><td>1</td><td></td><td>0</td><td>CAN1接收</td></tr><tr><td>EMIF1_CLK</td><td></td><td></td><td></td><td>外部存储器接口1时钟</td></tr><tr><td>CANFD1_RX</td><td></td><td></td><td>一 0</td><td>CAN2接收 输出 X-BAR 输出7</td></tr><tr><td>OUTPUTXBAR7</td><td>6</td><td>40</td><td>1/0</td><td>eQEP-3 Strobe</td></tr><tr><td>EQEP3_STROBE</td><td></td><td></td><td></td><td>SDFM-2通道4数据输入</td></tr><tr><td>SD2_D4</td><td>7</td><td></td><td>0</td><td></td></tr><tr><td>EMIF1_CS4n</td><td>9</td><td></td><td></td><td>外部存储器接口1芯片选择4(Chip Select 4)</td></tr><tr><td>EPWM16_A</td><td>13</td><td></td><td>0 1/0</td><td>ePWM-16输出A</td></tr><tr><td>SPI4_SIMO</td><td>15</td><td></td><td></td><td></td><td>SPI4 外设输入，控制器输出</td></tr><tr><td>GPI031</td><td>0、4、8、12</td><td>66</td><td></td><td>1/0 0</td><td>通用输入/输出31</td></tr><tr><td>CAN1_TX</td><td>1</td><td></td><td></td><td></td><td>CAN1发送</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>EMIF1_WEn</td><td>2</td><td></td><td></td><td>0</td><td>外部存储器接口1写使能</td></tr><tr><td>CANFD1_TX</td><td>3</td><td></td><td></td><td>0</td><td>CAN2发送</td></tr><tr><td>OUTPUTXBAR8</td><td>5</td><td></td><td></td><td>0</td><td>输出 X-BAR 输出8</td></tr><tr><td>EQEP3_INDEX</td><td>6</td><td></td><td></td><td>1</td><td>eQEP-3索引</td></tr><tr><td>SD2_C4</td><td>7</td><td></td><td></td><td>1</td><td>SDFM-2通道4时钟输入</td></tr><tr><td>EMIF1_RNW</td><td>9</td><td></td><td></td><td>0</td><td>外部存储器接口1读信号 (非写信号)</td></tr><tr><td>I2C1_SDA</td><td>10</td><td></td><td></td><td>1/0</td><td>I2C-1开漏双向数据</td></tr><tr><td>SPI4_NCS</td><td>11</td><td></td><td></td><td>1/0</td><td>SPI4 外设发送使能</td></tr><tr><td>EPWM16_B</td><td>13</td><td></td><td></td><td>0</td><td>ePWM-16输出B</td></tr><tr><td>LIN2_TX</td><td>14</td><td></td><td></td><td>0</td><td>LIN-2发送</td></tr><tr><td>SPI4_SOMI</td><td>15</td><td></td><td></td><td>1/0</td><td></td></tr><tr><td>GPI032</td><td>0、4、8、12</td><td></td><td></td><td>1/0 1/0 0</td><td>通用输入/输出32 ntial</td></tr><tr><td>I2C1_SDA</td><td>1</td><td></td><td></td><td></td><td>I2C-1开漏双向数据</td></tr><tr><td>EMIF1_CS0n</td><td>2</td><td></td><td></td><td>1/0</td><td>外部存储器接口1芯片选择0(Chip Select 0)</td></tr><tr><td>SPI1_SIMO</td><td>3</td><td></td><td>NotFinxzed</td><td></td><td>SPI1外设输入，控制器输出</td></tr><tr><td>EQEP4_A</td><td>5</td><td></td><td></td><td></td><td>eQEP-4输入A</td></tr><tr><td>LIN2_TX</td><td>6</td><td>67</td><td></td><td></td><td>LIN-2发送</td></tr><tr><td>CLB_OUTPUTXBAR1</td><td>7</td><td></td><td></td><td></td><td>CLB 输出 X-BAR 输出</td></tr><tr><td>EMIF1_OEn</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1输出使能</td></tr><tr><td>I2C1_SCL</td><td>10</td><td></td><td></td><td>1/0</td><td>I2C-1开漏双向时钟</td></tr><tr><td>EMIF1_A12</td><td>11</td><td></td><td></td><td></td><td>外部存储器接口1地址线12</td></tr><tr><td>SPI4_CLK</td><td>15</td><td></td><td></td><td>1/0</td><td>SPI4时钟</td></tr><tr><td>GPI033</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出33</td></tr><tr><td>I2C1_SCL</td><td>1</td><td></td><td></td><td>1/0</td><td>I2C-1开漏双向时钟</td></tr><tr><td>EMIF1_RNW</td><td>2</td><td></td><td></td><td>0</td><td>外部存储器接口1读信号 (非写信号)</td></tr><tr><td>SPI1_SOMI</td><td>3</td><td></td><td></td><td>1/0</td><td>SPI1外设输出，控制器输入</td></tr><tr><td>EQEP4_B</td><td></td><td>69</td><td></td><td>一</td><td>eQEP-4输入B</td></tr><tr><td>CLB_OUTPUTXBAR2</td><td></td><td></td><td></td><td>0</td><td>CLB 输出 X-BAR输出</td></tr><tr><td>EMIF1_BA0</td><td>9</td><td></td><td></td><td>0</td><td>外部存储器接口1bank address 0</td></tr><tr><td>LPTIM_ALTO</td><td>14</td><td></td><td></td><td>0</td><td>LPTIM 脉冲输入源</td></tr><tr><td>SPI4_NCS</td><td>15</td><td></td><td></td><td>1/0</td><td>SPI4 外设发送使能</td></tr><tr><td>GPI034</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出34</td></tr><tr><td>OUTPUTXBAR1</td><td>1</td><td></td><td>42</td><td>0</td><td>输出X-BAR 输出1</td></tr><tr><td>EMIF1_CS2n</td><td>2</td><td>70</td><td></td><td>0</td><td>外部存储器接口1芯片选择 2(Chip Select 2)</td></tr><tr><td>SPI1_CLK</td><td>3</td><td></td><td></td><td>1/0</td><td>SPI1时钟</td></tr><tr><td>EQEP4_STROBE</td><td>5</td><td></td><td></td><td>1/0</td><td>eQEP-4 Strobe</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>I2C2_SDA</td><td>6</td><td></td><td></td><td>/0</td><td>I2C-2开漏双向数据</td></tr><tr><td>CLB_OUTPUTXBAR3</td><td>7</td><td></td><td></td><td></td><td>CLB 输出X-BAR输出3</td></tr><tr><td>EMIF1_BA1</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1bank address 1</td></tr><tr><td>EPWM18_A</td><td>11</td><td></td><td></td><td></td><td>ePWM-18输出A</td></tr><tr><td>UART1_TX</td><td>13</td><td></td><td></td><td>0</td><td>UART1发送数据</td></tr><tr><td>EPWM2_A</td><td>15</td><td></td><td></td><td>0</td><td>ePWM-2输出A</td></tr><tr><td>GPI035</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出35</td></tr><tr><td>UART1_RX</td><td>1</td><td></td><td></td><td></td><td>UART1接收数据</td></tr><tr><td>EMIF1_CS3n</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1芯片选择</td></tr><tr><td>SPI1_NCS</td><td>3</td><td></td><td></td><td>1/0</td><td>SPI1外设发送使能</td></tr><tr><td>EQEP4_INDEX</td><td>5</td><td></td><td></td><td></td><td>eQEP-4索引</td></tr><tr><td>I2C2_SCL</td><td>6</td><td>71</td><td>43</td><td>1/0</td><td></td></tr><tr><td>CLB_OUTPUTXBAR4</td><td>7</td><td></td><td></td><td></td><td>CLB输出 X-BAR输出4</td></tr><tr><td>EMIF1_A0</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1地址线0</td></tr><tr><td>EPWM18_B</td><td>11</td><td></td><td></td><td></td><td>ePWM-18输出B</td></tr><tr><td>UART1_RX</td><td>13</td><td></td><td></td><td></td><td>UART1接收数据</td></tr><tr><td>EPWM2_B</td><td>15</td><td></td><td></td><td></td><td>ePWM-2输出B</td></tr><tr><td>GPI036</td><td>0、4、8、12</td><td></td><td></td><td></td><td>通用输入/输出36</td></tr><tr><td>UART1_TX</td><td>1</td><td></td><td>otFmalize</td><td></td><td>UART1发送数据</td></tr><tr><td>EMIF1_WAIT</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1异步 SRAM 等待信号</td></tr><tr><td>EMIF1_BA0</td><td>3</td><td></td><td></td><td></td><td>外部存储器接口1bank address 0</td></tr><tr><td>CAN1_RX</td><td>6</td><td></td><td></td><td></td><td>CAN1接收</td></tr><tr><td>CLB_OUTPUTXBAR5</td><td>7</td><td></td><td></td><td></td><td>CLB输出X-BAR输出5</td></tr><tr><td>EMIF1_A1</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1地址线1</td></tr><tr><td>CANFD1_RX</td><td>10</td><td></td><td></td><td></td><td>CAN2接收</td></tr><tr><td>SD1_D1</td><td>13</td><td></td><td></td><td></td><td>SDFM-1通道1数据输入</td></tr><tr><td>EMIF1_WEn</td><td>14</td><td></td><td></td><td></td><td>外部存储器接口1写使能</td></tr><tr><td>EMIF1_A11</td><td>15</td><td></td><td></td><td></td><td>外部存储器接口1地址线11</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>GPI037</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出37</td></tr><tr><td>OUTPUTXBAR2</td><td>1</td><td></td><td></td><td></td><td>输出X-BAR 输出</td></tr><tr><td>EMIF1_OEn</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1输出使能</td></tr><tr><td>EPWM18_A</td><td>3</td><td></td><td></td><td></td><td>ePWM-18输出A</td></tr><tr><td>CAN1_TX</td><td>6</td><td>84</td><td></td><td>0</td><td>CAN1发送</td></tr><tr><td>CLB_OUTPUTXBAR6</td><td>7</td><td></td><td></td><td></td><td>CLB 输出 X-BAR 输出 6</td></tr><tr><td>EMIF1_A2</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1地址线2</td></tr><tr><td>CANFD1_TX</td><td>10</td><td></td><td></td><td>0</td><td>CAN2发送</td></tr><tr><td>SD1_D2</td><td>13</td><td></td><td></td><td></td><td>SDFM-1通道2数据输入</td></tr><tr><td>EMIF1_A12</td><td>15</td><td></td><td></td><td>0</td><td></td></tr><tr><td>GPI038</td><td>0、4、8、12</td><td></td><td></td><td>1/0 0</td><td>通用输入/输出38</td></tr><tr><td>UART2_TX</td><td>1</td><td></td><td></td><td></td><td>UART2发送数据</td></tr><tr><td>EMIF1_A0</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1地址线0</td></tr><tr><td>EPWM18_B</td><td>3</td><td></td><td></td><td></td><td>ePWM-18输出B</td></tr><tr><td>UART3_TX</td><td>5</td><td>85</td><td></td><td></td><td>UART3发送数据</td></tr><tr><td>CANFD1_TX</td><td>6</td><td></td><td></td><td></td><td>CAN2发送</td></tr><tr><td>CLB_OUTPUTXBAR7</td><td>7</td><td></td><td></td><td></td><td>CLB输出 X-BAR输出7</td></tr><tr><td>EMIF1_A3</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1地址线3</td></tr><tr><td>SD1_D3</td><td>13</td><td></td><td></td><td></td><td>SDFM-1通道3数据输入</td></tr><tr><td>EMIF1_CS2n</td><td>14</td><td></td><td></td><td></td><td>外部存储器接口1芯片选择2(Chip Select 2)</td></tr><tr><td>GPI039</td><td>0、4、8、12 OtFinal2et</td><td></td><td></td><td>1/0</td><td>通用输入/输出39</td></tr><tr><td>UART2_RX</td><td>1</td><td></td><td></td><td></td><td>UART2接收数据</td></tr><tr><td>EMIF1_A1</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1地址线1</td></tr><tr><td>UART3_RX</td><td>5</td><td></td><td></td><td></td><td>UART3接收数据</td></tr><tr><td>CANFD1_RX</td><td>6</td><td></td><td></td><td></td><td>CAN2接收</td></tr><tr><td>CLB_OUTPUTXBAR8</td><td>7</td><td></td><td></td><td></td><td>CLB 输出 X-BAR 输出8</td></tr><tr><td>EMIF1_A4</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1地址线4</td></tr><tr><td>SD1_D4</td><td>13</td><td></td><td></td><td></td><td>SDFM-1通道4数据输入</td></tr></table>

<table><tr><td></td><td>多路复用器</td><td></td><td></td><td>说明</td><td></td></tr><tr><td>名称</td><td>位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td></td></tr><tr><td>GPI040</td><td>0、4、8、12 2</td><td rowspan="6">87</td><td rowspan="6"></td><td>1/0 0</td><td>通用输入/输出40 外部存储器接口1地址线2</td></tr><tr><td>EMIF1_A2</td><td></td><td></td><td></td></tr><tr><td>EPWM13_A</td><td>3</td><td>0</td><td>ePWM-13输出A</td></tr><tr><td>CANFD2_RX</td><td>5</td><td>一</td><td>CAN3接收</td></tr><tr><td>I2C2_SDA</td><td>6</td><td>1/0</td><td>I2C-2开漏双向数据</td></tr><tr><td>SD4_C3</td><td>7</td><td>0 0</td><td>SDFM-4通道3时钟输入 CLB 输出 X-BAR 输出1</td></tr><tr><td>CLB_OUTPUTXBAR1</td><td>10</td><td rowspan="6">89</td><td rowspan="6">51</td><td rowspan="6">1 1/0 0</td><td>通用输入/输出41</td></tr><tr><td>SD2_C1 GPI041</td><td>13 0、4、8、12</td><td>SDFM-2通道1时钟输入</td></tr><tr><td></td><td>2</td><td></td></tr><tr><td>EMIF1_A3</td><td>3</td><td></td></tr><tr><td>EPWM13_B</td><td></td><td>0 ePWM-13输出B CAN3发送</td></tr><tr><td>CANFD2_TX</td><td>5</td><td>0 1/0</td></tr><tr><td>I2C2_SCL</td><td>6</td><td rowspan="6"></td><td rowspan="6"></td><td>0</td><td>I2C-2开漏双向时钟</td></tr><tr><td>SD4_D3</td><td>7</td><td>SDFM-4通道3数据输入</td></tr><tr><td>CLB_OUTPUTXBAR2</td><td>10</td><td>0 CLB 输出X-BAR 输出2</td></tr><tr><td>SD2_D1</td><td>13</td><td>SDFM-2通道1数据输入 通用输入/输出42</td></tr><tr><td>GPI042</td><td>0、4、8、12</td><td>1/0 ePWM-14输出A</td></tr><tr><td>EPWM14_A</td><td>3</td><td></td></tr><tr><td>EQEP4_A</td><td>5</td><td rowspan="6">130</td><td>N0tnaIZe6</td><td></td><td>eQEP-4输入A</td></tr><tr><td>I2C1_SDA</td><td>6</td><td>1/0</td><td>I2C-1开漏双向数据</td></tr><tr><td>SD4_C4</td><td>7</td><td>0</td><td>SDFM-4通道4时钟输入</td></tr><tr><td>CLB_OUTPUTXBAR5</td><td>10</td><td>0</td><td>CLB 输出X-BAR 输出5</td></tr><tr><td>UART3_TX</td><td></td><td>0</td><td></td></tr><tr><td></td><td>11 15</td><td>0</td><td>UART3发送数据 UART1发送数据</td></tr><tr><td>UART1_TX</td><td>0、4、</td><td rowspan="8"></td><td rowspan="8">74</td><td>1/0</td><td>通用输入/输出43</td></tr><tr><td>GPI043</td><td></td><td>0 ePWM-14输出B</td><td></td></tr><tr><td>EPWM14_B 3</td><td></td><td>一</td><td>eQEP-4输入B</td></tr><tr><td>EQEP4_B</td><td></td><td>1/0</td><td></td></tr><tr><td>I2C1_SCL</td><td></td><td>0</td><td>I2C-1开漏双向时钟</td></tr><tr><td>SD4_D4</td><td>131</td><td></td><td>SDFM-4通道4数据输入</td></tr><tr><td>CLB_OUTPUTXBAR6 10</td><td></td><td>0</td><td>CLB 输出 X-BAR 输出6</td></tr><tr><td>UART3_RX</td><td></td><td>1</td><td>UART3接收数据</td></tr><tr><td></td><td></td><td rowspan="11"></td><td rowspan="11"></td><td rowspan="6"></td><td></td></tr><tr><td></td><td>11</td><td></td></tr><tr><td></td><td></td><td></td></tr><tr><td></td><td></td><td>UART1接收数据</td></tr><tr><td>UART1_RX</td><td>15</td><td></td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN 100PIN</td><td>1/0/Z</td><td>说明</td></tr><tr><td>GPI044</td><td>0、4、8、12 1</td><td rowspan="6">113</td><td>1/0 1/0</td><td>通用输入/输出44</td></tr><tr><td>SPI4_SOMI</td><td></td><td>SPI4外设输出，控制器输入</td></tr><tr><td>EMIF1_A4</td><td>0</td><td>外部存储器接口1地址线4</td></tr><tr><td>CANFD2_RX</td><td>一</td><td>CAN3接收</td></tr><tr><td></td><td>0</td><td>SDFM-3通道4时钟输入</td></tr><tr><td>SD3_C4 UART4_TX</td><td></td><td>0 UART4发送数据</td><td></td></tr><tr><td></td><td>7 9</td><td></td><td>0</td><td>外部时钟输出。此引脚输出设备内部选定时钟信号的分频 entla</td></tr><tr><td>XCLKOUT2</td><td>10</td><td rowspan="6"></td><td>0</td><td>版本</td></tr><tr><td>CLB_OUTPUTXBAR6</td><td>0、4、8、12</td><td>1/0 通用输入/输出45</td><td>CLB 输出 X-BAR 输出6</td></tr><tr><td>GPI045 SPI4_NCS 1</td><td></td><td>1/0</td><td>SPI4 外设发送使能</td></tr><tr><td>EMIF1_A5</td><td></td><td>0</td><td>外部存储器接口1地址线5</td></tr><tr><td>CANFD2_TX</td><td>115</td><td>0</td><td>CAN3发送</td></tr><tr><td>SD3_D4</td><td>3</td><td>0</td><td>SDFM-3通道4数据输入</td></tr><tr><td></td><td>6 7</td><td></td><td>UART4接收数据</td><td></td></tr><tr><td>UART4_RX CLB_OUTPUTXBAR7</td><td>10</td><td></td><td>0</td><td>CLB 输出 X-BAR 输出</td></tr><tr><td>GPI046</td><td>0、4、8、12</td><td></td><td>1/0</td><td>通用输入/输出46</td></tr><tr><td>EPWM4_A</td><td>1</td><td></td><td></td><td>ePWM-14输出A</td></tr><tr><td>EMIF1_A6</td><td>2</td><td>128 N6tnalizes</td><td></td><td>外部存储器接口1地址线6</td></tr><tr><td></td><td>3</td><td></td><td>O</td><td>ePWM-14输出A</td></tr><tr><td>EPWM14_A</td><td>5</td><td></td><td></td><td></td></tr><tr><td>EMIF1_DQS</td><td>6</td><td></td><td></td><td>EMIF1数据选通信号</td></tr><tr><td>UART1_RX</td><td>7</td><td></td><td>0</td><td>UART1接收数据</td></tr><tr><td>SD3_C4</td><td></td><td></td><td>一</td><td>SDFM-3通道4时钟输入</td></tr><tr><td>UART4_RX</td><td>9 0、4、</td><td></td><td>1/0</td><td>UART4接收数据</td></tr><tr><td>GPI047</td><td></td><td>129</td><td>0</td><td>通用输入/输出47</td></tr><tr><td>EPWM4_B</td><td></td><td></td><td>0</td><td>ePWM-4输出B</td></tr><tr><td>EMIF1_A7</td><td></td><td></td><td></td><td>外部存储器接口1地址线7</td></tr><tr><td>EPWM14_B</td><td></td><td>72</td><td>0</td><td>ePWM-14输出 B</td></tr><tr><td>EMIF1_DQS4</td><td></td><td></td><td>0</td><td>EMIF1数据选通4信号</td></tr><tr><td>UART1_TX</td><td>6</td><td></td><td>0</td><td>UART1发送数据</td></tr><tr><td>SD4_C3</td><td>7</td><td></td><td>0</td><td>SDFM-4通道3时钟输入</td></tr><tr><td></td><td></td><td></td><td></td><td></td></tr><tr><td>UART4_TX</td><td>9</td><td></td><td>0</td><td>UART4发送数据</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI048</td><td>0、4、8、12</td><td></td><td></td><td>1/0 0</td><td>通用输入/输出48</td></tr><tr><td>OUTPUTXBAR3</td><td>1</td><td></td><td></td><td></td><td>输出 X-BAR输出</td></tr><tr><td>EMIF1_A8</td><td>2</td><td></td><td></td><td>0</td><td>外部存储器接口1地址线8</td></tr><tr><td>EMIF1_CLK1</td><td>3</td><td>90</td><td></td><td>0</td><td>外部存储器接口1时钟</td></tr><tr><td>UART1_TX</td><td>6</td><td></td><td></td><td>0</td><td>UART1发送数据</td></tr><tr><td>SD1_D1</td><td>7</td><td></td><td></td><td>1 一</td><td>SDFM-1通道1数据输入 SDFM-2通道2时钟输入</td></tr><tr><td>SD2_C2</td><td>13</td><td></td><td></td><td></td><td>通用输入/输出49</td></tr><tr><td>GPI049</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td></td></tr><tr><td>OUTPUTXBAR4</td><td>1</td><td></td><td></td><td>0</td><td>输出 X-BAR 输出</td></tr><tr><td>EMIF1_A9</td><td>2</td><td></td><td></td><td>0</td><td></td></tr><tr><td>UART1_RX</td><td>6</td><td>93</td><td></td><td>一</td><td>UART1接收数据 SDFM-1通道1时钟输入</td></tr><tr><td>SD1_C1</td><td>7</td><td></td><td></td><td>一</td><td></td></tr><tr><td>EMIF1_A5</td><td>9</td><td></td><td></td><td>0 一</td><td>外部存储器接口1地址线5</td></tr><tr><td>SD2_D1</td><td>13</td><td></td><td></td><td>0</td><td>SDFM-2通道1数据输入 TIM2 外部触发输入</td></tr><tr><td>TIM2_ETR</td><td>15 0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出50</td></tr><tr><td>GPI050 EQEP1_A</td><td>1</td><td></td><td></td><td></td><td></td></tr><tr><td>EMIF1_A10</td><td>2</td><td></td><td></td><td></td><td>eQEP-1输入A</td></tr><tr><td>EPWM15_A</td><td></td><td>94</td><td></td><td></td><td>外部存储器接口1地址线10</td></tr><tr><td></td><td>3</td><td></td><td></td><td></td><td>ePWM-15输出A</td></tr><tr><td>SPI3_SIMO</td><td>6</td><td></td><td></td><td>/0</td><td>SPI3 外设输入，控制器输出 SDFM-1通道2数据输入</td></tr><tr><td>SD1_D2</td><td>7</td><td></td><td></td><td></td><td></td></tr><tr><td>EMIF1_A6</td><td>9</td><td></td><td></td><td>0</td><td>外部存储器接口1地址线6</td></tr><tr><td>SD2_D2</td><td>13</td><td></td><td></td><td>0</td><td>SDFM-2通道2数据输入</td></tr><tr><td>TIM2_CH1</td><td>15</td><td></td><td></td><td>1/0</td><td>TIM-2 捕获/比较通道1 通用输入/输出51</td></tr><tr><td>GPI051</td><td></td><td></td><td></td><td></td><td>eQEP-1输入B</td></tr><tr><td>EQEP1_B</td><td></td><td></td><td></td><td>一</td><td></td></tr><tr><td>EMIF1_A11</td><td></td><td></td><td></td><td>0 0</td><td>外部存储器接口1地址线11</td></tr><tr><td>EPWM15_B</td><td></td><td>95</td><td></td><td></td><td>ePWM-15输出B</td></tr><tr><td></td><td></td><td></td><td></td><td>1/0</td><td>SPI3 外设输出，控制器输入</td></tr><tr><td>SPI3_SOMI</td><td>7</td><td></td><td></td><td>1</td><td></td></tr><tr><td>SD1_C2</td><td></td><td></td><td></td><td>0</td><td>SDFM-1通道2时钟输入 外部存储器接口1地址线7</td></tr><tr><td>EMIF1_A7</td><td>9</td><td></td><td></td><td></td><td></td></tr><tr><td>SD2_D3</td><td>13</td><td></td><td></td><td>0</td><td>SDFM-2通道3数据输入</td></tr><tr><td>TIM2_CH1N</td><td>15</td><td></td><td></td><td></td><td>TIM-2比较输出反相通道1</td></tr><tr><td>GPI052</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出52</td></tr><tr><td></td><td>1</td><td></td><td></td><td>1/0</td><td></td></tr><tr><td>EQEP1_STROBE</td><td></td><td>96</td><td></td><td></td><td>eQEP-1 Strobe</td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>EMIF1_A12</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td>0</td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td>外部存储器接口1地址线12</td></tr><tr><td></td><td>2</td><td></td></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/Z</td><td>说明</td></tr><tr><td>EPWM16_A</td><td>3</td><td></td><td></td><td>0</td><td>ePWM-16输出A</td></tr><tr><td>SPI3_CLK</td><td>6</td><td></td><td></td><td>1/0</td><td>SPI3时钟</td></tr><tr><td>SD1_D3</td><td>7</td><td></td><td></td><td></td><td>SDFM-1通道3数据输入</td></tr><tr><td>EMIF1_A8</td><td>9</td><td></td><td></td><td>0</td><td>外部存储器接口1地址线8</td></tr><tr><td>SD2_D4</td><td>13</td><td></td><td></td><td></td><td>SDFM-2通道4数据输入 TIM-2 捕获/比较通道 2</td></tr><tr><td>TIM2_CH2</td><td>15</td><td></td><td></td><td>0 1/0</td><td>通用输入/输出53</td></tr><tr><td>GPI053</td><td>0、4、8、12</td><td></td><td></td><td></td><td>ential</td></tr><tr><td>EQEP1_INDEX</td><td>1</td><td></td><td></td><td></td><td>eQEP-1索引</td></tr><tr><td>SPI3_NCS</td><td>6</td><td>97</td><td></td><td>1/0</td><td>SPI3 外设发送使能</td></tr><tr><td>SD1_C3</td><td>7</td><td></td><td></td><td>1</td><td>SDFM-1通道3时钟输入</td></tr><tr><td>EMIF1_A9</td><td>9</td><td></td><td></td><td>0 1</td><td>外部存储器接口1地址线9</td></tr><tr><td>SD1_C1</td><td>13</td><td></td><td></td><td>0</td><td>SDFM-1通道1时钟输入 TIM-2 比较输出反相通道 2</td></tr><tr><td>TIM2_CH2N</td><td>15</td><td></td><td></td><td></td><td></td></tr><tr><td>GPI054</td><td>0、4、8、12 1</td><td></td><td></td><td>1/0</td><td>通用输入/输出54</td></tr><tr><td>SPI1_SIMO</td><td>5</td><td></td><td></td><td>1/0</td><td>SPI1外设输入，控制器输出</td></tr><tr><td>EQEP2_A</td><td></td><td></td><td></td><td></td><td>eQEP-2输入A</td></tr><tr><td>UART2_TX</td><td>6</td><td>98</td><td></td><td></td><td>UART2发送数据</td></tr><tr><td>SD1_D4</td><td>7</td><td></td><td></td><td></td><td>SDFM-1通道4数据输入</td></tr><tr><td>EMIF1_A10</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1地址线10</td></tr><tr><td>SD1_C2</td><td>13</td><td></td><td></td><td></td><td>SDFM-1通道2时钟输入</td></tr><tr><td>TIM2_CH4</td><td>15</td><td></td><td></td><td>0</td><td>TIM-2 捕获/比较通道4</td></tr><tr><td>GPI055</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出55</td></tr><tr><td>SPI1_SOMI</td><td>1</td><td></td><td>yotFmanzer</td><td>1/0</td><td>SPI1外设输出，控制器输入</td></tr><tr><td></td><td>3</td><td></td><td></td><td></td><td></td></tr><tr><td>EPWM16_B</td><td>5</td><td></td><td></td><td></td><td>ePWM-16 输出B eQEP-2输入B</td></tr><tr><td>EQEP2_B</td><td></td><td></td><td></td><td></td><td>UART2接收数据</td></tr><tr><td>UART2_RX</td><td>6</td><td></td><td></td><td></td><td></td></tr><tr><td>SD1_C4</td><td></td><td></td><td></td><td></td><td>SDFM-1通道4时钟输入 外部存储器接口1数据线0</td></tr><tr><td>EMIF1_D0</td><td></td><td></td><td></td><td>0</td><td></td></tr><tr><td>SD1_C3</td><td></td><td></td><td></td><td></td><td>SDFM-1通道3时钟输入</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI056</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出56</td></tr><tr><td>SPI1_CLK</td><td>1</td><td></td><td>1/0</td><td>SPI1时钟</td><td></td></tr><tr><td>EPWM17_A</td><td>3</td><td></td><td></td><td>0</td><td>ePWM-17输出A</td></tr><tr><td>EQEP2_STROBE</td><td>5</td><td></td><td></td><td>1/0</td><td>eQEP-2 Strobe</td></tr><tr><td>TIM2_CH3</td><td>6</td><td></td><td></td><td>0</td><td>TIM-2 捕获/比较通道3</td></tr><tr><td>SD2_D1</td><td>7</td><td>101</td><td></td><td>1</td><td>SDFM-2通道1数据输入</td></tr><tr><td>EMIF1_D1</td><td>9</td><td></td><td></td><td>0</td><td>外部存储器接口1数据线1</td></tr><tr><td>I2C1_SDA</td><td>10</td><td></td><td></td><td>1/0</td><td>I2C-1开漏双向数据</td></tr><tr><td>UART3_TX</td><td>11</td><td></td><td></td><td>0</td><td>UART3发送数据</td></tr><tr><td>SD1_C4</td><td>13</td><td></td><td></td><td>1</td><td>SDFM-1通道4时钟输入</td></tr><tr><td>GPI057</td><td>0、4、8、12</td><td></td><td></td><td>1/0 1/0</td><td>通用输入/输出57 ndential</td></tr><tr><td>SPI1_NCS</td><td>1</td><td></td><td></td><td></td><td>SPI1外设发送使能</td></tr><tr><td>EPWM17_B</td><td>3</td><td></td><td></td><td>0</td><td>ePWM-17输出 B</td></tr><tr><td>EQEP2_INDEX</td><td>5</td><td>102</td><td></td><td></td><td>eQEP-2索引</td></tr><tr><td>TIM2_CH3N</td><td>6</td><td></td><td></td><td>0</td><td>TIM-2 比较反向通道3</td></tr><tr><td>SD2_C1</td><td>7</td><td></td><td></td><td></td><td>SDFM-2通道1时钟输入</td></tr><tr><td></td><td></td><td></td><td></td><td></td><td>外部存储漏双接1数据线2</td></tr><tr><td>E2MI_1LC02</td><td>910</td><td></td><td></td><td></td><td></td></tr><tr><td>UART3_RX</td><td>11</td><td></td><td></td><td></td><td>UART3接收数据</td></tr><tr><td>SD3_D3</td><td>13</td><td></td><td></td><td></td><td>SDFM-3通道3数据输入</td></tr><tr><td>GPI058</td><td>0、4、8、12</td><td></td><td>NotFnal2k</td><td>/0</td><td>通用输入/输出58</td></tr><tr><td>SPI1_SIMO</td><td>1</td><td></td><td></td><td>1/0</td><td>SPI1外设输入，控制器输出</td></tr><tr><td>EPWM8_A</td><td>3</td><td></td><td></td><td>0</td><td>ePWM-8输出A</td></tr><tr><td>OUTPUTXBAR1</td><td>5</td><td></td><td></td><td>0</td><td>输出X-BAR 输出1</td></tr><tr><td>SPI2_CLK</td><td>6</td><td></td><td></td><td>1/0</td><td>SPI2时钟</td></tr><tr><td>SD2_D2</td><td></td><td></td><td>52</td><td></td><td>SDFM-2通道2数据输入</td></tr><tr><td>EMIF1_D3</td><td></td><td></td><td></td><td>0</td><td>外部存储器接口1数据线3</td></tr><tr><td>CAN1_RX</td><td></td><td></td><td>1</td><td></td><td>CAN1接收</td></tr><tr><td>SD2_C2</td><td></td><td></td><td></td><td></td><td>SDFM-2通道2时钟输入</td></tr><tr><td>SPI1_SIMO</td><td>15</td><td></td><td>/0</td><td></td><td>SPI1外设输入，控制器输出</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI059</td><td>0、4、8、12</td><td rowspan="9"></td><td rowspan="9">53 54</td><td rowspan="9">1/0</td><td>通用输入/输出59</td><td></td></tr><tr><td>EPWM5_A 1</td><td>0</td><td>ePWM-5输出A</td><td></td></tr><tr><td>EPWM8_B 3</td><td>0</td><td></td><td>ePWM-8输出B</td></tr><tr><td>OUTPUTXBAR2 5</td><td></td><td>0</td><td>输出 X-BAR 输出2</td></tr><tr><td>SPI2_NCS</td><td>6</td><td>1/0</td><td>SPI2 外设发送使能</td></tr><tr><td>SD2_C2</td><td>104 7</td><td></td><td>SDFM-2通道2时钟输入</td></tr><tr><td>EMIF1_D4</td><td>9</td><td>0</td><td>外部存储器接口1数据线4</td></tr><tr><td>CAN1_TX</td><td>11</td><td>0</td><td>CAN1发送</td></tr><tr><td>SD2_C3 13</td><td></td><td>1</td><td>SDFM-2通道3时钟输入</td></tr><tr><td>SPI1_SOMI</td><td>15</td><td rowspan="9">105 Emakze</td><td rowspan="9"></td><td rowspan="9"></td><td>1/0</td><td></td></tr><tr><td>GPI060</td><td>0、4、8、12</td><td>1/0</td><td>通用输入/输出60</td></tr><tr><td>EPWM3_B 1</td><td></td><td>0 0</td><td>ePWM-3输出 B 输出 X-BAR输出3</td></tr><tr><td>OUTPUTXBAR3</td><td>5</td><td>1/0</td><td>SPI2 外设输入，控制器输出</td></tr><tr><td>SPI2_SIMO</td><td>6</td><td></td><td></td></tr><tr><td>SD2_D3</td><td>7</td><td>0</td><td>SDFM-2通道3数据输入</td></tr><tr><td>EMIF1_D5</td><td>9</td><td></td><td>外部存储器接口1数据线5</td></tr><tr><td>SD2_C4</td><td>13</td><td></td><td>SDFM-2通道4时钟输入</td></tr><tr><td>SPI1_CLK</td><td>15</td><td></td><td>SPI1时钟</td></tr><tr><td>GPI061</td><td></td><td></td><td></td><td>通用输入/输出61</td><td></td></tr><tr><td></td><td>0、4、8、12</td><td></td><td></td><td></td><td>ePWM-17输出B</td></tr><tr><td>EPWM17_B</td><td>1</td><td></td><td></td><td></td><td>输出X-BAR 输出4</td></tr><tr><td>OUTPUTXBAR4</td><td>5</td><td>107</td><td></td><td>1/0</td><td>SPI2 外设输出，控制器输入</td></tr><tr><td>SPI2_SOMI</td><td>6</td><td></td><td></td><td></td><td>SDFM-2通道3时钟输入</td></tr><tr><td>SD2_C3</td><td>7</td><td></td><td></td><td>0</td><td>外部存储器接口1数据线6</td></tr><tr><td>EMIF1_D6</td><td>9</td><td></td><td></td><td></td><td>CAN1接收</td></tr><tr><td>CAN1_RX</td><td>14</td><td></td><td></td><td>1/0</td><td>SPI1 外设发送使能</td></tr><tr><td>SPI1_NCS</td><td>15</td><td></td><td></td><td></td><td></td></tr></table>

NO

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI062</td><td>0、4、8、12</td><td rowspan="10"></td><td rowspan="10"></td><td>1/0</td><td>通用输入/输出62</td></tr><tr><td>UART1_RX</td><td></td><td></td><td>UART1接收数据</td></tr><tr><td>EQEP3_A</td><td></td><td></td><td>eQEP-3输入A</td></tr><tr><td>CAN1_RX</td><td></td><td></td><td>CAN1接收</td></tr><tr><td>SD2_D4</td><td></td><td></td><td>SDFM-2通道4数据输入</td></tr><tr><td>EMIF1_D7</td><td>9</td><td>0</td><td>外部存储器接口1数据线7</td></tr><tr><td>UART3_RX</td><td>11</td><td></td><td>UART3接收数据</td></tr><tr><td>EMIF1_CRLE</td><td>13</td><td>0</td><td>EMIF1片选和命令使能信号</td></tr><tr><td>CAN1_TX</td><td>14</td><td>0</td><td>CAN1发送</td></tr><tr><td>GPI063</td><td>0、4、8、12</td><td>1/0</td><td>通用输入/输出63</td></tr><tr><td>UART1_TX</td><td></td><td></td><td>0</td><td>UART1发送数据</td></tr><tr><td>EPWM9_A</td><td>1 3</td><td></td><td></td><td>enal</td></tr><tr><td></td><td>5</td><td></td><td></td><td></td></tr><tr><td>EQEP3_B</td><td>6</td><td></td><td>0</td><td>CAN1发送</td></tr><tr><td>CAN1_TX SD2_C4</td><td>7</td><td>109</td><td></td><td>SDFM-2通道4时钟输入</td></tr><tr><td></td><td></td><td></td><td>O</td><td></td></tr><tr><td>EMIF1_RNW</td><td>9</td><td></td><td></td><td>外部存储器接口1读信号 (非写信号)</td></tr><tr><td>EMIF1_BA0</td><td>10</td><td></td><td></td><td>外部存储器接口1bank address 0</td></tr><tr><td>UART3_TX</td><td>11</td><td></td><td></td><td>UART3发送数据</td></tr><tr><td>SD1_D1</td><td>13</td><td></td><td>1/0</td><td>SDFM-1通道1数据输入</td></tr><tr><td>SPI2_SIMO</td><td>15</td><td></td><td></td><td>SPI2外设输入，控制器输出</td></tr><tr><td>GPI064</td><td>0、4、8、12 tFihah2g</td><td></td><td>1/0</td><td>通用输入/输出64</td></tr><tr><td>EPWM9_B</td><td>3</td><td></td><td>O</td><td>ePWM-9输出B</td></tr><tr><td>EQEP3_STROBE</td><td>5</td><td></td><td>1/0</td><td>eQEP-3 Strobe</td></tr><tr><td>UART1_RX</td><td>6</td><td>59</td><td></td><td>UART1接收数据</td></tr><tr><td>EMIF1_WAIT</td><td>9</td><td></td><td>0</td><td>外部存储器接口1异步 SRAM 等待信号</td></tr><tr><td>EMIF1_BA1</td><td>10</td><td></td><td>0</td><td>外部存储器接口1bank address1</td></tr><tr><td>SD1_C1</td><td>13</td><td></td><td>1</td><td>SDFM-1通道1时钟输入</td></tr><tr><td>SPI2_SOMI</td><td>15</td><td></td><td>/0</td><td>SPI2外设输出，控制器输入</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI065</td><td rowspan="5">0、4、8、12 3</td><td rowspan="5">111 60</td><td rowspan="5"></td><td>1/0 通用输入/输出65 ePWM-10输出A</td><td></td></tr><tr><td>EPWM10_A</td><td>0 eQEP-3索引</td><td></td></tr><tr><td>EQEP3_INDEX 5</td><td>一</td><td></td></tr><tr><td>UART1_TX</td><td>0</td><td>UART1发送数据</td></tr><tr><td>EMIF1_WEn</td><td>0 1</td><td>外部存储器接口1写使能 SDFM-1通道2数据输入</td></tr><tr><td>SD1_D2</td><td>13 15 0、4、8、12</td><td rowspan="6"></td><td rowspan="6">61</td><td>1/0 1/0</td><td>ential</td></tr><tr><td>SPI2_CLK</td><td></td><td>SPI2时钟 通用输入/输出66</td><td></td></tr><tr><td>GPI066</td><td></td><td>一</td><td>eQEP-6输入B</td></tr><tr><td>EQEP6_B EPWM10_B</td><td></td><td>0</td><td>ePWM-10输出B</td></tr><tr><td>I2C2_SDA</td><td>112</td><td>1/0</td><td>I2C-2开漏双向数据 外部存储器接口1地址线12</td></tr><tr><td>EMIF1_A12</td><td></td><td></td><td>0</td><td></td></tr><tr><td></td><td>7 9</td><td rowspan="6"></td><td rowspan="6"></td><td>0 1</td><td></td></tr><tr><td>EMIF1_OEn</td><td></td><td></td><td>外部存储器接口1输出使能</td></tr><tr><td>SD1_C2</td><td>13 15</td><td>1/0</td><td>SDFM-1通道2时钟输入 SPI2外设发送使能</td></tr><tr><td>SPI2_NCS</td><td>0、4、8、12</td><td>1/0</td><td>通用输入/输出67</td></tr><tr><td>GPI067</td><td>132</td><td></td><td>ePWM-1输出A</td></tr><tr><td>EPWM1_A</td><td>1 3 5</td><td rowspan="5"></td><td rowspan="5"></td><td></td><td>ePWM-17输出A</td></tr><tr><td>EPWM17_A</td><td></td><td></td><td>LIN-2发送</td></tr><tr><td>LIN2_TX SD1_D3</td><td>13 0、4、8、12</td><td></td><td>SDFM-1通道3数据输入</td></tr><tr><td>GPI068</td><td></td><td>1/0</td><td>通用输入/输出68</td></tr><tr><td></td><td></td><td>0</td><td></td></tr><tr><td>EPWM1_B</td><td>1 3</td><td rowspan="5"></td><td rowspan="5">AotNah</td><td></td><td>ePWM-1输出 B</td><td></td></tr><tr><td>EPWM17_B</td><td></td><td></td><td>0 ePWM-17输出B</td><td></td></tr><tr><td>LIN2_RX</td><td>5</td><td></td><td></td><td>LIN-2接收</td></tr><tr><td>SD1_C3</td><td></td><td>一</td><td></td><td>SDFM-1通道3时钟输入</td></tr><tr><td></td><td>13</td><td></td><td>1/0</td><td></td></tr><tr><td>GPI069</td><td rowspan="5"></td><td rowspan="5">134</td><td rowspan="5"></td><td></td><td>通用输入/输出69</td><td></td></tr><tr><td>EMIF1_D15</td><td></td><td>0</td><td>外部存储器接口1数据线15</td></tr><tr><td>EPWM11_A</td><td>75</td><td>0</td><td>ePWM-11输出A</td></tr><tr><td>I2C2_SCL</td><td>1/0</td><td>I2C-2开漏双向时钟</td><td></td></tr><tr><td>SD1_D4 13</td><td>1</td><td>1/0</td><td>SDFM-1通道4数据输入 SPI3 外设输入，控制器输出</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>GPI070</td><td>0、4、8、12</td><td rowspan="10"></td><td rowspan="10"></td><td>1/0</td><td>通用输入/输出70</td></tr><tr><td>EMIF1_D14</td><td>2</td><td>0</td><td>外部存储器接口1数据线14</td></tr><tr><td>EPWM11_B</td><td>3</td><td>0</td><td>ePWM-11输出 B</td></tr><tr><td>CAN1_RX</td><td>5</td><td></td><td>CAN1接收</td></tr><tr><td>UART2_TX</td><td>6</td><td>0</td><td>UART2发送数据</td></tr><tr><td>UART4_TX</td><td>7</td><td>0</td><td>UART4发送数据</td></tr><tr><td>CANFD1_RX</td><td>9</td><td></td><td>CAN2接收</td></tr><tr><td>SD1_C4</td><td>13</td><td>1</td><td>SDFM-1通道4时钟输入</td></tr><tr><td>SPI3_SOMI</td><td>15</td><td>1/0 1/0</td><td>SPI3 外设输出，控制器输入</td></tr><tr><td>GPI071</td><td>0、4、8、12</td><td></td><td></td></tr><tr><td></td><td></td><td rowspan="9"></td><td rowspan="9"></td><td></td><td>通用输入/输出71</td></tr><tr><td>EMIF1_D13</td><td>2</td><td>0 0</td><td>110</td></tr><tr><td>EPWM12_A</td><td>3</td><td>0</td><td>ePWM-12输出A</td></tr><tr><td>CAN1_TX</td><td>5</td><td></td><td>CAN1发送</td></tr><tr><td>UART2_RX</td><td>6</td><td></td><td>UART2接收数据</td></tr><tr><td>UART4_RX</td><td>7</td><td>0</td><td>UART4接收数据</td></tr><tr><td>CANFD1_TX</td><td>9</td><td></td><td>CAN2发送</td></tr><tr><td>SD3_D1</td><td>13</td><td></td><td>SDFM-3通道1数据输入</td></tr><tr><td>SPI3_CLK</td><td>15</td><td></td><td>SPI3时钟</td></tr><tr><td>GPI072</td><td>0、4、8、12 tFmalizee</td><td></td><td></td><td>通用输入/输出72</td></tr><tr><td>EQEP6_STROBE</td><td></td><td></td><td></td><td>eQEP-6 Strobe</td></tr><tr><td>EMIF1_D12</td><td>1</td><td></td><td></td><td>外部存储器接口1数据线12</td></tr><tr><td>EPWM12_B</td><td>2</td><td></td><td>O</td><td>ePWM-12输出 B</td></tr><tr><td></td><td>3</td><td></td><td>0</td><td>输出 X-BAR输出8</td></tr><tr><td>OUTPUTXBAR8</td><td>5</td><td>80</td><td>0</td><td>UART3发送数据</td></tr><tr><td>UART3_TX</td><td>6</td><td></td><td></td><td>CAN3接收</td></tr><tr><td>CANFD2_RX</td><td>9</td><td></td><td></td><td></td></tr><tr><td>SD3_C1</td><td>13</td><td></td><td>0</td><td>SDFM-3通道1时钟输入</td></tr><tr><td>CANFD1_TX</td><td>14</td><td></td><td>0</td><td>CAN2发送</td></tr><tr><td>SPI3_NCS</td><td>15</td><td></td><td>1/0</td><td>SPI3外设发送使能</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI073</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出73</td></tr><tr><td>EQEP6_INDEX</td><td>1</td><td></td><td></td><td></td><td>eQEP-6索引</td></tr><tr><td>EMIF1_D11</td><td>2</td><td></td><td></td><td>0</td><td>外部存储器接口1数据线11</td></tr><tr><td>XCLKOUT1</td><td>3</td><td></td><td></td><td>0</td><td>外部时钟输出。此引脚输出设备内部选定时钟信号的分频 版本 enta</td></tr><tr><td>OUTPUTXBAR6</td><td>5</td><td></td><td></td><td>0</td><td>输出X-BAR 输出6</td></tr><tr><td>UART3_RX</td><td>6</td><td>140</td><td>81</td><td></td><td>UART3接收数据</td></tr><tr><td>EPWM5_B</td><td>7</td><td></td><td></td><td>0</td><td>ePWM-5输出B</td></tr><tr><td>CANFD2_TX</td><td>9</td><td></td><td></td><td>0</td><td>CAN3发送</td></tr><tr><td>SD4_D4</td><td>10</td><td></td><td></td><td>0</td><td>SDFM-4通道4数据输</td></tr><tr><td>SD2_D2</td><td>13</td><td></td><td></td><td></td><td></td></tr><tr><td>CANFD1_RX</td><td>14</td><td></td><td></td><td>一</td><td>CAN2接收</td></tr><tr><td>GPI074</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出74</td></tr><tr><td>EPWM8_A</td><td>1</td><td></td><td>otFnal2gr1</td><td>0</td><td>ePWM-8输出A</td></tr><tr><td>EMIF1_D10</td><td>2</td><td></td><td></td><td>0</td><td>外部存储器接口1数据线10</td></tr><tr><td>TIM1_CH1</td><td>3</td><td>141</td><td></td><td>O</td><td>TIM-1 捕获/比较通道1</td></tr><tr><td></td><td>6</td><td></td><td></td><td></td><td>eQEP-5输入A</td></tr><tr><td>EQEP5_A</td><td>9</td><td></td><td></td><td></td><td>CAN2发送</td></tr><tr><td>CANFD1_TX</td><td>10</td><td></td><td></td><td></td><td>SDFM-1通道4数据输入</td></tr><tr><td>SD1_D4</td><td>13</td><td></td><td></td><td></td><td>SDFM-2通道2时钟输入</td></tr><tr><td>SD2_C2 GPI075</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出75</td></tr><tr><td></td><td>1</td><td></td><td></td><td>O</td><td>ePWM-8输出B</td></tr><tr><td>EPWM8_B</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1数据线9</td></tr><tr><td>EMIF1_D9</td><td>3</td><td></td><td></td><td></td><td></td></tr><tr><td>TIM1_CH1N</td><td></td><td></td><td></td><td>0</td><td>TIM-1 比较输出反相通道1</td></tr><tr><td>EQEP5_B</td><td>6</td><td></td><td></td><td></td><td>eQEP-5输入B</td></tr><tr><td>SPI4_CLK</td><td></td><td></td><td></td><td>1/0</td><td>SPI4时钟</td></tr><tr><td>CANFD1_RX</td><td></td><td></td><td></td><td></td><td>CAN2接收</td></tr><tr><td>CLB_OUTPUTXBAR8</td><td></td><td></td><td>0</td><td></td><td>CLB 输出X-BAR 输出8</td></tr><tr><td>SD2_D3</td><td></td><td></td><td></td><td></td><td>SDFM-2通道3数据输入</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI076</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出76</td></tr><tr><td>EPWM9_A</td><td>1</td><td></td><td></td><td>0</td><td>ePWM-9 输出A</td></tr><tr><td>EMIF1_D8</td><td>2</td><td></td><td></td><td>0</td><td>外部存储器接口1数据线8</td></tr><tr><td>TIM1_CH2</td><td>3</td><td></td><td></td><td>0</td><td>TIM-1 捕获/比较通道 2</td></tr><tr><td>UART4_TX</td><td>5</td><td>143</td><td></td><td>0</td><td>UART4发送数据</td></tr><tr><td>EQEP5_STROBE</td><td>6</td><td></td><td></td><td>1/0</td><td>eQEP-5 Strobe</td></tr><tr><td>SD3_C1</td><td>7</td><td></td><td></td><td>0</td><td>SDFM-3通道1时钟输入</td></tr><tr><td>SD4_D4</td><td>9</td><td></td><td></td><td>0</td><td>SDFM-4通道4数据输入</td></tr><tr><td>SD2_C3</td><td>13</td><td></td><td></td><td>一</td><td>SDFM-2通道3时钟输入</td></tr><tr><td>GPI077</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出77 ential</td></tr><tr><td>EPWM9_B</td><td>1</td><td></td><td></td><td>0</td><td>ePWM-9输出B</td></tr><tr><td>EMIF1_D7</td><td>2</td><td></td><td></td><td>0</td><td>外部存储器接口1数据线7</td></tr><tr><td>TIM1_CH2N</td><td>3</td><td></td><td></td><td>0</td><td>TIM-1 比较输出反相通道 2</td></tr><tr><td>UART4_RX</td><td>5</td><td>144</td><td></td><td>一</td><td>UART4接收数据</td></tr><tr><td>EQEP5_INDEX</td><td>6</td><td></td><td></td><td></td><td>eQEP-5索引</td></tr><tr><td>SD3_D1</td><td>7</td><td></td><td></td><td>0</td><td>SDFM-3通道1数据输入</td></tr><tr><td>SD1_D4</td><td>9</td><td></td><td></td><td></td><td>SDFM-1通道4数据输入</td></tr><tr><td>SD2_D4</td><td>13</td><td></td><td></td><td></td><td>SDFM-2通道4数据输入</td></tr><tr><td>GPI078</td><td>0、4、8、12</td><td></td><td></td><td></td><td>通用输入/输出78</td></tr><tr><td>EPWM10_A</td><td>1</td><td></td><td>0</td><td></td><td>ePWM-10输出A</td></tr><tr><td>EMIF1_D6</td><td>2</td><td></td><td></td><td>0</td><td>外部存储器接口1数据线6</td></tr><tr><td>TIM1_CH3</td><td>3</td><td>145</td><td></td><td>0</td><td>TIM-1 捕获/比较通道3</td></tr><tr><td>EQEP2_A</td><td>6</td><td></td><td></td><td></td><td>eQEP-2输入A</td></tr><tr><td>SD3_C2</td><td>7</td><td></td><td></td><td>0</td><td>SDFM-3通道2时钟输入</td></tr><tr><td>SD4_D4</td><td>10</td><td></td><td></td><td>0</td><td>SDFM-4通道4数据输入</td></tr><tr><td>SD2_C4</td><td>13</td><td></td><td></td><td>一</td><td>SDFM-2通道4时钟输入</td></tr><tr><td>GPI079</td><td></td><td></td><td></td><td>1/0</td><td>通用输入/输出79</td></tr><tr><td>EPWM10_B</td><td></td><td></td><td></td><td>0</td><td>ePWM-10输出B</td></tr><tr><td>EMIF1_D5</td><td></td><td></td><td></td><td>0</td><td>外部存储器接口1数据线5</td></tr><tr><td>TIM1_CH3N</td><td>3</td><td>146</td><td></td><td>0</td><td>TIM-1 比较输出反相通道3</td></tr><tr><td>ERRORSTS</td><td>5</td><td></td><td></td><td>0</td><td>错误状态输出。此信号需要外部下拉电阻</td></tr><tr><td>EQEP2_B</td><td>6</td><td></td><td></td><td>一</td><td>eQEP-2输入B</td></tr><tr><td>SD3_D2</td><td>7</td><td></td><td></td><td>0</td><td>SDFM-3通道2数据输入</td></tr><tr><td>SD2_D1</td><td>13</td><td></td><td></td><td>一</td><td>SDFM-2通道1数据输入</td></tr><tr><td>GPI080</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出80</td></tr><tr><td></td><td></td><td>148</td><td>83</td><td></td><td></td></tr><tr><td>EPWM11_A</td><td>1</td><td></td><td></td><td>0</td><td>ePWM-11输出A</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>EMIF1_D4</td><td>2 3</td><td rowspan="6"></td><td rowspan="6"></td><td>0 0</td><td>外部存储器接口1数据线4</td></tr><tr><td>TIM1_CH4</td><td>0</td><td>TIM-1捕获/比较通道4</td></tr><tr><td>ERRORSTS</td><td></td><td>错误状态输出。此信号需要外部下拉电阻</td></tr><tr><td>EQEP2_STROBE</td><td></td><td>eQEP-2 Strobe</td></tr><tr><td>SD3_C3</td><td></td><td>SDFM-3通道3时钟输入</td></tr><tr><td>SD1_D4</td><td>0 一</td><td>SDFM-1通道4数据输入</td></tr><tr><td>SD2_C1</td><td rowspan="6">10 13 0、4、8、12</td><td rowspan="6"></td><td rowspan="6">0 0</td><td>一 1/0</td><td>SDFM-2通道1时钟输入</td></tr><tr><td>GPI081</td><td>通用输入/输出81</td><td></td></tr><tr><td>EPWM11_B</td><td></td><td>ePWM-11输出B</td></tr><tr><td>EMIF1_D3</td><td>149</td><td></td></tr><tr><td>TIM1_BKIN</td><td></td><td>TIM-1刹车输入</td></tr><tr><td>EQEP2_INDEX</td><td></td><td>eQEP-2索引</td></tr><tr><td>SD3_D3</td><td>6 7</td><td rowspan="6"></td><td rowspan="6"></td><td>0 1/0</td><td>SDFM-3通道3数据输入</td></tr><tr><td>GPI082</td><td>0、4、8、12</td><td>通用输入/输出82</td><td></td></tr><tr><td>EPWM12_A</td><td>1 2 150</td><td>0</td><td>ePWM-12输出A</td></tr><tr><td>EMIF1_D2</td><td>3</td><td>0</td><td>外部存储器接口1数据线2</td></tr><tr><td>TIM1_ETR</td><td></td><td></td><td>TIM-1 外部触发输入</td></tr><tr><td>SD3_C2</td><td>13 0、4、8、12</td><td></td><td>SDFM-3通道2时钟输入 通用输入/输出83</td></tr><tr><td>GPI083 EPWM12_B</td><td rowspan="6">0、4、8、12 3 A0tFinaXze</td><td rowspan="6">151 154</td><td rowspan="7"></td><td>1/0 0 0</td><td></td></tr><tr><td>1 2</td><td>ePWM-12 输出 B</td></tr><tr><td>EMIF1_D1 13</td><td>外部存储器接口1数据线1</td></tr><tr><td>SD3_D2</td><td>SDFM-3通道2数据输入</td></tr><tr><td>GPI084 EPWM12_B</td><td>通用输入/输出84</td></tr><tr><td>1 2</td><td>ePWM-12 输出 B</td></tr><tr><td>EMIF1_D1</td><td></td><td>0 0</td><td>外部存储器接口1数据线1</td></tr><tr><td>EMIF1_CS4n</td><td></td><td></td><td>0</td><td>外部存储器接口1芯片选择4(Chip Select 4)</td></tr><tr><td>UART1_TX</td><td></td><td>85</td><td>一</td><td>UART1发送数据</td></tr><tr><td>EQEP6_A</td><td></td><td></td><td>0</td><td>eQEP-6输入A</td></tr><tr><td>SD3_D2</td><td>10</td><td></td><td>/0</td><td>SDFM-3通道2数据输入 TRACE数据0</td></tr><tr><td>TRACEDO</td><td>11</td><td></td><td>0</td><td>UART3发送数据</td></tr><tr><td>UART3_TX</td><td>13</td><td></td><td>0</td><td>SDFM-3通道2时钟输入</td></tr><tr><td>SD3_C2 GPI085</td><td>0、4、8、12</td><td></td><td>1/0</td><td>通用输入/输出85</td></tr><tr><td></td><td>1</td><td>86</td><td>0</td><td>ePWM-13输出A</td></tr><tr><td>EPWM13_A</td><td></td><td>155</td><td></td><td>外部存储器接口1数据线0</td></tr><tr><td>EMIF1_D0</td><td>2</td><td></td><td>0</td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td></tr><tr><td>UART1_RX</td><td>5</td><td></td><td>1</td><td>UART1接收数据</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/Z</td><td>说明</td></tr><tr><td>EQEP6_B</td><td>6</td><td></td><td></td><td></td><td>eQEP-6输入B</td></tr><tr><td>SD3_D1</td><td>7</td><td></td><td></td><td></td><td>SDFM-3通道1数据输入</td></tr><tr><td>TRACED1</td><td>10</td><td></td><td></td><td>0</td><td>TRACE数据1</td></tr><tr><td>UART3_RX</td><td>11</td><td></td><td></td><td></td><td>UART3接收数据</td></tr><tr><td>SD3_D3</td><td>13</td><td></td><td></td><td>0</td><td>SDFM-3通道3数据输入</td></tr><tr><td>GPI086</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出86</td></tr><tr><td>EPWM13_B</td><td>1</td><td></td><td></td><td></td><td>ePWM-13 输出B dential</td></tr><tr><td>EMIF1_A13</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1地址线13</td></tr><tr><td>EMIF1_CAS</td><td>3</td><td>156</td><td></td><td></td><td>外部存储器接口1列地址选</td></tr><tr><td>UART2_TX</td><td>5</td><td></td><td></td><td></td><td>UART2发送数据</td></tr><tr><td>EQEP6_STROBE</td><td>6</td><td></td><td></td><td>1/0</td><td>eQEP-6 Strobe</td></tr><tr><td>TRACED2</td><td>10</td><td></td><td></td><td>0</td><td>TRACE数据2</td></tr><tr><td>SD3_C3</td><td>13</td><td></td><td></td><td>0</td><td>SDFM-3通道3时钟输入</td></tr><tr><td>GPI087</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出87</td></tr><tr><td>EPWM14_A</td><td>1</td><td></td><td></td><td></td><td>ePWM-14输出A otFnantet</td></tr><tr><td>EMIF1_A14</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1地址线14</td></tr><tr><td>EMIF1_RAS</td><td>3</td><td>157</td><td></td><td></td><td>外部存储器接口1行地址选通信号</td></tr><tr><td>UART2_RX</td><td>5</td><td></td><td></td><td></td><td>UART2接收数据</td></tr><tr><td>EQEP6_INDEX</td><td>6</td><td></td><td></td><td></td><td>eQEP-6索引</td></tr><tr><td>TRACED3</td><td>10</td><td></td><td></td><td></td><td>TRACE数据3</td></tr><tr><td>SD3_D4</td><td>13</td><td></td><td></td><td>0</td><td>SDFM-3通道4数据输入</td></tr><tr><td>GPI088</td><td>0、4、8、12</td><td></td><td></td><td>/0</td><td>通用输入/输出88</td></tr><tr><td>EPWM14_B</td><td>1</td><td></td><td></td><td></td><td>ePWM-14输出B</td></tr><tr><td></td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1地址线15</td></tr><tr><td>EMIF1_A15</td><td></td><td></td><td>0</td><td></td><td>外部存储器接口1字节0输入/输出掩码</td></tr><tr><td>EMIF1_DQM0</td><td>3</td><td></td><td></td><td></td><td></td></tr><tr><td>QSPI_NCS</td><td>5</td><td></td><td></td><td>1/0 0</td><td>QSPI片选</td></tr><tr><td>EMIF1_DQM1 SD3_C4</td><td>9 13</td><td></td><td></td><td></td><td>外部存储器接口1字节1输入/输出掩码 SDFM-3通道4时钟输入</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI089</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出89</td></tr><tr><td>EPWM15_A</td><td>1</td><td></td><td>0 0</td><td></td><td>ePWM-15输出A</td></tr><tr><td>EMIF1_A16</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1地址线16</td></tr><tr><td>EMIF1_DQM1</td><td>3</td><td></td><td>0</td><td></td><td>外部存储器接口1字节1输入/输出掩码</td></tr><tr><td>QSPI_D0</td><td>5</td><td></td><td></td><td>1/0</td><td>QSPI数据0</td></tr><tr><td>UART3_TX</td><td>6</td><td>171</td><td>96</td><td>0</td><td>UART3发送数据</td></tr><tr><td>SD1_D3</td><td>7</td><td></td><td></td><td>1</td><td>SDFM-1通道3数据输入</td></tr><tr><td>EMIF1_CAS</td><td>9</td><td></td><td></td><td>0</td><td>外部存储器接口1列地址选通信</td></tr><tr><td>TRACECLK</td><td>10</td><td></td><td></td><td>0</td><td>TRACE时钟</td></tr><tr><td>SD4_D1</td><td>13</td><td></td><td></td><td>0</td><td>SDFM-4通道1数据输）</td></tr><tr><td>SPI4_NCS</td><td>15</td><td></td><td></td><td>1/0</td><td>SPI4 外设发送使能</td></tr><tr><td>GPI090</td><td>0、4、8、12</td><td></td><td></td><td>1/0 0</td><td>ental</td></tr><tr><td>EPWM15_B</td><td>1</td><td></td><td></td><td>0</td><td>ePWM-15输出 B</td></tr><tr><td>EMIF1_A17</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1地址线17</td></tr><tr><td>QSPI_D1</td><td>5</td><td></td><td></td><td>1/0</td><td>QSPI数据1</td></tr><tr><td>UART3_RX</td><td>6</td><td>172</td><td></td><td></td><td>UART3接收数据</td></tr><tr><td>SD1_C3</td><td>7</td><td></td><td>97</td><td></td><td>SDFM-1通道3时钟输入</td></tr><tr><td>EMIF1_RAS</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1行地址选通信号</td></tr><tr><td>TRACESWO</td><td>10</td><td></td><td></td><td></td><td>TRACE的 SWO 输出</td></tr><tr><td>SD4_C1</td><td>13</td><td></td><td></td><td></td><td>SDFM-4通道1时钟输入</td></tr><tr><td>SPI4_CLK</td><td>15</td><td></td><td></td><td>1/0</td><td>SPI4时钟</td></tr><tr><td>GPI091</td><td>0、4、8、12</td><td></td><td>6tEinaXze</td><td>1/0</td><td>通用输入/输出91</td></tr><tr><td>EPWM16_A</td><td>1</td><td></td><td></td><td>0 0</td><td>ePWM-16输出A</td></tr><tr><td>EMIF1_A18</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1地址线18</td></tr><tr><td></td><td>5</td><td></td><td></td><td>1/0</td><td>QSPI数据2</td></tr><tr><td>QSPI_D2</td><td>6</td><td></td><td></td><td>1/0</td><td>I2C-1开漏双向数据</td></tr><tr><td>I2C1_SDA</td><td></td><td></td><td>98</td><td>0</td><td>SDFM-4通道2数据输入</td></tr><tr><td>SD4_D2</td><td></td><td></td><td></td><td>1/0</td><td>PMBUS开漏双向时钟</td></tr><tr><td>PMBUS_SCL</td><td></td><td></td><td>0</td><td></td><td>CLB输出X-BAR 输出1</td></tr><tr><td>CLB_OUTPUTXBAR1</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>SPI4_SIMO</td><td>15</td><td></td><td></td><td>/0</td><td>SPI4 外设输入，控制器输出</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 176PIN 位置</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>GPI092</td><td>0、4、8、12</td><td>99</td><td>1/0</td><td>通用输入/输出92</td></tr><tr><td>EPWM16_B</td><td rowspan="6"></td><td rowspan="6"></td><td>0</td><td>ePWM-16 输出 B</td></tr><tr><td>EMIF1_A19 2</td><td>0 外部存储器接口1地址线19</td></tr><tr><td></td><td>0 外部存储器接口1bank address1</td></tr><tr><td>EMIF1_BA1 3 QSPI_D3 5</td><td>1/0 QSPI数据3</td></tr><tr><td>/0</td><td>I2C-1开漏双向时钟</td></tr><tr><td>I2C1_SCL 6 SD4_C2</td><td>0</td></tr><tr><td>7 9</td><td></td><td>SDFM-4通道2时钟输入 0</td></tr><tr><td>EMIF1_DQM0</td><td></td><td>PMBUS开漏双向数据</td></tr><tr><td>PMBUS_SDA</td><td></td><td>1/0</td></tr><tr><td>CLB_OUTPUTXBAR2 14</td><td>0</td><td>CLB 输出X-BAR输出2</td></tr><tr><td>SPI4_SOMI 15</td><td>0、4、8、12</td><td>0</td><td>1/0</td><td>通用输入/输出93</td></tr><tr><td>GPI093 EPWM17_A</td><td rowspan="6">2 3</td><td rowspan="10">N0tEnah2</td><td>0</td></tr><tr><td>1</td><td>1/0</td></tr><tr><td></td><td>ePWM-17输出A ePWM-1输出A</td></tr><tr><td>0</td><td>外部存储器接口1bank address 0</td></tr><tr><td>0</td><td>UART4发送数据</td></tr><tr><td>UART4_TX</td><td>175</td><td></td></tr><tr><td>SD4_D3</td><td></td><td>SDFM-4通道3数据输入</td></tr><tr><td>PMBUS_ALERT</td><td></td><td>PMBUS开漏双向警报信号</td></tr><tr><td>CLB_OUTPUTXBAR3</td><td></td><td>CLB 输出 X-BAR输出3</td></tr><tr><td>14 SPI4_CLK 15</td><td>/0 T</td><td>SPI4时钟</td></tr><tr><td>GPI094</td><td>0、4、8、12</td><td>1/0</td><td></td></tr><tr><td></td><td>1 2</td><td>0</td><td>通用输入/输出94</td><td></td></tr><tr><td>EPWM17_B</td><td></td><td>0</td><td>ePWM-17输出 B</td><td></td></tr><tr><td>EPWM1_B</td><td>5 6</td><td></td><td></td><td>ePWM-1输出B</td></tr><tr><td>QSPI_SCLK</td><td></td><td></td><td>1/0</td><td>QSPI时钟</td></tr><tr><td>UART4_RX</td><td></td><td></td><td></td><td>UART4接收数据</td></tr><tr><td>SD4_C3</td><td>7</td><td></td><td>0</td><td>SDFM-4通道3时钟输入</td></tr><tr><td>EMIF1_BA1</td><td></td><td></td><td>0</td><td>外部存储器接口1bank address1</td></tr><tr><td></td><td></td><td></td><td>1/0</td><td>PMBUS 控制信号-目标输入/控制器输出</td></tr><tr><td>PMBUS_CTL</td><td></td><td></td><td></td><td>EMIF1片选和命令使能信号</td></tr><tr><td>EMIF1_CRLE</td><td>14</td><td></td><td>0</td><td></td></tr><tr><td>CLB_OUTPUTXBAR4</td><td></td><td></td><td>0</td><td>CLB 输出X-BAR 输出4</td></tr><tr><td>SPI4_NCS</td><td>15</td><td></td><td>1/0</td><td>SPI4 外设发送使能</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>GPI099</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出99</td></tr><tr><td>EPWM8_A</td><td>3</td><td></td><td></td><td>0</td><td>ePWM-8输出A</td></tr><tr><td>EQEP1_INDEX</td><td>5</td><td>17</td><td></td><td>一</td><td>eQEP-1索引</td></tr><tr><td>SD4_D4</td><td>7</td><td></td><td></td><td>0</td><td>SDFM-4通道4数据输入</td></tr><tr><td>GPI0103</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出103</td></tr><tr><td>EMIF1_BA0</td><td>2</td><td></td><td></td><td>0</td><td>外部存储器接口1bank address 0</td></tr><tr><td>EPWM8_B</td><td>3</td><td></td><td></td><td>0</td><td>ePWM-8 输出B</td></tr><tr><td>EQEP2_INDEX</td><td>5</td><td>126</td><td></td><td>一</td><td>eQEP-2索引</td></tr><tr><td>SPI3_NCS</td><td>6</td><td></td><td></td><td>1/0</td><td>SPI3 外设发送使能</td></tr><tr><td>SD4_C4</td><td>7</td><td></td><td></td><td>0</td><td>SDFM-4通道4时钟输入</td></tr><tr><td>GPI0104</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出104</td></tr><tr><td>I2C1_SDA</td><td>1</td><td></td><td></td><td>1/0</td><td></td></tr><tr><td>EPWM18_A</td><td>2</td><td></td><td></td><td>0</td><td></td></tr><tr><td>EPWM2_A</td><td>3</td><td>147</td><td></td><td>0</td><td>ePWM-2输出A</td></tr><tr><td>EQEP3_A</td><td>5</td><td></td><td></td><td>一</td><td>eQEP-3输入A</td></tr><tr><td>SD3_D1</td><td>6</td><td></td><td></td><td>0</td><td>SDFM-3通道1数据输入</td></tr><tr><td>UART4_TX</td><td>9</td><td></td><td></td><td>0</td><td>UART4发送数据</td></tr><tr><td>GPI0105</td><td>0、4、8、12</td><td></td><td></td><td></td><td>通用输入/输出105</td></tr><tr><td>I2C1_SCL</td><td>1</td><td></td><td></td><td></td><td>I2C-1开漏双向时钟</td></tr><tr><td>EPWM18_B</td><td>2</td><td></td><td></td><td></td><td>ePWM-18输出 B</td></tr><tr><td>EPWM2_B</td><td>3 106</td><td></td><td></td><td>0</td><td>ePWM-2输出 B</td></tr><tr><td>EQEP3_B</td><td>5</td><td></td><td></td><td></td><td>eQEP-3输入B</td></tr><tr><td>SD3_C1</td><td>6</td><td></td><td></td><td>0</td><td>SDFM-3通道1时钟输入</td></tr><tr><td>UART4_RX</td><td>9</td><td></td><td></td><td></td><td>UART4接收数据</td></tr><tr><td>GPI0106</td><td></td><td></td><td></td><td>1/0</td><td>通用输入/输出106</td></tr><tr><td>EPWM16_A</td><td>1</td><td></td><td></td><td>0</td><td>ePWM-16输出A</td></tr><tr><td>EMIF1_A10</td><td></td><td></td><td></td><td>0</td><td>外部存储器接口1地址线10</td></tr><tr><td>EQEP3_STROBE</td><td>20</td><td></td><td></td><td>1/0</td><td>eQEP-3 Strobe</td></tr><tr><td>SD3_D2</td><td></td><td></td><td></td><td>0</td><td>SDFM-3通道2数据输入</td></tr><tr><td>UART3_TX</td><td>9</td><td></td><td></td><td>0</td><td>UART3发送数据</td></tr><tr><td>GPI0133</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出133</td></tr><tr><td>EMIF1_A11</td><td>1 118</td><td></td><td></td><td>0</td><td>外部存储器接口1地址线11</td></tr><tr><td>EPWM9_A</td><td>2</td><td></td><td></td><td>0</td><td>ePWM-9 输出A</td></tr><tr><td>SD2_C2</td><td>7</td><td></td><td></td><td></td><td>SDFM-2通道2时钟输入</td></tr><tr><td>GPI0172</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出172</td></tr><tr><td>EQEP1_STROBE</td><td>1</td><td>11</td><td></td><td>1/0</td><td>eQEP-1 Strobe</td></tr><tr><td>UART2_TX</td><td>3</td><td></td><td>0</td><td></td><td>UART2发送数据</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>EPWM12_A</td><td></td><td></td><td></td><td>0</td><td>ePWM-12输出A</td></tr><tr><td>SPI2_CLK</td><td>5 6</td><td></td><td></td><td>1/0</td><td>SPI2时钟</td></tr><tr><td>SD1_D4</td><td>7</td><td></td><td></td><td>一</td><td>SDFM-1通道4数据输入</td></tr><tr><td>CANFD1_TX</td><td>9</td><td></td><td></td><td>0</td><td>CAN2发送</td></tr><tr><td>EMIF1_RAS</td><td>10 14</td><td></td><td></td><td>0</td><td>外部存储器接口1行地址选通信号</td></tr><tr><td>SPI3_CLK</td><td>0、4、8、12</td><td></td><td></td><td>1/0 1/0</td><td>SPI3时钟 通用输入/输出174</td></tr><tr><td>GPI0174</td><td></td><td></td><td></td><td>0</td><td>sentia</td></tr><tr><td>OUTPUTXBAR1</td><td>1</td><td>159</td><td></td><td>一</td><td>输出 X-BAR 输出1</td></tr><tr><td>EQEP2_A</td><td>2</td><td></td><td></td><td></td><td>eQEP-2输入A</td></tr><tr><td>LIN2_TX</td><td>5</td><td></td><td></td><td>0</td><td>LIN-2发送</td></tr><tr><td>SPI2_SIMO</td><td>6</td><td></td><td></td><td>1/0</td><td></td></tr><tr><td>SD2_D1</td><td>7</td><td></td><td></td><td></td><td>SDFM-2通道1数据输入</td></tr><tr><td>PMBUS_SCL</td><td>9</td><td></td><td></td><td>1/0</td><td>PMBUS开漏双向时钟</td></tr><tr><td>EMIF1_DQM0</td><td>10</td><td></td><td></td><td>0</td><td>外部存储器接口1字节0输入/输出掩码</td></tr><tr><td>EPWM13_A</td><td>13</td><td></td><td></td><td>0</td><td>ePWM-13输出A</td></tr><tr><td>GPI0175</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出175</td></tr><tr><td>OUTPUTXBAR2</td><td>1</td><td></td><td>nalized</td><td></td><td>输出X-BAR输出2</td></tr><tr><td></td><td>2</td><td></td><td></td><td></td><td></td></tr><tr><td>EQEP2_B</td><td>5</td><td></td><td></td><td></td><td>eQEP-2输入B</td></tr><tr><td>LIN2_RX</td><td>6</td><td></td><td></td><td></td><td>LIN-2接收</td></tr><tr><td>SPI2_SOMI</td><td></td><td></td><td></td><td>1/0</td><td>SPI2 外设输出，控制器输入</td></tr><tr><td>SD2_C1</td><td>7</td><td>153</td><td></td><td></td><td>SDFM-2通道1时钟输入</td></tr><tr><td>PMBUS_SDA</td><td>9</td><td></td><td></td><td>1/0</td><td>PMBUS开漏双向数据</td></tr><tr><td>EMIF1_DQM1</td><td>10</td><td></td><td>0</td><td></td><td>外部存储器接口1字节1输入/输出掩码</td></tr><tr><td></td><td>11</td><td></td><td></td><td></td><td>eQEP-5输入B</td></tr><tr><td>EQEP5_B EPWM13_B</td><td>13</td><td></td><td>0</td><td></td><td>ePWM-13 输出 B</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/Z</td><td>说明</td></tr><tr><td>GPI0176</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出176</td></tr><tr><td>OUTPUTXBAR3</td><td>1</td><td></td><td></td><td></td><td>输出X-BAR输出3</td></tr><tr><td>EQEP2_INDEX</td><td>2</td><td></td><td></td><td></td><td>eQEP-2索引</td></tr><tr><td>OUTPUTXBAR3</td><td>5</td><td></td><td></td><td>0</td><td>输出 X-BAR输出3</td></tr><tr><td>SPI2_CLK</td><td>6</td><td>82</td><td></td><td>1/0</td><td>SPI2时钟</td></tr><tr><td>SD2_D2</td><td>7</td><td></td><td></td><td></td><td>SDFM-2通道2数据输入</td></tr><tr><td>PMBUS_ALERT</td><td>9</td><td></td><td></td><td>1/0</td><td>PMBUS开漏双向警报信号</td></tr><tr><td>EPWM14_A</td><td>13</td><td></td><td></td><td>0</td><td>Epwm-14输出A</td></tr><tr><td>FSITXA_D0</td><td>14</td><td></td><td></td><td>0</td><td>FSITX-A主数据输出</td></tr><tr><td>GPI0177</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出177</td></tr><tr><td>OUTPUTXBAR4</td><td>1</td><td></td><td></td><td>0</td><td>输出X-BAR输出4 ential</td></tr><tr><td>EQEP2_STROBE</td><td>2</td><td></td><td></td><td>1/0</td><td>eQEP-2 Strobe</td></tr><tr><td>OUTPUTXBAR4</td><td>5</td><td>125</td><td></td><td>0</td><td></td></tr><tr><td>SPI2_NCS</td><td>6</td><td></td><td></td><td>1/0</td><td>SPI2外设发送使能</td></tr><tr><td>SD2_C2</td><td>7</td><td></td><td></td><td></td><td>SDFM-2通道2时钟输入</td></tr><tr><td>PMBUS_CTL</td><td>9</td><td></td><td></td><td>1/0</td><td>PMBUS控制信号-目标输入/控制器输出</td></tr><tr><td>EPWM14_B</td><td>13</td><td></td><td></td><td></td><td>ePWM-14输出B</td></tr><tr><td>GPI0178</td><td>0、4、8、12</td><td></td><td>Fnalie</td><td></td><td>通用输入/输出178</td></tr><tr><td>UART1_RX</td><td>1</td><td></td><td></td><td></td><td>UART1接收数据</td></tr><tr><td>EMIF1_CS4n</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1芯片选择4(Chip Select 4)</td></tr><tr><td>UART3_RX</td><td>3</td><td></td><td></td><td></td><td>UART3接收数据</td></tr><tr><td>OUTPUTXBAR5</td><td>5</td><td></td><td></td><td></td><td>输出X-BAR输出5</td></tr><tr><td>EQEP3_A</td><td>6</td><td></td><td></td><td></td><td>eQEP-3输入A</td></tr><tr><td>SD2_D3</td><td></td><td></td><td></td><td></td><td>SDFM-2通道3数据输入</td></tr><tr><td>EMIF1_CS2n</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1芯片选择 2(Chip Select 2)</td></tr><tr><td>EPWM15_A</td><td>13</td><td></td><td></td><td></td><td>ePWM-15输出A</td></tr><tr><td>EMIF1_D12</td><td>14</td><td></td><td></td><td></td><td>外部存储器接口1数据线12</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI0179</td><td>0、4、8、12</td><td></td><td></td><td>/0</td><td>通用输入/输出179</td></tr><tr><td>UART1_TX</td><td>1</td><td></td><td></td><td></td><td>UART1发送数据</td></tr><tr><td>EMIF1_SDCKE</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1SDRAM 时钟使能</td></tr><tr><td>UART3_TX</td><td>3</td><td>73</td><td></td><td></td><td>UART3发送数据</td></tr><tr><td>OUTPUTXBAR6</td><td>5</td><td></td><td></td><td></td><td>输出X-BAR 输出6</td></tr><tr><td>EQEP3_B</td><td>6</td><td></td><td></td><td></td><td>eQEP-3输入B</td></tr><tr><td>SD2_C3</td><td>7</td><td></td><td></td><td></td><td>SDFM-2通道3时钟输入</td></tr><tr><td>EMIF1_CS3n</td><td>9</td><td></td><td></td><td></td><td></td></tr><tr><td>EPWM15_B</td><td>13</td><td></td><td></td><td>0</td><td>ePWM-15输出B</td></tr><tr><td>GPI0180</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出180</td></tr><tr><td>CAN1_RX</td><td>1</td><td></td><td></td><td></td><td>CAN1接收</td></tr><tr><td>EMIF1_CLK</td><td>2</td><td></td><td></td><td></td><td></td></tr><tr><td>CANFD1_RX</td><td>3</td><td></td><td></td><td></td><td>CAN2接收</td></tr><tr><td>OUTPUTXBAR7</td><td>5</td><td></td><td></td><td></td><td>输出X-BAR输出7</td></tr><tr><td>EQEP3_STROBE</td><td>6</td><td>79</td><td></td><td></td><td>eQEP-3 Strobe</td></tr><tr><td>SD2_D4</td><td>7</td><td></td><td></td><td></td><td>SDFM-2通道4数据输入</td></tr><tr><td>EMIF1_CS4n</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1芯片选择4(Chip Select 4)</td></tr><tr><td>EPWM16_A</td><td>13</td><td></td><td></td><td></td><td>ePWM-16输出A</td></tr><tr><td>SPI4_SIMO</td><td>15</td><td></td><td></td><td></td><td>SPI4外设输入，控制器输出</td></tr><tr><td>GPI0181</td><td>0、4、8、12</td><td>W0tFnal2e</td><td></td><td>/</td><td>通用输入/输出181</td></tr><tr><td>CAN1_TX</td><td>1</td><td></td><td></td><td></td><td>CAN1发送</td></tr><tr><td>EMIF1_WEn</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1写使能</td></tr><tr><td>CANFD1_TX</td><td>3</td><td></td><td></td><td></td><td>CAN2发送</td></tr><tr><td>OUTPUTXBAR8</td><td>5</td><td></td><td></td><td></td><td>输出 X-BAR 输出8</td></tr><tr><td>EQEP3_INDEX</td><td>6</td><td></td><td></td><td></td><td>eQEP-3索引</td></tr><tr><td>SD2_C4</td><td>7</td><td></td><td></td><td></td><td>SDFM-2通道4时钟输入</td></tr><tr><td>EMIF1_RNW</td><td>9</td><td></td><td></td><td></td><td>外部存储器接口1读信号 (非写信号)</td></tr><tr><td>I2C1_SDA</td><td></td><td></td><td>o 1/0</td><td></td><td>I2C-1开漏双向数据</td></tr><tr><td>EPWM16_B</td><td></td><td></td><td></td><td></td><td>ePWM-16输出 B</td></tr><tr><td>SPI4_SOMI</td><td>15</td><td></td><td></td><td>1/0</td><td>SPI4外设输出，控制器输入</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/Z</td><td>说明</td></tr><tr><td>GPI0182</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出182</td></tr><tr><td>I2C1_SDA</td><td>1</td><td></td><td>1/0 0</td><td></td><td>I2C-1开漏双向数据</td></tr><tr><td>EMIF1_CS0n</td><td>2</td><td></td><td></td><td></td><td>外部存储器接口1芯片选择0(Chip Select0)</td></tr><tr><td>SPI1_SIMO</td><td>3</td><td></td><td></td><td>1/0</td><td>SPI1外设输入，控制器输出</td></tr><tr><td>EQEP4_A</td><td>5</td><td></td><td></td><td></td><td>eQEP-4输入A</td></tr><tr><td>LIN2_TX</td><td>6</td><td>1166</td><td></td><td>0</td><td>LIN-2发送</td></tr><tr><td>CLB_OUTPUTXBAR1</td><td>7</td><td></td><td></td><td>0</td><td>CLB 输出 X-BAR 输出1</td></tr><tr><td>EMIF1_OEn</td><td>9</td><td></td><td></td><td>0</td><td>外部存储器接口1输出使能</td></tr><tr><td>I2C1_SCL</td><td>10</td><td></td><td></td><td>1/0</td><td>I2C-1开漏双向时钟</td></tr><tr><td>EMIF1_A12</td><td>11</td><td></td><td></td><td>0</td><td></td></tr><tr><td>SPI4_CLK</td><td>15</td><td></td><td></td><td>1/0</td><td>SPI4时钟</td></tr><tr><td>GPI0183</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出183 带有内部上拉电阻器的 JTAG 测试模式选择（TMS）数据接</td></tr><tr><td>TMS</td><td>1</td><td></td><td></td><td>0</td><td>□ ha</td></tr><tr><td>I2C1_SDA</td><td>2</td><td></td><td></td><td>1/0 0</td><td>I2C-1开漏双向数据</td></tr><tr><td>CANFD1_TX</td><td>3</td><td>80</td><td>49</td><td></td><td>CAN2发送</td></tr><tr><td>CAN1_TX</td><td>5</td><td></td><td></td><td></td><td>CAN1发送</td></tr><tr><td>LIN1_TX</td><td>6</td><td></td><td></td><td></td><td>LIN-1发送</td></tr><tr><td>LIN2_TX</td><td>7</td><td></td><td></td><td></td><td>LIN-2发送</td></tr><tr><td>UART1_TX</td><td>9</td><td></td><td></td><td></td><td>UART1发送数据</td></tr><tr><td>CANFD2_TX</td><td>10</td><td></td><td></td><td>0</td><td>CAN3发送</td></tr><tr><td>GPI0184</td><td>0、4、8、12 A16tEinaze</td><td></td><td></td><td>1/0</td><td>通用输入/输出184</td></tr><tr><td>TCK</td><td>1</td><td></td><td></td><td></td><td>带有内部上拉电阻器的JTAG 测试时钟</td></tr><tr><td>I2C1_SCL</td><td>2</td><td></td><td></td><td>1/0</td><td>I2C-1开漏双向时钟</td></tr><tr><td>CANFD1_RX</td><td>3</td><td></td><td></td><td></td><td>CAN2接收</td></tr><tr><td>CAN1_RX</td><td>5</td><td></td><td>50</td><td></td><td>CAN1接收</td></tr><tr><td>LIN1_RX</td><td></td><td></td><td></td><td></td><td>LIN-1接收</td></tr><tr><td>LIN2_RX</td><td></td><td></td><td></td><td></td><td>LIN-2接收</td></tr><tr><td>UART1_RX</td><td></td><td></td><td></td><td></td><td>UART1接收数据</td></tr><tr><td>CANFD2_RX</td><td>10</td><td></td><td></td><td></td><td>CAN3接收</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI0198</td><td rowspan="4">0、4、8、12 1</td><td rowspan="4">26</td><td rowspan="4"></td><td>1/0</td><td>通用输入/输出198</td></tr><tr><td>EQEP1_A</td><td>一</td><td>eQEP-1输入A</td></tr><tr><td>EPWM9_B</td><td>0</td><td>ePWM-9 输出B</td></tr><tr><td>SPI1_SIMO 3</td><td>1/0</td><td>SPI1外设输入，控制器输出</td></tr><tr><td>GPI0199</td><td rowspan="6">0、4、8、12</td><td rowspan="6"></td><td rowspan="6">9</td><td>1/0 1/0</td><td>通用输入/输出199 eQEP-1 Strobe ential</td></tr><tr><td>EQEP1_STROBE 1</td><td>0</td></tr><tr><td>2</td><td>ePWM-17输出A</td></tr><tr><td>EPWM17_A UART2_TX 3</td><td>0 UART2发送数据</td></tr><tr><td>5 6 22</td><td>0 ePWM-12输出A SPI2时钟</td></tr><tr><td>SPI2_CLK</td><td>1/0 一</td></tr><tr><td>SD1_D4</td><td rowspan="6">7</td><td rowspan="6">23</td><td rowspan="6"></td><td></td><td>SDFM-1通道4数据输入</td></tr><tr><td>CANFD1_TX 9</td><td>0 CAN2发送</td></tr><tr><td>10</td><td>0 外部存储器接口1行地址选通信号</td></tr><tr><td>EMIF1_RAS SPI3_CLK</td><td>1/0 SPI3时钟</td></tr><tr><td>14 GPI0200 0、4、8、12</td><td>1/0 通用输入/输出200</td></tr><tr><td>1</td><td>eQEP-1索引</td></tr><tr><td>EQEP1_INDEX EPWM17_B</td><td rowspan="6"></td><td rowspan="6"></td><td rowspan="6">10 NtotFmakzed</td><td></td><td></td></tr><tr><td>2</td><td>ePWM-17输出B</td></tr><tr><td>3</td><td>UART2接收数据</td></tr><tr><td>UART2_RX EPWM12_B 5</td><td>ePWM-12输出B</td></tr><tr><td>SPI2_NCS 6</td><td>SPI2 外设发送使能</td></tr><tr><td></td><td>SDFM-1通道4时钟输入</td></tr><tr><td>SD1_C4 CANFD1_RX</td><td>7 9 0、4、8、12</td><td>1/0</td><td>CAN2接收</td></tr><tr><td>GPI0201</td><td>1</td><td>0</td><td>通用输入/输出201</td></tr><tr><td>OUTPUTXBAR1</td><td>2</td><td>1</td><td>输出 X-BAR输出1</td></tr><tr><td>EQEP2_A</td><td>3</td><td>0</td><td>eQEP-2输入A</td></tr><tr><td>EPWM18_A</td><td></td><td></td><td>ePWM-18输出A</td></tr><tr><td>LIN2_TX</td><td></td><td></td><td>0 LIN-2发送</td><td></td></tr><tr><td>SPI2_SIMO</td><td></td><td></td><td>1/0</td><td>SPI2 外设输入，控制器输出</td></tr><tr><td>SD2_D1</td><td></td><td></td><td>一</td><td>SDFM-2通道1数据输入</td></tr><tr><td>PMBUS_SCL</td><td>9</td><td></td><td>1/0</td><td>PMBUS开漏双向时钟</td></tr><tr><td></td><td></td><td></td><td></td><td></td></tr><tr><td>EPWM13_A</td><td>13</td><td></td><td>0</td><td>ePWM-13输出A</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 176PIN 位置</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>GPI0202 OUTPUTXBAR2</td><td>0、4、8、12 1 2 3 5 25</td><td></td><td>1/0 0 1 0 一 1/0</td><td>通用输入/输出202 输出X-BAR 输出2 eQEP-2输入B ePWM-18输出 B LIN-2接收</td></tr><tr><td>LIN2_RX SPI2_SOMI SD2_C1 PMBUS_SDA EPWM13_B</td><td>6 7 9 13 0、4、8、12</td><td></td><td>一 1/0 0 /0 0</td><td>SPI2外设输出，控制器输入 SDFM-2通道1时钟输入 PMBUS开漏双向数据 ePWM-13输出B 通用输入/输出203 输出X-BAR输出 3 nential</td></tr><tr><td>GPI0203 OUTPUTXBAR3 1 EQEP2_INDEX 2 SPI1_SOMI 3</td><td></td><td></td><td>1 1/0</td><td>eQEP-2索引</td></tr><tr><td>OUTPUTXBAR3 SPI2_CLK</td><td>5 27 6</td><td>11</td><td>0 1/0</td><td>SPI1外设输出，控制器输入 输出 X-BAR输出3</td></tr><tr><td>SD3_D1</td><td>7 9 13 0、4、8、12</td><td></td><td>0 1/0</td><td>SPI2时钟 SDFM-3通道1数据输入</td></tr><tr><td>PMBUS_ALERT EPWM14_A</td><td>tFinalize</td><td></td><td></td><td>PMBUS开漏双向警报信号</td></tr><tr><td>GPI0204</td><td></td><td></td><td></td><td>ePWM-14输出A</td></tr><tr><td>OUTPUTXBAR4</td><td>1</td><td></td><td></td><td>通用输入/输出204</td></tr><tr><td>EQEP2_STROBE</td><td></td><td></td><td></td><td>输出X-BAR 输出4</td></tr><tr><td></td><td>2</td><td></td><td>1/0</td><td>eQEP-2 Strobe</td></tr><tr><td>SPI1_CLK</td><td>3</td><td></td><td>1/0</td><td></td></tr><tr><td></td><td></td><td></td><td></td><td>SPI1时钟</td></tr><tr><td>OUTPUTXBAR4</td><td>5</td><td></td><td>0</td><td></td></tr><tr><td></td><td>28</td><td></td><td></td><td>输出X-BAR输出4</td></tr><tr><td>SPI2_NCS</td><td></td><td></td><td></td><td></td></tr><tr><td></td><td>6</td><td></td><td>1/0 1</td><td>SPI2 外设发送使能</td></tr><tr><td>SD2_C2</td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td>SDFM-2通道2时钟输入</td></tr><tr><td>PMBUS_CTL</td><td>9</td><td></td><td>1/0</td><td>PMBUS 控制信号-目标输入/控制器输出</td></tr><tr><td></td><td></td><td></td><td>0</td><td></td></tr><tr><td>EPWM14_B</td><td>13</td><td></td><td></td><td>ePWM-14 输出B</td></tr><tr><td>GPI0205</td><td>0、4、8、12</td><td></td><td>1/0</td><td>通用输入/输出205</td></tr><tr><td>EQEP1_INDEX</td><td>1</td><td></td><td>一</td><td>eQEP-1索引</td></tr><tr><td></td><td>2</td><td></td><td>0</td><td>ePWM-10输出A</td></tr><tr><td>EPWM10_A</td><td>29</td><td>13</td><td>1/0</td><td></td></tr><tr><td>SPI1_NCS</td><td>3</td><td></td><td></td><td>SPI1外设发送使能</td></tr><tr><td></td><td></td><td></td><td></td><td></td></tr><tr><td>OUTPUTXBAR1 SD1_C3</td><td>11 15</td><td></td><td>0 一</td><td>输出 X-BAR 输出1 SDFM-1通道3时钟输入</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>GPI0206</td><td rowspan="4">0、4、8、12 30</td><td rowspan="4">14</td><td rowspan="4">1/0</td><td></td><td>通用输入/输出206</td></tr><tr><td>EMIF1_A11 1</td><td>0</td><td>外部存储器接口1地址线11</td></tr><tr><td>EPWM10_B 2</td><td>0</td><td>ePWM-10输出B</td></tr><tr><td>EMIF1_WEn 3</td><td>0</td><td>外部存储器接口1写使能</td></tr><tr><td>OUTPUTXBAR2 GPI0207</td><td rowspan="2">11 0、4、8、12 1 2</td><td rowspan="2">55</td><td rowspan="2">36 ahize</td><td rowspan="2">0 1/0 1</td><td>输出X-BAR输出2</td></tr><tr><td></td><td>通用输入/输出207 eQEP-2输入A ePWM-11输出A 外部ePWM同步脉冲 CAN1发送 enta</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI0209 EQEP2_STROBE</td><td rowspan="6">0、4、8、12 2 5</td><td rowspan="6">57</td><td rowspan="6"></td><td>1/0</td><td>通用输入/输出209</td></tr><tr><td>1</td><td>1/0 eQEP-2 Strobe</td></tr><tr><td>0</td><td>ePWM-12输出A</td></tr><tr><td>3</td><td>0 外部存储器接口1数据线14</td></tr><tr><td>1/0</td><td>SPI2 外设输出，控制器输入</td></tr><tr><td>SPI2_SOMI SD4_D2</td><td>38 0</td><td>SDFM-4通道2数据输入</td></tr><tr><td>EPWM12_B</td><td>6 7</td><td>0</td><td>ePWM-12输出B</td></tr><tr><td></td><td>10</td><td>一</td><td>LIN-2接收</td></tr><tr><td>LIN2_RX OUTPUTXBAR5</td><td>11</td><td>0</td><td>输出 X-BAR 输出5</td></tr><tr><td>PMBUS_SDA</td><td></td><td>1/0</td><td>PMBUS开漏双向数据</td></tr><tr><td>GPI0210</td><td rowspan="6">15 0、4、8、12 3</td><td rowspan="6">58</td><td rowspan="6"></td><td>1/0</td><td>通用输入/输出210</td></tr><tr><td>EQEP2_INDEX 1</td><td>一</td><td>eQEP-2索引 dential</td></tr><tr><td>EPWM12_B 2</td><td>0</td><td>ePWM-12输出B</td></tr><tr><td>EMIF1_D15</td><td>0</td><td>外部存储器接口1数据线15</td></tr><tr><td>SD4_C2</td><td>0</td><td>SDFM-4通道2时钟输入</td></tr><tr><td>LIN2_TX</td><td>0</td><td>LIN-2发送</td></tr><tr><td>OUTPUTXBAR6</td><td>10 11</td><td></td><td>0</td><td>输出 X-BAR输出 6</td><td></td></tr><tr><td>PMBUS_SCL</td><td>15</td><td></td><td></td><td></td><td>PMBUS开漏双向时钟</td></tr><tr><td>GPI0211</td><td>0、4、8、12</td><td></td><td></td><td></td><td>通用输入/输出211</td></tr><tr><td>EQEP6_A</td><td>1</td><td>59</td><td>0</td><td></td><td>eQEP-6输入A</td></tr><tr><td>EPWM14_A</td><td>2</td><td></td><td></td><td></td><td>ePWM-14输出A</td></tr><tr><td>SD4_D3</td><td>6</td><td></td><td></td><td>0</td><td>SDFM-4通道3数据输入</td></tr><tr><td>GPI0212</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出212</td></tr><tr><td>EQEP6_B</td><td>1</td><td></td><td></td><td></td><td>eQEP-6输入B</td></tr><tr><td>EPWM14_B</td><td>2</td><td></td><td>0</td><td></td><td>ePWM-14输出 B</td></tr><tr><td>SD4_C3</td><td>6</td><td></td><td></td><td>0</td><td>SDFM-4通道3时钟输入</td></tr><tr><td>GPI0213</td><td>1</td><td></td><td></td><td>1/0</td><td>通用输入/输出213</td></tr><tr><td>EQEP6_STROBE EPWM8_A</td><td>2</td><td></td><td>39</td><td>1/0 0</td><td>eQEP-6 Strobe ePWM-8 输出A</td></tr><tr><td>EMIF1_CLK1</td><td>3</td><td>62</td><td></td><td>0</td><td></td></tr><tr><td></td><td></td><td></td><td>0</td><td></td><td>外部存储器接口1时钟</td></tr><tr><td>SD4_D4</td><td>6</td><td></td><td></td><td></td><td>SDFM-4通道4数据输入</td></tr><tr><td>LIN2_TX</td><td>10</td><td></td><td></td><td>0</td><td>LIN-2发送</td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z</td><td>说明</td></tr><tr><td>GPI0219</td><td rowspan="4">0、4、8、12</td><td rowspan="4">61</td><td rowspan="4"></td><td>1/0</td><td>通用输入/输出219</td></tr><tr><td>EQEP6_INDEX 1</td><td>1</td><td>eQEP-6索引</td></tr><tr><td>EPWM8_B 2</td><td>0</td><td>ePWM-8输出B</td></tr><tr><td>6</td><td>0</td><td>SDFM-4通道4时钟输入</td></tr><tr><td>SD4_C4 GPI0220</td><td rowspan="6">0、4、8、12 2</td><td rowspan="6">123</td><td rowspan="6">68</td><td>/0</td><td>通用输入/输出220</td></tr><tr><td></td><td>0</td><td>ePWM-6输出A ential</td></tr><tr><td>EPWM6_A SPI4_SOMI 3</td><td>1/0</td><td>SPI4 外设输出，控制器输入</td></tr><tr><td>OUTPUTXBAR2 5</td><td>0</td><td>输出X-BAR 输出2</td></tr><tr><td>UART2_TX 6</td><td>0</td><td>UART2发送数据</td></tr><tr><td>CANFD1_TX</td><td>0</td><td>CAN2发送</td></tr><tr><td>PMBUS_ALERT</td><td>7 15</td><td rowspan="6">121</td><td rowspan="6"></td><td>1/0 1/0</td><td></td></tr><tr><td>GPI0221 0、4、8、12</td><td></td><td>通用输入/输出221</td></tr><tr><td>EPWM6_B</td><td></td><td>0 ePWM-6输出B</td></tr><tr><td>SPI4_NCS</td><td>1/0 0</td><td>SPI4 外设发送使能</td></tr><tr><td>OUTPUTXBAR3 5</td><td>66</td><td>输出X-BAR输出3</td></tr><tr><td>UART2_RX</td><td></td><td></td><td>UART2接收数据</td></tr><tr><td>CANFD1_RX</td><td>7 15</td><td rowspan="6"></td><td rowspan="6">AotFmahzen</td><td></td><td>CAN2接收</td></tr><tr><td></td><td></td><td>PMBUS控制信号-目标输入/控制器输出</td></tr><tr><td>PMBUS_CTL GPI0222</td><td></td><td>通用输入/输出222</td></tr><tr><td>TDI</td><td>0、4、8、12</td><td>JTAG 测试数据输入(TDI)带内部上拉。TDI在TCK的上升沿</td></tr><tr><td></td><td></td><td>时钟进入选定的寄存器（指令或数据）中</td></tr><tr><td>EPWM7_A</td><td></td><td>O</td><td>ePWM-7输出A</td></tr><tr><td>SPI1_SIMO</td><td>3 5 6</td><td rowspan="4"></td><td rowspan="4">0</td><td>1/0</td><td>SPI1外设输入，控制器输出</td></tr><tr><td>OUTPUTXBAR4</td><td>46</td><td>输出 X-BAR 输出4</td><td></td></tr><tr><td>UART1_RX</td><td></td><td></td><td>UART1接收数据</td></tr><tr><td>UART4_TX</td><td></td><td>0</td><td>UART4发送数据</td></tr><tr><td>I2C1_SDA</td><td></td><td rowspan="4"></td><td rowspan="4"></td><td>1/0</td><td>I2C-1开漏双向数据</td></tr><tr><td>SPI3_CLK</td><td></td><td>SPI3时钟</td><td></td></tr><tr><td></td><td></td><td>1/0</td><td></td></tr><tr><td>PMBUS_SDA</td><td>1/0</td><td>PMBUS开漏双向数据</td><td></td></tr></table>

<table><tr><td>名称</td><td>多路复用器 位置</td><td>176PIN</td><td>100PIN</td><td>1/0/z 说明</td><td></td></tr><tr><td>GPI0223</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出223</td></tr><tr><td>TDO</td><td></td><td></td><td></td><td>0</td><td>JTAG 扫描输出，测试数据输出(TDO)。选定寄存器 (指令或 数据）的内容在TCK的下降沿从TDO 移位输出</td></tr><tr><td>EPWM7_B</td><td>2</td><td></td><td></td><td>0</td><td>ePWM-7输出B</td></tr><tr><td>EMIF1_A11</td><td>3</td><td></td><td></td><td>0</td><td>外部存储器接口1地址线11</td></tr><tr><td>OUTPUTXBAR5</td><td>5</td><td>78</td><td>47</td><td>0</td><td>输出 X-BAR输出 5 rential</td></tr><tr><td>UART1_TX</td><td>6</td><td></td><td></td><td>0</td><td>UART1发送数据</td></tr><tr><td>UART4_RX</td><td>7</td><td></td><td></td><td>1</td><td>UART4接收数据</td></tr><tr><td>I2C1_SCL</td><td>9</td><td></td><td></td><td>1/0</td><td>I2C-1开漏双向时钟</td></tr><tr><td>SPI3_NCS</td><td>10</td><td></td><td></td><td>1/0</td><td>SPI3外设发送使能</td></tr><tr><td>PMBUS_SCL</td><td>15</td><td></td><td></td><td>1/0</td><td>PMBUS开漏双向时钟</td></tr><tr><td>GPI0224</td><td>0、4、8、12</td><td></td><td></td><td>1/0</td><td>通用输入/输出224</td></tr><tr><td>ERRORSTS</td><td>1</td><td></td><td></td><td>0</td><td>错误状态输出。此信号需要外部下拉电阻</td></tr><tr><td>EMIF1_SDCKE</td><td>2</td><td></td><td></td><td>0</td><td>外部存储器接口1SDRAM时钟使能</td></tr><tr><td>XCLKOUT1</td><td>3</td><td>92</td><td></td><td>0</td><td>外部时钟输出。此引脚输出设备内部选定时钟信号的分频</td></tr><tr><td>OUTPUTXBAR1</td><td>5</td><td></td><td></td><td></td><td>版本 输出X-BAR输出1</td></tr><tr><td>SD2_C1</td><td>13</td><td></td><td></td><td>L</td><td>SDFM-2通道1时钟输入</td></tr><tr><td>TIM2_BKIN</td><td>15</td><td></td><td></td><td>0</td><td>TIM2刹车输入</td></tr></table>

# 8.2.1电源和地线

<table><tr><td>信号名称</td><td>描述</td><td>176PIN</td><td>100PIN</td></tr><tr><td>VDD</td><td>1.2V数字逻辑电源引脚。建议在每个VDD引脚附近放置一个去耦电容器， 最小总电容约为20uF。去耦电容的确切值应根据您的系统电压调节解决方16,76,117,137,169</td><td></td><td>8,45,63,78, 95</td></tr><tr><td>VDDA</td><td>案来确定。 3.3V模拟电源引脚。每个引脚上应放置最小为2.2uF的去耦电容器连接到</td><td>36,54</td><td>18,35</td></tr><tr><td>VDDIO</td><td>VSSA。 3.3V数字I/O 电源引脚。每个引脚上应放置最小为0.1μF的去耦电容器。</td><td>314127,7,75295897741456</td><td></td></tr><tr><td>VDDOSC</td><td>3.3V片上晶体振荡器（X1和X2）及两个零引脚内部振荡器（INTOSC）的 电源引脚。每个引脚上应放置最小为0.1uF的去耦电容器。</td><td>120</td><td>65</td></tr><tr><td>Vss</td><td>数字地</td><td>PAD</td><td>PAD</td></tr><tr><td>VSSA</td><td>模拟地</td><td></td><td>17,33</td></tr><tr><td>VSSOSC</td><td>晶体振荡器(X1和×2）的地线引脚。当使用外部晶体时，不要将此引脚 连接到电路板地。相反，应将其连接到外部晶体振荡器电路的地参考。如122 果未使用外部晶体，则此引脚可以连接到电路板地。</td><td>O</td><td>67</td></tr></table>

# 8.2.2测试、JTAG 和复位

<table><tr><td>信号名称</td><td>引脚类型描述</td><td></td><td>176PIN</td><td>100PIN</td></tr><tr><td>TCK</td><td></td><td>带有内部上拉的JTAG测试时钟</td><td>81</td><td>50</td></tr><tr><td>TMS</td><td>1/0</td><td>带有内部上拉的JTAG 测试模式选择(TMS)。这个串行控制输入在 TCK 的上升沿时钟进入TAP控制器。此设备没有TRSTn引脚。为 了在正常操作期间保持JTAG处于复位状态，建议在电路板上放置80 -个外部上拉电阻（推荐2.2kΩ）连接到TMS引脚和VDDIO之 间。</td><td>rentol</td><td>49</td></tr><tr><td>VREGENZ</td><td></td><td>带有内部上拉的内部电压调节器使能。将此引脚拉低至VSS 以启 用内部电压调节器(VREG)。将此引脚拉高至VDDIO 以使用外部电 源。</td><td>119</td><td>64</td></tr><tr><td>XRSn</td><td>1/0</td><td>设备复位(输入)和看门狗复位(输出)。在上电条件下，此引脚由设 备拉低。外部电路也可以驱动此引脚以断言设备复位。当发生看 门狗复位时，此引脚也会由MCU拉低。在看门狗复位期间，XRSn 引脚会在512个OSCCLK周期的看门狗复位持续时间内被拉低。 应在XRSn和VDDIO之间放置一个介于2.2kΩ到10kΩ之间的电 阻。如果为了噪声滤波而在XRSn和VSS之间放置电容，则该电容 应为100nF或更小。这些值将允许看门狗在断言看门狗复位时， 在512个OSCCLK周期内正确地将XRSn引脚驱动至VOL。此引脚 是一个带有内部上拉的开漏输出。如果此引脚由外部设备驱动， 则应使用开漏设备进行驱动。</td><td>124</td><td>69</td></tr></table>

# 8.3 带有内部上拉和下拉的引脚

器件上的某些引脚具有内部上拉或下拉。表8-1列出了拉动方向及其活动时间。默认情况下，GPIO引脚的上拉被禁用，可以通过软件启用。

表 8-1.带有内部上拉和下拉的引脚  

<table><tr><td>引脚</td><td>复位 (XRSn =0)</td><td>应用</td></tr><tr><td>GPIOx</td><td>禁用上拉/下拉</td><td>应用定义</td></tr><tr><td>TDI</td><td>禁用上拉/下拉</td><td></td></tr><tr><td>TDO</td><td>禁用上拉/下拉</td><td>应用定义</td></tr><tr><td>AGPIOx</td><td>禁用上拉/下拉</td><td>应用定义</td></tr><tr><td>TCK/SWCLK</td><td>上拉有效</td><td>应用定义</td></tr><tr><td>TMS/SWDIO</td><td>上拉有效</td><td>应用定义</td></tr><tr><td>XRSn</td><td colspan="2">上拉有效 ROONN</td></tr><tr><td>VREGENZ 下拉有效</td><td colspan="2"></td></tr><tr><td>AI0x</td><td>禁用上拉/下拉</td><td>应用定义</td></tr><tr><td>其他引脚 (纯模拟功能)</td><td>上拉或下拉不存在</td><td></td></tr></table>

# 8.4引脚复用

# 8.4.1 GPIO多路复用引脚

表8-2GPIO多路复用引脚  

<table><tr><td>176PI10PI</td><td>PinGroup</td><td>PinNam</td><td> Analog</td><td>0/4/8</td><td>1</td><td>2</td><td>3</td><td>5</td><td>6</td><td>7</td><td>9</td><td>10</td><td>11</td><td>13</td><td>14</td><td>15</td><td>ALT</td><td></td></tr><tr><td></td><td>100 GPI010</td><td>PA10</td><td></td><td>GPI010</td><td>EPWM6_A</td><td></td><td>EMIF1_CAS</td><td>ADCS0CB0</td><td>EQEP1_A</td><td>UART2_TX</td><td>SD4_C1</td><td>CANFD1_RX</td><td>CLB_OUTPUTXBAR5</td><td></td><td></td><td></td><td>UPP_WAIT</td><td></td></tr><tr><td>1 2</td><td>GPI011</td><td>PA11</td><td></td><td>GPI011</td><td>EPWM6_B</td><td></td><td>OUTPUTXBAR7</td><td></td><td></td><td>UART2_RX</td><td>×</td><td>PMB_ALERT</td><td></td><td></td><td></td><td></td><td>UPP_START</td><td></td></tr><tr><td></td><td>1 2</td><td>GPI0100</td><td>PD4</td><td>GPI0100</td><td></td><td></td><td>EMIF1_BA1</td><td>EPWM9_A</td><td>EQEP1_B EQEP2_A</td><td></td><td>SD4_D1</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>3</td><td></td><td></td><td></td><td>VDDIO</td><td>SPI1_SIMO</td><td></td><td></td><td></td><td></td><td>SPI3_SIMO</td><td>SD4_C4</td><td>SD1_D1</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td>VDDIO 3</td><td></td><td>VDDI0 PA12</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td>X</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>4</td><td>GPI012</td><td></td><td></td><td>GPI012</td><td>EPWM7_A</td><td></td><td>CLB_OUTPUTXBAR6</td><td>ADCS0CA0O</td><td>EQEP1_STROBE</td><td>UART1_TX</td><td>SD4C2</td><td>EMIF1_A1</td><td>CANFD1_TX</td><td>UART3_TX</td><td>PMB_CTL</td><td></td><td>UPP_ENA</td><td></td></tr><tr><td>5 4</td><td>GPI013</td><td></td><td>PA13</td><td>GPI013</td><td>EPWM7_B</td><td></td><td>CLB_OUTPUTXBAR7EQEP5_STROBE</td><td></td><td>EQEP1_INDEX</td><td>UART1_RX</td><td>SD4_D2</td><td>EMIF1_CS0n</td><td>CANFD1_RX</td><td>UART3_RX</td><td>PMB_SDA</td><td></td><td>UPP_D7</td><td></td></tr><tr><td>6 5</td><td>GPI014</td><td></td><td>PA14</td><td>GPI014</td><td>EPWM8_A</td><td></td><td>UART2_TX</td><td>EQEP5_INDEX</td><td>LIN1_TX</td><td>OUTPUTXBAR3</td><td>OUTPUTXBAR8</td><td></td><td></td><td></td><td>PMB_SCL</td><td></td><td>UPP_D6</td><td></td></tr><tr><td>7 6</td><td>GPI015</td><td></td><td>PA15</td><td>GPI015</td><td>EPWM8_B</td><td></td><td>UART2_RX</td><td></td><td>LIN1_RX</td><td>OUTPUTXBAR4CLB_OUTPUTXBAR8</td><td></td><td>QSPL_NCS</td><td></td><td>EQEP5_A</td><td></td><td></td><td>UPP_D5</td><td></td></tr><tr><td>89</td><td>GP017</td><td></td><td>PA1</td><td>GPO017</td><td>SPLI</td><td></td><td></td><td></td><td></td><td></td><td>S0L1</td><td>OSPD0</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td>OUTPURBART</td><td>EP</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>10</td><td>GPI018</td><td></td><td>PA18</td><td>GPI018</td><td>SPII_CLK</td><td></td><td>UART2_TX</td><td>CAN1_RX</td><td>EPWM10_A</td><td>XCLKOUT2</td><td>SD1_D2</td><td>CANFD1_RX</td><td>EMIF1_CS2n</td><td>EQEP5_INDEX</td><td>QSPI_D2</td><td></td><td>UPP_D2</td><td></td></tr><tr><td>11</td><td>GPI022</td><td></td><td>PF12</td><td>GPI022</td><td>EQEP1_STROBE</td><td></td><td></td><td>UART2_TX</td><td>EPWM12_A</td><td>SPI2_CLK</td><td>SD1_D4</td><td>CANFD1_TX</td><td>EMIF1_RAS</td><td>TRACED2</td><td></td><td>SPI3_CLK</td><td></td><td></td></tr><tr><td>12</td><td>GPI019</td><td></td><td>PA19</td><td>GPI019</td><td>SPII_NCS</td><td></td><td>UART2_RX</td><td>CAN1_TX</td><td>EPWM10_BO</td><td></td><td>SD1_C2</td><td>CANFD1_TX</td><td>EMIF1_CS3n</td><td>TRACED0</td><td></td><td></td><td>UPP_D1</td><td></td></tr><tr><td>13</td><td>GPI020</td><td></td><td>PA20</td><td>GPI020</td><td>EQEP1_A</td><td></td><td></td><td>CANFD1_TX</td><td>EPWM1ILA</td><td>QSPLD3</td><td>SD1_D3</td><td>CANFD2_TX</td><td>EMIF1_BA0</td><td>TRACED1</td><td></td><td>SPI3_SIMO</td><td>UPp_D0</td><td></td></tr><tr><td>14</td><td>GPI021</td><td></td><td>PA21</td><td>GPI021</td><td>EQEP1_B</td><td></td><td></td><td>CANFD1_RX</td><td>EPWM11_B</td><td>QSPI_SCLK</td><td>SD1_C3</td><td>CANFD2_RX</td><td>EMIF1_BA1</td><td></td><td></td><td>SPI3_SOMI</td><td>UPP_CLK</td><td></td></tr><tr><td>15</td><td>VDDI0</td><td></td><td>VDDI0</td><td>VDDIO</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>161 8</td><td></td><td></td><td>o</td><td>VDD</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>18</td><td></td><td></td><td></td><td></td><td>GPI099</td><td></td><td></td><td>EPMNBA</td><td>EQEP1_INDEX</td><td></td><td>SD4_D4</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>19</td><td>GPI08</td><td></td><td>PA8</td><td></td><td>GPI08 EPWM5_A</td><td></td><td>CANFD1_TX</td><td>ADCSOCAO</td><td>EQEP3_STROBE</td><td>UART1_TX</td><td>CLB_OUTPUTXBAR4</td><td>EMIF1_RAS</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>20</td><td>GPI09</td><td></td><td>PA9</td><td></td><td>GPI09 EPWM5_B</td><td></td><td>UART2_TX</td><td>OUTPUTXBAR6</td><td>EQEP3_INDEX</td><td>UART1_RX</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>21</td><td>GPI0106</td><td></td><td>PD10</td><td></td><td>GPI0106 EPWM16_A</td><td></td><td>EMIF1_A10</td><td></td><td>EQEP3_STROBE</td><td>SD3_D2</td><td></td><td>UART3_TX</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>22</td><td>GPI023 9 B24/C0/GPI0199</td><td></td><td>PA23 PG7</td><td>B24/C0</td><td>GPI023 EQEP1_INDEX GPI0199EQEP1_STROBE</td><td></td><td>EPWM17A</td><td>UART2_RX UART2_TX</td><td>EPWM12_B EPWM12_A</td><td>SPI2_NCS SPI2_CLK</td><td>SD1_C4 SD1_D4</td><td>CANFD1_RX CANFD1_TX</td><td>EMIF1_CAS EMIF1_RAS</td><td>TRACED3</td><td></td></table>

<table><tr><td></td><td></td><td>PinGroup</td><td>PinNam</td><td>Analog</td><td>1</td><td></td><td>2 3</td><td>5</td><td>6 7</td><td>9</td><td>10</td><td>11 13</td><td></td><td>14</td><td>15</td><td>ALT</td></tr><tr><td>35</td><td>19</td><td>VREFHIC</td><td>VREFHIC</td><td>VREFHIC</td><td>0</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>36</td><td>18</td><td>VDDA</td><td>VDDA</td><td>VDDA</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>37</td><td>19</td><td>VREFHIA</td><td>VREFHIA</td><td>VREFHIA</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td>A5/B23</td><td></td><td>A5/B23</td><td>A10232</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>38</td><td>202</td><td>A4/B22</td><td>P</td><td>A4/B22</td><td>A10231</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>40</td><td></td><td>A3/B21</td><td>PH6</td><td>A3/B21</td><td>AI0230</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td>22</td><td>A2/B20</td><td>PH5</td><td>A2/B20 A10229</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>41 42</td><td>23 24</td><td>A1/B19</td><td>PH4</td><td>A1/B19 AI0228</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>43</td><td></td><td>A0/A12/B12/C12/DAC10UT</td><td>PH3</td><td>A0/A12/B12/C12/DAC1OUTAI0227</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>44</td><td>25</td><td>A14/B14/C14</td><td>PH1</td><td>A14/B14/C14 A10225</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td>26</td><td>A15/B15/C15</td><td></td><td>A15/B15/C15 A10226</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>4546</td><td>1728</td><td>A24/B0/VDAC</td><td></td><td>A24/B0/VDAC AI0233</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>47</td><td>29</td><td>A25/B1/DAC30UT</td><td>PH10</td><td>A25/B1/DAC30UT A10234</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>4849</td><td></td><td>A26/B2</td><td>PH11</td><td>A26/B2 AI0235</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td>3031</td><td>A27/B3</td><td>PH12</td><td>A27/B3 A10236</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>50</td><td>32</td><td>VREFLOB</td><td>VREFLOB</td><td>VREFLOB</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td>B11/C31</td><td></td><td>B11/C31 AI0240</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>5152</td><td>33</td><td>VSSA</td><td></td><td>VSSA</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>53</td><td>34</td><td>VREFHIB</td><td>VREFHIB</td><td>VREFHIB</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>54</td><td>35</td><td>VDDA</td><td>VDDA</td><td>VDDA</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>55</td><td>36</td><td>A30/B6/GPI0207</td><td>PG15</td><td>A30/B6 GPI0207</td><td>EQEP2_A</td><td>EPWM11LA</td><td>EXTSYNCOUT</td><td>CAN1_TX</td><td>SD4_D1</td><td>UART1_RX LIN1_RX</td><td>12C2_SCL</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>56</td><td>37</td><td>A31/B7/GPI0208</td><td>PG16</td><td>A31/B7 GPIO208</td><td>EQEP2_B</td><td>EPWM11_B</td><td>EMIF1_D13</td><td>SPI2_SIM0</td><td>SD4_C1</td><td>UART1_TX</td><td></td><td>OUTPUTXBAR3</td><td></td><td></td><td>PMB_ALERT</td><td></td></tr><tr><td>57</td><td>38</td><td>A6/GPI0209</td><td>PG17</td><td>A6</td><td>GPIO209EQEP2_STROBE</td><td>EPWM12_A</td><td>EMIF1_D14</td><td>SPI2_SOMI</td><td>SD4_D2</td><td>EPWM12_B</td><td>LIN2_RX</td><td>OUTPUTXBAR4 OUTPUTXBAR5</td><td></td><td></td><td>PMB_CTL</td><td></td></tr><tr><td></td><td></td><td>A7/GPI0210</td><td>PG18</td><td>A7 GPI0210</td><td>EQEP2_INDEX</td><td>EPWM12_B</td><td>EMIF1_D15</td><td></td><td>SD4_C2</td><td></td><td>LIN2_TX</td><td>OUTPUTXBAR6</td><td></td><td></td><td>PMB_SDA</td><td></td></tr><tr><td>5</td><td></td><td>A8/C24/GPI0211</td><td>PG19</td><td>A8/C24 GPI0211</td><td>EQEP6_A EQEP6_B</td><td>EPWM14A EPWM14_B</td><td>C</td><td></td><td>SD4_D3</td><td></td><td></td><td></td><td></td><td></td><td>PMB_SCL</td><td></td></tr><tr><td>60 61</td><td></td><td>A9/C25/GPI0212 B10/C30/GPI0219</td><td>PG20 PG27</td><td>A9/C25 GPI0212 B10/C30 GPI0219</td></table>

<table><tr><td>176PI100PI</td><td>PinGroup</td><td>PinNam</td><td>Analog</td><td>0/4/1</td><td>1</td><td>2</td><td>3</td><td>5</td><td>6</td><td>7</td><td>9</td><td>10</td><td>11</td><td>13</td><td>14</td><td>15</td><td>ALT</td></tr><tr><td>75</td><td>VDDIO</td><td>VDDIO</td><td>VDDIO</td><td>VDDI0</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>76</td><td>45 VDD</td><td>VDD</td><td>VDD</td><td>VDD</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td>46 GPI0222/TDI</td><td>PG30</td><td></td><td>GPI0222</td><td>TDI</td><td>EPWM7_A</td><td>SPI1_SIMO</td><td>OUTPUTXBAR4</td><td>UART1_RX</td><td>UART4_TX</td><td>12C1_SDA</td><td>SPI3_CLK</td><td></td><td></td><td></td><td>PMB_SDA</td><td></td></tr><tr><td></td><td>GPI0223/TDO</td><td></td><td>PG31</td><td>GPI0223</td><td>TDO</td><td>EPWM7_B</td><td>EMIF1_A11</td><td>OUTPUTXBAR5</td><td>UART1_TX</td><td>UART4_RX</td><td>12C1_SCL</td><td>SPI3_NCS</td><td></td><td></td><td></td><td>PMB_SCL</td><td></td></tr><tr><td>79</td><td>48 GPI030</td><td>PF20</td><td></td><td>GPI030</td><td>CAN1_RX</td><td>EMIF1_CLK</td><td>CANFD1_RX</td><td>OUTPUTXBAR7</td><td>EQEP3_STROBE</td><td>SD2_D4</td><td>EMIF1_CS4n</td><td></td><td></td><td>EPWM16_A</td><td></td><td>SPI4_SIMO</td><td></td></tr><tr><td>80</td><td>GPI0183/TMS</td><td>PF23</td><td></td><td>GPI0183</td><td>TMS</td><td>I2C1_SDA</td><td>CANFD1_TX</td><td>CAN1_TX</td><td>LIN1_TX</td><td>LIN2_TX</td><td>UART1_TX</td><td>CANFD2_TX</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>49</td><td>GPI0184/TCK</td><td>PF24</td><td></td><td>GPI0184</td><td>TCK</td><td>12C1_SCL</td><td>CANFD1_RX</td><td>CAN1_RX</td><td>LIN1_RX</td><td></td><td>UART1_RX</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>81 50</td><td></td><td>PF16</td><td></td><td></td><td>GPI026OUTPUTXBAR3</td><td>EQEP2_INDEX</td><td></td><td></td><td></td><td>LIN2_RX</td><td></td><td>CANFD2_RX</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>8</td><td>GPI026</td><td>PB4</td><td></td><td>GPI036</td><td>UART1_TX</td><td></td><td></td><td>OUTPUTXBAR3</td><td>SPI2_CLK</td><td>SD2_D2</td><td>PMB_ALERT</td><td></td><td></td><td>EPWM14_A</td><td></td><td></td><td></td></tr><tr><td></td><td>GPI036</td><td></td><td></td><td></td><td></td><td>EMIF1_WAIT</td><td>EMIF1_BA0 EPWM18A</td><td></td><td>CAN1_RX</td><td>CLB_0UTPUTXBAR5</td><td>EMIF1_A1</td><td>CANFD1_RX</td><td></td><td>SD1_D1</td><td>EMIF1_WEn</td><td>EMIF1_A11</td><td></td></tr><tr><td>84</td><td>GPI037</td><td>PB5 PB6</td><td></td><td>GPI038</td><td>GPI037OUTPUTXBAR2</td><td>EMIF1_OEn</td><td></td><td></td><td>CAN1_TX</td><td>CLB_OUTPUTXBAR6</td><td>EMIF1_A2</td><td>CANFD1_TX</td><td></td><td>SD1_D2</td><td></td><td>EMIF1_A12</td><td></td></tr><tr><td>85</td><td>GPI038</td><td></td><td></td><td></td><td>UART2_TX UART2_RX</td><td>EMIF1_A0 EMIF1_A1</td><td>EPWM18_B</td><td>UART3_TX</td><td>CANFD1_TX</td><td>CLB_0UTPUTXBAR7</td><td>EMIF1_A3</td><td></td><td></td><td>SD1_D3</td><td>EMIF1_CS2n</td><td></td><td></td></tr><tr><td>88</td><td>GPI039 GPI040</td><td>PB7 PB8</td><td></td><td>GPI039 GPI040</td><td></td><td>EMIF1_A2</td><td>EPWM13_A</td><td>UART3_RX CANFD2_RX</td><td>CANFD1_RX 12C2_SDA</td><td>CLB_OUTPUTXBAR8</td><td>EMIF1_A4</td><td></td><td></td><td>SD1_D4</td><td></td><td></td><td></td></tr><tr><td>88</td><td>VDDIO</td><td>VDDIO</td><td>VDDIO</td><td>VDDIO</td><td></td><td></td><td></td><td></td><td>DK</td><td>SD4_C3</td><td></td><td>CLB_OUTPUTXBAR1</td><td></td><td>SD2_C1</td><td></td><td></td><td></td></tr><tr><td>89 51</td><td>GPI041</td><td>PB9</td><td></td><td>GPI041</td><td></td><td>EMIF1_A3</td><td>EPWM13_B</td><td>CANFD2_TX</td><td>12C2_scL</td><td></td><td></td><td>CLB_OUTPUTXBAR2</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>90</td><td>GPI048</td><td>PB16</td><td></td><td>GPI048</td><td>OUTPUTXBAR3</td><td>EMIF1_A8</td><td>EMIF1_CLK1</td><td></td><td>UART1_TX</td><td>SD4_D3</td><td></td><td></td><td></td><td>SD2_D1</td><td></td><td></td><td>WKUP4</td></tr><tr><td>12</td><td>VDDI0O</td><td>VDDIO</td><td>VDDIO</td><td></td><td></td><td></td><td></td><td></td><td></td><td>SD1_D1</td><td></td><td></td><td></td><td>SD2_C2</td><td></td><td></td><td></td></tr><tr><td></td><td>GPI0224/ERRORSTS</td><td>PHO</td><td></td><td>GPI0224</td><td>ERRORSTS</td><td>EMIF1_SDCKE</td><td>XCLKOUT1</td><td>OUTPUTXBARI lento</td><td></td><td></td><td></td><td></td><td></td><td>SD2_C1</td><td></td><td>TIM2_BKIN</td><td></td></tr><tr><td>93</td><td>GPI049</td><td>PB17</td><td></td><td>GPI049</td><td>OUTPUTXBAR4</td><td>EMIF1_A9</td><td></td><td></td><td>UART1_RX</td><td>SD1_C1</td><td>EMIF1_A5</td><td></td><td></td><td>SD2_D1</td><td></td><td>TIM2_ETR</td><td></td></tr><tr><td>94</td><td>GPI050</td><td>PB18</td><td></td><td>GPI050</td><td>EQEP1_A</td><td>EMIF1_A10</td><td>EPWM15_A</td><td></td><td>SPI3_SIMO</td><td>SD1_D2</td><td>EMIF1_A6</td><td></td><td></td><td>SD2_D2</td><td></td><td>TIM2_CH1</td><td></td></tr><tr><td>95</td><td>GPI051</td><td>PB19</td><td></td><td>GPI051</td><td>EQEP1_B</td><td>EMIF1_A11</td><td>EPWM15_B</td><td></td><td>SPI3_SOMI</td><td>SD1_C2</td><td>EMIF1_A7</td><td></td><td></td><td>SD2_D3</td><td></td><td>TIM2_CH1N</td><td></td></tr><tr><td>96</td><td>GPI052</td><td>PB20</td><td></td><td></td><td>GPI052EQEP1_STROBE</td><td>EMIF1_A12</td><td>EPWM16AO</td><td></td><td>SPI3_CLK</td><td>SD1_D3</td><td>EMIF1_A8</td><td></td><td></td><td>SD2_D4</td><td></td><td>TIM2_CH2</td><td></td></tr><tr><td>97 98</td><td>GPI053</td><td>PB21</td><td></td><td>GPI053</td><td>EQEP1_INDEX</td><td></td><td></td><td></td><td>SPI3_NCS</td><td>SD1_C3</td><td>EMIF1_A9</td><td></td><td></td><td>SD1_C1</td><td></td><td>TIM2_CH2N</td><td></td></tr><tr><td>99</td><td>GPI054 VDDIO</td><td>PB22 VDDI0</td><td>VDDIO</td><td>GPI054</td><td>SPII_SIMO</td><td></td><td></td><td>EQEP2_A</td><td>UART2_TX</td><td>SD1_D4</td><td>EMIF1_A10</td><td></td><td></td><td>SD1_C2</td><td></td><td>TIM2_CH4</td><td></td></tr></table>

<table><tr><td>176PI100PI</td><td>PinGroup</td><td>PinNam</td><td>Analog</td><td>0/4/8/1</td><td>1</td><td></td><td>2 3</td><td>5</td><td>6</td><td>7</td><td>9</td><td>10</td><td>11</td><td>13</td><td>14 15</td><td>ALT</td></tr><tr><td>115</td><td>GPI045</td><td>PB13</td><td></td><td>GPI045</td><td>SPI4_NCS</td><td>EMIF1_A5</td><td>CANFD2_TX</td><td></td><td>SD3_D4</td><td>UART4_RX</td><td></td><td>CLB_OUTPUTXBAR7</td><td></td><td></td><td></td><td></td></tr><tr><td>116 117</td><td>GPI032</td><td>PF22</td><td></td><td>GPI032</td><td>12C1_SDA</td><td>EMIF1_CSOn</td><td>SPII_SIMO</td><td>EQEP4_A</td><td>LIN2_Tx</td><td>CLB_OUTPUTXBAR1</td><td>EMIF1_OEn</td><td>12C1_SCL</td><td>EMIF1_A12</td><td></td><td>SPI4_CLK</td><td></td></tr><tr><td>118</td><td>63 VDD GPI0133</td><td></td><td>VDD</td><td>GPI0133</td><td>EMIF1_A11</td><td>EPWM9_A</td><td></td><td></td><td></td><td>SD2_C2</td><td></td><td></td><td></td><td></td><td></td><td>AUXCLKIN</td></tr><tr><td>119</td><td>64 VREGENZ</td><td>VREGENZ</td><td>VREGENZ</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>120</td><td>65 VDDIO</td><td>VDDIO</td><td>VDDIO</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>121</td><td>66 GPI0221/X2</td><td>PG29</td><td></td><td>GPI0221</td><td></td><td>EPWM6_B</td><td>SPI4_NCS</td><td>OUTPUTXBAR3</td><td>UART2_RX</td><td>CANFD1_RX</td><td></td><td></td><td></td><td></td><td>PMB_CTL</td><td>x2</td></tr><tr><td></td><td>67 NC</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>122</td><td>68 GPI0220/X1</td><td>PG28</td><td></td><td>GPI0220</td><td></td><td>EPWM6_A</td><td>SPI4_SOMI</td><td>OUTPUTXBAR2</td><td>UART2_TX</td><td>CANFD1_TX</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>123</td><td>69 XRSn</td><td>XRSn</td><td>XRSn</td><td></td><td></td><td></td><td></td><td></td><td></td><td>X</td><td></td><td></td><td></td><td></td><td>PMB_ALERT</td><td>X1</td></tr><tr><td>124 125</td><td>GPI027</td><td>PF17</td><td></td><td>GPI027</td><td>OUTPUTXBAR4</td><td>EQEP2_STROBE</td><td></td><td>OUTPUTXBAR4</td><td>SPI2_NCS</td><td>SD2C2</td><td>PMB_CTL</td><td></td><td></td><td>EPWM14_B</td><td></td><td></td></tr><tr><td>126</td><td>GPI0103</td><td>PD7</td><td></td><td>GPI0103</td><td></td><td>EMIF1_BA0</td><td>EPWM8_B</td><td>EQEP2_INDEX</td><td>SPI3_NCS</td><td>SD4_C4</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>127</td><td>70 VDDIO</td><td>VDDIO</td><td>VDDIO</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>128</td><td>71 GPI046</td><td>PB14</td><td></td><td>GPI046</td><td>EPWM4_A</td><td>EMIF1_A6</td><td>EPWM14_A</td><td>EMIF1_DQS</td><td>UART1_RX</td><td>SD3_C4</td><td>UART4_RX</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td></td><td>GPI047</td><td>PB15</td><td></td><td>GPI047</td><td>EPWM4_B</td><td>EMIF1_A7</td><td>EPWM14_B</td><td>EMIF1_DQS4</td><td>UART1_TX</td><td>SD4_C3</td><td>UART4_TX</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>1</td><td>GPI042</td><td>PB10</td><td></td><td>GP1042</td><td></td><td></td><td>EPWM14_A</td><td>EQEP4_A</td><td>12C1_SDA</td><td>SD4_C4</td><td></td><td>CLB_0UTPUTXBAR5</td><td>UART3_TX</td><td></td><td>UART1_TX</td><td></td></tr><tr><td>131</td><td>74 GPI043</td><td>PB11</td><td></td><td>GPI043</td><td></td><td></td><td>EPWM14_B</td><td>EQEP4_B</td><td>I2C1_SCL</td><td>SD4_D4</td><td></td><td>CLB_0UTPUTXBAR6</td><td>UART3_RX</td><td></td><td>UART1_RX</td><td></td></tr><tr><td>1</td><td>GPI067</td><td>PC3</td><td></td><td>GPI067</td><td>EPWM1_A</td><td></td><td>EPWM17_A</td><td>LIN2_TX LN2.RxO</td><td></td><td></td><td></td><td></td><td></td><td>SD1_D3</td><td></td><td></td></tr><tr><td></td><td>GPI068</td><td>PC4</td><td></td><td>GPI068</td><td>EPWM1_B</td><td></td><td>EPWM17_B</td><td></td><td></td><td></td><td></td><td></td><td></td><td>SD1_C3</td><td></td><td></td></tr><tr><td>134</td><td>75 GPI069</td><td>PC5</td><td></td><td>GPI069</td><td></td><td>EMIF1_D15</td><td>EPWM11_A</td><td>2</td><td>12C2_SCL</td><td></td><td></td><td></td><td></td><td>SD1_D4</td><td>SPI3_SIMO</td><td></td></tr><tr><td>135</td><td>76 GPI070</td><td>PC6</td><td></td><td>GPI070</td><td></td><td>EMIF1_D14</td><td>EPWM11_B</td><td>CAN1_RX</td><td>UART2_TX</td><td>UART4_TX</td><td>CANFD1_RX</td><td></td><td></td><td>SD1_4</td><td>SPI3_SOMI</td><td>WKUP2</td></tr><tr><td>136</td><td>77 GPI071</td><td>PC7</td><td></td><td>GPI071</td><td></td><td>EMIF1_D13</td><td>EPWM12A</td><td>CAN1_TX</td><td>UART2_RX</td><td>UART4_RX</td><td>CANFD1_TX</td><td></td><td></td><td>SD3_D1</td><td>SPI3_CLK</td><td></td></tr><tr><td>137</td><td>78 VDD</td><td>VDD</td><td>VDD</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>138</td><td>79 VDDIO</td><td>VDDIO</td><td>VDDIO</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>130</td><td>88 GPI072</td><td>PC8 PC9</td><td></td><td></td><td>GPI072EQEP6_STROBE</td><td>EMIF1_D12</td><td>EPWM12B</td><td>OUTPUTXBAR8</td><td>UART3_TX</td><td></td><td>CANFD2_RX</td><td></td><td></td><td>SD3_C1 CANFD1_TX</td><td>SPI3_NCS</td><td></td></tr><tr><td>141</td><td>GPI073</td><td>PC10</td><td></td><td>GPI073</td><td>EQEP6_INDEX EPWM8_A</td><td>EMIF1_D11 EMIF1_D10</td><td>xcLKoUT1 VTIM1_CH1</td><td>OUTPUTXBAR6</td><td>UART3_RX EQEP5_A</td><td>EPWM5_B</td><td>CANFD2_TX CANFD1_TX</td><td>SD4_D4</td><td></td><td>SD2_D2 CANFD1_RX SD2_C2</td><td></td><td>WKUP3</td></tr><tr><td>142</td><td>GPI074 GPI075</td><td>PC11</td><td></td><td>GPI074 GPI075</td></table>

<table><tr><td>1P</td><td></td><td>PinGroup</td><td>PinNam</td><td>Analog</td><td>0/4/8/1</td><td>1</td><td>2</td><td>3 5</td><td>6</td><td></td><td>7</td><td>9</td><td>10</td><td>11</td><td>13</td><td>14</td><td>ALt</td></tr><tr><td>155</td><td></td><td>GPI085</td><td>PC21</td><td></td><td>GPI085</td><td></td><td>EMIF1_D0</td><td>UART1_RX</td><td></td><td>SD3_D1</td><td></td><td></td><td></td><td>UART3_RX SD3D3</td><td></td><td>15</td><td></td></tr><tr><td>156</td><td>86 87</td><td>GPI086</td><td>PC22</td><td></td><td>GPI086</td><td>EPWM13_A</td><td>EMIF1_A13</td><td></td><td>EQEP6_B</td><td></td><td></td><td>TRACED1 TRACED2</td><td></td><td>SD3.C3</td><td></td><td></td><td></td></tr><tr><td>157</td><td></td><td>GPI087</td><td>PC23</td><td></td><td></td><td>EPWM13_B</td><td></td><td>EMIF1_CAS UART2_TX</td><td>EQEP6_STROBE</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>158</td><td>88</td><td></td><td>PF21</td><td></td><td>GPI087</td><td>EPWM14_A</td><td>EMIF1_A14</td><td>EMIF1_RAS UART2_RX</td><td>EQEP6_INDEX</td><td></td><td></td><td>TRACED3</td><td></td><td></td><td>SD3_D4</td><td></td><td></td></tr><tr><td>159</td><td></td><td>GPI031</td><td></td><td></td><td>GPI031</td><td>CAN1_TX</td><td>EMIF1_WEn</td><td>CANFD1_TX OUTPUTXBAR8</td><td>EQEP3_INDEX</td><td>SD2_C4</td><td>EMIF1_RNW</td><td>12C1_SDA</td><td></td><td></td><td>EPWM16_B</td><td>SPI4_SOMI</td><td></td></tr><tr><td>160</td><td></td><td>GPI024</td><td>PF14</td><td></td><td>GPI024</td><td>OUTPUTXBAR1</td><td>EQEP2A</td><td>LIN2_TX</td><td>SPI2_SIMO</td><td>SD2_D1</td><td>PMB_SCL</td><td>EMIF1_DQM0</td><td></td><td></td><td>EPWM13_A</td><td></td><td></td></tr><tr><td>161</td><td>89</td><td>GPI00</td><td>PA0</td><td></td><td>GPI00</td><td>EPWM1_A</td><td></td><td>CLB_OUTPUTXBAR1</td><td>12C1_SDA</td><td></td><td>EMIF1A13</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>162</td><td>GPI01</td><td></td><td>PA1</td><td></td><td>GPI01</td><td>EPWM1_B</td><td></td><td>CLB_0UTPUTXBAR2</td><td>12C1_SCL</td><td></td><td>EMIF1_A14</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>163</td><td>GPI02</td><td></td><td>PA2</td><td></td><td>GP102</td><td>EPWM2_A</td><td></td><td>OUTPUTXBAR1</td><td>12C2_SDA</td><td></td><td>UART3_TXEMIFL_A15</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>164</td><td>92 GPI03</td><td></td><td>PA3</td><td></td><td>GPI03</td><td>EPWM2_B</td><td>OUTPUTXBAR2</td><td>OUTPUTXBAR2</td><td>12C2_SCL</td><td>UART3_Rx</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>165</td><td>93 GPI04</td><td>PA4</td><td></td><td></td><td>GPI04</td><td>EPWM3_A</td><td></td><td>OUTPUTXBAR3</td><td>CAN1_TX</td><td></td><td>CANFD1_TX</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>166</td><td>GPI05</td><td>PA5</td><td></td><td></td><td>GPI05</td><td>EPWM3_B</td><td></td><td>OUTPUTXBAR3 CLB_OUTPUTXBAR3</td><td>CAN1_RX</td><td></td><td>CANFD1_RX</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>167</td><td>GPI06</td><td></td><td>PA6</td><td></td><td>GPI06</td><td>EPWM4_A</td><td>OUTPUTXBAR4 EXTSYNCOUT</td><td>EQEP3_A</td><td>CANFD2_TX</td><td>LIN1_Tx</td><td>EMIF1_DQM0</td><td></td><td></td><td>CANFD1_TX</td><td></td><td></td><td></td></tr><tr><td>168</td><td>GPI07</td><td></td><td>PA7</td><td></td><td>GPI07</td><td>EPWM4_B</td><td></td><td>OUTPUTXBAR5 EQEP3_B</td><td>CANFD2_RX</td><td>LIN1_RX</td><td>EMIF1_DQM1</td><td></td><td></td><td>CANFD1_RX</td><td></td><td></td><td></td></tr><tr><td>169</td><td>94</td><td>VDDIO</td><td>VDDIO</td><td>VDDIO</td><td></td><td></td><td></td><td></td><td></td><td>D</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>170</td><td>95</td><td>VDD</td><td>VDD</td><td>VDD</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>171</td><td></td><td>GPI088</td><td>PC24</td><td></td><td>GPI088</td><td>EPWM14_B</td><td>EMIF1_A15</td><td>EMIF1_DQM0 QSPI_NCS</td><td></td><td></td><td>EMIF1_DQM1</td><td></td><td></td><td></td><td>SD3_C4</td><td></td><td></td></tr><tr><td></td><td>96 GPI089</td><td></td><td>PC25</td><td></td><td>GPI089</td><td>EPWM15_A</td><td>EMIF1_A16</td><td>EMIF1_DQM1 QSPLD0</td><td>UART3_TX</td><td>SD1_D3</td><td>EMIF1_CAS</td><td></td><td>TRACECLK</td><td></td><td>SD4_D1</td><td>SPI4_NCS</td><td></td></tr><tr><td>172</td><td>97 GPI090</td><td></td><td>PC26</td><td></td><td>GPI090</td><td>EPWM15_B</td><td>EMIF1_A17</td><td>QSPI_D1</td><td>UART3_RX</td><td>SD1_C3</td><td>EMIF1_RAS</td><td></td><td>TRACESWO</td><td></td><td>SD4_C1</td><td>SPI4_CLK</td><td></td></tr><tr><td>173</td><td>98 GPI091</td><td></td><td>PC27</td><td></td><td>GPI091</td><td>EPWM16_A</td><td>EMIF1_A18</td><td>QSPLD2O</td><td>12C1_SDA</td><td>SD4_D2</td><td></td><td></td><td>PMB_SCL</td><td></td><td>CLB_OUTPUTXBAR1</td><td></td><td></td></tr><tr><td>174</td><td>99 GP1092</td><td></td><td>PC28</td><td></td><td>GP1092</td><td>EPWM16_B</td><td>EMIF1_A19</td><td>EMIF1_BA1 QSPLD3</td><td>I2C1_SCL</td><td>SD4_C2</td><td>EMIF1_DQM0</td><td></td><td>PMB_SDA</td><td></td><td>CLB_OUTPUTXBAR2</td><td>SPI4_SIMO</td><td></td></tr><tr><td>175</td><td>GPI093</td><td></td><td>PC29</td><td></td><td>GPI093</td><td>EPWM17_A</td><td>EPWM1_A</td><td>e</td><td>UART4_TX</td><td>SD4_D3</td><td></td><td></td><td>PMB_ALERT</td><td></td><td>CLB_0UTPUTXBAR3</td><td>SPI4_SOMI</td><td></td></tr><tr><td></td><td></td><td>GPI094</td><td>PC30</td><td></td><td>GPI094</td><td>EPWM17_B</td><td>EPWM1_B</td><td>EMIF1_BA0</td><td>QSPL_SCLK UART4_RX</td><td></td><td>SD4_C3</td><td>EMIF1_BA1</td><td>PMB_CTL</td><td></td><td>EMIF1_CRLECLB_OUTPUTXBAR4</td><td>SPI4_CLK</td><td></td></tr><tr><td>176 Frame</td><td>Frame</td><td>vss VDDI0O</td><td>vss VDDIO</td><td>vss VDDIO</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td>SPI4_NCS</td><td></td></tr></table>

(1)I=输入， $\circ =$ 输出， $\mathsf { O D = }$ 漏极开路(2）保留9、10、11、13和14的GPI0索引设置。

# 8.4.2输入 X-BAR

输入X-BAR用于将任何GPIO输入路由到ADC、eCAP和ePWM 外设以及外部中断（XINT）（参阅图8-3）。表8-3 显示了输入X-BAR 指向的目标。有关配置输入X-BAR的详细信息，请参阅用户手册的“交叉开关（X-BAR)”一章。

![](images/a0e8e663a4b78eeb8482d20b6c5d78ccd23a826ee1b7e7ba466b0822081ddd79.jpg)  
图8-3 输入 X-BAR

<table><tr><td></td><td>Preliminary Datasheet(CN) 0.61</td></tr><tr><td>NS800RT7P65</td><td> Subject to change without notice</td></tr></table>

表8-3 输入 X-BAR 指向目标  

<table><tr><td>INPUT</td><td>eCAP</td><td>xPWM</td><td>XCLBR</td><td>Xutput</td><td> NVIC</td><td> ePWM Trip</td><td>ePWM</td><td>ADC</td><td>ePWM/eCAP</td><td>EPG</td><td>DCC</td><td>CMPSS</td></tr><tr><td>Input1</td><td>Yes</td><td>Yes</td><td>Yes</td><td>Yes</td><td></td><td>TZ1，TRIP1</td><td>Yes</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>Input2</td><td>Yes</td><td>Yes</td><td>Yes</td><td>Yes</td><td></td><td>TZ2，TRIP2</td><td>Yes</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>Input3</td><td>Yes</td><td>Yes</td><td>Yes</td><td>Yes</td><td></td><td>TZ3， TRIP3</td><td>Yes</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>Input4</td><td>Yes</td><td>Yes</td><td>Yes</td><td>Yes</td><td>Yes</td><td></td><td>Yes</td><td></td><td></td><td></td><td></td><td>EXT_FILTIN_H/L1</td></tr><tr><td>Input5</td><td>Yes</td><td>Yes</td><td>Yes</td><td>Yes</td><td>Yes</td><td></td><td>Yes</td><td>ADCEXTSOC</td><td>EXTSYNCIN1</td><td></td><td></td><td>EXT_FILTIN_H/L2</td></tr><tr><td>Input6</td><td>Yes</td><td>Yes</td><td>Yes</td><td>Yes</td><td>Yes</td><td></td><td>Yes</td><td>ADCEXTSOC</td><td>EXTSYNCIN2</td><td></td><td></td><td>EXT_FILTIN_H/L3</td></tr><tr><td>Input7</td><td>Yes</td><td>Yes</td><td>Yes</td><td>-</td><td></td><td></td><td>Yes</td><td></td><td></td><td></td><td></td><td>EXT_FILTIN_H/L4</td></tr><tr><td>Input8</td><td>Yes</td><td>Yes</td><td>Yes</td><td>-</td><td></td><td></td><td>Yes</td><td></td><td></td><td></td><td></td><td>EXT_FILTIN_H/L5</td></tr><tr><td>Input9</td><td>Yes</td><td>Yes</td><td>Yes</td><td>-</td><td></td><td></td><td>Yes</td><td></td><td></td><td></td><td></td><td>EXT_FILTIN_H/L6</td></tr><tr><td>Input10</td><td>Yes</td><td>Yes</td><td>Yes</td><td>1</td><td></td><td></td><td>Yes</td><td></td><td></td><td></td><td></td><td>EXT_FILTIN_H/L7</td></tr><tr><td>Input11</td><td>Yes</td><td>Yes</td><td>Yes</td><td></td><td></td><td></td><td>Yes</td><td></td><td></td><td></td><td>CLK2</td><td></td></tr><tr><td>Input12</td><td>Yes</td><td>Yes</td><td>Yes</td><td></td><td></td><td></td><td>Yes</td><td></td><td></td><td></td><td>CLK3</td><td></td></tr><tr><td>Input13</td><td>Yes</td><td>Yes</td><td>Yes</td><td>-</td><td>Yes</td><td></td><td>Yes</td><td></td><td></td><td>EPGIN1</td><td></td><td></td></tr><tr><td>Input14</td><td>Yes</td><td>Yes</td><td>Yes</td><td></td><td>Yes</td><td></td><td>Yes</td><td></td><td></td><td>EPGIN2</td><td></td><td></td></tr><tr><td>Input15</td><td>Yes</td><td>-</td><td></td><td>1</td><td></td><td></td><td>Yes</td><td></td><td></td><td>EPGIN3</td><td>CLKO</td><td></td></tr><tr><td>Input16</td><td>Yes</td><td></td><td>-</td><td></td><td></td><td></td><td>Yes</td><td></td><td></td><td>EPGIN4</td><td>CLK1</td><td></td></tr></table>

# 8.4.3输出 X-BAR 和 ePWM X-BAR

输出X-BAR有8个输出，可以在GPIO 多路复用器上选择为OUTPUTXBARx。ePWMX-BAR有8个输出，与ePWM的TRIPx输入相连。输出X-BAR和ePWMX-BAR的源如图8-4所示。有关输出X-BAR和ePWMXBAR的详细信息，请参阅用户手册的“交叉开关(X-BAR)”一章。

![](images/8e6c37dd39e1b0e708a4dc7ba544cc9e3bc471444018654ffbaf1ef34f97a46c.jpg)  
图8-4 输出 X-BAR 和 ePWMX-BAR

# 8.5未使用引脚的连接

对于不需要使用器件所有功能的应用，表8-4列出了对任何未使用引脚的可接受条件。当表8-4中列出了多个选项，则任何选项都可接受。表8-4中未列的引脚必须根据节8.2 进行连接。

表8-4未使用引脚的连接  

<table><tr><td>信号名称</td><td>可接受的做法</td></tr><tr><td>模拟</td><td></td></tr><tr><td>VREFHIx</td><td>连接至VDDA</td></tr><tr><td>VREFLOx</td><td>连接至VSSA</td></tr><tr><td>ADCINx</td><td>连接至VSSA</td></tr><tr><td>数字</td><td>DARestNCtI</td></tr><tr><td>GPIOx</td><td>无连接 (启用内部上拉的输入模式) 无连接 (禁用内部上拉的输出模式)</td></tr><tr><td>X1</td><td>上拉或下拉电阻器 (任意值电阻器，输入模式，禁用内部上拉) 连接至VSS</td></tr><tr><td>×2</td><td>一</td></tr><tr><td>TCK</td><td></td></tr><tr><td>TDI</td><td>上拉电阻器 Contidential</td></tr><tr><td>TDO</td><td></td></tr><tr><td>TMS</td><td></td></tr><tr><td>ERRORSTS</td><td></td></tr><tr><td>电源和接地</td><td></td></tr><tr><td>VDD</td><td>所有VDD引脚必须按照节8.2所述进行连接。</td></tr><tr><td>VDDA</td><td>如果未使用专用模拟电源，则连接到VDDIO。</td></tr><tr><td>VDDIO</td><td>所有VDDIO引脚必须按照节8.2所述进行连接。</td></tr><tr><td>VDDOSC</td><td>必须连接到VDDIO</td></tr><tr><td>vSs</td><td>所有VSS引脚必须连接到电路板接地。</td></tr><tr><td>VSSA NO</td><td>如果未使用专用模拟接地，则连接到VSS。</td></tr><tr><td>VSSOSC</td><td>如果未使用外部晶体，则该引脚必须连接到电路板接地。</td></tr></table>

# 8.6典型应用电路图

![](images/99e1688ef0ec7e037d40b4c8a32ca811024c06e05309005990ff89ce7fbd55dd.jpg)

注：VDDIO，VDDA，VDD 引脚上的电容容值详细请参考章节9.7.1.5.1电源管理模块运行条件的说明。

# 9规格

# 9.1绝对最大额定值

在自然通风条件下的工作温度范围内测得 (除非另有说明） (1） (2)

<table><tr><td colspan="2"></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="3">电源电压</td><td>VDDIO以VSS为基准</td><td>-0.3</td><td>4.3</td><td rowspan="3"></td></tr><tr><td>VDDA以VSSA为基准</td><td>-0.3</td><td>4.3</td></tr><tr><td>VDD以VSS为基准</td><td>-0.3</td><td>1.5</td></tr><tr><td>输入电压</td><td>VIN (3.3V)</td><td>-0.3</td><td></td><td>V</td></tr><tr><td>输出电压</td><td>vo</td><td>-0.3</td><td></td><td>V</td></tr><tr><td rowspan="3">输入钳位电流</td><td>数字/模拟输入（每引脚），IIK（VIN&lt;VSS/VSSA 或 VIN&gt;VDDIO/VDDA) (5)</td><td>-20 XDA</td><td>20</td><td rowspan="3">mA</td></tr><tr><td>所有输入的总计，IKTOTAL (VIN&lt;VSS/VSSA或</td><td></td><td>20</td></tr><tr><td>VIN&gt;VDDIO/VDDA) 数字输出（每引脚），IOUT</td><td>-65</td><td></td></tr><tr><td>输出电流 自然通风温度</td><td>ntia</td><td></td><td>55 105 (125)</td><td>mA</td></tr><tr><td>工作结温(4)</td><td></td><td>-40</td><td>125 (135)</td><td>℃</td></tr><tr><td>贮存温度(3)</td><td></td><td>-40 -65</td><td>150</td><td>℃ ℃</td></tr></table>

(1）超出绝对最大额定值运行可能会对器件造成损坏。绝对最大额定值并不表示器件在这些条件下或在建议运行条件以外的任何其他条件下能够正常运行。如果超出建议运行条件但在绝对最大额定值范围内使用，器件可能不会完全正常运行，这可能影响器件的可靠性、功能和性能，并缩短器件寿命。

(2）除非另有说明，否则所有电压值均以VSS为基准。

(3）长期高温贮存或在最大温度条件下超期使用可能会导致器件总体使用寿命缩短。

(4）车规级封装的产品温度范围是 $T A = - 4 0 - 1 2 5 ^ { \circ } C$ （T $\mathsf { j } = - 4 0 \sim 1 3 5 ^ { \circ } C )$ ，当使用内置LDO供电时， ${ \sf T a } = 1 2 5 ^ { \circ } { \sf C }$ 时的最高工作频率是$3 0 0 M H z$ ，且需要控制结温Tj ${ < } 1 3 5 ^ { \circ } \mathsf { C }$ ，当使用外供 LDO 供电时， ${ \sf T a } = 1 2 5 ^ { \circ } { \sf C }$ 时的最高工作频率是,300MHz，且需要控制结温T ${ \mathsf { 1 } } { \mathsf { 1 } } { \mathsf { 3 } } { \mathsf { 5 } } ^ { \circ } { \mathsf { C } } _ { \circ }$ 工规级产品的产品温度范围是 $\mathtt { T a } = - 4 0 { \sim } 1 0 5 ^ { \circ } C$ $. 7 \} = - 4 0 - 1 2 5 ^ { \circ } C .$ ）。当使用内置LDO供电时，最高工作频率是 $3 0 0 M H z$ ，当使用内置 LDO 供电时，当使用外供LDO 时，最高工作频率是 $4 0 0 M H z _ { o }$

(5）每个引脚的连续钳位电流为土2mA。请勿在此条件下连续工作，因为VDDIO/VDDA 电压可能会在内部上升并影响其他电气规格。

# 9.2 ESD等级

# 9.2.1ESD 等级-工规

<table><tr><td colspan="3"></td><td>值</td><td>单位</td></tr><tr><td colspan="4">所有封装</td><td></td></tr><tr><td rowspan="3">V (EsD)静电放电 (ESD)</td><td>充电器件模型（CDM），符合</td><td>人体放电模型(HBM），符合ANSI/ESDA/JEDEC JS-0O1标准(1)</td><td>TBD。</td><td rowspan="3"></td></tr><tr><td></td><td>All pins</td><td>TBD ? V</td></tr><tr><td>ANS/ESDAJEDECJS-002标准</td><td>Corner pins X</td><td></td></tr></table>

(1）JEDEC文档 JEP155指出：500V HBM 时能够在标准 ESD 控制流程下安全生产。(2）JEDEC文档 JEP157指出：250V CDM 能够在标准 ESD 控制流程下安全生产。

# 9.2.2ESD 等级-车规

<table><tr><td colspan="3"></td><td>值</td><td>单位</td></tr><tr><td>所有封装</td><td colspan="3"></td><td></td></tr><tr><td rowspan="3">V (ESD)静电放电(ESD)</td><td>人体放电模型 (HBM），符合AEC Q100-002标准(1)</td><td>All pins</td><td>TBD</td><td rowspan="3">V</td></tr><tr><td>充电器件模型</td><td></td><td>TBD</td></tr><tr><td>(CDM），符合AEC Q100-011标准</td><td>Corner pins</td><td>TBD</td></tr></table>

(1）AEC Q100-002 指示应当按照 ANSI/ESDA/JEDEC JS-001规范执行 HBM 测试。

# 9.3建议运行条件

<table><tr><td colspan="2"></td><td>最小值</td><td>标称值</td><td>最大值</td><td>单位</td></tr><tr><td>器件电源电压，</td><td>启用内部 BOR (3)</td><td>2.9 (2)</td><td>3.3</td><td>3.63</td><td rowspan="2">V</td></tr><tr><td rowspan="2">VDDIO 和 VDDA</td><td>禁用内部BOR</td><td>2.5</td><td>3.3</td><td>3.63</td></tr><tr><td>标准模式 (5)</td><td>0.99</td><td>1.1</td><td>1.21</td><td>v</td></tr><tr><td rowspan="2">器件电源电压VDD</td><td>高速模式 (5)</td><td>1.09</td><td>1.15</td><td>1.21</td><td></td></tr><tr><td>外供电压模式 (5)</td><td>1.15</td><td>1.20</td><td></td><td></td></tr><tr><td>器件接地VSS</td><td></td><td></td><td>0</td><td></td><td>V</td></tr><tr><td>模拟接地VSSA</td><td></td><td></td><td>0</td><td></td><td>V</td></tr><tr><td>SRSUPPLY</td><td>电源斜坡速率 (4)</td><td></td><td></td><td></td><td></td></tr><tr><td rowspan="2">VIN</td><td>数字输入电压</td><td>VSS-0.3</td><td></td><td>VDDIO+0.3</td><td>V</td></tr><tr><td>模拟输入电压</td><td>VSSA-0.3</td><td></td><td>VDDA+0.3</td><td>V</td></tr><tr><td>结温TJ</td><td></td><td>-40</td><td></td><td>125/135</td><td>℃</td></tr><tr><td>自然通风温度TA (1)</td><td></td><td>-40</td><td></td><td>105/125</td><td>℃</td></tr></table>

(1）车规级产品支持的温度范围是 $T a = - 4 0 { \sim } 1 2 5 ^ { \circ } C$ ，工规级产品支持的温度范围是 $T a { = } { - } 4 0 { \sim } 1 0 5 ^ { \circ } C$

(2）请参阅电源管理模块（PMU）部分。

(3）默认情况下会启用内部 BOR。

(4）请参阅电源管理模块运行条件表。

(5）当系统时钟频率 $( { \sf S Y S C L K } ) { \sf > } 2 4 0 { \sf M H z }$ 时，必须使用高速模式，将VDD 电压的典型值抬高到1.15V，或使用外供电压模式。

# 9.4功耗摘要

本小节中列出的电流值仅代表给定的测试条件下的值，而不是可能的绝对最大值。应用中的实际器件电流将随应用代码和引脚配置的不同而变化。

# 9.4.1系统电流消耗

在自然通风条件下的工作温度范围内测得（除非另有说明）。

典型值: $\mathsf { V n o m } { = } 3 . 3 \mathsf { V }$ ， $2 5 ^ { \circ } \mathsf { C }$ ，内置LDO 启用

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td colspan="5">工作模式</td><td></td><td></td></tr><tr><td>IDDIO</td><td>CPU1和CPU2在运行期 间的VDDIO 电流消耗</td><td>这是典型重负载应用中电流的估算值。 实际电流会因系统活动、I/O电气负载和 开关频率而异。这包括启用内部Vreg 时 的内核电源电流。</td><td></td><td></td><td></td><td>mA</td></tr><tr><td>IDDIO</td><td>单个CPU在运行期间的 VDDIO电流消耗</td><td>-CPU从RAM运行 -闪存上电 - HXTL晶体上电</td><td></td><td>TBD</td><td></td><td>mA</td></tr><tr><td>IDDA</td><td>任何CPU处于运行期间 的VDDA电流消耗</td><td>=400MHz -模拟模块上电 -输出在没有直流负载的情况下是静态 -输入为静态高电平或低电平</td><td></td><td>TBD</td><td></td><td>mA</td></tr><tr><td colspan="5">CSLEEP模式</td><td></td><td></td></tr><tr><td>IDDIO</td><td>单个CPU子系统处于睡 眠模式时的VDDIO电流 消耗</td><td>- CPU子系统处于CSLEEP模式(立即休 眠，SLLEPONEXIT=0 且执行WFE指令) -闪存上电 - PLL被启用，SYSCLK=最大器件频率</td><td></td><td>TBD</td><td></td><td>mA</td></tr><tr><td>IDDA g</td><td></td><td>=400MHz，CPUCLK关闭 -X1/X2 晶体上电 -模拟模块上电 ：输出在没有直流负载的情况下是静态</td><td></td><td>TBD</td><td></td><td>μA</td></tr></table>

<table><tr><td colspan="6">SLEEP模式</td></tr><tr><td>IDDIO</td><td>CPU1和CPU2子系统均 处于睡眠模式时的 VDDIO电流消耗</td><td rowspan="2">-CPU子系统处于CSLEEP模式(立即休 眠，SLLEPONEXIT=O 且执行WFE指令) -闪存上电 - PLL被启用，SYSCLK=最大器件频率 =400MHz，CPUCLK关闭 -X1/X2 晶体上电 -模拟模块上电 ：输出在没有直流负载的情况下是静态</td><td></td><td>TBD</td><td>mA</td></tr><tr><td>IDDA</td><td>器件处于睡眠模式时的 VDDA电流消耗 -输入为静态高电平或低电平</td><td></td><td>TBD</td><td>μA</td></tr><tr><td colspan="2">CSTOP模式 -CPU子系统处于CSTOP模式</td><td colspan="4"></td></tr><tr><td>IDDIO</td><td>CPU1和CPU2子系统均 处于核域停止模式时的 VDDIO 电流消耗</td><td rowspan="3">(SLEEPDEEP=1且执行WFI) - SYSLPEN 配置为0 =400MHz，CPUCLK 关闭 -X1/X2晶体上电 －模拟模块上电 -输出在没有直流负载的情况下是静态 entiar</td><td></td><td></td><td></td></tr><tr><td>IDDIO</td><td>单个CPU子系统处于核 -闪存上电 域停止模式时的VDDIO 电流消耗</td><td></td><td>TBD</td><td></td></tr><tr><td>IDDA</td><td>CPU子系统处于核域停 止模式时的VDDA 电流 消耗</td><td></td><td>TBD</td><td></td></tr><tr><td colspan="5">－输入为静态高电平或低电平 b 一</td><td></td></tr><tr><td>STOP模式 IDDIO</td><td>器件处于停止模式时的 VDDIO电流消耗</td><td rowspan="2">-CPU子系统均处于STOP模式 (SLEEPDEEP=1且执行WFI) -SYSLPEN 配置为1 - PLL被禁用，SYSCLK和CPUCLK都关闭 ：输出在没有直流负载的情况下是静态</td><td></td><td>TBD</td><td></td><td rowspan="2">mA</td></tr><tr><td>IDDA</td><td>- 闪存上电 器件处于停止模式时的 -X1/X2晶体禁用 VDDA电流消耗 -数字域时钟被关闭 ENSE</td><td></td><td>TBD</td></tr></table>

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td colspan="7">STANDBY模式</td></tr><tr><td>IDDIO</td><td>器件处于待机模式时的 VDDIO电流消耗</td><td>-CPU子系统均处于STANDBY模式 (SLEEPDEEP=1,CPDDS=1,执行WFI) -SYSLPEN 配置为1 -数字域VDD 断电，备份 SRAM掉电 -PLL被禁用，SYSCLK和CPUCLK都关闭</td><td></td><td>0.02</td><td></td><td>mA</td></tr><tr><td>IDDA</td><td>器件处于待机模式时的 VDDA电流消耗</td><td>-X1/X2晶体禁用 -模拟模块禁用 -关闭比较器内部 DAC 的使能 ：输出在没有直流负载的情况下是静态 -输入为静态高电平或低电平</td><td></td><td>0.2</td><td></td><td>uA</td></tr><tr><td colspan="2">闪存擦除/编程</td><td colspan="2"></td><td></td><td></td><td></td></tr><tr><td>IDDIO</td><td>擦除/编程周期期间的 VDDIO电流消耗(1)</td><td rowspan="2">-CPU从RAM运行 -闪存进行连续编程/擦除操作 - PLL被启用，SYSCLK为400MHz -外设时钟被关闭 - HXTL晶体上电 -模拟模块上电 -输出在没有直流负载的情况下是静态 输入为静态高电平或低电平 ntial-XDRestrictXns</td><td></td><td>TBD</td><td></td><td rowspan="4">mA</td></tr><tr><td>IDDA</td><td>擦除/编程周期期间的 VDDA电流消耗</td><td></td><td>TBD</td><td></td></tr><tr><td colspan="2">复位模式</td><td></td><td></td><td></td><td></td></tr><tr><td>IDDIO</td><td>复位状态时的VDDIO 电 流消耗(2)</td><td></td><td></td><td>TBD</td><td></td><td></td></tr><tr><td>IDDA</td><td>流消耗(2)</td><td></td><td></td><td>TBD</td><td></td><td>mA</td></tr></table>

(1）闪存编程期间的欠压事件可能会损坏闪存数据并永久锁定器件。使用备用电源的编程环境必须能够为器件和其他系统组件提供额定电流，并留有足够的裕度以避免电源欠压情况。  
(2）这是复位（即XRSn为低电平）时的电流消耗。

# 9.4.2系统电流消耗-禁用VREG-外部电源

典型值：Vnom $\mathsf { \Omega } | { = } 3 . 3 \mathsf { V }$ ， $2 5 ^ { \circ } \mathsf { C }$ ，内置LDO 启用

<table><tr><td colspan="2"></td><td></td><td></td><td></td><td>最大值</td><td>单位</td></tr><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td></td><td></td></tr><tr><td>工作模式 IDD</td><td colspan="2">CPU1和CPU2在运行期 间的VDD电流消耗</td><td></td><td>TBD</td><td></td><td>mA</td></tr><tr><td>IDD</td><td>单个CPU在运行期间的 VDD 电流消耗</td><td rowspan="3">这是典型重负载应用中电流的估算值。 实际电流会因系统活动、I/O电气负载和 开关频率而异。这包括启用内部Vreg时 的内核电源电流。 - CPU从 RAM运行 - 闪存上电 - HXTL晶体上电 - PLL被启用，SYSCLK=最大器件频率 =400MHz －模拟模块上电 DReXicto -输出在没有直流负载的情况下是静态</td><td></td><td>TBD</td><td>mA</td></tr><tr><td>IDDIO</td><td>任何CPU 处于运行期间 的VDDIO电流消耗</td><td></td><td>TBD</td><td>mA</td></tr><tr><td>IDDA</td><td>任何CPU 处于运行期间 的VDDA电流消耗</td><td></td><td>TBD</td><td>mA</td></tr><tr><td colspan="2">CSLEEP模式</td><td colspan="5"></td></tr><tr><td>IDD</td><td>单个CPU子系统处于睡 眠模式时的VDD 电流消 耗</td><td rowspan="3">眠，SLLEPONEXIT-0且执行WFE指令） 闪存上电 =400MHz，CPUCLK关闭 -X1/X2 晶体上电 模拟模块上电 －输入为静态高电平或低电平</td><td></td><td>TBD</td><td>mA</td></tr><tr><td>IDDIO</td><td>器件处于睡眠模式时的 VDD 电流消耗</td><td>- PLL被启用，SYSCLK=最大器件频率</td><td>TBD</td><td></td><td>mA</td></tr><tr><td>IDDA</td><td>器件处于睡眠模式时的 VDDA 电流消耗</td><td>-输出在没有直流负载的情况下是静态</td><td>TBD</td><td></td><td>μA</td></tr></table>

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td colspan="5">SLEEP模式</td><td></td><td></td></tr><tr><td>IDD</td><td>CPU1和CPU2子系统均 处于睡眠模式时的VDD 电流消耗</td><td rowspan="3">-CPU子系统处于CSLEEP模式(立即休 眠，SLLEPONEXIT=O 且执行WFE指令) -闪存上电 - PLL被启用，SYSCLK=最大器件频率 =400MHz，CPUCLK关闭 -X1/x2 晶体上电 - 模拟模块上电 -输出在没有直流负载的情况下是静态 -输入为静态高电平或低电平</td><td></td><td>TBD</td><td></td><td>mA</td></tr><tr><td>IDDIO</td><td>器件处于睡眠模式时的 VDDIO 电流消耗</td><td></td><td>TBD</td><td></td><td>mA</td></tr><tr><td>IDDA</td><td>器件处于睡眠模式时的 VDDA电流消耗</td><td></td><td></td><td></td><td>HA</td></tr><tr><td colspan="6"></td><td colspan="2"></td></tr><tr><td>CSTOP模式 IDD</td><td>CPU1和CPU2子系统均 处于核域停止时的VDD -CPU子系统处于CSTOP模式</td><td rowspan="4">-SYSLPEN 配置为0 - 闪存上电 - PLL被启用，SYSCLK=最大器件频率 =400MHz，CPUCLK关闭 模拟模块上电 输出在没有直流负载的情况下是静态 输入为静态高电平或低电平</td><td></td><td>TBD</td><td></td><td rowspan="9">mA</td></tr><tr><td>IDD</td><td>电流消耗 单个CPU子系统处于核 域停止模式时的VDD 电</td><td></td><td>TBD</td><td></td></tr><tr><td>IDDIO</td><td>流消耗 CPU子系统处于核域停 止模式时的VDDIO电流 -X1/X2 晶体上电</td><td></td><td>TBD</td><td></td></tr><tr><td>IDDA</td><td>消耗 CPU子系统处于核域停 止模式时的VDDA 电流 消耗</td><td></td><td>TBD</td><td></td></tr></table>

<table><tr><td colspan="7"></td></tr><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td colspan="7">STOP模式</td><td rowspan="5"></td></tr><tr><td>IDD</td><td>器件处于停止模式时的 VDD 电流消耗</td><td>-CPU子系统均处于STOP模式 (SLEEPDEEP=1且执行WFI) - SYSLPEN 配置为1 -闪存上电</td><td></td><td>TBD TBD</td><td></td></tr><tr><td>IDDIO</td><td>器件处于停止模式时的 VDDIO 电流消耗</td><td>- PLL被禁用，SYSCLK和CPUCLK都关闭 -X1/X2 晶体禁用 数字域时钟被关闭</td><td></td><td>TBD</td><td></td></tr><tr><td>IDDA STANDBY模式</td><td>器件处于停止模式时的 VDDA 电流消耗</td><td>-输出在没有直流负载的情况下是静态 -输入为静态高电平或低电平</td><td></td><td></td><td></td></tr><tr><td colspan="7"></td></tr><tr><td>IDD</td><td>器件处于待机模式时的 VDD 电流消耗</td><td rowspan="3">-CPU子系统均处于STANDBY模式 (SLEEPDEEP=1,CPDDS=1,执行 WFI) - SYSLPEN 配置为1 - PLL 被禁用，SYSCLK和 CPUCLK都关闭 -X1/X2 晶体禁用 －模拟模块禁用 ：关闭比较器内部 DAC的使能 ：输出在没有直流负载的情况下是静态 输入为静态高电平或低电平 dene</td><td></td><td>0.02</td><td></td><td>mA</td></tr><tr><td>IDDIO</td><td>器件处于待机模式时的 VDDI电流消耗</td><td></td><td></td><td></td><td>mA</td></tr><tr><td>IDDA</td><td>器件处于待机模式时的 VDDA 电流消耗</td><td></td><td>0.02</td><td></td><td>uA</td></tr><tr><td colspan="6">闪存擦除/编程</td><td></td></tr><tr><td>IDD</td><td></td><td rowspan="2">- CPU从 RAM运行 闪存进行连续编程/擦除操作 - PLL被启用，SYSCLK为400MHz -输出在没有直流负载的情况下是静态</td><td></td><td>TBD</td><td></td><td rowspan="2">mA</td></tr><tr><td>VDDIO电流消耗</td><td>外设时钟被关闭 - HXTL晶体上电 ：模拟模块上电 -输入为静态高电平或低电平</td><td></td><td>TBD</td><td></td></tr></table>

<table><tr><td>IDDA</td><td>擦除/编程周期期间的 VDDA电流消耗</td><td></td><td></td><td>TBD</td><td></td><td></td></tr><tr><td>参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td><td>参数</td></tr><tr><td colspan="7">复位模式</td></tr><tr><td>IDD</td><td>复位状态时的VDD 电流 消耗（2）</td><td></td><td></td><td>TBD</td><td></td><td></td></tr><tr><td>IDDIO</td><td>复位状态时的VDDIO 电 流消耗(2)</td><td></td><td></td><td>TBD</td><td></td><td>mA</td></tr><tr><td>IDDA</td><td>复位状态时的VDDA 电 流消耗(2)</td><td></td><td></td><td></td><td></td><td></td></tr></table>

(3）闪存编程期间的欠压事件可能会损坏闪存数据并永久锁定器件。使用备用电源的编程环境必须能够为器件和其他系统组件提供额定电流，并留有足够的裕度以避免电源欠压情况。2  
(4）这是复位（即XRSn为低电平）时的电流消耗。

# 9.4.3工作模式测试说明

工作模式提供了一些实际应用可能遇到的测试工况，测试条件包括以下特性：从 RAM 执行代码。  
读取闪存，并让闪存处于工作状态。  
I/O 引脚不驱动任何外部元件。  
所有外设都启用了时钟。  
CPU 正在执行代码。  
所有模拟外设均已通电。ADC 和 DAC 会定期转换。

# 9.4.4减少电流消耗

本产品提供了一些减少器件电流消耗的方法：

在应用的空闲期间，可以进入两种低功耗模式中的任何一种：CSLEEP或CSTOP。

禁用输出引脚的上拉电阻。

每个外设都有一个单独的时钟使能位 (PCLKENx/HCLKENx）。通过关闭给定应用中未使用外设的时钟，可以减少电流消耗。通过使用PCLKENx/HCLKENx寄存器禁用时钟可以降低电流。

表9-1每个禁用外设的典型电流降低  

<table><tr><td>外设</td><td>IDD 电流减少 (mA)</td></tr><tr><td>ADC (1)</td><td>1.37</td></tr><tr><td>CMPSS (1)</td><td>0.391 R</td></tr><tr><td>CAN1</td><td>0.806</td></tr><tr><td>CANFD</td><td>1.445</td></tr><tr><td>DAC (1)</td><td>一 0.723</td></tr><tr><td>DCC</td><td>0.564</td></tr><tr><td>eDMA</td><td>1.045</td></tr><tr><td>EPG</td><td>0.518</td></tr><tr><td>eCAPx (x=1~7)</td><td>0.241</td></tr><tr><td>ePWM1至ePWM8 (2)</td><td>1.209</td></tr><tr><td>eQEP</td><td>0.696</td></tr><tr><td>12C</td><td>0.196</td></tr><tr><td>LIN</td><td>1.536</td></tr><tr><td>UART</td><td>0.348</td></tr><tr><td>SDFM</td><td>0.101</td></tr><tr><td>SPI</td><td>0.325</td></tr><tr><td>STIM</td><td>0.120</td></tr><tr><td>TIM A</td><td>0.945</td></tr><tr><td>CLB</td><td>TBD</td></tr><tr><td>uPP</td><td>TBD</td></tr><tr><td>EMIF</td><td>TBD</td></tr></table>

(1）此电流代表了每个模块的数字部分汲取的电流。  
(2）ePWM1到 ePWM8也可以配置为 HRPWM。

# 9.5电气特性

在建议运行条件下测得 (除非另有说明)

<table><tr><td colspan="3">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位 S3</td></tr><tr><td colspan="3">数字和模拟IO</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td rowspan="2">VoH</td><td rowspan="2" colspan="2">高电平输出电压</td><td>loH=-8mA</td><td>VDDIO*0.8</td><td></td><td>d</td><td rowspan="2"></td></tr><tr><td>loH=-100μA</td><td>VDDIO-0.2</td><td></td><td></td></tr><tr><td rowspan="2">VoL</td><td rowspan="2" colspan="2">低电平输出电压</td><td></td><td></td><td></td><td></td><td rowspan="2">V</td></tr><tr><td>1oL-10A</td><td></td><td></td><td>0.2</td></tr><tr><td rowspan="4">loH</td><td rowspan="4" colspan="2">所有输出引脚的高电平输出源电</td><td>Level--0</td><td>TBD</td><td colspan="2">3.3</td><td></td><td rowspan="4">mA</td></tr><tr><td></td><td></td><td>100</td><td>TBD</td></tr><tr><td>Level-2</td><td>TBD</td><td></td><td></td></tr><tr><td>Level--3</td><td>TBD</td><td>29.8</td><td>TBD</td></tr><tr><td rowspan="4">loL</td><td rowspan="4" colspan="2">所有输出引脚的低电平输出灌电</td><td>Level--0</td><td>TBD</td><td>4.0</td><td>TBD</td><td rowspan="4">mA</td></tr><tr><td>Level-2</td><td></td><td></td><td>TBD</td></tr><tr><td></td><td>TBD</td><td>200</td><td></td></tr><tr><td>Level--3</td><td>TBD</td><td></td><td>TBD</td></tr><tr><td>VIH</td><td colspan="2">高电平输入电压</td><td></td><td>2.0</td><td>36.0</td><td></td><td>V</td></tr><tr><td>VIL</td><td colspan="2">低电平输入电压</td><td></td><td></td><td></td><td>0.8</td><td>V</td></tr><tr><td>VHYSTERESIS</td><td colspan="2">输入迟滞</td><td></td><td></td><td>320</td><td></td><td>mV</td></tr><tr><td>RPULLDOWN</td><td colspan="2">弱下拉电阻</td><td></td><td>22</td><td>31</td><td>62</td><td>k</td></tr><tr><td>RPULLUP</td><td colspan="2">弱上拉电阻</td><td>上拉和输出被禁</td><td>19</td><td>30</td><td>54</td><td>k</td></tr><tr><td rowspan="4">ILEAK</td><td rowspan="4">引脚漏电</td><td>数字输入</td><td rowspan="2">用0V≤VIN≤VDDI0 模拟驱动器禁用</td><td></td><td></td><td>0.2</td><td rowspan="4">HA</td></tr><tr><td>引ADCINB3</td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td>1.2</td><td></td></tr><tr><td>ADCINB3/VDAC 数字输入</td><td></td><td>5</td><td>2.5</td><td></td></tr><tr><td rowspan="2">C</td><td rowspan="2">输入电容</td><td></td><td></td><td></td><td></td><td></td><td rowspan="2">pF</td></tr><tr><td>模拟引脚(1)</td><td></td><td></td><td></td><td></td></tr><tr><td colspan="8">VREG、POR 和 BOR</td></tr><tr><td>VREG、POR、BOR(2)</td><td colspan="2">VS</td><td></td><td colspan="3"></td><td></td></tr></table>

(1）模拟引脚寄生电容请参阅“ADC输入模型”部分中的“每通道寄生电容”表。(2）请参阅电源管理模块(PMU）部分。

# 9.6热阻特性

# 9.6.1HLQFP-176 PIN封装的热阻特性

<table><tr><td colspan="2"></td><td>C/W (1)</td><td>气流 (lfm) (2)</td></tr><tr><td>R0JC</td><td>结至外壳热阻</td><td>11.5</td><td>N/A estrictio</td></tr><tr><td>ROJB</td><td>结至电路板热阻</td><td>7.1</td><td>N/A</td></tr><tr><td>ROJA (高k PCB)</td><td>结至大气热阻</td><td>20</td><td>0</td></tr><tr><td>PsisT</td><td>结至封装顶部</td><td>0.5</td><td>0</td></tr><tr><td>PsijB</td><td>结至电路板</td><td>7</td><td>0</td></tr></table>

(1）以上值基于JEDEC定义的2S2P系统（基于JEDEC定义的1SOP 系统的Theta JC[ROJc]值除外），将随环境和应用的变化而更改。有关更多信息，请参阅以下EIA/JEDEC标准：

JESD51-2,Integrated Circuits Thermal Test Method Environmental Conditions- Natural Convection (StillAir) JESD51-3,Low Effective Thermal Conductivity Test Board for Leaded Surface Mount Packages JESD51-7, High Effective Thermal Conductivity Test Board for Leaded Surface Mount Packages JESD51-9,Test Boards for Area Array Surface Mount Package Thermal Measurements

(2)Ifm $=$ Linear Feet per Minute

# 9.6.2 HLQFP-100 PIN封装的热阻特性

<table><tr><td colspan="2"></td><td>℃C/W (1)</td><td>气流 (lfm) (2)</td></tr><tr><td>ROJc</td><td>结至外壳热阻</td><td>11.9</td><td>N/A tnictions</td></tr><tr><td>ROJB</td><td>结至电路板热阻</td><td>8.5</td><td>N/A</td></tr><tr><td>ROJA (高k PCB)</td><td>结至大气热阻</td><td>22</td><td>0</td></tr><tr><td>PsijT</td><td>结至封装顶部</td><td>0.6</td><td>0</td></tr><tr><td>PsiJB</td><td>结至电路板</td><td>8.1</td><td>0</td></tr></table>

(3）以上值基于 JEDEC定义的2S2P 系统（基于JEDEC定义的1S0P 系统的Theta JC $[ \mathsf { R } \Theta \mathrm { J } \mathsf { c } ]$ 值除外），将随环境和应用的变化而更改。有关更多信息，请参阅以下EIA/JEDEC标准：

JESD51-2,Integrated Circuits Thermal Test Method Environmental Conditions- Natural Convection (StilAir) JESD51-3,Low Efective Thermal Conductivity Test Board for Leaded Surface Mount Packages JESD51-7, High Effective Thermal Conductivity Test Board for Leaded Surface Mount Packages JESD5l-9,Test Boards for Area Array Surface Mount Package Thermal Measurements

(4)lfm $=$ Linear Feet per Minute

# 9.6.3散热设计注意事项

根据最终应用设计和运行情况，IDD和IDDIO电流可能有所不同。最终产品中超过建议最大功率耗散的系统可能需要额外的散热增强措施。环境温度(TA）随最终应用和产品设计的不同而不同。影响可靠性和功能性的关键参数是结温T，而不是环境温度。因此，应该注意将T保持在指定限值内。应该测量 $\mathsf { T } _ { \mathsf { c a s e } }$ 以评估工作结温 ${ \sf T } _ { \sf { J } \circ }$ 通常在封装顶部表面的中心测量Tcaseo

# 9.7系统

# 9.7.1电源管理模块 (PMU)

# 9.7.1.1 引言

电源管理模块（PMU）可以处理运行器件时所需的所有电源管理功能。

# 9.7.1.2概述

在下图中给出了PMU的框图。可以看出，PMU包含多个子组件，这些子组件将在后续章节中进行介绍。

![](images/9840d54bff894a65dd858d1ae66943ba492dcfca21639df3fde9f46a02c46c03.jpg)  
图9-1PMU方框图

# 9.7.1.2.1 电源轨监视器

PMU在电源轨上有电压监视器，一旦电压在上电期间超过设定的阈值，XRSn信号便会释放为高电平。如果任何电压降至阈值以下，这些电压监视器将使XRSn信号翻转为低电平。后续各节将介绍各种电压监视器。

备注：如果器件在应用运行过程中需要检测电源电压，则建议使用外部监视器（不适合使用内部监视器的应用场景）。

三个电压监视器（I/OPOR、I/O BOR、VDD POR）都必须在器件开始运行（即 XRSn变为高电平）之前解除复位状态。如果触发了任何电压监视器，XRSn将被驱动为低电平，I/O保持高阻抗（特殊引脚除外）。 ×

# 9.7.1.2.1.1 I/O POR（上电复位）监视器

I/O POR 监视器会监控VDDIO 电源轨。在上电期间，这是第一个产生动作的监视器。

# 9.7.1.2.1.2 I/O BOR（欠压复位）监视器

I/O BOR 监视器同样监控VDDIO 电源轨。在上电期间，这是第二个产生动作的监视器。与I/O POR相比，该监视器具有更严格的容差。

只要电压降至低于建议工作电压，都会导致I/O BOR翻转并复位器件，但可以通过将 FLASH_OBR.BOREN（User Option Byte）设置为0来禁用该功能。只有在器件完全启动后，才能禁用I/O BOR。如果I/O BOR被禁用，I/OPOR将在电压下降时复位器件。

备注：I/O POR 阈值的电平远低于VDDIO 的最小建议电压，因此不适合用于需要VDDIO 监控的应用场景。

下图所示为I/OBOR的工作区域。

![](images/f03388340d90fe803b7f723be59d073cc11ba169cb5062cac8451032fbd15c15.jpg)  
图9-2 BOR工作区域

# 9.7.1.2.1.3 VDD POR（上电复位）监视器

VDD POR 监视器监控VDD 电源轨。在上电期间VDD 电压一旦超过设定的阈值，该监视器解除复位状态。  
备注：VDD POR 阈值低于VDD最小建议电压，因此，如果应用中需要VDD 监控，不应该依赖VDD POR。

# 9.7.1.2.2 外部电压监控器使用情况

VDDIO 监控：可使用I/O BOR，因此无需外部监控器来监控I/O 电源轨。  
VDD 监控：如果应用需要监控VDD，则建议使用外部监控器。

# 9.7.1.2.3 延迟模块

在电压监控器解除复位状态之后延迟一段时间XRSn才会变高（通过延迟模块实现）。在外部VREG模式下XRSn延时释放，旨在确保电源电压稳定。延迟时间仅在上电期间（当VDDIO和VDD上升时）有效。

延迟模块有助于实现电源管理模块电气数据和时序中所指定的电源轨最小压摆率。

# 9.7.1.2.4 内部 1.1V LDO 稳压器 (VREG)

内部 VREG由VDDIO电源轨供电，为VDD引脚产生所需的1.1V或1.15V电压将VREGENZ引脚接为低电平则开启内部 VREG。即使用内部VREG后不再需要外电源为VDD供电，但VDD引脚上仍需去耦电容器以确保VREG稳定性和减小瞬时波动。有关详细信息，请参阅VDD 去耦一节。

# 9.7.1.2.5 VREGENZ

VREGENZ引脚可控制内部 VREG的状态。要启用内部 VREG，请将VREGENZ引脚接为低电平。对于从外部为VDD供电（外部VREG）的应用，通过将VREGENZ引脚接至高电平来禁用内部VREG。

备注：并非所有器件封装都具有VREGENZ引脚输出。对于没有VREGENZ的封装，不支持外部 VREG 模式。

# 9.7.1.3 外部元件

# 9.7.1.3.1 去耦电容器

$V _ { \mathsf { D D I O } }$ 和 $V _ { \mathsf { D D } }$ 需要去耦电容器才能正常运行。后续章节将概述这些要求。

# 9.7.1.3.1.1 VDDIO 去耦

在VDDIO上放置最小的去耦电容值。请参阅CvpIo参数（位于电源管理模块电气数据和时序中）。实际使用的去耦电容值取决于驱动VDDIO 的电源。

配置1：根据 CvDDIo参数在每个VDDIO 引脚上放置一个去耦电容器。

备注：将去耦电容器（一个或多个）靠近器件引脚放置至关重要。

# 9.7.1.3.1.2 VDD 去耦

在VDD上放置最小的去耦电容值。请参阅CvoDTOTAL参数（位于电源管理模块电气数据和时序中）。在外部VREG 模式下，实际使用的去耦电容值取决于驱动VDD 的电源。

配置：每个VDD引脚上至少接 $4 . 7 \mathsf { u F } \mathsf { + } 0 . 1 \mathsf { u F }$ 的去耦电容 (总去耦电容>10uF)备注：将去耦电容器（一个或多个）靠近器件引脚放置至关重要。

# 9.7.1.4 电源时序

# 9.7.1.4.1电源引脚联动

强烈建议将所有3.3V电源轨连接在一起并由单个电源供电。该列表包括：

VDDIO

VDDA

此外，连接所有电源引脚以避免任何未连接的情况。

在外部VREG 模式下，所有VDD引脚应连接在一起并由单个电源供电。

在内部 VREG模式下，将所有VDD引脚连接在一起，每个VDD引脚上都有一个电容器连接到引脚。请参阅VDD去耦一节以了解VDD去耦配置。 e

器件上的模拟模块具有较高的PSRR要求；因此，在大多数情况下VDDA上的噪声只有超出电源轨的建议运行条件之后，模拟模均才会出现性能下降。为了改善噪声，推荐在VDDIO 和VDDA之间放置一个π型滤波器。 V

备注：每个电源轨的所有电源引脚在内部连接在一起。所有VDDO引脚在内部连接在一起，所有VDD引脚在内部连接在一起，以此类推。 N

# 9.7.1.4.2信号引脚电源序列

在给器件供电之前，请勿向任何数字引脚施加比VDDIO高0.3V或比VSS低0.3V的电压，也不得向任何模拟引脚施加比VDDA高0.3V或比VSSA低0.3V的电压（包括VREFHI和VDAC）。简单地说，在XRSn变为高电平后才允许驱动信号引脚，且所有3.3V电源轨连接在一起。即使VDDIO和 VDDA 未连接在一起，仍需进行此时序控制。

备注：如果违反上述序列，则可能会发生器件故障，甚至可能造成损坏，因为电流将流经器件中的意外寄生路径。

# 9.7.1.4.3电源引脚电源序列

# 9.7.1.4.3.1 外部VREG/VDD 模式序列

下图展示了外部VREG模式的电源时序控制要求。所有参数的值可在电源管理模块电气数据和时序中找到。

![](images/e4f57559c52cba22ef0278dc0fc5b9382460c113f10361d9b8408fc74eff6e1a.jpg)  
图9-3 外部 VREG上电序列

A. 请参阅“电源管理模块特性”表。 NB. 请参阅“电源管理模块特性”表。 一C. 上电期间，AIlMonitors Release信号在所有POR和 BOR 监控器解除复位后变为高电平。请参阅 PMU方框图。D. 在断电期间，如果任何POR或 BOR 监视器翻转，AIlMonitors Release信号变为低电平。请参阅 PMU方框图。

在上电期间：

1. VDDIO（即3.3V电源轨）应首先以指定的最小压摆率上电。  
2. VDD（即1.1V电源轨）应其次以指定的最小压摆率上电。  
3. 指定了VDDIO 电源轨和VDD 电源轨出现时间之间的时间差。  
4. 在VDDIO-MON-TOT-DELAY 和VXRSNPDELAY 之后，XRSn将被释放，并且器件开始执行启动流程。在XRSn 释放(即变为高电平)  
和开始启动之间还有额外的延迟。请参阅

5.

6.

7.图9-2。

8．I/O BOR 监视器在上电和断电期间具有不同的阈值。

9．在上电期间，VDDIO 和VDD 电源轨都必须在 XRSn 释放之前启动。

在掉电期间：

1．对VDDIO和VDD 中哪个应先断电没有要求；但是有最小压摆率要求。

2．I/OBOR 监视器在上电和断电期间具有不同的阈值点。

3．在断电期间任何POR 或 BOR 监视器翻转都会导致 XRSn 在VXRSN-PD-DELAY 之后变为低电平。

备注：All Monitors Release 信号是一个内部信号。

备注：若有一个外部电路（例如，监控器）正在驱动 XRSn，那么在所有内部和外部驱动源释放 XRSn 引脚之前器件不会启动。

# 9.7.1.4.3.2 内部 VREG/VDD 模式序列

下图展示了内部VREG模式的电源时序控制要求。所有所示参数的值均可在电源管理模块电气数据和时序中找到。

![](images/ddc95b77a7368a093abd97d8a61d1fc8979af8ba86e3bb6094240817a5d9cc86.jpg)  
图9-4内部VREG上电序列

A．请参阅“电源管理模块特性”表。 NLB. 请参阅“电源管理模块特性”表。C. 上电期间，AIlMonitors Release 信号在所有 POR 和 BOR 监控器解除复位后变为高电平。请参阅 PMU方框图。D．在断电期间，如果任何 POR或 BOR 监视器翻转，AIlMonitors Release信号变为低电平。请参阅 PMU方框图。

在上电期间：

1. VDDIO（即3.3V电源轨）应提供指定的最小压摆率。  
2. 在I/O 监视器（I/O POR 和I/O BOR）释放后，内部 VREG 将上电。  
10. 在VDIO-MON-TOT-DELAY 和 VXRSN-PU-DELAY 之后，XRSn将被释放，并且器件开始启动。在XRSn释放（即变为高电平）和启动开始之间有额外的延迟。请参阅

11.

12.

13.图9-2。

3．I/O BOR 监视器在上电和断电期间具有不同的阈值点。

在断电期间：

1．在断电期间对VDDIO的唯一要求是最小压摆率。  
2．I/O BOR监视器在上电和断电期间具有不同的阈值点。  
3．I/O BOR翻转将导致XRSn在VxRSN-PD-DELAY 之后变为低电平，并使内部VREG断电。

备注：AllMonitors Release 信号是一个内部信号。

备注：如果有一个外部电路（例如，监控器）正在驱动XRSn，只有在所有内部和外部驱动源释放XRSn引脚之后器件不会启动。

# 9.7.1.4.3.3 电源时序摘要和违规影响

电源轨的可接受上电顺序汇总如下。此处的“上电”表示相关电源轨已达到建议的最低工作电压。  
备注：错误的上电顺序导致可靠性问题并可能导致损坏。

表9-2外部VREG序列摘要  

<table><tr><td rowspan="2">情形</td><td colspan="3">电源轨上电顺序</td><td rowspan="2">可接受</td></tr><tr><td>VDDIO</td><td>VDDA</td><td>VDD</td></tr><tr><td>A</td><td>1</td><td>2</td><td>3</td><td>是</td></tr><tr><td>B</td><td>1</td><td>3</td><td>2</td><td>是</td></tr><tr><td>C</td><td>2</td><td>1</td><td>3</td><td></td></tr><tr><td>D</td><td>2</td><td>3</td><td>1</td><td></td></tr><tr><td>E</td><td>3</td><td>2</td><td>1</td><td></td></tr><tr><td>F</td><td>3</td><td>1</td><td>2</td><td>1</td></tr><tr><td>G</td><td>1</td><td>1</td><td>2</td><td>是</td></tr><tr><td>H</td><td>2</td><td>2</td><td>1</td><td></td></tr></table>

表9-3内部VREG序列摘要  

<table><tr><td rowspan="2">情形</td><td colspan="2">电源轨上电顺序</td><td rowspan="2">可接受</td></tr><tr><td>VDDIO</td><td>VDDA</td></tr><tr><td>A</td><td></td><td>2</td><td>是</td></tr><tr><td>B</td><td>2</td><td>1</td><td></td></tr><tr><td>C</td><td>Hde</td><td>1</td><td>是</td></tr></table>

备注：应当仅在VDDA达到建议的最低工作电压后才为器件上的模拟模块供电。

# 9.7.1.4.3.4电源压摆率

VDDIO 有最低压摆率要求。如果不满足最低压摆率要求，XRSn可能会来回翻转多次，直到VDDIO越过I/O BOR区域。

备注：XRSn 上的来回翻转对器件没有不利影响，因为只有当 XRSn稳定为高电平时才会开始启动。但是，如果使用器件的 XRSn来控制其他IC的复位信号，则应满足压摆率要求以防止这种来回翻转。 S

VDD 在外部VREG 模式下具有最低压摆率要求。如果未满足此要求，则VDD POR可能会在满足VDD最低工作电压之前释放，并E器件可能无法正常工作。 ×

备注：如果最小压摆率不能满足，则需要一个外部监视器来拉低 XRSn，等到VDD 超过最小工作电压再释放 XRSn, $\dot { \gamma }$ 启动芯片。

# 9.7.1.5电源管理模块电气数据和时序

# 9.7.1.5.1 电源管理模块运行条件

在建议运行条件下测得 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td colspan="7">通用</td></tr><tr><td>CVDDI0（1）（2）</td><td>每个引脚的 VDDIO 电容(7)</td><td></td><td>2.2</td><td>4.7</td><td></td><td>uF</td></tr><tr><td>CVDA(1 （2）</td><td>每个引脚的VDDA 电容(7)</td><td></td><td>2.2</td><td>4.7</td><td></td><td>uF</td></tr><tr><td>SRvDDI0-Up (（3)</td><td>3.3V电源轨（VDDIO）的电源上升 速率</td><td></td><td>8</td><td></td><td>100</td><td>mV/us</td></tr><tr><td>SRVDDI0-DN （3)</td><td>3.3V 电源轨（VDDIO）的电源下降 速率</td><td></td><td>20</td><td></td><td>100</td><td>mV/us</td></tr><tr><td>VBOR-VDDI0-GB （5)</td><td>VDDIO 欠压复位电压保护带</td><td></td><td></td><td>0.15</td><td></td><td>V</td></tr><tr><td colspan="7">外部VREG</td></tr><tr><td>CVDD TOTAL(1）（4)</td><td>总VDD电容(7)</td><td></td><td>10</td><td></td><td></td><td>uF</td></tr><tr><td>SRvDD-UP (3)</td><td>1.1V 电源轨（VDD）的电源上升 速率</td><td></td><td>3.5</td><td></td><td>100</td><td>mV/us</td></tr><tr><td>SRvVDD-DN （3)</td><td>速率</td><td></td><td>10</td><td></td><td>100</td><td>mV/us</td></tr><tr><td>VDDIO-VDD 延迟（6）</td><td>VDDIO和VDD之间的延迟</td><td></td><td>0</td><td></td><td>无限制</td><td>us</td></tr><tr><td colspan="7">内部VREG</td></tr><tr><td>CVDD TOTAL (4)</td><td>总VDD电容（7）</td><td></td><td>10</td><td></td><td>26.8</td><td>uF</td></tr></table>

(1）去耦电容的确切值取决于为这些引脚供电的系统电压解决方案。

(2）建议将3.3V电压轨（VDDIO、VDDA）连接在一起并由单电源供电。

(3）请参阅电源压摆率一节。电源斜坡速率高于最大值会触发片上ESD 保护。

(4）请参阅电源管理模块（PMU）一节，了解总去耦电容的配置。

（5) 建议使用VBORVDIO-GB，避免由于正常电源噪声或 3.3VVDDIO系统稳压器上的负载瞬态事件而导致I/OBOR 复位。要防止在器件正常运行期间发生I/OBOR复位，良好的系统稳压器设计和去耦电容（符合系统稳压器规格）非常重要。在系统级设计时需要关注VBOR-VDDIO-GB的值，此处列出的电压是许多应用的典型值。

(6）3.3V 电源轨上电和1.1V 电源轨上电之间的延迟，请参阅VREG上电顺序摘要表，了解允许的电源上电顺序。

(7）最大电容器容差应为 $20 \text{‰}$

# 9.7.1.5.2 电源管理模块特征

在建议运行条件下测得 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="2">WREG</td><td>内部稳压器输出(通常模式)</td><td></td><td>0.99</td><td>1.1</td><td>1.21</td><td></td></tr><tr><td>内部稳压器输出(高速模式)</td><td></td><td>1.09</td><td>1.15</td><td>1.21</td><td></td></tr><tr><td>VW/REG-PU</td><td>内部稳压器上电时间</td><td></td><td></td><td></td><td></td><td>μs</td></tr><tr><td>VVREG-INRUSH (4)</td><td>内部稳压器浪涌电流</td><td></td><td></td><td></td><td></td><td>mA</td></tr><tr><td>VPOR-VDDIO</td><td>VDDIO上电复位电压</td><td>XRSn释放 之前和之后</td><td></td><td></td><td></td><td>V</td></tr><tr><td>VBOR-VDDIO-UP(1)</td><td>上升时的VDDIO 欠压复位电压</td><td></td><td></td><td>2.7</td><td></td><td>V</td></tr><tr><td>VBOR-VDDI0-DN(1）</td><td>下降时的 VDDIO 欠压复位电压</td><td></td><td></td><td>2.6</td><td></td><td>V</td></tr><tr><td>VPOR-VDD-UP (1)</td><td>上升时的 VDD 上电复位电压</td><td></td><td></td><td>0.95</td><td></td><td>V</td></tr><tr><td>VPOR-VDD-DN （1)</td><td>下降时的 VDD 上电复位电压</td><td></td><td></td><td>0.91</td><td></td><td>V</td></tr><tr><td>VXRSn-PU-DELAY (2)</td><td>上电期间电源上升后的 XRSn释 放延迟</td><td>这是最后的 延迟</td><td></td><td>40</td><td></td><td>us</td></tr><tr><td>VXRSn-PDELAY (2</td><td>断电期间电源下降后的XRSn 翻 转延迟</td><td></td><td></td><td>1.4</td><td></td><td>us</td></tr><tr><td>VDDI0-MON-TOT-DELAY</td><td>VDDIO 监视器（POR、BOR）路径 中的总延迟</td><td></td><td></td><td>145</td><td></td><td>us</td></tr><tr><td rowspan="4"></td><td>VDD POR 发生之后的 XRSn 释放 延迟</td><td rowspan="3">电源处于工 作范围内</td><td></td><td>40</td><td></td><td>us</td></tr><tr><td>VDDIO BOR 发生之后的 XRSn 释 放延迟</td><td></td><td>140</td><td></td><td>us</td></tr><tr><td>VDDIO POR 发生之后的 XRSn 释</td><td></td><td>185</td><td></td><td></td></tr><tr><td>放延迟</td><td></td><td></td><td></td><td></td><td>us</td></tr></table>

请参阅电源电压图。

(1）VPOR-VDD不可用于监控VDD，此阈值低于建议运行条件。如果需要监视VDD，则需要一个外部监控器。

# NS800RT7P65

# Subject to change without notice

(2）电源在越过相应电源轨的最低建议运行条件后被视为完全上电。在该延迟生效之前，所有的POR和BOR 监视器需要解除复位。RC网络延迟将与该延迟相加。  
(3) 断电时，POR或BOR 监视器的复位信号都会立即使XRSn变为低电平。该延迟是任何POR、BOR 监视器产生复位信号和 XRSn变为低电平之间的时间。该延迟和电源的下降速率有关。RC网络延迟将与该延迟相加。C  
(4) 这是内部 VREG开启时在VDDIO电源轨上抽取的瞬态电流，此时 VDDIO 电源轨上可能会出现一些压降，有可能导致VREG 逐步上升。这不会对器件产生不利影响，可以通过在VDDI0上使用足够的去耦电容器或选择能够提供此瞬态电流的LDO或直流/直流稳压器来降低影响。 X

![](images/19e3e92d7a9fe3ade7521bb92be92facc408a25b65466189237d0a1ba8eb53a3.jpg)  
图9-5电源电压

# 9.7.2复位时序

XRSn是器件复位引脚。它用作输入和漏极开路输出。该器件内置上电复位（POR）和欠压复位（BOR）监控器。在上电期间，监控器电路会将XRSn引脚保持为低电平。有关更多详细信息，请参阅电源管理模块（PMU）部分。看门狗或NMI看门狗复位也会驱动引脚至低电平。外部开漏电路可以驱动该引脚，从而使器件复位生效。

应在XRSn和VDDIO之间放置一个阻值为 $2 . 2 \mathsf { k } \Omega$ 至10kΩ的电阻。应在XRSn和VSS之间放置一个电容器进行噪声滤除；电容应为100nF或更小 $\backprime _ { \circ }$ 下图显示了推荐的复位电路。

![](images/d8089c5aca10020e5cf7129002ba9858ae5dacb78a0de416afad33776189a906.jpg)  
图9-6复位电路

# 9.7.2.1复位源

“复位信号”表总结了各种复位信号及其对器件的影响。

<table><tr><td>复位源</td><td>CPU1内 核复位</td><td>CPU1外设 复位</td><td>CPU2内 核复位</td><td>CPU2外设 复位</td><td>JTAG/调试 逻辑复位</td><td>IOs 状态</td><td>XRSn输 出</td></tr><tr><td>POR</td><td>是</td><td>是</td><td>是</td><td>是</td><td>是</td><td>高阻态</td><td>是</td></tr><tr><td>BOR</td><td>是</td><td>是</td><td>是</td><td>是</td><td>是</td><td>高阻态</td><td>是</td></tr><tr><td>XRSn引脚</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td></td></tr><tr><td>SIMXRS 复位</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>是</td></tr><tr><td>IWDG2RST (IWDG2复位)</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香 esx</td><td>高阻态</td><td>是</td></tr><tr><td>LVDRST (LVD 复位）</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>是</td></tr><tr><td>PLLLOLRST (PLL失锁复位)</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>是</td></tr><tr><td>CLKFAILRST (时钟监测复位)</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>是</td></tr><tr><td>LPWRRST (低功耗复位)</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>是</td></tr><tr><td>STYDBGRST (STANDBY debug 复位)</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>香</td></tr><tr><td>CPURST (内部 CPU复位)</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>香</td></tr><tr><td>SMPURST (SMPU 监控复位)</td><td>是</td><td>是e</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>否</td></tr><tr><td>CPU1.WWDGRST (WWDG复位）</td><td>是 X</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>是</td></tr><tr><td>CPU1.NMIWDRSn （NMIWDG复位）</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>是</td></tr><tr><td>CPU1.IWDG1RST (IWDG1复位）</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>是</td></tr><tr><td>CPU1.LOCKUPRST （内核 lockup复位）</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>是</td></tr><tr><td>CPU1.SOFTRST （内部软复位)</td><td>是</td><td>是</td><td>是</td><td>是</td><td>香</td><td>高阻态</td><td>是</td></tr><tr><td>CPU2.WWDGRST (WWDG复位）</td><td>香</td><td>香</td><td>是</td><td>是</td><td>香</td><td>无影响</td><td>香</td></tr><tr><td>CPU2.NMIWDRSn (NMIWDG 复位)</td><td>香</td><td>香</td><td>是</td><td>是</td><td>香</td><td>无影响</td><td>香</td></tr><tr><td>CPU2.IWDG1RST (IWDG1复位)</td><td>香</td><td>香</td><td>是</td><td>是</td><td>香</td><td>无影响</td><td>香</td></tr><tr><td>CPU2.LOCKUPRST （内核 lockup 复位）</td><td>香</td><td>香</td><td>是</td><td>是</td><td>香</td><td>无影响</td><td>香</td></tr><tr><td>CPU2.SOFTRST （内部软复位)</td><td>香</td><td>香</td><td>是</td><td>是</td><td>香</td><td>无影响</td><td>香</td></tr></table>

复位源可以分为四类：

(1）上电/欠电复位：POR/BOR，复位所有的逻辑。

# NS800RT7P65

(2）芯片级复位：

XRSn/SIMXRS/CPU1.WWDGRST/CPU1.IWDG1RST/IWDG2RST/CPU1.NMIWDGRST/LVDRST/PLLLOLRST/CLKFAILRST/CPU1.LOCKUPRST/CPU1.SOFTRST/LPWRRST，这些复位能复位芯片里几乎所有的资源，除了调试模块，同时也可以输出到XRSn端子上去。

(3）系统级复位：SBYDBGRST/CPURST/SMPURST，复位大部分的逻辑，但是不输出到XRSn 端子上。

(4）CPU2子系统复位：CPU2.WWDGRST/CPU2.IWDG1RST/CPU2.NMIWDTRST/CPU2.LOCKUPRST/CPU2.SOFTRST，复位 CPU2，CPU2独立配置寄存器及分配给CPU2的外设。

# 9.7.2.2复位电气数据和时序

# 9.7.2.2.1.1 复位 XRSn 时序要求

<table><tr><td></td><td></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>th (引导模式)</td><td>引导模式引脚的保持时间</td><td>1.5</td><td></td><td>ms GO</td></tr><tr><td>tw (RSL2)</td><td>脉冲持续时间，热复位时XRSn 处于低电平</td><td>10</td><td>.</td><td></td></tr></table>

# 9.7.2.2.1.2 复位XRSn开关特性

在建议运行条件下测得 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>tw (RSL1)</td><td>脉冲持续时间，XRSn在电源稳定后由器件 驱动为低电平</td><td>1</td><td>100</td><td></td><td>us</td></tr><tr><td>tboot-flash</td><td>在闪存中第一次取指令之前的引导 ROM 执 行时间</td><td>al</td><td></td><td>1.2</td><td>ms</td></tr></table>

# 9.7.2.2.1.3复位时序图

![](images/93d4177af2ce5cea6ce049c74215c70aaaff9a7d66b574ca0bbafb8b38438a31.jpg)  
图9-7上电复位

A. XRSn 引脚可以由监控器或外部上拉电阻从外部驱动，请参阅“引脚属性”表。片上监控器将保持该引脚为低电平，直到电源处于有效范围内。 ?  
B. 从 POR源（参阅“复位源”部分）复位后，引导ROM代码将对引导模式引脚进行采样。基于引导模式引脚的状态，引导代码分支到目的内存或者引导代码功能。

![](images/532f6489f7bed569e1c86daab902f7d065d9af96e12185ba745d047b50bf7a01.jpg)  
图9-8热复位

# 9.7.3时钟规格

# 9.7.3.1 时钟源

表9-4基准时钟源  

<table><tr><td>时钟源</td><td>说明</td></tr><tr><td>MIRC1</td><td>内部振荡器1。 无外部引脚10MHz内部振荡器。</td></tr><tr><td>MIRC2 (1 (2)</td><td>内部振荡器2。 无外部引脚10MHz内部振荡器。 strictiO</td></tr><tr><td>X1 (HXTL） (2）</td><td>连接在X1和X2引脚之间的外部晶体或谐振器，或单端连接在X1引脚的时钟。</td></tr></table>

（1）复位时，内部振荡器2（MIRC2）为PLL（OSCCLK）的默认时钟源。(2）支持 MIRC2和晶振时钟停止检测功能。

![](images/3cbbdb7a6d641dc22a6233e6fd958bb66f8fa6e642b9a3acfa7f4214941e0650.jpg)

<table><tr><td>时钟</td><td>用途</td><td>说明</td></tr><tr><td>LIRC</td><td>外设：可作为 IWDG2,AWK,LPTIM 时钟</td><td>频率：128KHz 支持频率微调</td></tr><tr><td>MIRC1</td><td>系统：可作为系统时钟 外设：可作为 IWDG1,AWK,LPTIM 时钟</td><td>频率：10MHz 支持频率微调 on</td></tr><tr><td>MIRC2</td><td>系统：可作为系统时钟 外设：可作为CANFD，CAN1时钟</td><td>频率：10MHz 支持频率微调 支持时钟停止监测 频率范围：8MHz~32MHz Restrictio</td></tr><tr><td>HXTL</td><td>系统：可作为系统时钟 外设：可作为CANFD，CAN1时钟 三路时钟输出：PLLP,PLLQ,PLLR</td><td>外部时钟(X1):1MHz~50MHz 支持时钟停止监测 输入频率范围：2MHz~50MHz 输出频率范围：10MHz~400MHz</td></tr><tr><td>OSCCLK</td><td>PLL参考时钟</td><td>参考时钟选择： MIRC1、MIRC2、HXTL 支持失锁监测 三个时钟源：MIRC1、MIRC2、HXTL 频率范围：2MHz~50MHz 可通过寄存器选择时钟源</td></tr><tr><td>AUXCLKIN</td><td></td><td>输入频率范围：1MHz~50MHz 四个时钟源：MIRC1、MIRC2、HXTL、PLL 最高频率：400MHz</td></tr><tr><td>CPUCLK</td><td>CPU时钟 CPU(Cache,ITCM,DTCM)</td><td>可通过寄存器选择时钟源 最高频率400MHz 可通过寄存器选择分频系数 可选择分频为：1，2，4，8，..,，256，512</td></tr></table>

<table><tr><td>时钟</td><td>用途</td><td>说明</td></tr><tr><td>SYSTICK</td><td>CPU系统定时器时钟</td><td>CPUCLK的8分频</td></tr><tr><td>HCLK</td><td>FLAHCU NMIWDT,DEBUGMCU,FMU,AES,TRNG, LIN(BAUD),CAN, MMATH,EXTI,WWDG,IWDG1, STIM</td><td>最高频率 200MHz 可通过寄存器选择分频系数 可选择分频为：1，2</td></tr><tr><td>HCLK_FLASH</td><td>FLASH</td><td>最高频率150MHz</td></tr><tr><td>HCLK_TRACE</td><td>TPIU</td><td>最高频率100MHz 可通过寄存器选择分频系数 可选择分频为：1，2，4，8，16</td></tr><tr><td>HCLK_EMIF</td><td>EMIF</td><td>最高频率100MHz 可通过寄存器选择分频系数 可选择分频为：1，2，4，8，16</td></tr><tr><td>PCLK1</td><td>ePWM,eCAP,eQEP,ADC,C C,XBAR, SDFM,ANALOGSS,SYSC</td><td>最高频率 200MHz 可通过寄存器选择分频系数 可选择分频为：1，2，4，8，16</td></tr><tr><td>PCLK1_HRPWM</td><td>HRPW</td><td>最高频率180MHz 可通过 寄存器选择分频系数 可选择分频为：1，2</td></tr><tr><td></td><td>UART,SPI,I2C,PMBUS,BTIM,EPG,DCC, SDIO NONOSENSENIONU</td><td>最高频率200MHz 可通过 寄存器选择分频系数 可选择分频为：1，2，4，8，16</td></tr><tr><td>PCLK2_TIM</td><td>TIM</td><td>最高频率200MHz 可通过 寄存器选择分频系数 可选择分频为：1，2，4，8</td></tr></table>

<table><tr><td>时钟</td><td>用途</td><td>说明</td></tr><tr><td></td><td></td><td>注：PCLK2_TIM也是APB2分频器生成的时 钟。在 RCC_CFGR.APB2DIV[2:0]=3&#x27;b000 即 APB2不分频的情况下频率同PCLK2。其他设定 即有分频的情况下频率是PCLK2的2倍。</td></tr><tr><td>PCLK5</td><td>LPTIM,IWDG2,AWK,PWR</td><td>最高频率50MHz 可通过寄存器选择分频系数</td></tr><tr><td>CANFDCLK</td><td>CANFD Bit Clock</td><td>HXTL、MIRC2 频率范围：1MHz~200MHz</td></tr><tr><td>CAN1CLK</td><td>CAN1 Bit Clock</td><td>五个时钟源可选：HCLK4、PLLR、AUXCLKIN、 HXTL、MIRC2 频率范围：1MHz~200MHz</td></tr><tr><td>LINCLK</td><td>LIN Baud Clock dentia</td><td>LINCLK 时钟源：HCLK 最高频率200MHz</td></tr></table>

# 9.7.3.2时钟频率、要求和特性

本节提供了输入时钟的频率和时序要求、PLL锁定时间、内部时钟的频率以及输出时钟的频率和电气特性。

# 9.7.3.2.1 输入时钟频率和时序要求，PLL锁定时间

# 9.7.3.2.1.1 输入时钟频率

<table><tr><td colspan="2"></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>f (HXTL)</td><td>频率，X1/X2，来自外部晶体或谐振器</td><td>8</td><td>32 X</td><td>MHz</td></tr><tr><td>f x1)</td><td>频率，X1，来自外部振荡器</td><td>2</td><td>50</td><td>MHz</td></tr><tr><td>f Aux0</td><td>频率，AUXCLKIN，来自外部振荡器</td><td>2 □</td><td>50</td><td>MHz</td></tr></table>

# 9.7.3.2.1.2 HXTL振荡器电气特性

在建议运行条件下测得 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>X1 VIL</td><td>有效低电平输入电压 (比较器)</td><td>-0.3</td><td></td><td>0.3 *VDDIO</td><td>V</td></tr><tr><td>X1 VIH</td><td>有效高电平输入电压 (比较器)</td><td>0.7*VDDI0</td><td></td><td>VDDIO + 0.3</td><td>V</td></tr></table>

# 9.7.3.2.1.3 使用外部时钟源（非晶体）时的X1输入电平特性

在建议运行条件下测得 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>X1 VIL</td><td>有效低电平输入电压</td><td>-0.3</td><td>0.3 * VDDIO</td><td>V</td></tr><tr><td>X1 VIH</td><td>有效高电平输入电压</td><td>0.7 *VDDIO</td><td>VDDIO + 0.3</td><td>V</td></tr></table>

# 9.7.3.2.1.4 X1时序要求

<table><tr><td colspan="2"></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>tf (x1)</td><td>下降时间，×1</td><td></td><td>6</td><td>ns</td></tr><tr><td>tr x）</td><td>上升时间，×1</td><td></td><td>6</td><td>ns</td></tr><tr><td>tw x1L)</td><td>脉冲持续时间，X1低电平</td><td>45%*周期</td><td>55%*周期</td><td>ns</td></tr><tr><td>tw (X1H)</td><td>脉冲持续时间，X1高电平</td><td>45%*周期</td><td>55%*周期</td><td>ns</td></tr></table>

# 9.7.3.2.1.5 AUXCLKIN 时序要求

<table><tr><td colspan="2"></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>tf (AUXI)</td><td>下降时间，AUXCLKIN</td><td></td><td>6</td><td>ns</td></tr><tr><td>t (AuxI)</td><td>上升时间，AUXCLKIN</td><td></td><td>6</td><td>ns</td></tr><tr><td>tw (AUXL)</td><td>脉冲持续时间，AUXCLKIN 低电平</td><td>45%*周期</td><td>55%*周期</td><td>ns</td></tr><tr><td>tw (AUXH)</td><td>脉冲持续时间，AUXCLKIN高电平</td><td>45%*周期</td><td>55%*周期</td><td>ns</td></tr></table>

# 9.7.3.2.1.6 PLL特性

在自然通风条件下的工作温度范围内测得 (除非另有说明)

<table><tr><td>参数</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>PLL锁定时间</td><td></td><td></td><td></td><td></td></tr><tr><td>PLL 锁定时间(1)</td><td></td><td>5us+ (1024* （PLLN+1) *tc (scci)）</td><td></td><td>us</td></tr></table>

(1）此处的 PLL 锁定时间定义了PLL启用（RCC_CR.PLLEN=1）后PLL锁定所需的典型时间。

# 9.7.3.2.1.7 XCLKOUT电气特性－旁路或启用 PLL

在建议运行条件下测得 (除非另有说明)

<table><tr><td colspan="2">参数(1)</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>tf (xco）</td><td>下降时间，XCLKOUT</td><td></td><td>5</td><td>ns</td></tr><tr><td>tr (xco)</td><td>上升时间，XCLKOUT</td><td></td><td>5</td><td>ns</td></tr><tr><td>tw (xcoL）</td><td>脉冲持续时间，XCLKOUT低电平</td><td>H-2 (2)</td><td>H+2 (2)</td><td>ns</td></tr><tr><td>tw (XCOH)</td><td>脉冲持续时间，XCLKOUT高电平</td><td>H-2 (2)</td><td>H+2 (2)</td><td>ns</td></tr><tr><td>f (xco）</td><td>频率，xCLKOUT</td><td></td><td>50</td><td>MHz</td></tr></table>

(1）假定这些参数有10pF的负载。 (2） $\mathsf { H } = 0 . 5 \mathsf { t } _ { \mathrm { c } }$ (xco） IN

# 9.7.3.2.1.8 内部时钟频率

<table><tr><td></td><td></td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>f (syscCLK)</td><td>频率，器件（系统）时钟</td><td></td><td></td><td>400</td><td>MHz</td></tr><tr><td>tc (sysCLK)</td><td>周期，器件（系统）时钟</td><td>2.5</td><td></td><td></td><td>nsS</td></tr><tr><td>f (INTCLK)</td><td>频率，PLL的参考时钟 (f (INTCLK) =f (PLCL) /N)</td><td>2</td><td></td><td>50</td><td>MHz</td></tr><tr><td>f(vcocLr)</td><td>频率，系统 PLL VCO (在 ODIV 之前)</td><td></td><td></td><td>800</td><td>MHz</td></tr><tr><td>f (PLCLK)</td><td>频率，系统 PLL 输出 (在 SYSCLK分频器之前)</td><td></td><td></td><td>400</td><td>MHz</td></tr><tr><td>f (PLL_LIMP)</td><td>频率，PLL跛行频率(1)</td><td></td><td></td><td>800/PLLP (2）</td><td>MHz</td></tr><tr><td>f (HCLK)</td><td>频率，HCLK</td><td></td><td></td><td>200</td><td>MHz</td></tr><tr><td>f (PCLK1)</td><td>频率，PCLK1</td><td></td><td></td><td>200</td><td>MHz</td></tr><tr><td>f (PCLK2)</td><td>频率，PCLK2</td><td></td><td></td><td>200</td><td>MHz</td></tr><tr><td>f (PCLK5)</td><td>频率，PCLK5</td><td></td><td></td><td>50</td><td>MHz</td></tr><tr><td>f (osccLk)</td><td>频率，OSCCLK (MIRC1、MIRC2、HXTL或 X1)</td><td></td><td>NXRRSt</td><td>50</td><td>MHz</td></tr><tr><td>f (EPWMO</td><td>频率，EPWMCLK</td><td></td><td></td><td>200</td><td>MHz</td></tr><tr><td>f (HRPWM)</td><td>频率，HRPWMCLK</td><td></td><td></td><td>200</td><td>MHz</td></tr><tr><td colspan="2"></td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr></table>

(1）OSCCLK无效时的PLL输出频率（OSCCLK丢失导致PLL工作在跛行模式）。(2）PLLP是PLL的输出时钟分频配置位，请详见用户手册中寄存器 RCC_PLLCR2的 BIT[21:17]。

# 9.7.3.3输入时钟和 PLL

除了内部振荡器外，还支持三种类型的外部时钟源：

单端3.3V外部时钟。时钟信号应连接到X1（如图 9-9所示），且RCC_CR.HXTLEN位设置为1。： 外部晶体。如图9-10所示，晶体应连接在X1和X2之间，其负载电容器连接至 ${ \tt V S S } _ { \tt S }$ 外部谐振器。如图9-11所示，谐振器应连接在X1和X2之间，且其接地端连接至VSSo

![](images/3b75ed0947b954731181c2aec6f709e1fff772da512f498047c3a8039174c267.jpg)  
图9-9单端3.3V外部时钟

![](images/bf5871dfd96971aa601ab84e583177e77cc0b3c3609ce5a276d8af816731b4e2.jpg)  
图9-10 外部晶体

![](images/d1867fabc7f788cd99470ffbcc4f71ec8fc1259e1fe22f9a9c0266282e30a1f9.jpg)  
图9-11外部谐振器

# 9.7.3.4 HXTL振荡器

# 9.7.3.4.1 引言

该器件中的晶体振荡器是一种嵌入式电振荡器，当与兼容的石英晶体（或陶瓷谐振器）配对使用时，可生成器件所需的系统时钟。

# 9.7.3.4.2概述

以下几节将介绍电振荡器和晶体的元件。

# 9.7.3.4.2.1 电子振荡器

该器件中的电子振荡器是皮尔斯振荡器。当内部的Pierceinverter与一个兼容的晶体配对时，会形成振荡电路。该振荡电路在晶体的基频处振荡。下图所示为电子振荡器和振荡电路的元件。 L

![](images/ef77149c41edc2a40248c6249eb29238646797779b32f41060757703fb564e0c.jpg)

# 9.7.3.4.2.1.1运行模式

此器件中的电振荡器有两种工作模式：晶体模式和单端模式。

# 9.7.3.4.2.1.1.1晶体的工作模式

在晶体工作模式下，必须将带有负载电容器的石英晶体连接到×1和 $\times 2 0$

当 RCC_CR.HXTLEN $\sp { \underline { { \mathbf { \Lambda } } } } = \mathbf { 1 } $ ， $\mathsf { R C C \_ C R . H X T L B Y P = 0 }$ 时，会启用此工作模式。反馈环路有一个内部偏置电阻器，因此不应使用外部偏置电阻器。添加外部偏置电阻器会产生与内部 Rbias并联的电阻，从而移动工作偏置点并可能导致波形削波、占空比超出规格以及有效负阻降低。

# 9.7.3.4.2.1.1.2单端工作模式

在单端工作模式下，一个时钟信号连接至X1，而×2悬空。在此模式下不应使用石英晶体。

当 RCC_CR.HXTLEN $\lvert = 1$ ，RCC_CR.HXTLBYP $^ { \prime = 1 }$ 时会启用此模式。

在此工作模式下，X1上的时钟通过一个缓冲器(Buffer）传递到芯片的其余部分。有关缓冲器的输入要求，请参阅使用外部时钟源（非晶体）时的X1输入电平特性表。

# 9.7.3.4.2.1.2 XCLKOUT 上的 HXTL输出

通过配置RCC_MCOCR.MCOxSEL和RCC_MCOCR.MCOXDIV，RCC_MCOCR.MCOXEN寄存器，可以将馈入芯片其余部分的电振荡器输出引出到XCLKOUT上以供观察。如需查看输出XCLKOUT的GPIO的列表，请参阅“GPIO多路复用引脚”表。

# 9.7.3.4.2.2 石英晶体

石英晶体可以由LCR（电感-电容-电阻）电路进行电学表征。然而与LCR电路不同，晶体由于低动态电阻而具有非常高的Q值，并且阻尼也非常低。晶体元件如图9-13晶体电学表征所示，并在下文中有相应说明。

![](images/02494bb0e79f9403fd551bcc732283a63bcdc29043a2d0e8eea99d7d638554f2.jpg)  
图9-13 晶体电学表征

Cm（动态电容）：表征晶体的弹性  
Lm（动态电感）:表征晶体的振动质量 Rm（动态电阻）：表征晶体内的电阻损耗 fide  
C0（并联电容）:由两个晶体电极和杂散封装电容形成的电容  
CL（负载电容）:晶体在其电极处看到的电容请注意，大多数晶体制造商将CL指定为晶体引脚上的有效电容，而一些晶体制造商将CL指定为仅其中一个晶体引脚上的电容。  
请与晶体制造商核实CL的指定值，以便在计算中使用正确的值。

根据图7-12所示，CL1和CL2是串联的；因此，要找到晶体看到的等效总电容，必须应用电容串联公式：如果 ${ \mathsf { C L 1 } } = { \mathsf { C L 2 } }$ ，只需计算[CL1]/2即可。

建议将杂散 PCB 电容与该值相加。合理的估算值为3pF至 5pF，但实际值将取决于相关的 $\mathsf { P C B } _ { \circ }$ 请注意，电振荡器和晶体都需要负载电容。所选的值必须同时满足电振荡器和晶振的要求。

CL对晶体的影响是频率牵引。如果有效负载电容低于目标值，晶体频率将增加，反之亦然。然而，频率牵引的影响通常非常小，通常会导致与标称频率相差不到10ppm。

# 9.7.3.4.2.3 GPIO工作模式

在此器件上，X1和X2分别可用作GPIO19和GPIO18，具体取决于HXTL的工作模式。请参阅用户手册中的“外部振荡器(HXTL）”一节。

# 9.7.3.4.3 功能运行

# 9.7.3.4.3.1 ESR有效串联电阻

有效串联电阻是晶体在谐振时提供给电子振荡器的电阻负载。ESR越高，Q值越低，晶体启动或保持振荡的可能性就越小。ESRS 一和晶体元件之间的关系如下所示。

$$
E S R = R m * ( 1 + \frac { C 0 } { C L } )
$$

请注意，ESR与晶体的动态电阻不同，但如果有效负载电容远高于并联电容CO、则可以按此近似计算。

# 9.7.3.4.3.2 Rneg负电阻

负电阻是电振荡器向晶体呈现的阻抗。为确保晶体在所有条件下都能启动，普遍的做法是让 $\mathsf { R n e g } > 3$ 倍ESR至5倍 $\mathsf { E S R } _ { \odot }$ 请注意，启动晶体所需的能量略大于维持振荡所需的能量；因此，如果能够确保在启动时满足负电阻要求，则维持振荡将不是问题。

# 9.7.3.4.3.3启动时间

在选择晶体电路的元件时，启动时间是一个重要的考虑因素。如Rneg负电阻一节所述，为了在所有条件下实现可靠启动，建议昌体的 $\mathsf { R n e g } > 3$ 倍 ESR至5倍ESR。 n

晶体 ESR和阻尼电阻(Rd）会极大地影响启动时间。这两个值越高，晶体启动所需的时间就越长。较长的启动时间通常表明晶体和元件未正确匹配。 一

如需了解典型的启动时间，请参阅晶体振荡器规格。请注意，此处指定的数字是仅供参考的典型数字。实际启动时间在很大程度上取决于所涉及的晶体和外部元件。

# 9.7.3.4.3.4 Drive Level (DL)

Drive Level是指电子振荡器所提供以及晶体耗散的功率。晶体制造商数据表中指定的最大driverlevel通常是晶体在不损坏或显著缩短使用寿命的情况下可以耗散的最大功率。另一方面，电子振荡器指定的DL是它可以提供的最大功率。电子振荡器提供的实际功率不一定是最大功率，具体取决于晶体和电路板元件。

如果电子振荡器的实际DL超过晶体的最大DL规格，则应使用阻尼电阻(Rd）以限制电流并降低晶体的功率耗散。请注意，Rd会降低电路增益；因此，应评估要使用的实际值，以确保满足启动和持续振荡的所有其他条件。

# 9.7.3.4.4 如何选择晶体

请参考晶体振荡器规格：选择一个晶体频率（例如，20MHz）。

1. 确认晶体的ESR $\mathtt { < = } 5 0 \Omega$ ，符合 $2 0 M H z$ 的规格。  
2. 确认晶体制造商的负载电容要求位于6pF和12pF之间，符合 $2 0 M H z$ 的规格。如前所述，CL1和CL2是串联的；因此，如果 ${ \mathsf { C L 1 } } = { \mathsf { C L 2 } }$ ，则有效负载电容 $\mathsf { C L } = [ \mathsf { C L 1 } ] / 2 \mathsf { \Lambda }$ 在此基础上加上电路板寄生效应会得到 ${ \mathsf { C l } } = [ { \mathsf { C l } } ] ] / 2 +$ 杂散电容  
3. $\mathsf { D L } > = 1 \mathsf { m W } _ { \odot }$ 解使用Rd时要考虑的其他要点。

# 9.7.3.4.5测试

建议用户让晶体制造商使用其电路板对晶体进行完整表征，以确保晶体始终启动并保持振荡。

下面简要概述了可执行的一些测量：

由于晶体电路对电容非常敏感，建议不要将示波器探针连接到X1和X2。如果必须使用示波器探针来监测X1/X2，则应使用输入电容小于1pF的有源探针。 ia

频率:

1. 在 XCLKOUT 上引出 HXTL。  
2． 测量该频率作为晶体频率。

负电阻：

1．在XCLKOUT上引出 HXTL。  
2．在负载电容器之间放置一个与晶体串联的可变电阻。  
3. 增加可变电阻的阻值，直到XCLKOUT上的时钟停止。  
4．该电阻加上晶体的实际 ESR 就是电振荡器的负电阻。

启动时间：

1．关闭 HXTL。

2．在 XCLKOUT上引出 HXTL。

3．开启 HXTL并测量 XCLKOUT 上的时钟保持在 $4 5 \%$ 和 $5 5 \%$ 占空比范围内所需的时间。

# 9.7.3.4.6常见问题和调试提示

晶体无法启动：  
浏览如何选择晶体部分，确保符合要求。  
晶体需要很长时间才能启动：  
如果使用了阻尼电阻Rd，可能阻值过高。  
如果未使用阻尼电阻，则晶体 ESR过高或由于高负载电容而导致电路增益过低。

# 9.7.3.4.7晶体振荡器规格

# 9.7.3.4.7.1晶体振荡器参数

<table><tr><td colspan="2"></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>CL1、CL2</td><td>负载电容</td><td>10</td><td>18</td><td>pF</td></tr></table>

# 9.7.3.4.7.2 晶振等效串联电阻（ESR）要求

对于晶振等效串联电阻（ESR）需求表：

1. 晶振并联电容（CO）应小于或等于7pF。   
2． ESR $=$ 负电阻/3

表9-5 晶振等效串联电阻（ESR）要求  

<table><tr><td>晶体频率 (MHz)</td><td>最大 ESR (Ω) (CL1 = CL2 = 10pF)</td></tr><tr><td>8</td><td>120</td></tr><tr><td>12</td><td>80</td></tr><tr><td>16</td><td>60</td></tr><tr><td>24</td><td>40</td></tr><tr><td>? 32</td><td>30</td></tr></table>

# 9.7.3.4.7.3晶体振荡器电气特性

在建议运行条件下 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="2">启动时间 (1）</td><td>f=8MHz</td><td>ESR最大值 =110Ω CL1=CL2 =10pF</td><td>4</td><td></td><td></td><td>ms</td></tr><tr><td>f=16 MHz</td><td>ESR最大值 =60Ω CL1= CL2=10pF</td><td>2</td><td></td><td></td><td>ms</td></tr></table>

(1) 启动时间取决于晶体和振荡电路元件。建议晶体供应商使用所选晶体来表征应用。

# 9.7.3.5内部振荡器

为了减少电路板生产成本和缩短应用开发时间，本器件都包含两个独立的内部振荡器，称为MIRC1和MIRC2。默认情况下，MIRC2设置为系统参考时钟（OSCCLK）源，MIRC1设置为备用时钟源。

在建议运行条件下测得 (除非另有说明)  

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>fMIRC</td><td>频率,MIRC1(1)</td><td>-40°C至125°℃</td><td>9.88 (-1.2%)</td><td>10</td><td>. 10.12 (+1.2%) xestr</td><td>MHz</td></tr><tr><td>fMIRC- STABILITY</td><td>室温下的频率稳定性</td><td>25°C,VDD=1.1V</td><td></td><td>±0.1 X</td><td></td><td>%</td></tr><tr><td>tINTOSC-ST</td><td>启动和趋稳时间</td><td></td><td></td><td>20</td><td></td><td>us</td></tr></table>

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>fMIRC</td><td>频率,MIRC2(1)</td><td>-40°℃C至125°C</td><td>9.88 (-1.2%)</td><td>10</td><td>10.12 (+1.2%)</td><td>MHz</td></tr><tr><td>fMIRC- STABILITY</td><td>室温下的频率稳定性</td><td>. 25°C,VDD=1.1V</td><td></td><td>±0.1</td><td></td><td>%</td></tr><tr><td>tINTOSC-ST</td><td>启动和趋稳时间</td><td></td><td></td><td>20</td><td></td><td>us</td></tr></table>

(1）由于回流焊的热应力和机械应力，MIRC频率可能会发生偏移。

# 9.7.3.5.1 LIRC 特性

在建议运行条件下测得 (除非另有说明)  

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>fLIRC</td><td>频率(1</td><td>-40℃至125℃</td><td>121.6(-5%)</td><td>128</td><td>134.4(5%)</td><td>KHz</td></tr><tr><td>fLIRC-STABILITY</td><td>室温下的频率稳定性</td><td>25℃</td><td></td><td>±0.1</td><td></td><td>%</td></tr><tr><td>tINTOSC-ST</td><td>启动和趋稳时间</td><td></td><td></td><td>60</td><td></td><td>us</td></tr></table>

(1）由于回流焊的热应力和机械应力，LIRC频率可能会发生偏移。

# 9.7.4闪存参数

下表列出了不同时钟频率下所需的最低闪存等待状态。等待状态是寄存器FLASH_ACR[LATENCY]中设置的值。

表9-6不同时钟频率下所需的最低闪存等待状态  

<table><tr><td>BUSCLK频率</td><td>FLASHDIV设定值</td><td>FLASHCLK 频率</td><td>LATENCY设定值</td></tr><tr><td>BUSCLK≤ 30MHz</td><td>0</td><td>BUSCLK</td><td>0 X</td></tr><tr><td>BUSCLK≤60MHz</td><td>0</td><td>BUSCLK</td><td>1</td></tr><tr><td>BUSCLK ≤90MHz</td><td>0</td><td>BUSCLK</td><td>XRestNC</td></tr><tr><td>BUSCLK≤120MHz</td><td>0</td><td>BUSCLK</td><td></td></tr><tr><td>BUSCLK≤150MHz</td><td>0</td><td>BUSCLK</td><td>4</td></tr><tr><td>BUSCLK≤210MHz</td><td>1</td><td>BUSCLK/2</td><td>2</td></tr></table>

(1）当使用 MIRC作为所示频率范围的时钟源时，闪存睡眠操作需要一个额外的等待状态。任何等待状态FLASH_ACR[LATENCY]更改都必须在开始睡眠模式操作之前进行。

下表列出了闪存参数。

<table><tr><td colspan="2">参数</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>编程时间</td><td>64数据位+ECC位</td><td></td><td>76</td><td></td><td>us</td></tr><tr><td>扇区擦除时间</td><td>1KB (扇区）</td><td></td><td>14</td><td></td><td>ms</td></tr><tr><td>整个闪存 Bank擦除时间</td><td>512KB (主存储区单个 Bank)</td><td></td><td>14</td><td></td><td>ms</td></tr><tr><td>Tretention数据保持持续时间（TJ=85C) C</td><td></td><td>15</td><td></td><td></td><td>年</td></tr><tr><td>擦写次数</td><td></td><td></td><td></td><td>10000</td><td>次</td></tr></table>

# 9.7.5 RAM 参数

当ITCM/DTCM的ECC校验功能无效时，最高工作频率是400MHz，如果ECC校验功能有效时，最高工作频率是 $3 0 0 M H z _ { \circ }$

# 9.7.6 JTAG

调试接口（JTAG）允许软件设计人员调试和跟踪他们的嵌入式软件。调试功能可以通过JTAG/串行线调试访问端口，使用行业标准调试工具进行控制。跟踪端口允许捕获数据以进行记录和分析。

调试模块结构框图如下图所示。

![](images/1587699f707ec9e8b85786af4def9bcf2091ed862c32382e1b7f536665154e6b.jpg)  
图9-14调试模块结构框图

# 9.7.6.1 调试端口引脚

表9-7调试模块结构框图  

<table><tr><td rowspan="2">引脚名称</td><td colspan="2">JTAG调试端口</td><td colspan="2">SW调试端口</td><td rowspan="2">引脚分配</td></tr><tr><td>类型</td><td>说明</td><td>类型</td><td>说明</td></tr><tr><td>TMS/SWDIO</td><td></td><td>JTAG 测试模式选择</td><td>10</td><td>测试数据输入/输出</td><td>PF23</td></tr><tr><td>TCK/SWCLK</td><td>一</td><td>JTAG测试时钟</td><td></td><td>测试时钟</td><td>PF24</td></tr><tr><td>TDI</td><td></td><td>JTAG 测试数据输入</td><td>二</td><td></td><td>PG30</td></tr><tr><td>TDO</td><td>0</td><td>JTAG 测试数据输出</td><td>一</td><td></td><td>PG31</td></tr></table>

调试接口可以配置为：

一个4针标准JTAG调试端口 (JTAG-DP). 一个2针（时钟 $^ +$ 数据）调试端口 (SW-DP)

这两种模式共用相同的IO引脚，因此两者互斥。

# 9.7.7 GPIO电气数据和时序

外设信号与通用输入/输出（GPIO）信号多路复用。复位时，GPIO引脚配置为输入。对于特定的输入，用户还能选择输入限定周期的数量来滤除不必要的噪声干扰。

# 9.7.7.1 GPIO 输出时序

# 9.7.7.1.1通用输出特性

在推荐的工作条件下 (除非另有说明)

<table><tr><td colspan="3">参数</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>tr(GPO)</td><td>上升时间，GPIO 从低电平切换至高电平</td><td>所有GPIO</td><td></td><td>2.5</td><td></td><td>ns</td></tr><tr><td>tf(GPO)</td><td>下降时间，GPIO 从高电平切换至低电平</td><td>所有GPIO</td><td></td><td>2.5</td><td></td><td>ns</td></tr><tr><td>tfGPO</td><td>切换频率，GPIO引脚</td><td></td><td></td><td></td><td>65</td><td>MHz</td></tr></table>

(1）上升时间和下降时间随负载而变化。这些值假定负载为20pF。

# 9.7.7.1.2 通用输出时序图

![](images/4d05349b526b7aa9f88a89aecfd0ea9647ce997c1de1daa7d009cbf8403f3b6f.jpg)  
图9-15通用输出时序

# 9.7.7.2 GPIO 输入时序

# 9.7.7.2.1 通用输入时序要求

<table><tr><td colspan="3"></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="2">tw(SP)</td><td rowspan="2">采样周期</td><td>QUALPRD(1)=0</td><td>1tc(GPIOCLK)</td><td></td><td>周期</td></tr><tr><td>QUALPRD≠ 0</td><td>2tc(GPIOCLK)*QUALPRD</td><td></td><td>周期</td></tr><tr><td>tw(IQsw)</td><td>输入采样窗口</td><td></td><td>tw(SP)*(n(2)-1)</td><td></td><td>周期</td></tr><tr><td rowspan="2">tw(GP(3)</td><td rowspan="2">脉冲持续时间，GPIO低 电平/高电平</td><td>同步模式</td><td>2tc(GPIOCLK)</td><td>RXstrict</td><td>周期</td></tr><tr><td>带输入采样</td><td>tw(IQSW) + tw(SP)+1tc(GPIOCLK)</td><td></td><td>周期</td></tr></table>

(2) (1) 采样周期由 “n”代表由GPxQSELn寄存器定义的采样次数（3次/6次采样等）。 $\mathsf { G P x C T R L }$ 寄存器中的采样周期选择位（QUALPRD）指定。 IDA(3) 对于tw（GPI），对低电平有效信号在VIL至VIL之间测量脉宽，而高电平有效信号，在VIH至VIH之间测量脉宽。

# 9.7.7.2.2 采样模式

![](images/10369a88a641abc6852358977455023fb071b55105aa4f32f7adc785721ae5de.jpg)  
图9-16输入采样时钟周期图

# NS800RT7P65

# Preliminary Datasheet(CN) 0.61 Subject to change without notice

A．该毛刺将被输入采样忽略。QUALPRD位决定了采样周期。它可以在 $0 \times 0 0$ 到OxFF间变化。如果 $\mathsf { Q } \mathsf { U A } \mathsf { L P R D } = 0 \times 0 0$ ，则采样周期为1个GPIOCLK周期。对于任何其他值"n”，采样周期为2n个GPIOCLK周期（即每2n个GPIOCLK周期对GPIO引脚采样一次）。B．通过GPxCTRL寄存器选择的采样周期适用于一组8个 $G P | \mathsf { O } _ { \circ }$   
C．可以选择3次采样或者6次采样，GPxQSELn寄存器选择使用哪种采样方式。  
SD.在上述示例中，如果要采样到数据变化，输入信号应该稳定在10个GPIOCLK周期或者更长时间内保持稳定。换句话说，输入信号应该稳定在 $( 5 \times { \sf Q } \mathsf { U A L P R D } \times 2 )$ 个 GPIOCLK周期。这将确保有5个采样周期来进行检测。由于外部信号是异步驱动的，因此13个GPIOCLK周期宽度的脉冲能确保可靠识别。 +

# 9.7.7.3输入信号的采样窗口宽度

下述小节总结了各种配置下的输入信号的采样窗口宽度。  
采样频率表示相对于GPIOCLK对信号进行采样的频率。

如果QUALPRD $\neq 0$ ，采样频率 $=$ GPIOCLK/ ( $2 \times$ QUALPRD)

如果QUALPRD $= 0$ ，则采样频率 $=$ GPIOCLK

如果QUALPRD $\neq 0$ ，则采样周期 $=$ GPIOCLK 周期 $\times 2 \times$ QUALPRD

在上面的等式中，GPIOCLK周期表示GPIOCLK的时间周期。

如果QUALPRD $= 0$ ，则采样周期 $=$ GPIOCLK周期

在给定的采样窗口中，对输入信号采样3次或者6次来确定信号的有效性。这是由写入到GPxQSELn寄存器的值确定的。情况1:

3次采样：

如果QUALPRD $\neq 0$ ，则采样窗口宽度 $=$ (GPIOCLK周期 $\times 2 \times$ QUALPRD) ×2如果QUALPRD $= 0$ ，则采样窗口宽度 $=$ (GPIOCLK 周期） $\times 2$

情况2：

6次采样：

如果QUALPRD $\neq 0$ ，则采样窗口宽度 $=$ (GPIOCLK 周期 ×2×QUALPRD） ×5一如果QUALPRD $= 0$ ，则采样窗口宽度 $=$ （GPIOCLK周期） $\times 5$

![](images/419badeb858b73ac406084159c153ed94ca56ff79290100d31f98fbcba8d5a70.jpg)  
图9-17通用输入时序

# 9.7.8扩展中断和事件控制器 (EXTI)

EXTI的主要特性如下：

所有事件输入均可让CPU唤醒以及生成CPU中断/CPU事件

异步事件输入分为2组：

可配置事件（来自能够生成脉冲的I/O或外设的信号），这类事件具有以下特性：

可选择有效触发边沿：中断挂起状态寄存器位单独的中断和事件生成屏蔽支持软件触发

直接事件（来自其他外设的中断和唤醒源，需要在外设中清除），这类事件具有以下特性：

：固定上升沿有效触发EXTI中无中断挂起状态寄存器位 (中断挂起状态由生成事件的外设提供)单独的中断和事件生成屏蔽一不支持软件触发 tial

# 9.7.8.1 外部中断（XINT）电气数据和时序

有关输入采样参数的解释，请参见通用输入时序要求表。

# 9.7.8.1.1 外部中断时序要求表

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="2">tw (INT)</td><td rowspan="2">脉冲持续时间，中断输入低/高</td><td>无输入滤波</td><td>2tc (GPIOCLK)</td><td></td><td>周期</td></tr><tr><td>带输入滤波</td><td>1tc (GPIOCLx) +tw (SP） +tw (IQSW)</td><td></td><td>周期</td></tr></table>

# 9.7.8.1.2 外部中断开关特性

<table><tr><td colspan="2">参数</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>td(INT)</td><td>延迟时间，中断低/高到中断向量获取</td><td>tw(QSW) + 6tc(GPIOCLK)</td><td>tw(QSw)+tW(SP)+ 6tc(POCLK)</td><td>周期</td></tr></table>

# 9.7.8.1.3 外部中断时序

![](images/c516ebbdd44822ea58266a71e6f9553bdc745620d69860e0b9e5a1fec1d99331.jpg)  
图9-18外部中断时序图

# 9.7.9低功耗模式

该器件具有核域睡眠（CSLEEP）、核域停止（CSTOP）、睡眠（SLEEP）、停止（STOP）和待机（STANDBY）五种时钟门控低功耗模式。

有关所有低功耗模式的更多详细信息以及进入和退出过程，请参阅用户手册的“低功耗模式”一节。

# 9.7.9.1时钟门控低功耗模式

下表描述了进入任何一种低功耗模式时对系统的影响。

表9-8时钟门控低功耗模式对器件的影响  

<table><tr><td>模块/时钟域</td><td>CSLEEP</td><td> SLEEP</td><td>CSTOP</td><td>STOP</td><td>STANDBY</td></tr><tr><td>CPU运行时钟</td><td>关闭</td><td>关闭</td><td>关闭</td><td>关闭</td><td>掉电</td></tr><tr><td>CPWDG/W边G17字MWDG</td><td>运行</td><td>运行</td><td>关闭</td><td>关闭</td><td>掉电</td></tr><tr><td>周边模块时钟</td><td>运行</td><td>运行</td><td>运行</td><td>关闭</td><td>掉电</td></tr><tr><td>周边数字电路 下述模块以外</td><td>运行</td><td>运行</td><td>运行 一</td><td>关闭</td><td>掉电</td></tr><tr><td>周边数字电路IWDG2/AWK</td><td>运行</td><td>运行</td><td>运行</td><td>运行</td><td>运行</td></tr><tr><td>周边数字电路 CAN1/CANFD/CMPSS/I2C1/EXTI</td><td>运行</td><td>运行</td><td>运行 一</td><td>可以作为唤醒源工 作，</td><td>掉电</td></tr><tr><td>模拟电路PMU</td><td>供电</td><td>供电</td><td>供电</td><td>只能唤醒电路工作 供电</td><td>供电(1)</td></tr><tr><td>模拟电路PMU 以外</td><td>供电</td><td>供电</td><td>供电</td><td>供电</td><td>保持standby状态</td></tr><tr><td>PLL</td><td>供电</td><td>供电</td><td>供电</td><td>关闭</td><td>掉电</td></tr><tr><td>MIRC1</td><td>供电</td><td>供电</td><td>供电</td><td>供电</td><td>掉电</td></tr><tr><td>MIRC2</td><td>供电</td><td>供电</td><td>供电</td><td>供电</td><td>掉电</td></tr><tr><td>LIRC</td><td>供电</td><td>供电</td><td>供电</td><td>供电</td><td>供电</td></tr><tr><td>HXTL</td><td>供电</td><td>供电</td><td>供电</td><td>供电</td><td>掉电</td></tr><tr><td>GPI0</td><td>供电</td><td>供电</td><td>供电</td><td>供电</td><td>保持（2）</td></tr><tr><td>FLASH (闪存) QSeN</td><td>供电</td><td>供电</td><td>供电</td><td>关闭（3)</td><td>掉电</td></tr></table>

(1）PMU里的BackupLDO电路可以选择继续供电，MainLDO将停止工作(2）可以选择GPIO的高压域的PULLUP/PULLDOWN有效，然后保持状态。(3）FLASH是否供电可以根据用户设定。

# 9.7.9.2低功耗模式唤醒时序

# 9.7.9.2.1 核域睡眠 (CSLEEP）模式唤醒时序要求 (GPIO输入)

<table><tr><td colspan="3">参数</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="3">tw (WAKE)</td><td rowspan="3">脉冲持续时间，外部唤醒信号</td><td>无滤波</td><td>2tc (GPIOCLK)</td><td></td><td rowspan="3">周期</td></tr><tr><td>带滤波</td><td>2tc (cPIOCLK)） +tw (IQsW)</td><td></td></tr><tr><td></td><td></td><td></td></tr></table>

(1）tw (IQSw)：根据用户设定的滤波时间而定。详细参考GPIO的滤波章节的说明。

# 9.7.9.2.2 核域睡眠（CSLEEP）模式唤醒时序

在推荐的运行条件下测得 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="2">td (WAKE-SLEEP)</td><td rowspan="2">延迟时间，外部唤醒信号到程序执行 重新开始的时间 (1)</td><td>无输入滤波</td><td>17te (PuCLr</td><td></td><td>周期</td></tr><tr><td>带输入滤波17tc(cPUcLK） +tw (WAKE)</td><td></td><td></td><td>周期</td></tr></table>

(1）这个时间是在WFI/WFE指令之后立即开始指令执行的时间。中断子程序的执行涉及额外延迟。

# 9.7.9.2.3 核域睡眠（CSLEEP）进入和唤醒时序图

![](images/4e0562efd56b9bb09dfc0141b0c33343d3e31ff8776fcc5412056b2944f66d03.jpg)  
图9-19 SLEEP模式唤醒时序图

# 9.7.9.2.4 睡眠 (SLEEP）模式唤醒时序要求(GPIO输入)

<table><tr><td colspan="3">参数</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="2">tw (WAKE)</td><td rowspan="2">脉冲持续时间，外部唤醒信号</td><td>无滤波</td><td>2tc (GPIOCLK)</td><td></td><td rowspan="2">周期</td></tr><tr><td>带滤波</td><td>2tc (cPIOCLk） +tw (IQSW)</td><td></td></tr></table>

(1） $\mathfrak { t } _ { \mathfrak { w } }$ (IQsw)：根据用户设定的滤波时间而定。详细参考GPIO的滤波章节的说明。

# 9.7.9.2.5睡眠（SLEEP）模式唤醒时序9.7.9.2.6 核域停止（CSTOP）模式唤醒时序

在推荐的工作条件下 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>td (WFI-CSTOP)</td><td>WFI指令被执行到CSTOP 进入的延迟时间</td><td></td><td>8tc (cPUCLK) st</td><td></td><td>周期</td></tr><tr><td>td (WAKE-STOP)</td><td rowspan="2">延迟时间，外部唤醒信 号到程序执行重新开始 的时间(1)</td><td>从闪存唤醒</td><td>16tc (CPUCLK)+tw (WAKE-INT)</td><td></td><td>周期</td></tr><tr><td>td (WAKE-STOP)</td><td>从RAM唤醒</td><td>16tc (CPUCLK)</td><td></td><td>周期</td></tr></table>

(1）这个时间是在WFI/WFE指令之后立即开始指令执行的时间。ISR（由唤醒信号触发）的执行涉及额外延迟。

# 9.7.9.2.7 停止(STOP）模式唤醒时序要求（GPIO 输入)

<table><tr><td colspan="2">参数</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>tw (WAKE-INT)</td><td>脉冲持续时间，外部唤醒信号</td><td>2tc (GPIOCLK)</td><td></td><td>周期</td></tr></table>

# 9.7.9.2.8 停机（STOP）模式进入和唤醒时序图

![](images/c60e9d25294f32ea010b86438ddec2e4cf4bc23391d2df7fbada4b4ad625de0d.jpg)  
图9-20 STOP模式进入和退出时序图

# 9.7.9.2.9 停止（STOP）模式唤醒时序

在推荐的工作条件下 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>td (WF1-XCOS)</td><td>WFI指令被执行到 XCLKOUT停止的延迟时 间</td><td></td><td>16tc (MIRC2) +8tc (CPUCLK)</td><td></td><td></td></tr><tr><td>td (WAKE-STOP)</td><td rowspan="3">延迟时间，外部唤醒信 号到程序执行重新开始 的时间(1)</td><td>从闪存唤醒 (闪存模块处于活 动状态)</td><td>Tmirc2st (WAKE-INT) （2）+17tc（HCLK） +16tc (CPU</td><td></td><td>周期</td></tr><tr><td>td (WAKE-STOP)</td><td>从闪存唤醒 (闪存模块处于睡 眠状态)</td><td>Tmirc2st + tw (WAKE-INT)</td><td></td><td>周期</td></tr><tr><td>td (WAKE-STOP)</td><td>从 RAM唤醒</td><td>Tmirc2st (WAKE-INT) t(2）+17tc(HCL)+16tc(cPUCL+t</td><td></td><td>周期</td></tr></table>

(2）这个时间是在WFI/WFE指令之后立即开始指令执行的时间。ISR（由唤醒信号触发）的执行涉及额外延迟。(3）Tmirc2st：MIRC2的启动稳定时间，默认是128个周期，用户可以自由设定。

# 9.7.9.2.10待机 (STANDBY）模式唤醒时序要求 (外部输入)

<table><tr><td colspan="2">参数</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>tw (WAKE-GPIO)</td><td>脉冲持续时间，GPIO唤醒信号(1)</td><td>0.2</td><td></td><td>μs</td></tr><tr><td>tw (WAKE-XRS)</td><td>脉冲持续时间，XRSn唤醒信号(1)</td><td>2.0</td><td></td><td>us</td></tr></table>

# 9.7.9.2.11待机（STANDBY）模式唤醒时序

在建议运行条件下 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>td (wWf-Xcos)</td><td>WFI指令被执行到 XCLKOUT停止的延迟 时间</td><td>16tc (MIRC2) A</td><td></td><td>周期</td></tr><tr><td rowspan="2">td (WAKE-STANDBY)</td><td>从闪存唤醒-闪存模块处于活动状态</td><td>tmir2s (2)+ 5256t (HCLK)</td><td></td><td rowspan="2"></td></tr><tr><td>从RAM唤醒</td><td>tmir2s (2)+ 5256t (HCLK)</td><td></td></tr></table>

(1）Tmirc2st：MIRC2的启动稳定时间，默认是128个周期，用户可以自由设定。

# 9.7.9.2.12待机（STANDBY）模式进入和退出时序图

![](images/4ff6ae1dbe1ddb9dcb896f9437cb3e31f77fb99d846202d150e6c7deac1ab492.jpg)  
图 9-21停机模式进入和退出时序图

# 9.7.10外部存储器接口 (EMIF)

EMIF提供了一种将CPU连接到各种外部存储器件的方法，例如异步存储器（SRAM、NAND 闪存、NOR闪存）或同步存储器（SDRAM）。

# 9.7.10.1 异步内存支持

EMIF 支持异步内存：SRAMNAND 闪存NOR闪存

存在外部等待输入，其允许较慢的异步存储器扩展存储器访问。EMIF模块最多支持三种芯片选择(EMIF_CS[4:2]）。每种芯片选择具有以下可独立编程的属性：

$\bullet$ 数据总线宽度  
$\bullet$ 读取周期时序：设置、保持、选通$\bullet$ 写入周期时序：设置、保持、选通： 总线变换时间  
$\bullet$ 具有可编程超时的延长等待选项选择选通选项

# 9.7.10.2 同步 DRAM 支持

EMIF 存储器控制器与使用16位数据总线的JESD21-CSDRSDRAM 兼容。EMIF具有单个SDRAM芯片选择（EMIF_CS[0]）。用于同步存储器（SDRAM）的EMIF的地址空间超出程序地址总线的22位范围，只能通过数据总线访问，这给C编译器带来了限制，使其无法在此空间中有效地处理数据。因此，使用 SDRAM时，建议用户在处理数据之前先将数据从外部存储器复制（使用DMA）到RAM中。请参阅用户手册。

支持的 SDRAM 配置包含：

一存储库、二存储库和四存储库 SDRAM 器件具有8、9、10和11列地址的器件两个或三个时钟周期的CAS 延迟? 16位/32位数据总线宽度3.3V LVCMOS接口

此外，EMIF支持将 SDRAM置于自刷新模式和省电模式。自刷新模式允许将 SDRAM置于低功耗状态，同时仍然保留内存内容，因为即使没有微控制器的时钟，SDRAM也将继续进行自刷新。省电模式实现更低的功耗，但如果需要保留数据，微控制器必须定期唤醒并发出刷新。EMIF模块不支持移动 SDRAM器件。在该器件上，EMIF不支持对 SDRAM配置进行突发访问。这意味着每次对外部 SDRAM 器件进行访问时都将有CAS延迟。

# 9.7.10.3EMIF电气数据和时序

9.7.10.3.1异步 RAM

# 9.7.10.3.1.1 EMIF 异步内存时序要求

<table><tr><td colspan="2"></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>E1</td><td>EMIF时钟周期</td><td>TBD</td><td></td><td>ns</td></tr><tr><td>tw(EM_WAIT)</td><td>EMxWAIT生效和无效的脉冲持续时间</td><td>TBD</td><td></td><td>ns</td></tr><tr><td>tsu(EMDV-EMOEH)</td><td>建立时间，EMxD[y:0]在EMxOE高电平之前有效</td><td>TBD</td><td></td><td>ns</td></tr><tr><td>th(EMOEH-EMDIV)</td><td>保持时间，EMxD[y:0]在EMxOE高电平之后有效</td><td>TBD</td><td></td><td>ns</td></tr><tr><td>tsu(EMOEL-EMWAIT)</td><td>选通阶段结束前，EMxWAIT生效的建立时间(2)</td><td>TBD</td><td>RetNCt</td><td>ns</td></tr><tr><td>tsu(EMWEL-EMWAIT)</td><td>选通阶段结束前，EMxWAIT生效的建立时间(2)</td><td>TBD</td><td></td><td>ns</td></tr></table>

(1） $\mathsf { E } = \mathsf { E M } \mathsf { x C l } \mathsf { K }$ 周期，单位为nso(2）在选通阶段结束前建立（如果没有插入扩展等待状态），此时 EMxWAIT必须生效以增加延长等待状态。

# 9.7.10.3.1.2 EMIF 异步存储器开关特性

<table><tr><td colspan="2"></td><td colspan="2"></td></tr><tr><td colspan="2">参数(1)(2)(3)</td><td>最小值</td><td>最大值 单位</td></tr><tr><td colspan="2">读取和写入</td><td></td><td></td></tr><tr><td colspan="2">td(TURNAROUND) 周转时间 TBD</td><td>TBD</td><td>ns</td></tr><tr><td rowspan="5">tc(EMRCYCLE)</td><td>读取 EMIF 读取周期时间(EW=0) TBD</td><td>TBD</td><td>ns</td></tr><tr><td>EMIF 读取周期时间(EW=1)(4) TBD</td><td>TBD</td><td>ns</td></tr><tr><td>输出建立时间，EMxCS[y:2]低电平至 TBD EMxOE 低电平(SS=0)</td><td>TBD</td><td>ns</td></tr><tr><td>输出建立时间，EMxCS[y:2]低电平至 TBD EMxOE 低电平(SS=1)</td><td></td><td>ns</td></tr><tr><td>输出保持时间，EMxOE高电平至 TBD EMxCS[y:2]高电平(SS= 0)</td><td>TBD</td><td>ns</td></tr><tr><td>tsu(EMBAV-EMOEL)</td><td>输出保持时间，EMxOE高电平至 TBD EMxCS[y:2]高电平(SS=1) 输出建立时间，EMxBA[y:0]有效至EMxOE</td><td>TBD</td><td>ns ns</td></tr><tr><td>th(EMOEH-EMBAIV)</td><td>低 输出保持时间，EMxOE高电平至 EMxBA[y:0]无效</td><td>TBD</td><td>ns</td></tr><tr><td>tsu(EMAV-EMOEL) 低</td><td>TBD</td><td>TBD</td><td>ns</td></tr><tr><td>th(EMOEH-EMAIV)</td><td>输出保持时间，EMxOE高电平至 TBD EMxA[y:0]无效</td><td>TBD</td><td>ns</td></tr><tr><td>tW(EMOEL)</td><td>EMxOE有效低电平宽度(EW=0) TBD EMxOE有效低电平宽度(EW=1)(4) TBD</td><td>TBD TBD</td><td>ns ns</td></tr><tr><td>td(EMWAITH-EMOEH) 高电平</td><td>延迟时间，从 EMxWAIT取消置位到 EMxOE TBD</td><td>TBD</td><td>ns</td></tr><tr><td>tsu(EMDQMV-EMOEL) EMxOE低</td><td>输出建立时间，EMxDQM[y:0] 有效至 TBD</td><td>TBD</td><td>ns</td></tr><tr><td colspan="2">输出保持时间，EMxOE高电平至 TBD EMxDQM[y:0]无效</td><td>TBD</td><td>ns</td></tr><tr><td colspan="2">写入</td><td></td><td>ns</td></tr><tr><td rowspan="2">NO t(EMWCYCLE)</td><td>EMIF写入周期时间(EW=0) EMIF写入周期时间(EW=1)(4)</td><td>TBD TBD</td><td></td></tr><tr><td>TBD</td><td>TBD</td><td>ns</td></tr><tr><td>tsu(EMCEL-EMWEL) EMxWE低电平(SS=0)</td><td>输出建立时间，EMxCS[y:2]低电平至 TBD</td><td>TBD</td><td>ns</td></tr></table>

<table><tr><td colspan="2">参数(1)(2)(3)</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td></td><td>输出建立时间，EMxCS[y:2]低电平至 EMxWE低电平(SS=1)</td><td>TBD</td><td>TBD</td><td>ns</td></tr><tr><td rowspan="2">th(EMWEH-EMCEH)</td><td>输出保持时间，EMxWE 高电平至 EMxCS[y:2]高电平(SS=0)</td><td>TBD</td><td>TBD</td><td></td></tr><tr><td>输出保持时间，EMxWE高电平至 EMxCS[y:2]高电平(SS= 1)</td><td>TBD</td><td>TBD</td><td>ns</td></tr><tr><td>tsu(EMDQMV-EMWEL)</td><td>输出建立时间，EMxDQM[y:0]有效至 EMxWE低</td><td>TBD</td><td>TBD</td><td>ns</td></tr><tr><td>th(EMWEH-EMDQMIV)</td><td>输出保持时间，EMxWE高电平至 EMxDQM[y:0]无效</td><td>TBD</td><td></td><td>ns</td></tr><tr><td>tsu(EMBAV-EMWEL)</td><td>输出建立时间，EMxBA[y:0]有效至EMxWE 低</td><td>TBD</td><td></td><td>ns</td></tr><tr><td>th(EMWEH-EMBAIV)</td><td>输出保持时间，EMxWE高电平至 EMxBA[y:0]无效</td><td>TBD</td><td>TBD</td><td>ns</td></tr><tr><td>tsu(EMAV-EMWEL)</td><td>输出建立时间，EMxA[y:0] 有效至 EMxWE 低</td><td></td><td>TBD</td><td>ns</td></tr><tr><td>th(EMWEH-EMAIV)</td><td>输出保持时间，EMxWE高电平至EMxA[y:0] 无效</td><td></td><td>TBD</td><td>ns</td></tr><tr><td rowspan="2">tw(EMWEL)</td><td>EMxWE有效低电平宽度 (EW=0)</td><td>TBD</td><td>TBD</td><td>ns</td></tr><tr><td>EMWWE有效低电平宽度</td><td>TBD</td><td>TBD</td><td>ns</td></tr><tr><td>td(EMWAITH-EMWEH)</td><td>延迟时间，从EMxWAIT取消置位到EMxWE 高电平</td><td>TBD</td><td>TBD</td><td>ns</td></tr><tr><td>tsu(EMDV-EMWEL)</td><td>输出建立时间，EMxD[y:0]有效至EMxWE 低 &lt;</td><td>TBD</td><td>TBD</td><td>ns</td></tr><tr><td>th(EMWEH-EMDIV)</td><td>输出保持时间，EMxWE高电平至 EMxD[y:0]无效</td><td>TBD</td><td>TBD</td><td>ns</td></tr></table>

(1）TA $\underline { { \underline { { \mathbf { \delta \pi } } } } }$ 周转，RS $\underline { { \underline { { \mathbf { \delta \pi } } } } }$ 读取建立，RST $\underline { { \underline { { \mathbf { \delta \pi } } } } }$ 读取选通， $\mathsf { R H } =$ 读取保持， ${ \sf W S } =$ 写入建立，WST $\underline { { \underline { { \mathbf { \delta \pi } } } } }$ 写入选通， ${ \sf W H } =$ 写入保持，MEWC $\underline { { \underline { { \mathbf { \delta \pi } } } } }$ 最大外部等待周期。这些参数通过异步组和异步等待周期配置寄存器进行编程。这些参数支持以下范围内的值：TA[4-1]、RS[16-1]、RST[64-4]、RH[8-1]、WS[16-1]、WST[64-1]、WH[8-1]和 MEWC[1-256]。有关更多信息，请参阅用户手册。

(2） $E = E M \times C L K$ 周期，单位为nso

(3) EWC $\underline { { \underline { { \mathbf { \delta \pi } } } } }$ 由 EMxWAIT 输入信号确定的外部等待周期。EWC 支持下列范围的值：EWC[256-1]。超时之前的最大等待时间由异步等待周期配置寄存器中的位字段MEWC指定。有关更多信息，请参阅用户手册。

(4）最大等待超时条件。

![](images/8c74315d7e3a97928acd30485bc2378c30714fc1874a67eda7d9f218b0f16054.jpg)  
图9-22异步存储器读取时序

![](images/99f253679897d0e16a6ffc1ccf1762d31176cbcd637d1a09e49aff0172209786.jpg)  
图9-23 EMxWAIT 读取时序要求

![](images/244793f35c8d4f7a327af449b0c624f60bcfb2df5da76a9cbc6c0606f3603c8c.jpg)  
图9-24异步存储器写入时序

![](images/9e3cd2293e2b18c85527f238578a374ee73936150c756fafa648f74a2ff614f4.jpg)  
图9-25 EMxWAIT 写入时序要求

# 9.7.10.3.2同步 RAM

# 9.7.10.3.2.1同步存储器时序要求

<table><tr><td colspan="2"></td><td>最小值最大值</td><td>单位</td></tr><tr><td>tsu (EMIFDV-EM_CLKH)</td><td>EMxCLK上升前，EMxD[y:0]上的读取数据有效的输入建立时间</td><td>2</td><td>ns</td></tr><tr><td>th (CLKH-DIV)</td><td>EMxCLK上升后，EMxD[y:0]上的读取数据有效的输入保持时间</td><td>1.5</td><td>nS</td></tr></table>

# 9.7.10.3.2.2EMIF同步存储器开关特征

<table><tr><td>参数</td><td></td><td>最小值 最大值</td><td>单位</td></tr><tr><td>te(CLK)</td><td>周期时间，EMIF 时钟 EMxCLK</td><td>10</td><td>ns</td></tr><tr><td>tw(CL)</td><td>脉冲宽度，EMIF 时钟 EMxCLK高电平或低电平</td><td></td><td>ns</td></tr><tr><td>td(CLKH-CSV</td><td>EMxCLK上升至EMxCS[y:2]有效的延迟时间</td><td>8</td><td>ns</td></tr><tr><td>toh(CLKH-CSIV)</td><td>EMxCLK上升至EMxCS[y:2]无效的输出保持时间</td><td>1</td><td>ns</td></tr><tr><td>td(CLKH-DQMV)</td><td>EMxCLK上升至EMxDQM[y:0]有效的延迟时间</td><td>8</td><td>ns</td></tr><tr><td>toh(CLKH-DQMIM</td><td>EMxCLK上升至EMxDQM[y:0]无效的输出保持时间</td><td>1</td><td>ns</td></tr><tr><td>ta(CLKH-A)</td><td>EMxCLK上升至 EMxA[y:0]和 EMxBA[y:0]有效的延迟时间</td><td>8</td><td>ns</td></tr><tr><td>toh(CLKH-AIV)</td><td>EMxCLK上升至EMxA[y:0]和 EMxBA[y:0]无效的输出保持时间</td><td>1</td><td>ns</td></tr><tr><td>td(CLKH-DV)</td><td>EMxCLK上升至EMxD[y:0]有效的延迟时间</td><td>8</td><td>ns</td></tr><tr><td>toh(CLKH-DIV)</td><td>EMxCLK上升至EMxD[y:0]无效的输出保持时间</td><td>1</td><td>ns</td></tr><tr><td>td(CLKH-RASV</td><td>EMxCLK上升至 EMxRAS有效的延迟时间</td><td>8</td><td>ns</td></tr><tr><td>toh(CLKH-RASM)</td><td>EMxCLK上升至EMxRAS无效的输出保持时间</td><td>1</td><td>ns</td></tr><tr><td>td(CLKH-CASV)</td><td>EMxCLK上升至EMxCAS有效的延迟时间</td><td>8</td><td>ns</td></tr><tr><td>toh(CLKH-CASIV)</td><td>EMxCLK上升至EMxCAS无效的输出保持时间</td><td>1</td><td>ns</td></tr><tr><td>td(CLKH-WEV)</td><td>EMxCLK上升至EMxWE有效的延迟时间</td><td>8</td><td>ns</td></tr><tr><td>toh(CLKH-WEIN)</td><td>EMxCLK上升至EMxWE无效的输出保持时间</td><td>1</td><td>ns</td></tr><tr><td>td(CLKH-DZ)</td><td>EMxCLK上升至EMxD[y:0]三态的延迟时间</td><td>8</td><td>ns</td></tr><tr><td>toh(CLKH-DLZ)</td><td>EMxCLK上升至EMxD[y:0]驱动的输出保持时间</td><td>1</td><td>ns</td></tr></table>

![](images/52e6d6e5677f279a3bb7e237ec797a6ec5433e6347b4f810f30a561f4ceab3d3.jpg)  
图9-26 基本 SDRAM 读取操作

![](images/0bcb01c4814f6776e743974b6e9a3b3ebb324f7a895e073e6aa75efa63593b9f.jpg)  
图9-27 基本 SDRAM 写入操作

# 9.8模拟外设

本节介绍了模拟子系统模块。

亥设备上的模拟模块包括模数转换器（ADC）、温度传感器、12位数模转换器（DAC）和比较器子系统（CMPS）。模拟子系统具有以下特性： S

灵活的参考电压ADC 参考电压为VREFHI和 VREFLO电压参考驱动的VREFHIA，或由外部参考独立驱动  
. 内部电压参考可选择为1.65V或2.5V12位DAC 参考电压为VDAC和VSSA比较器子系统 DAC 参考电压为VDDA/VDAC/VREFHI和 VSSA  
. 灵活的引脚使用12位DAC输出、比较器子系统输入、数字输入与ADC输入进行多路复用所有ADC与VREFLO 内部连接 一

漠拟互联图显示了不同集成模拟模块与设备引脚之间的连接。这些引脚可分为两类：模拟模块输入/输出和参考引脚。

VDAC 引脚可用于为DAC1、DAC3和CMPSS 模块内的 DAC提供参考电压（默认情况下，CMPSS DAC引用为VDDA和 VSSA）。VDAC用作参考电压时，禁止使用此引脚作为ADC输入（但如果需要，ADC可以用来对VDAC 电压进行采样）。对于每个CMPSS，每个模块都可以使用模块的配置寄存器单独配置参考电压。

以下说明适用于所有封装：

并非所有封装都有所有的模拟引脚。请查看模拟引脚和内部连接章节，以确定哪些引脚可用。. 请查看数据手册，以确定VREFHI和VREFLO的允许电压范围。VREFHI引脚上需要一个外部电容器。有关所需的特定值，请参见数据手册。 2

对于CMPSS 模块，无论选择VDACVDDA/VREFHI作为高参考电压，VSSA 都将是低参考电压。

![](images/df74c71a135852e7ef23fd1235e269b18efa7fbb296c88f877ad4392a1f36eae.jpg)  
图9-9-28模拟子系统框图

与 CMPSS 模块的输入连接可通过可编程输入多路复用器进行选择。图9-31展示了CMPSS 输入连接。表9-9展示了 ADC 输入信号到 CMPSS 多路复用器输入的映射。

要为CMPSSx 配置 CMPH_HPx 输入多路复用器，请写入 CMPHPMXSEL或 CMPHPMXSEL1 模拟子系统寄存器中的CMPxHPMXSEL 字段。 （要为 CMPSSx 配置 CMPH_HNx 输入多路复用器，请写入CMPHNMXSEL 模拟子系统寄存器中的 CMPXHNMXSEL 字段。要为CMPSX配置CMP_LPx输入多路复用器，请写入CMPLPMXSEL或CMPLPMXSEL1模拟子系统寄存器中的CMPxLPMXSEL 字段。 Ct中要为CMPSSx 配置CMPL_LNx 输入多路复用器，请写入CMPLNMXSEL 模拟子系统寄存器中的CMPXLNMXSEL字段。

![](images/70d993741eeb90d6101aefd3315074110e6503ee647e90fd371e7c7dc81fa080.jpg)  
图9-29CMPSS输入连接

表9-8模拟信号描述  

<table><tr><td>信号名</td><td>描述</td></tr><tr><td>ADCINAx,Ax</td><td>ADCA输入</td></tr><tr><td>ADCINBx,Bx</td><td>ADCB输入</td></tr><tr><td>ADCINCx,Cx</td><td>ADCC输入</td></tr><tr><td>CMPx_HPx</td><td>比较器子系统高比较器正输入</td></tr><tr><td>CMPx_HNx</td><td>比较器子系统高比较器负输入</td></tr><tr><td>CMPx_LPx</td><td>比较器子系统低比较器正输入</td></tr><tr><td>CMPx_LNx</td><td>比较器子系统低比较器负输入</td></tr><tr><td>DACOUTx</td><td>DAC 输出</td></tr><tr><td>TEMP SENSOR,TS</td><td>内部温度传感器</td></tr><tr><td>VDAC</td><td>片上dac的可选外部参考电压。在这个引脚上有一个100-pF的电容器到VSSA，无论是用于 ADC 输入或DAC参考，都不能被禁用。如果此引脚被用作芯片上数据的参考，在此引脚上至 少放置一个1-μF电容器。 R&amp;OtNOtIOns</td></tr></table>

<table><tr><td>模块</td><td>参考电压选择</td><td>配置寄存器</td><td>注意</td></tr><tr><td rowspan="2">ADC</td><td>外部/内部</td><td>ANASS-&gt;ANAREFCTL[ANAREFSEL]</td><td rowspan="2">内部引用仅连接到ADCA。对于 ADCB/ADCC，VREFHI引脚必须与外部连 接。</td></tr><tr><td>内部 1.65V/2.5V</td><td>ANASS&gt;ANAREFCTL[ANAREF2P5SEL]</td></tr><tr><td rowspan="2">DAC</td><td></td><td></td><td></td></tr><tr><td>外部FHDAC</td><td></td><td></td></tr><tr><td>CMPSS中的 DAC</td><td>VDDA/VDAC/VREFHI</td><td>CMPSS-&gt;COMPDACHCTL[SELREF]</td><td></td></tr></table>

表9-9模拟内部互连  

<table><tr><td rowspan="2">引脚名</td><td colspan="2">封装</td><td colspan="2">ADC</td><td rowspan="2"></td><td rowspan="2">DAC</td><td colspan="4">CMPSS</td><td rowspan="2"> AIO/GPIO</td></tr><tr><td>176 pin</td><td>100 pin</td><td>A B</td><td>C</td><td>HP</td><td>HN</td><td>LP</td><td>LN</td></tr><tr><td>VREFHIA</td><td>37</td><td>19</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>VREFHIB</td><td>53</td><td>34</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>VREFHIC</td><td>35</td><td>19</td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>VREFLOA</td><td>33</td><td>16</td><td>A18</td><td></td><td>C18</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>VREFLOB</td><td>50</td><td>32</td><td>A19</td><td>B18</td><td>C19</td><td></td><td></td><td></td><td></td><td></td><td></td></tr><tr><td>VREFLOC</td><td>32</td><td>16</td><td>A20</td><td></td><td>C20</td><td>模拟组A</td><td></td><td></td><td></td><td></td><td></td></tr><tr><td colspan="14"></td></tr><tr><td>A0 A1</td><td>43</td><td>25</td><td>A0,A12</td><td>B12</td><td>C12</td><td>DAC1_OUT</td><td>CMP1_HP1</td><td>CMP9_HNO</td><td>CMP1_LP1</td><td>CMP9_LNO</td><td>AI0227</td></tr><tr><td></td><td>42</td><td>24</td><td>A1</td><td>B19</td><td></td><td></td><td>CMP1_HP2</td><td>CMP1_HN1</td><td>CMP1_LP2</td><td>CMP1_LN1</td><td>AI0228</td></tr><tr><td>A2</td><td>41</td><td>23</td><td>A2</td><td>B20</td><td></td><td></td><td>CMP1_HP0</td><td>CMP2_HN1</td><td>CMP1_LP0</td><td>CMP2_LN1</td><td>AI0229</td></tr><tr><td>A3</td><td>40</td><td>22</td><td>A3</td><td>B21</td><td></td><td></td><td>CMP1_HP3</td><td>CMP1_HN0</td><td></td><td>CMP1_LN0</td><td>AI0230</td></tr><tr><td>A4</td><td>39</td><td>21</td><td>A4</td><td>B22</td><td></td><td></td><td>CMP2_HP0</td><td></td><td>CMP2_LP0</td><td></td><td>AI0231</td></tr><tr><td>A5</td><td>38</td><td>20</td><td>A5</td><td>B23</td><td></td><td></td><td>CMP2_HP3</td><td>CMP2_HN0</td><td>CMP9_LP2</td><td>CMP2_LNO</td><td>AI0232</td></tr><tr><td>A6</td><td>57</td><td>38</td><td>A6</td><td></td><td></td><td></td><td>CMP7_HP0</td><td></td><td>CMP7_LP0</td><td></td><td>GPI0209</td></tr><tr><td>A7</td><td>58</td><td></td><td>A7</td><td></td><td></td><td></td><td>CMP9_HP2</td><td>CMP7_HN0</td><td>CMP4_LP3</td><td>CMP7_LN0</td><td>GPIO210</td></tr><tr><td>A8</td><td>59</td><td></td><td>A8</td><td></td><td>C24</td><td></td><td>CMP8_HP0</td><td></td><td>CMP8_LP0</td><td></td><td>GPI0211</td></tr><tr><td>A9</td><td>60</td><td></td><td>A9</td><td></td><td>C25</td><td></td><td></td><td>CMP8_HN0</td><td>CMP5_LP3</td><td>CMP8_LN0</td><td>GPI0212</td></tr><tr><td>A10</td><td>62</td><td>39</td><td>A10</td><td></td><td>C26</td><td></td><td>CMP8_HP1</td><td>CMP8_HN1</td><td>CMP8_LP1</td><td>CMP8_LN1</td><td>GPI0213</td></tr><tr><td>A11</td><td>63</td><td>40</td><td>A11</td><td></td><td>C27</td><td></td><td>CMP8_HP2</td><td></td><td>CMP8_LP2</td><td></td><td>GPI030</td></tr></table>

# Subject to change without notice

<table><tr><td>引脚名</td><td>176 pin</td><td>100 pin</td><td>A</td><td>b</td><td>C</td><td>DAC</td><td>HP HN</td><td>LP</td><td>LN</td><td>AIO/GPIO</td></tr><tr><td>A14/B14/C14</td><td>44</td><td>26</td><td>A14</td><td>B14</td><td>C14</td><td>CMP4_HP0</td><td></td><td>CMP4_LP0</td><td></td><td>AI0225</td></tr><tr><td>A15/B15/C15</td><td>45</td><td>27</td><td>A15</td><td>B15</td><td>C15</td><td>CMP4_HP3</td><td>CMP4_HNO</td><td></td><td>CMP4_LNO</td><td>AI0226</td></tr><tr><td colspan="11">模拟组B ?</td></tr><tr><td>B0</td><td>46</td><td>28</td><td>A24</td><td>B0</td><td></td><td>VDAC</td><td>CMP3_HP1 CMP11_HN0</td><td>CMP3_LP1</td><td>CMP11_LN0</td><td>AI0233</td></tr><tr><td>B1</td><td>47</td><td>29</td><td>A25</td><td>B1</td><td></td><td>DAC3_OUT</td><td>CMP3_HP2</td><td>CMP3_LP2</td><td></td><td>AI0234</td></tr><tr><td>B2</td><td>48</td><td>30</td><td>A26</td><td>B2</td><td></td><td></td><td>CMP3_HP0</td><td>CMP3_LP0</td><td></td><td>AI0235</td></tr><tr><td>B3</td><td>49</td><td>31</td><td>A27</td><td>B3</td><td></td><td></td><td>CMP3_HNO</td><td>CMP1_LP3</td><td>CMP3_LNO</td><td>AI0236</td></tr><tr><td>B4</td><td>64</td><td></td><td>A28</td><td>B4</td><td></td><td></td><td>CMP5_HP1 CMP5_HN1</td><td>CMP5_LP1</td><td>CMP5_LN1</td><td>GPI028</td></tr><tr><td>B5</td><td>65</td><td></td><td>A29</td><td>B5</td><td></td><td></td><td>CMP5_HP2</td><td>CMP5_LP2</td><td></td><td>GPI029</td></tr><tr><td>B6</td><td>55</td><td>36</td><td>A30</td><td>B6</td><td></td><td></td><td>CMP7_HP1 CMP7_HN1</td><td>CMP7_LP1</td><td>CMP7_LN1</td><td>GPI0207</td></tr><tr><td>B7</td><td>56</td><td>37</td><td>A31</td><td>B7</td><td>1</td><td></td><td>CMP7_HP2 CMP3_HN1</td><td>CMP7_LP2</td><td>CMP3_LN1</td><td>GPI0208</td></tr><tr><td>B8</td><td>66</td><td></td><td></td><td>B8</td><td>C28</td><td></td><td>CMP2_HP1 CMP10_HN0</td><td>CMP2_LP1</td><td>CMP10_LN0</td><td>GPI031</td></tr><tr><td>B9</td><td>67</td><td></td><td></td><td>B9</td><td>C29</td><td></td><td>CMP2_HP2 CMP9_HN1</td><td>CMP2_LP2</td><td>CMP9_LN1</td><td>GPI032</td></tr><tr><td>B10</td><td>61</td><td></td><td></td><td>B10</td><td>C30</td><td></td><td>CMP4_HP1 CMP4_HN1</td><td>CMP4_LP1</td><td>CMP4_LN1</td><td>GPI0219</td></tr><tr><td>B11</td><td>51</td><td></td><td>X</td><td>B11</td><td>C31</td><td></td><td>CMP4_HP2</td><td>CMP4_LP2</td><td></td><td>AI0240</td></tr><tr><td colspan="11">模拟组c</td></tr><tr><td>C1</td><td>22</td><td>9 10</td><td></td><td>B24</td><td>co</td><td>CMP6_HP1</td><td>CMP6_HN1</td><td>CMP6_LP1 CMP6_LP2</td><td>CMP6_LN1</td><td>GPI0199</td></tr><tr><td></td><td>23</td><td></td><td></td><td>B25</td><td>C1</td><td></td><td>CMP6_HP2</td><td></td><td></td><td>GPI0200</td></tr><tr><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td><td></td></tr></table>

<table><tr><td rowspan="2">引脚名</td><td colspan="2">封装</td><td colspan="3"> ADC</td><td rowspan="2"> DAC</td><td colspan="4">CMPSS</td><td rowspan="2"> AIO/GPIO</td></tr><tr><td>176 pin</td><td>100 pin</td><td>A</td><td>b</td><td>C</td><td>HP</td><td>HN</td><td>LP</td><td>LN</td></tr><tr><td>C2</td><td>31</td><td>15</td><td></td><td>B26</td><td>C2</td><td></td><td>CMP6_HP0</td><td></td><td>CMP6_LP0</td><td></td><td>AI0237</td></tr><tr><td>C3</td><td>30</td><td>14</td><td></td><td>B27</td><td>C3</td><td></td><td></td><td>CMP6_HNO</td><td>CMP3_LP3</td><td>CMP6_LNO</td><td>GPI0206</td></tr><tr><td>C4</td><td>29</td><td>13</td><td></td><td>B28</td><td>C4</td><td></td><td>CMP5_HP0</td><td>CMP10_HN1</td><td>CMP5_LP0</td><td>CMP10_LN1</td><td>GPIO205</td></tr><tr><td>C5</td><td>28</td><td>12</td><td></td><td>B29</td><td>C5</td><td></td><td></td><td>CMP5_HNO</td><td>CMP2_LP3</td><td>CMP5_LNO</td><td>GPI0204</td></tr><tr><td>C6</td><td>27</td><td>11</td><td></td><td>B30</td><td>C6</td><td></td><td>CMP10_HP1</td><td></td><td>CMP10_LP1</td><td></td><td>GPI0203</td></tr><tr><td>C7</td><td>26</td><td></td><td></td><td>B31</td><td>C7</td><td></td><td>CMP11_HP1</td><td></td><td>CMP11_LP1</td><td></td><td>GPI0198</td></tr><tr><td>C8</td><td>25</td><td></td><td></td><td></td><td>C8</td><td></td><td>CMP10_HP2</td><td></td><td>CMP10_LP2</td><td></td><td>GPI0202</td></tr><tr><td>C9</td><td>24</td><td></td><td></td><td></td><td>C9</td><td></td><td>CMP11_HP2</td><td></td><td>CMP11_LP2</td><td></td><td>GPI0201</td></tr><tr><td colspan="11">其他</td></tr><tr><td rowspan="2">TempSensor</td><td></td><td></td><td rowspan="2"></td><td rowspan="2">B18</td><td></td><td></td><td colspan="2">CMP3_HP3</td><td></td><td></td><td></td></tr><tr><td></td><td>A13</td><td></td><td></td><td colspan="2">CMP5_HP3</td><td></td><td></td><td></td></tr><tr><td>0.9*VREFHIA</td><td></td><td></td><td></td><td>B16</td><td>C16</td><td></td><td colspan="2">CMP6_HP3</td><td>CMP6_LP3</td><td></td><td></td></tr></table>

# 9.8.1模数转换器 (ADC)

此ADC模块是一个逐次逼近（SAR）型ADC，具有12位分辨率。转换器模拟电路包括通道选择MUX、采样保持（S/H）电路、逐次逼近电路、电压基准电路和其他模拟支持电路。转换器的数字电路被称为“控制器”，包括用于可编程转换的逻辑、结果寄存器、模拟电路接口、外设总线接口、后处理电路以及其他片上模块接口。

每个ADC模块都包含一个采样保持（S/H）电路。芯片内有多个ADC模块，可实现多个ADC的同步采样或独立运行。ADC 控制器基于 SOC 单元工作（请参阅用户参考手册中“模数转换器（ADC)”一章的“转换优先级仲裁”一节）。

每个ADC具有以下特性：

. 12位转换分辨率单端/差分输入，可配置14/32、1/2、1倍三种输入增益模式参考电压可选：外部参考电压、VREFBUFFER配置内部电压  
. 转换速度可配■采样窗口时间可调触发源：软件触发；来自 ePWM、STIM、TIM、INPUT_XBAR、eCAP 的事件触发；ADC中断触发；对多个ADC的 SOC进行软件全局触发 val  
. 32个 SOC单元：各自对应1个独立的结果寄存器，可参与仲裁组合出多种队列转换  
： 可配置转换完成前请求中断可请求DMA搬运4个独立的中断进程块4个独立的 PPB 功能块 (后处理） (延迟捕获、偏移校正、误差计算、过限检测、求和/取平均)

# Subject to change without notice

![](images/46930abc8036e37f7c7c10268772c4f0c9086a9da36e2154090c41cec3b232ff.jpg)  
图9-30ADC控制器功能框图

# 9.8.1.1 ADC可配置性

一些ADC配置由 SOC单独控制，而其他配置则由每个ADC 模块全局控制。下表汇总了基本的ADC选项及其可配置性级别。

表9-10ADC选项和配置级别  

<table><tr><td>选项</td><td>可配置性</td></tr><tr><td>时钟</td><td>各ADC 模块可单独配置</td></tr><tr><td>分辨率</td><td>不可配置 (仅限12位分辨率)</td></tr><tr><td>信号模式</td><td>支持单端/差分模式 Restng</td></tr><tr><td>基准电压源</td><td>对所有ADC 模块均为外部或内部</td></tr><tr><td>触发源</td><td>各 SOC单元可单独配置</td></tr><tr><td>转换通道选择</td><td>各 SOC单元可单独配置</td></tr><tr><td>采样时间</td><td>各 SOC单元可单独配置</td></tr><tr><td>EOC位置</td><td>各ADC模块可单独配置</td></tr><tr><td>突发模式</td><td>各ADC模块可单独配置</td></tr></table>

# 9.8.1.1.1 单端信号模式

ADC支持单端信号模式。以VREFLO为基准通过单个引脚（ADCINx）对转换器的输入电压进行采样。

![](images/2e85d7b073979502e6f44bfb00aee1ea170f1100add6e64deeb068f45b8433a2.jpg)  
图9-31单端信号模式

![](images/6f116f9d81c8cdd652f6ed7d3e922be50c5d2d2c16948a4af2641b52468af27c.jpg)

表 9-11单端信号模式输入  

<table><tr><td colspan="2">SDIF=O 单端输入模式</td></tr><tr><td>CHSEL[4:0]-通道选择</td><td> Analog input</td></tr><tr><td>00000</td><td>AINO</td></tr><tr><td>00001</td><td>AIN1</td></tr><tr><td>00010</td><td>AIN2</td></tr><tr><td>00011</td><td>AIN3</td></tr><tr><td>00100</td><td></td></tr><tr><td></td><td>AIN4</td></tr><tr><td>00101</td><td>AIN5</td></tr><tr><td>00110</td><td>AIN6</td></tr><tr><td>00111</td><td>AIN7</td></tr><tr><td>01000</td><td>AIN8</td></tr><tr><td>01001</td><td>AIN9</td></tr><tr><td>01010</td><td>AIN10</td></tr><tr><td>01011</td><td>AIN11</td></tr><tr><td>01100</td><td>AIN12 P</td></tr><tr><td>01101</td><td>AIN13</td></tr><tr><td>01110</td><td>AIN14</td></tr><tr><td>01111</td><td>AIN15</td></tr><tr><td>10000</td><td>AIN16</td></tr><tr><td>10001</td><td>AIN17</td></tr><tr><td>10010</td><td>AIN18</td></tr><tr><td>10011</td><td>AIN19 ?</td></tr><tr><td>10100</td><td>AIN20</td></tr><tr><td>10101</td><td>AIN21</td></tr><tr><td>10110</td><td>AIN22</td></tr><tr><td>10111</td><td>AIN23 AIN24</td></tr><tr><td>11000 11001</td><td>AIN25</td></tr><tr><td>11010</td><td>AIN26</td></tr><tr><td>11011</td><td>AIN27</td></tr><tr><td></td><td></td></tr><tr><td>11100</td><td>AIN28</td></tr><tr><td>11101</td><td>AIN29</td></tr><tr><td>11110</td><td>AIN30</td></tr><tr><td>11111</td><td>AIN31</td></tr></table>

详细的176LQFP/100LQFP等产品对应的ADC输入通道配置需要参考章节8.2信号说明。

# 9.8.1.1.2差分信号模式

ADC支持差分信号模式。通过一对差分信号输入引脚（ADCINP和ADCINN），以VREFLO为基准对转换器的输入电压进行采样。

![](images/6cd711eeb804888dc858f6d453f60402eb60746e6a18e676e69288df85b47597.jpg)  
图9-32差分信号模式输入

表9-12差分信号模式输入  

<table><tr><td colspan="2">SDIF=1 差分输入模式，偶数通道为P，奇数通道为 N</td></tr><tr><td>CHSEL[4:0]-通道选择</td><td>Analog input ADCINP-ADCINN</td></tr><tr><td>0000x</td><td>AINO-AIN1</td></tr><tr><td>0001x</td><td>AIN2-AIN3</td></tr><tr><td>0010x</td><td>AIN4-AIN5</td></tr><tr><td>0011x</td><td>AIN6-AIN7</td></tr><tr><td>0100x</td><td>AIN8-AIN9</td></tr><tr><td>0101x</td><td>AIN10-AIN11</td></tr><tr><td>0110x</td><td>AIN12-AIN13</td></tr><tr><td>0111x</td><td>AIN14-AIN15</td></tr><tr><td>1000x</td><td>AIN16-AIN17</td></tr><tr><td>1001x</td><td>AIN18-AIN19</td></tr><tr><td>1010x</td><td>AIN20-AIN21</td></tr><tr><td>1011x</td><td>AIN22-AIN23</td></tr><tr><td>1100x</td><td>AIN24-AIN25</td></tr><tr><td>1101x</td><td>AIN26-AIN27</td></tr><tr><td>1110x</td><td>AIN28-AIN29</td></tr><tr><td>1111x</td><td>AIN30-AIN31</td></tr></table>

详细的176LQFP/100LQFP等产品对应的ADC输入通道配置需要参考章节8.2信号说明。

# 9.8.1.1.3 ADC运行条件

在自然通风条件下的工作温度范围内测得 (除非另有说明)

<table><tr><td>参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>模拟AD 电路时钟ANA_ADCCLK (由控制器时钟 ADCCLK分频)</td><td></td><td>5</td><td></td><td>70</td><td>MHz ons</td></tr><tr><td rowspan="2">采样率</td><td>70MHz ANA_ADCCLK</td><td></td><td></td><td>4.375 (连续) 3.5 (单次)</td><td>万次果 样）</td></tr><tr><td>70MHz ANA_ADCCLK (AGPIO 引脚)</td><td></td><td></td><td></td><td>Msps</td></tr><tr><td rowspan="2">采样窗口持续时间 (@70MHz ANA_ADCCLK)(1)</td><td>具有 50Ω或更小的 Rs (连续模式)</td><td>1</td><td></td><td></td><td>TANA_ADCCLK</td></tr><tr><td>具有50Ω或更小的Rs(非连续模 式）</td><td>7</td><td></td><td></td><td>TANA_ADCCLK</td></tr><tr><td rowspan="2">AGPIO端子采样窗口持续时间 (@70MHz ANA_ADCCLK) (1)</td><td>具有 50Ω或更小的 Rs (连续模式) 具有 50Ω或更小的Rs(非连续模</td><td>6</td><td></td><td></td><td>TANA_ADCCLK</td></tr><tr><td>式） den</td><td>12</td><td></td><td></td><td>TANA_ADCCLK</td></tr><tr><td>VREFHI</td><td>外部基准</td><td>一</td><td></td><td>VDDA</td><td>V</td></tr><tr><td rowspan="2">VREFHI (2)</td><td>内部基准电压1.65V模式</td><td></td><td>1.65</td><td></td><td>V</td></tr><tr><td>内部基准电压2.5V模式</td><td></td><td>2.5</td><td></td><td>V</td></tr><tr><td>VREFLO</td><td></td><td>VSSA</td><td></td><td>VSSA</td><td>&gt;</td></tr><tr><td>VREFHI-VREFLO</td><td></td><td>1.65</td><td></td><td>VDDA</td><td>V</td></tr><tr><td rowspan="3">转换范围</td><td>内部基准电压1.65V模式(3)</td><td>0</td><td></td><td>1.65</td><td>V</td></tr><tr><td>内部基准电压2.5V模式</td><td>0</td><td></td><td>2.5</td><td>V</td></tr><tr><td>外部基准（3)</td><td>VREFLO</td><td></td><td>VREFHI</td><td>V</td></tr></table>

(1）采样窗口必须至少达到1个ANA_ADCCLK周期的长度，才能确保ADC 正确运行。

2）在内部基准模式下，基准电压由器件从VREFHI引脚驱动。在此模式下，用户不应将电压驱动到该引脚中。

(3）输入增益设定为1/2:内部基准电压设定为1.65V模式，则转换范围为 $0 { - } 3 . 3 0$ ；外部基准模式，转换范围为 $0 { - } 2 ^ { \star }$ VREFHI

# 9.8.1.1.4 ADC 特性

<table><tr><td colspan="7">在自然通风条件下的工作温度范围内测得 (除非另有说明)</td></tr><tr><td>参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>常规特性</td><td colspan="5">S</td></tr><tr><td>转换时间</td><td>ANA_ADCCLK &lt;= 70MHz</td><td></td><td>13</td><td></td><td></td></tr><tr><td rowspan="3">上电时间</td><td>内部基准模式@2.2uF负载电容</td><td>500</td><td></td><td></td><td></td></tr><tr><td>内部基准模式，在2.5V和1.65V模式之间切换。@2.2uF</td><td>5000</td><td></td><td></td><td>μs</td></tr><tr><td>负载电容 VREFHI输入电流(1)</td><td>130</td><td></td><td></td><td>uA</td></tr><tr><td>内部基准电容值 (2)</td><td></td><td>0.5 2.2</td><td></td><td></td><td>uF uF</td></tr><tr><td>外部基准电容值(2)</td><td colspan="5"></td></tr><tr><td>直流特性 增益误差</td><td>内部基准电压</td><td></td><td></td><td>45</td><td>LSB</td></tr><tr><td></td><td>外部基准</td><td></td><td>±3</td><td>5</td><td>LSB</td></tr><tr><td>偏移误差</td><td></td><td></td><td>±2</td><td>5</td><td>LSB</td></tr><tr><td>通道间增益误差</td><td></td><td></td><td>±2</td><td></td><td>LSB</td></tr><tr><td>通道间偏移量误差</td><td></td><td></td><td>+2</td><td></td><td>LSB</td></tr><tr><td>ADC 间增益误差</td><td></td><td></td><td>±4</td><td></td><td>LSB</td></tr><tr><td>ADC间偏移量误差</td><td>所有ADC的VREFHI和VREFLO都相同</td><td></td><td>+2</td><td></td><td>LSB</td></tr><tr><td>失调电压误差</td><td></td><td>-16.0</td><td></td><td>16.0</td><td>LSB</td></tr><tr><td>DNL误差</td><td></td><td>-1.5</td><td></td><td>1.5</td><td>LSB</td></tr><tr><td>INL误差</td><td></td><td>-2</td><td>±1.0</td><td>2</td><td>LSB</td></tr><tr><td>ADC间隔离</td><td></td><td>-1</td><td></td><td>1</td><td>LSB</td></tr><tr><td></td><td>VREFHI=2.5V，异步ADC</td><td></td><td>不支持</td><td></td><td>LSB</td></tr><tr><td>交流特性 SNDR (3)</td><td rowspan="5">fin=50kHz</td><td></td><td>65.0</td><td></td><td>dB</td></tr><tr><td>SNR THD (3)</td><td></td><td>-70.0</td><td></td><td>dB</td></tr><tr><td>SFDR</td><td></td><td></td><td></td><td></td></tr><tr><td>SINAD</td><td></td><td></td><td></td><td></td></tr><tr><td>ENOB（3）</td><td></td><td>10.5</td><td></td><td>位</td></tr><tr><td>PSRR</td><td>VDD=1.2V 直流 +100mV直流至正弦 (1kHz 时)</td><td></td><td>60</td><td></td><td></td></tr><tr><td>?</td><td>VDD=1.2V 直流 +100mV直流至正弦 (300kHz 时)</td><td></td><td></td><td></td><td>dB dB</td></tr><tr><td></td><td></td><td></td><td>57</td><td></td><td></td></tr><tr><td></td><td>VDDA=3.3V 直流 +100mV直流至正弦 (1kHz 时)</td><td></td><td>60</td><td></td><td>dB</td></tr><tr><td></td><td>VDDA=3.3V直流 +100mV直流至正弦 (300kHz 时)</td><td></td><td>57</td><td></td><td>dB</td></tr><tr><td>ADC间隔离</td><td></td><td></td><td></td><td></td><td></td></tr></table>

(1）当 ADC 输入大于VDDA 时，VREFHI上的负载电流会增加。这会导致转换不准确。

(2）优先选用封装尺寸为0805或更小的陶瓷电容器，允许容差为土 $20 \text{‰}$

(3）为了减少电容耦合和串扰，尽可能减少与ADC输入通道和 VREFHI相邻IO 引脚的翻转。

# 备注：

ADC 输入应保持低于 $\mathsf { V D D A } + 0 . 3 \mathsf { V } _ { \circ }$ 如果 ADC 输入高于此电平，则 ADC 可能会通过两种机制对其他通道产生干扰：

ADC 输入过压将过驱 CMPSS 多路复用器，从而干扰所有其他共用一个公共 CMPSS 多路复用器的通道。无论 ADC是否对过压输入进行采样，这种干扰都会持续存在 tr. 当 ADC 对过压 ADC 输入进行采样时，VREFHI 将被上拉至更高的电平。这将干扰任何通道上的后续 ADC 转换，直到VREF 稳定下来 Re

# 9.8.1.1.5 ADC输入模型

表9-14编辑模型参数  

<table><tr><td></td><td>说明</td><td>基准模式</td><td>值</td></tr><tr><td rowspan="3">Cp 寄生输入电容</td><td>引脚连接到ADC</td><td></td><td>7pF@Typ</td></tr><tr><td>引脚连接到ADC+CMP</td><td></td><td>8pF@Typ</td></tr><tr><td>引脚连接到ADC+CMP</td><td></td><td>9pF@Typ</td></tr><tr><td>Ron</td><td>采样开关电阻</td><td>外部基准</td><td>1000Ω@Max</td></tr><tr><td>Ch</td><td>采样电容器</td><td>外部基准</td><td>5pF@Typ</td></tr><tr><td>Rs</td><td>标称源阻抗</td><td>全部</td><td>50Ω</td></tr></table>

![](images/089460a589b3e599ef72c3529398859eb69f9013d42872905a2235caa06264f2.jpg)  
图9-33 输入模型

应将此输入模型与实际信号源阻抗配合使用，来确定采样窗口持续时间。

# 9.8.1.1.6 ADC 时序图

下图展示了有两个 SOC 参与仲裁的ADC 转换时序：

SOCO和SOC1配置为使用相同的触发源。SOCO 和SOC1被触发时，没有其他SOC正在转换或挂起。轮循指针使SOCO处于首先转换的状态。.使能寄存器和NVIC的寄存器配置决定）。 iC下面两个表格分别列出了 ADC 时序参数的说明和ADC 时序归一化计算公式。

![](images/1208aa20282a9e67948af00f43cbb7e7f5883396a0a0099fea0cb966e12d99d1.jpg)  
图9-34ADC时序

表9-15ADC 时序参数说明  

<table><tr><td>参数</td><td>说明</td></tr><tr><td>tSH</td><td>SH窗口的持续时间。 在该窗口结束时，SH电容器上的值则变为待转换成数字值的电压。持续时间由（ACQPS+1）个 ANA_ADCCLK周期计算得出。ACQPS可以为每个 SOC 单独配置，因此对于不同的 SOC，tsH不一定相同。 S</td></tr><tr><td>tLAT</td><td>从 SH 窗口结束到ADC结果锁存到RESULTx寄存器的时间。 如果在此时间之前读取RESULTx寄存器，返回的是之前的转换结果。</td></tr><tr><td>tEoC</td><td>结果锁存之前切换。 从 SH 窗口结束到ADCINT标志置起（若使能）的时间。</td></tr><tr><td>tNT</td><td>如果ADCCTL1寄存器中的 INTPULSEPOS 位被置位，tINT将与 tLAT一致。 如果INTPULSEPOS 位为0，tiNT将与 SH窗口的结束一致。此时tINT触发读取ADC结果寄存器（DMA读取或 CPU 读取），必须确保读取动作发生在结果锁存之后（否则，读取的是之前的结果）。 如果INTPULSEPOS位为0，并且ADCINTCYCLE寄存器不为O，则在设置ADCINT标志之前会有指定个 ANA_ADCCLK周期的延迟。此延迟可用于在采样完成后进入中断服务程序或触发DMA。</td></tr><tr><td>tEOCINT</td><td>中断置起时间。 指正常中断（非提前中断）情况下，从当前SOC的转换窗口结束到中断标志位置起所经历的时间。（该 SOC 需要路由到中断请求源上，并使能中断标志位)</td></tr></table>

表 9-16 归一化时间计算公式  

<table><tr><td>转换类型</td><td>SH窗口</td><td>转换窗口</td><td>tEOCINT</td></tr><tr><td>单次转换</td><td>(6+1+ACQPS) * (PRESCALE+1) *TADCCLK</td><td>13*（PRESCALE+1） *TADCCLK</td><td>（（PRESCALE+1） +1）*TACCLK</td></tr><tr><td>连续转换的首次转换</td><td>(6+1+ACQPS）* (PRESCALE+1) *TADCCLK</td><td>13*（PRESCALE+1） *TADCCLK</td><td></td></tr><tr><td>连续转换的非首次转换</td><td>(1+ACQPS) * （PRESCALE+1) *TADCCLK</td><td>13*（PRESCALE+1） *TADCCLK</td><td></td></tr><tr><td>连续转换的最后一次转换</td><td>(1+ACQPS) * (PRESCALE+1) *TADCCLK</td><td>13*（PRESCALE+1） *TADCCLK</td><td>（（PRESCALE+1） +1） *TADCCLK</td></tr></table>

说明：ADCSOCxCTL.ACQPS 寄存器指定每个SOC的采样窗口大小，ADCCTL2.PRESCALE指定分频系数，实际分频比例为$\left( { \mathsf { P R E S A C l } } \mathsf { E } + 1 \right)$ 。单次转换模式时将对应SOC接到中断触发源上，在对应通道转换窗口结束后，经历中断置起时间会拉高中断标志位并请求NVIC中断。连续转换模式时，将序列转换的最后一个SOC接到中断触发源上，会在最后一个SOC转换窗口结束后经历中断置起时间拉高中断标志位。

下表为基于归一化时间公式和不同分频比例所计算出对应的时间参数值：

表 9-17ADC 时序  

<table><tr><td colspan="2">ADCCLK分频</td><td colspan="4">ADCCLK周期数</td><td colspan="2">ANA_ADCCLK周期数</td></tr><tr><td>ADCCTL2.PRESCALE</td><td>分频比例</td><td>tEoc</td><td>tLAT</td><td>tINT (EARLY)</td><td>tINT (LATE)</td><td>tEoc</td><td></td></tr><tr><td></td><td>1</td><td>12.5</td><td>15</td><td>1</td><td>15</td><td>12.5</td><td></td></tr><tr><td>2</td><td>3</td><td>37.5</td><td>43</td><td>3</td><td>43</td><td>12.5</td><td></td></tr><tr><td>4</td><td>5</td><td>62.5</td><td>71</td><td>5</td><td>71</td><td>12.5</td><td></td></tr><tr><td>6</td><td>7</td><td>87.5</td><td>99</td><td>7</td><td>99</td><td>12.5</td><td></td></tr><tr><td>8</td><td>9</td><td>112.5</td><td>127</td><td>9</td><td>127</td><td>12.5 KNONS</td><td></td></tr><tr><td>10</td><td>11</td><td>137.5</td><td>155</td><td>11</td><td>155</td><td>12.5</td><td></td></tr><tr><td>12</td><td>13</td><td>162.5</td><td>183</td><td>13</td><td>183</td><td>12.5</td><td></td></tr><tr><td>14</td><td>15</td><td>187.5</td><td>211</td><td>15</td><td>211</td><td>12.5</td><td></td></tr></table>

说明：默认情况下，INTPULSEPOS为0，则 $\tan T$ 在 SH 窗口后的一个ANA_ADCCLK 周期内发生。这可以通过写ADCINTCYCLE寄存器来改变。

# 9.8.2温度传感器 (TS)

# 9.8.2.1 温度传感器电气数据和时序

温度传感器可用于测量器件结温。温度传感器通过与ADC的内部连接进行采样，并通过提供的软件转换为温度。在ADC对温度传感器进行采样时，必须满足“温度传感器特性”表中的采样时间要求。 S

# 9.8.2.1.1 温度传感器特征

在建议运行条件下测得 (除非另有说明)  

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>Tacc</td><td>温度精度</td><td>外部基准</td><td></td><td>±15</td><td></td><td>℃</td></tr><tr><td>tstartup</td><td>启动时间 （置位ADCANACTL.TS_EN 寄存器)</td><td></td><td></td><td>? 500</td><td></td><td>us</td></tr><tr><td>tacq</td><td>ADC采样时间</td><td></td><td></td><td>3</td><td></td><td>μs</td></tr></table>

说明：为保证ADC对 TS 输出电压的高精度转换，建议将 ADC的采样周期数配置到最大，且连续转换3次。

# 9.8.3比较器子系统 (CMPSS)

每个比较器子系统包含2个模拟比较器、2个8位参考DAC和2个数字滤波器。该子系统还包括2个斜坡发生器。斜坡发生器分为上升斜坡和下降斜坡。比较器在每个模块中表示为“H”或“L”，其中“H”和“L”分别表示高和低。每个比较器产生数字输出，该数字输出用于表示正输入上的电压是否大于负输入上的电压。比较器的正输入由外部引脚驱动（有关CMPSS可用的多路复用选项，请参阅模拟子系统章节）。负输入可以由外部引脚或可编程8位参考DAC驱动。每个比较器输出都通过一个可编程数字滤波器，如果不需要滤波，也可以使用未滤波的输出。斜坡发生器电路（可选地）可用于控制子系统中的高比较器和低比较器的8位参考DAC值。该子系统还与ePWM协作，支持二极管仿真模式。 X

11组比较器子系统，每组比较器子系统包含：

： 2个模拟比较器2个独立可编程的8位参考DAC2个斜坡发生器 (递减或递增)  
： 2个数字滤波器，滤波器最大时钟分频为224  
： ： 可通过CMPSSCLK来同步输出 可通过EPWMSYNCPER事件来同步输出 I-ND  
： 可通过EPWMBLANK来拓展清零信号  
： 可锁存输出比较结果可反向输出比较结果 idential输入迟滞可选  
： 比较器的负端输入可由外部信号驱动或8位参考DAC驱动  
： DAC参考电压可设置为VDDA或VDAC或VREFHICMPSS数字滤波器支持对外部信号滤波支持二极管仿真模式  
· 斜坡发生器预分频器DAC的输出可输入到CMPSS的负端  
. CMPSS比较结果支持异步输出到EXTI，进行低功耗唤醒 (STOP/SLEEP模式)

# 9.8.3.1 CMPSS连接图

![](images/88de6be12680ea5fe94c39c692c4f00705e872ac73a9f787e51300f9ffec4292.jpg)  
图9-35 CMPSS连接

# 9.8.3.2框图

CMPSS的框图如所示。

. CTRIPx（ $\stackrel { \cdot } { x } =$ “H”或“L”）信号连接到ePWMX-BAR，用于ePWM跳闸响应。更多有关ePWM X-BAR多路复用器配置的详细信息，请参阅用户手册中的“增强型脉宽调制器（ePWM）”一章。 S  
. CTRIPxOUTx（ $\scriptstyle \mathbf { x } =$ “H”或“L”）信号连接到输出X-BAR，用于外部信号。更多有关输出X-BAR多路复用器配置的详细信.息，请参阅用户手册中的“通用输入/输出（GPIO）”一章。

![](images/e74a68baf635f203e993fcfd6d95f8cd36205094d3a1bda74beab91c474c3454.jpg)  
图9-36 CMPSS模块方框图

# 9.8.3.3 CMPSS电气数据和时序

# 9.8.3.3.1比较器电气特性

在建议运行条件下测得 (除非另有说明)  

<table><tr><td>参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>比较器输入（CMPINxx）范围</td><td></td><td>0</td><td></td><td>VDDA</td><td></td></tr><tr><td>以输入为基准的失调电压误差</td><td>低共模负端输入设置为 50mV</td><td>-20</td><td></td><td></td><td>mV</td></tr><tr><td rowspan="4">迟滞 (负端连接外部输入)</td><td>1x</td><td>5</td><td>12</td><td></td><td rowspan="4">mV</td></tr><tr><td>2x</td><td>17</td><td>24</td><td>33</td></tr><tr><td>3x</td><td>27</td><td>36</td><td>50</td></tr><tr><td>4x</td><td>36</td><td>48</td><td>61</td></tr><tr><td rowspan="4">迟滞(1) (负端连接内部 DAC输出)</td><td>1x</td><td></td><td>1</td><td></td><td rowspan="4">LSB</td></tr><tr><td>2x</td><td></td><td>2</td><td></td></tr><tr><td>3x</td><td></td><td>4</td><td></td></tr><tr><td>4×</td><td></td><td>6</td><td></td></tr><tr><td rowspan="2">响应时间(通过ePWM X-BAR 或输出 X- BAR从CMPINx输入引脚更改到GPIO 输</td><td>阶跃响应</td><td></td><td>21</td><td>60</td><td rowspan="2">ns</td></tr><tr><td></td><td></td><td>26</td><td></td></tr></table>

(1）当CMPSS DAC输出用作负端输入，迟滞电压将会随 CMPSS DAC的输入参考电压值而变化。迟滞适用于所有比较器输入源配置。

![](images/68381a2a03ab808218d8662033bb27d2a6877166d35da01f86fd5ba2aa5a56fb.jpg)  
图9-37CMPSS比较器以输入为基准的偏移量

![](images/afc40802d325de8dc9d5282891e2d1b3f1f033a382f8a9a11f92932d382ce172.jpg)  
图9-38CMPSS 比较器迟滞

# 9.8.3.3.2 CMPSS DAC 静态电气特性

在建议运行条件下测得 (除非另有说明)

<table><tr><td>参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="2">CMPSS DAC 输出范围</td><td>内部基准</td><td>0</td><td></td><td>VDDA</td><td rowspan="2"></td></tr><tr><td>外部基准</td><td>0</td><td></td><td>VDAC</td></tr><tr><td>静态失调电压误差(1)</td><td></td><td>-25</td><td></td><td></td><td>mV</td></tr><tr><td>静态增益误差(1)</td><td></td><td>-2</td><td></td><td></td><td>%FSR</td></tr><tr><td>静态 DNL</td><td>offset已经校准</td><td>-1</td><td></td><td></td><td>LSB</td></tr><tr><td>静态INL</td><td>offset已经校准</td><td>-1</td><td></td><td>1</td><td>LSB</td></tr><tr><td>趋稳时间</td><td>满量程输出变化后稳定到1LSB</td><td></td><td></td><td></td><td>us</td></tr><tr><td>分辨率</td><td></td><td></td><td>8</td><td></td><td>位</td></tr><tr><td>CMPSS DAC 输出干扰(2)</td><td>由同一CMPSS 模块内的比较器阈 改引起的误差</td><td></td><td></td><td>6</td><td>LSB</td></tr><tr><td>CMPSS DAC 干扰时间(2)</td><td></td><td></td><td></td><td>200</td><td>ns</td></tr><tr><td>VDAC基准电压</td><td>当 VDAC 为基准时</td><td>2.4</td><td>2.5或3.0</td><td>VDDA</td><td>&gt;</td></tr><tr><td>VDAC 负载(3)</td><td>当VDAC为基准时</td><td>10</td><td>12.5</td><td>15</td><td>k</td></tr></table>

(1) 包含以比较器的输入失调误差。(2) 比较器在阈值附近翻转后的一段时间内，CMPSSDAC输出可能会出现干扰误差。(3) 每个 CMPSS 模块。

# 9.8.3.3.3 CMPSS示意图

![](images/44637258857e49611dd1487ea8206e13388b5afa15c17dc151b90b3a71acec73.jpg)  
图9-39 CMPSS静态偏移量

# Subject to change without notice

![](images/88e11b50734ba0db74096bf14c6bcf3f07ab43f6127ed1c0d67b31f4f9164729.jpg)  
图9-40 CMPSS DAC 静态增益

![](images/0e73306a0af041a1f478110ffd1d65e602dd130f796867cc7189ccbd3a3cc0f1.jpg)  
图9-41CMPSS DAC 静态线性

# 9.8.4模数转换器 DAC

输出缓冲数模转换器由一个内部12位DAC和模拟输出缓冲器构成，可驱动外部负载。DAC除了产生正弦波、方波、三角形波等交流波形外，还可用于产生直流电压。对DAC值寄存器的软件写入可以与分频时钟（PSCCLK）同步，也可以与 EPWMSYNCPER事件同步。 5

每个DAC 都具有以下特性：

： 12位可编程内部 DAC  
$\bullet$ 可选参考电压  
. 输出增益可选能够与分频时钟或EPWMSYNCPER同步

![](images/6015e7a1cf6d49be91e42b9a19446c110c0a6429f7d485375ed72e76483bc5de.jpg)  
图9-42DAC 模块方框图

# 9.8.4.1 输出缓冲DAC 电气特性和时序

# 9.8.4.1.1 输出缓冲 DAC 运行条件

在建议运行条件下测得 (除非另有说明） (i)

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>RL</td><td>电阻负载(2)</td><td></td><td>5</td><td></td><td></td><td>k</td></tr><tr><td>CL</td><td>容性负载</td><td></td><td></td><td></td><td></td><td>pF</td></tr><tr><td>VOUT</td><td>有效输出电压范围 (3)</td><td>RL=5kΩ</td><td>0.3</td><td></td><td></td><td>V</td></tr><tr><td colspan="2">基准电压(4)</td><td>VDAC</td><td>2.4</td><td></td><td>VDDA</td><td>V</td></tr></table>

(1) 参数是在 $\mathsf { V D A C } = 2 . 5 \mathsf { V }$ 时测得的，除非另外注明。

(2) DAC 若驱动小于 $5 \mathsf { k } \Omega$ 的阻性负载，输出范围会受到限制，无法保证线性度。

(3) 这是 DAC 的线性输出范围。DAC可以产生此范围以外的电压，但由于输出缓冲器的原因，输出电压将不呈线性。

(4) 为了获得最优 PSRR 性能，VDAC 应小于 VDDA。

# 9.8.4.1.2 输出缓冲 DAC 电气特性

在建议运行条件下测得 (除非另有说明）(1)

<table><tr><td colspan="2">参数</td><td>测试条件</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td colspan="7">通用</td></tr><tr><td colspan="2">分辨率</td><td></td><td></td><td>12</td><td></td><td>位 C</td></tr><tr><td colspan="2">负载调整率</td><td>负载由100KΩ 切换到 5KΩ</td><td>-1</td><td></td><td>1</td><td></td></tr><tr><td colspan="2">毛刺脉冲能量</td><td></td><td></td><td>3.375</td><td></td><td></td></tr><tr><td colspan="2">电压输出稳定时间满量程</td><td>在0.3V至3V切换后稳定到2LSB</td><td></td><td>0.45</td><td></td><td>us</td></tr><tr><td colspan="2">电压输出稳定时间第1/4满量程</td><td>在0.3V至0.75V切换后稳定到2LSB</td><td></td><td>0.21</td><td></td><td>us</td></tr><tr><td colspan="2">电压输出压摆率</td><td>从0.3V到3V转换的压摆率</td><td>2.8</td><td></td><td></td><td>V/us</td></tr><tr><td colspan="2">负载瞬态的稳定时间</td><td>负载由100KQ切换到 5KQ</td><td></td><td></td><td>265</td><td>ns</td></tr><tr><td colspan="2">基准输入电阻(2) VDAC</td><td></td><td>16.4</td><td></td><td>22.1</td><td>k</td></tr><tr><td colspan="7">直流特性</td></tr><tr><td>偏移</td><td>偏移量误差</td><td>中点</td><td>-10</td><td></td><td>10</td><td>mV</td></tr><tr><td>Gain</td><td>增益误差(3)</td><td></td><td></td><td></td><td>2.5</td><td>%FSR</td></tr><tr><td>DNL</td><td>微分非线性(4)</td><td>已校正端点</td><td></td><td>±0.4</td><td>1</td><td>LSB</td></tr><tr><td>INL</td><td>积分非线性</td><td>已校正端点</td><td></td><td>±2</td><td>5</td><td>LSB</td></tr><tr><td colspan="2">交流特性</td><td colspan="6"></td></tr><tr><td colspan="2" rowspan="2">输出噪声</td><td colspan="2"></td><td rowspan="2">100</td><td rowspan="2"></td><td rowspan="2">μVrms</td></tr><tr><td>10kHz时的噪声密度</td></tr><tr><td></td><td></td><td></td><td></td><td>200</td><td></td><td>nvrms/sq rt(Hz)</td></tr><tr><td>SNR THD</td><td>信噪比 总谐波失真</td><td></td><td></td><td>63 -65</td><td></td><td>dB</td></tr><tr><td>SFDR</td><td>无杂散动态范围</td><td>1kHz，200KSPS(实测) 1kHz，200KSPS(实测)</td><td></td><td>67</td><td></td><td>dB dB</td></tr><tr><td>SINAD</td><td>信噪比和失真比</td><td>1kHz，200KSPS(实测)</td><td></td><td>61</td><td></td><td>dB</td></tr><tr><td rowspan="2">PSRR</td><td rowspan="2">电源抑制比(5)</td><td>直流</td><td></td><td>75</td><td></td><td>dB</td></tr><tr><td>100kHz</td><td></td><td>21</td><td></td><td>dB</td></tr></table>

(1）参数是 $\mathsf { V D A C } = 2 . 5 \mathsf { V }$ 时测得的，除非另外注明。(2）每个输出缓冲DAC 模块。(3）增益误差是在线性输出范围内计算得出。(4）DAC 输出是单调输出。(5) $\mathsf { V D A C } = 2 . 5 \mathsf { V } , \mathsf { V D D A } = 3 . 3 \mathsf { V D C } + 1 0 0 \mathsf { m V }$ 正弦。

# 9.9 控制外设

# 9.9.1增强型脉宽调制器 (ePWM)

增强型脉宽调制定时器（ePWM）外设是在商用和工业设备中许多电力电子系统的关键元件。这些系统包括电机控制、数字电源、太阳能逆变器、蓄能转换器和其他形式的电源转换。 S

本手册包括ePWM模块中每个子模块的概述：

： 时基（TB）子模块计数比较（DC）子模块动作限定（AQ）子模块  
： 死区发生器（DB）子模块PWM 斩波（PC）子模块跳闸区（TZ）子模块事件触发器(ET）子模块数字比较（DC）子模块  
· 二极管仿真（DE）子模块最小死区（MINDB）和非

在本文中，信号或子模块名称中的字母× $x = 1 - 1 8$ ）表示设备上的通用ePWM实例。例如，输出信号 EPWMxA和EPWMxB指EPWMx实例的输出信号。因此，EPWM1A和 EPWM1B属于ePWM1，同样，EPWM4A和EPWM4B属于ePWM4。

每个ePWM模块由4个PWM输出组成：EPWMxA、EPWMxB。本芯片包含多个ePWM模块，例如，ePWM1是系统中的第一个实例，ePWM3是第三个实例，而 EPWMx则表示第×（ $\scriptstyle \chi = 1 \sim 1 8 ,$ ）个实例。每个ePWM模块都是相同的。ePWM模块通过一个时钟同步方案连接在一起，允许它们在需要时作为单个系统运行。

每个ePWM模块都支持以下功能:

： 专用的16位时基计数器，能控制周期和频率；2个PWM 输出(EPWMxA、EPWMxB)，可用于以下配置：通过单边操作，输出2个独立或2对互补的PWM通过双边对称操作，输出2个独立或2对互补的PWM通过双边非对称操作，输出2个独立或1对互补的 PWM： 通过软件对PWM信号进行异步控制相对于其他ePWM模块进行提前或滞后的可编程相位控制逐周期的硬件锁存（同步）相位关系

# NS800RT7P65

具有独立的上升和下降沿延迟控制的死区发生器

可编程保护逻辑，包括在故障发生时进行逐周期跳闸、单次跳闸

跳闸时可强制PWM输出到高电平、低电平或高阻态等逻辑电平

所有事件都可以触发 CPU 中断和 ADC 启动转换 (SOC)

可编程的事件预分频可以减少中断时的CPU开销

采用高频载波信号的PWM斩波，可用于脉冲变压器栅极驱动。

# 9.9.1.1 ePWM电气数据和时序

有关输入采样参数的说明，请参阅“通用输入时序要求”表。

# 9.9.1.1.1 ePWM 时序要求

<table><tr><td colspan="3"></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="3">tw (SYNCIN)</td><td rowspan="3">同步输入脉冲宽度</td><td>异步</td><td>1tc (EPWMCLK)</td><td>exic</td><td rowspan="3">周期</td></tr><tr><td>同步</td><td>2tc (EPWMCLK)</td><td></td></tr><tr><td>带滤波</td><td>1tc (EPWMCLK)+tw (IQSW)</td><td></td></tr></table>

# 9.9.1.1.2 ePWM开关特性

在建议运行条件下测得 (除非另有说明)

<table><tr><td colspan="2">参数(1)</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>tw (PWM)</td><td>脉冲持续时间，PWM×输出高电平/低电平 al</td><td>20</td><td></td><td>ns</td></tr><tr><td>tw (SYNCOUT)</td><td>同步输出脉冲宽度 nt</td><td>1tc (sysCLK)</td><td></td><td>周期</td></tr><tr><td>td (TZ-PWM)</td><td>延迟时间，跳变输入激活到PWM强制高电平延迟时间，跳 变输入激活到PWM强制低电平延迟时间，跳变输入激活到 PWM高阻抗</td><td>23</td><td></td><td>ns</td></tr></table>

(1）引脚上10pF负载。

# 9.9.1.1.3 跳闸区输入时序

有关输入采样参数的说明，请参阅“通用输入时序要求”表。

# 9.9.1.1.3.1 跳闸区域输入时序要求

<table><tr><td colspan="2"></td><td></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="4">tw (Tz)</td><td rowspan="3">脉冲持续时间，TZxn 输入低电</td><td>异步</td><td>1tc (EPWMCLK)</td><td></td><td>周期</td></tr><tr><td>同步</td><td>2tc (EPWMCLK)</td><td></td><td>周期</td></tr><tr><td>带输入采样</td><td>1tc (EPWMCLK) + tw (IQSW)</td><td></td><td>? 周期</td></tr></table>

# 9.9.1.1.3.2 PWM高阻态特征时序图

![](images/555f304f6f89f19fb8f6c05c79a24d1621f986c3d053baa808ed972bb04bfcdc.jpg)

A. TZ: TZ1、TZ2、TZ3、TRIP1至 TRIP2。  
B.PWM是指器件内所有的PWM引脚。TZ置于高电平后PWM引脚状态取决于PWM恢复软件。

# 9.9.2高分辨率脉宽调制器 (HRPWM)

通HRPWM为实现更精细的PWM波边沿调节在单个模块中集成了多条延迟线路和自动的延迟校准系统。对于每个ePWM模块，都有两个HR输出:

： 通道A上的HR占空比和死区控制. 通道B上的HR占空比和死区控制

HRPWM模块提供PWM分辨率（时间粒度），此分辨率明显优于使用传统数字PWM方法所能达到的分辨率。

HRPWM模块的关键点为：

. 大大扩展了传统数字PWM的时间分辨率能力 st此功能可用于单边沿（占空比控制）以及双边沿控制（相移控制），以实现高精度占空比，频率/周期调制。. 通过对ePWM模块的比较A、B、相位、周期和死区寄存器的扩展来控制更加精细的时间粒度控制或边沿定位。

# 9.9.2.1 HRPWM 电气数据和时序

# 9.9.2.1.1 高分辨率 PWM 特征

<table><tr><td></td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>微边沿定位（MEP）步长(1)</td><td></td><td>124</td><td></td><td>ps</td></tr></table>

(1）MEP步长由EPWMCLK决定，一个EPWMCLK周期被固定分成62等份，其中一等份等于MEP步长；HRPWM模块能随温度和电源电压变化调节MEP步长，自动保持MEP步长恒定。

# 9.9.2.2 外部 ADC转换启动电气数据和时序

# 9.9.2.2.1 外部 ADC 转换启动开关特性

在建议运行条件下测得 (除非另有说明)

<table><tr><td>参数</td><td></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>tw (ADCSOCL)</td><td>脉冲持续时间，ADCSOCxOn低电平</td><td>1tc (sysCLK)</td><td></td><td>周期</td></tr></table>

# 9.9.2.2.2 ADCSOCAOn 或 ADCSOCBOn 时序图

![](images/50f80b005e45483ff900813b24edbddce6da694b5092389b78f5002ffaa6782c.jpg)  
图 9-44 ADCSOCAO 或 ADCSOCBO 时序

# 9.9.3增强型捕获 (eCAP)

eCAP 主要特性如下：

测量旋转机械的速度 (例如，通过霍尔传感器感应齿状链轮)： 位置传感器脉冲之间的持续时间测量脉冲序列信号的周期和占空比测量解码来自占空比编码电流/电压传感器的电流或电压振幅

eCAP模块功能包括：4个事件时间戳寄存器 (每个32位)边缘极性选择，最多选择四个序列时间戳捕获事件对4个事件中的任何一个事件进行中断单次采集多达4个事件时间戳在深度为4的循环缓冲器中以连续模式采集时间戳绝对时间戳采集差分 $( \Delta )$ 模式时间戳采集事件过滤器重置位试很有用。模计数器状态位. DMA触发源.为每个eCAP添加ECAPxSYNCINSEL寄存器以选择外部SYNCIN。每个eCAP都可以有一个单独的SYNCIN信号。两个信号监测单元，可监控边沿脉冲宽度和周期信号监控可选择与ePWM全局加载选通脉冲和故障事件紧密耦合将多路复用器数量从128个增加到256个

在PWM工作模式下，具有DMA事件生成能力支持ADCSOC生成能力，用于触发ADC转换

# 9.9.3.1 eCAP方框图

ECCTL2[SYNCI_EN,SYNCOSEL,SWSYNC] ECCTL2[CAP/APWM]   
:CAPxSYNCIN + ON人S →CTR_OVF Ceoge Output   
APxSYNCOUT (counte 32bit RST Delta Mode CTR=PRD↑ 32 CTR[31:0] CTR=CMP 32 PRD[31:0] √ ECCTL1[CAPLDEN,CTRRSTx] 32 （APRD Active) LD LD1 Polarit APRD shadow 32 32 →CMP[31:0] 32 NDARestrictions + [15:0] x-put 32 (APRD Shadow)LD↑ LD3 ↑ LD[1:4] CTR_EQ_PRD ECAPx_DMA_INT 32 (ACMP Shadow)LD LD4 Polarity Select CTR_TR_EO_ORD) Capture Events ECCTL1lCAy SPOLt [ECCTL2[DMAEVTSEL] ECAPxDMA_INT CEVT[1:4] ECCTL2 CTR_EQ_PRD ECAPx_SOC_EVT ECCTL2[DMAEVTSEL 1 CTR_EQ_CMP CTR_EQ_CMP(PRD) MODCNTRSTS ECAPx↑ Control Flag ? CTR-0MP ECCTL2ICAP/EVWML1 (to ePIE) ECCTL2[REARM,CONT_ONESHT,STOP_WRAP] TRIP Ede EPWM Global LD Events MUNIT_X_ERROR_EVTy Pulse Monitor EPWM Trip Signals

# 9.9.3.2 eCAP同步

通过选择一个公共的SYNCIN源，eCAP模块可以互相同步。eCAP的SYNCIN源可以是软件同步输入或外部同步输入。外部同步输入信号可来自EPWM、eCAP或X-Bar。如下图所示，SYNC信号由ECAPx的ECAPxSYNCINSEL[SEL]位中的选择定义。

![](images/678f92d8452102cbe61f12517d7e0202a30ed73e795a074e392ad1aae12c6432.jpg)  
图9-45eCAP同步方案

# 9.9.3.3eCAP电气数据和时序

# 9.9.3.3.1 eCAP 时序要求

<table><tr><td colspan="3"></td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="3">tw (CAP)</td><td rowspan="3">采集输入脉冲宽度</td><td>异步</td><td>2tc(ECAPCLK)</td><td></td><td></td><td rowspan="3">ns</td></tr><tr><td>同步</td><td>2tc (ECAPCLK)</td><td></td><td></td></tr><tr><td>带输入滤波</td><td>1tc (ECAPCLK）+tw (IQSW) (1)</td><td></td><td></td></tr></table>

(1）tw (IQsw），GPlO章节的SamplingWindow

# 9.9.3.3.2 eCAP 开关特性

在建议运行条件下测得 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>最小值</td><td>典型值</td><td>最大值</td><td>单位</td></tr><tr><td>tw (APWM)</td><td>脉冲持续时间，APWMx输出高电平/低电平</td><td>20</td><td></td><td></td><td>ns</td></tr></table>

# 9.9.4增强型正交编码器脉冲 (eQEP)

eQEP直接与线性或旋转增量编码器相连，用于从高性能运动与位置控制系统的旋转机械中获取位置、方向及速度信息。该eQEP外设包含以下主要功能单元：

![](images/7447465dc7e3e1ff71d15e5e58fc34c8e3da305317ef41dd5b39242add700a0d.jpg)  
图9-46eQEP外设功能框图

# 9.9.4.1 eQEP 电气数据和时序

# 9.9.4.1.1 eQEP 时序要求

<table><tr><td colspan="3"></td><td colspan="2">最小值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="2">tw (QEPP)</td><td rowspan="2">QEP输入周期</td><td>同步(1)</td><td>2tc (EQEPCLK)</td><td></td><td rowspan="2"></td><td rowspan="2"></td></tr><tr><td>与滤波同步</td><td>2[1tc(EQEPCLK)+tw(IQSW)（2)]</td><td></td></tr><tr><td rowspan="2">tw (INDEXH)</td><td rowspan="2">QEP 索引输入高电平时间</td><td>同步(1)</td><td>2tc (EQEPCLK)</td><td></td><td rowspan="2"></td><td rowspan="2">周期</td></tr><tr><td>与滤波同步</td><td>2tc (EQEPCLK）)+tw (IQSW)(1)</td><td></td></tr><tr><td rowspan="2">tw (INDEXL)</td><td rowspan="2">QEP 索引输入低电平时间</td><td>同步(1)</td><td>2tc (EQEPCLK)</td><td></td><td rowspan="2"></td><td rowspan="2">周期</td></tr><tr><td>与滤波同步</td><td>2tc (EQEPCLK) + tw (IQSW) (2)</td><td></td></tr><tr><td rowspan="2">tw (STROBH)</td><td rowspan="2">QEP选通高电平时间</td><td>同步(1)</td><td>2tc (EQEPCLK)</td><td></td><td rowspan="2"></td><td rowspan="2">周期</td></tr><tr><td>与滤波同步</td><td>2tc (EQEPCLK)</td><td></td></tr><tr><td rowspan="2">tw (STROBL)</td><td rowspan="2">QEP选通输入低电平时间</td><td>同步(1)</td><td>2tc (EQEPCLK) Y</td><td></td><td rowspan="2"></td><td rowspan="2">周期</td></tr><tr><td>与滤波同步</td><td>2tc (EQEPCLK) +tw IQSW)</td><td>(2)</td></tr></table>

(1）GPIO GPxQSELn异步模式不得用于eQEP 模块输入引脚。(2）tw (IQsw），GPlO 章节的 Sampling Window

# 9.9.4.1.2 eQEP 开关特性

在建议运行条件下测得 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>td (CNTR) xin</td><td>延迟时间，外部时钟到计数器增量</td><td></td><td>2tc (PIOCLK) +tw (QSW)(1) +4tc (EQEPCLI)</td><td>周期</td></tr><tr><td>td (PCS-OUT) QEP</td><td>延迟时间，QEP 输入边沿到位置比 较同步输出</td><td></td><td>2t (GPIOCLK)+tw(QSW）（①)+4tc(EQEPCLI)</td><td>周期</td></tr></table>

(1）tw(IQsw），GPlo章节的Sampling Window

# 9.9.5£-△ 滤波器模块 (SDFM)

SDFM的特性包含：每个 SDFM 模块八个外部引脚

每个SDFM模块有四个∑-△数据输入引脚 (SD-Dx，其中> $\mathfrak { c } = 1 \sim 4 \mathrm { \AA }$ 每个SDFM模块有四个∑-△时钟输入引脚(SD-Cx，其中 $\times = 1 \sim 4 ,$ 支持不同的可配置调制器时钟模式：

模式0：调制器时钟速率等于调制器数据速率模式1：调制时钟速率为调制数据速率的一半模式2：无需调制时钟，调制数据以曼彻斯特格式编码模式3：调制时钟速率为调制数据速率的两倍

# 每个SDFM 模块有四个独立的可配置次级滤波器（比较滤波器）单元：

提供四个不同的滤波器类型选择 (Sincl/Sinc2/SincFast/Sinc3)能够检测过阈值、欠阈值和过Z限1.两个独立的上限阈值比较器 (用于检测超阈值条件) tia2.两个独立的下限阈值比较器 (用于检测低于阈值条件)3.一个独立的过限比较器 (用于通过eCAP测量占空比/频率)比较滤波器单元（COSR）的OSR值，可编程范围为1到32

每个 SDFM模块有四个独立的、可配置的初级滤波器（数据滤波器）单元：

四种不同的滤波器类型选择 (Sinc1/Sinc2/SincFast/Sinc3)  
数据滤波器（DOSR）的OSR值，可编程范围为1至256  
能够使能或禁用单个滤波器模块 (或同时使能和禁用多个滤波器模块)  
能够使用初级滤波器使能（MFE）或使用ePWMxSOCA/B信号同步SDFM模块的四个独立滤波器

数据滤波器输出可以用16位或32位表示。

数据滤波器单元具有可编程的FIFO，以减少中断开销。FIFO具有以下特征：

有一163位FFIFO等待同步功能：能够忽略数据就绪事件，直至接收到ePWM同步信号（SDSYNC）。一旦接收到SDSYNC事件，就会在每个数据就绪事件时填充FIFO。数据滤波器输出可以用16位或32位表示。

ePWMxSOCA/B可以被配置为每个数据滤波器通道的 SDSYNC源  
ePWM可用于生成 Sigma-Delta(∑-Δ）调制器的调制时钟  
可配置输入（SD_Cx和 SD_Dx）同步  
能够使用一个滤波器通道时钟(SD_C1）为其他通道的滤波器提供时钟  
次级滤波器的输出事件可进行数字滤波处理，以消除由杂散噪声导致的异常比较事件

![](images/7d4368347f0248c460fa5b3add3c78e61e122e615665f3f7af53de01643df1c2.jpg)  
图9-47SDFM功能框图

# 9.9.5.1 SDFM电气数据和时序

警告：应该对SD-Cx和SD-Dx信号采取特殊的预防措施，确保信号干净且无干扰，满足SDFM时序要求。建议的预防措施包括：对因时钟驱动器阻抗不匹配导致的振铃噪声采用串联终端电阻，以及将布线与其他噪声信号隔离开来等等。

备注：SDFMSD-Cx和SD-Dx信号与PLLCLK同步后可防止由于偶尔出现的随机噪声干扰（这些干扰可能造成比较器阈值和滤波器输出错误）而导致SDFM模块的结果损坏。但是，这些信号对持续违反上述时序要求的情况不提供保护。时序违反将导致数据损坏，其损坏程度与违反时序要求的位数成正比。 O

使用异步GPIO（ASYNC）选项时的SDFM时序要求  

<table><tr><td colspan="2">SDFM模块动作时钟-SDFMCLK</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td colspan="5">模式0 S</td></tr><tr><td>tc (SDC) MO</td><td>周期时间，SDx_Cy</td><td>40</td><td></td><td>ns</td></tr><tr><td>tw (SDCH) MO</td><td>脉冲持续时间，SDx_Cy高电平</td><td>10</td><td></td><td>ns</td></tr><tr><td>tsu (SDDV-SDCH） MO</td><td>SDx_Cy变为高电平之前 SDx_Dy有效的建立时间</td><td>5</td><td></td><td>ns</td></tr><tr><td>th (SDCH-SDD） M0</td><td>SDx_Cy变为高电平之后 SDx_Dy等待的保持时间</td><td></td><td></td><td>ns</td></tr><tr><td colspan="5">模式1</td></tr><tr><td>tc (SDC) M1 周期时间，SDx_Cy</td><td colspan="3">80 512*TsDFMCLK</td><td>ns</td></tr><tr><td>tw (SDCH) M1</td><td>脉冲持续时间，SDx_Cy高电平 ntial</td><td>10</td><td>tc (SDC) M1- 10</td><td>ns</td></tr><tr><td>tsu (SDDV-SDCL） M1</td><td>SDx_Cy变为低电平之前 SDx_Dy有效的建立时间</td><td>5</td><td></td><td>ns</td></tr><tr><td>tsu (SDDV-SDCH) M1</td><td>SDx_Cy变为高电平之前SDx_Dy有效的建立时间</td><td>5</td><td></td><td>ns</td></tr><tr><td>tsu (SDDLSDD M1</td><td>SDx_Cy变为低电平之后 SDx_Dy等待的保持时间</td><td>5</td><td></td><td>ns</td></tr><tr><td>tsu (SDDH-SDD) M1</td><td>SDx_Cy变为高电平之后SDx_Dy等待的保持时间</td><td>5</td><td></td><td>ns</td></tr><tr><td colspan="5">模式2 S</td></tr><tr><td>te (SDD) M2</td><td>周期时间，SDx_Dy</td><td>8*TSDFMCLK</td><td>20*TsDFMCLK</td><td>ns</td></tr><tr><td>tw (SDDH) M2</td><td>脉冲持续时间，SDx_Dy高电平</td><td>10</td><td></td><td>ns</td></tr><tr><td colspan="5">模式3</td></tr><tr><td></td><td>周期时间，SDx_Cy</td><td>40</td><td>512*TsDFMCLK</td><td>ns</td></tr><tr><td>tw (SDCH) M3</td><td>脉冲持续时间，SDx_Cy高电平</td><td>10</td><td>tc (SDC) M3-5</td><td>ns</td></tr><tr><td>tsu (SDDV-SDCH) M3</td><td>SDx_Cy变为高电平之前 SDx_Dy有效的建立时间</td><td>5</td><td></td><td>ns</td></tr><tr><td>th (SDCH-SDD） M3</td><td>SDx_Cy变为高电平之后SDx_Dy等待的保持时间</td><td>5</td><td></td><td>ns</td></tr></table>

使用异步GPIO（ASYNC）选项时的SDFM时序参考说明

![](images/a64f11c61b57a915a1c0881bff05c803581915335f2a0a622c133b9d93991860.jpg)  
图9-48 SDFM时序图

使用同步（QUAL3）选项时的 SDFM 时序要求

<table><tr><td colspan="2">同步时钟-GPIOCLK</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td colspan="5">模式0</td></tr><tr><td>tc (SDC) MO</td><td>周期时间，SDx_Cy</td><td>12</td><td>512</td><td>TGPIOCLK</td></tr><tr><td>tw (SDCH) MO</td><td>脉冲持续时间，SDx_Cy 高电平/低电平</td><td>4</td><td>256</td><td></td></tr><tr><td>tw (SDDHL) MO</td><td>脉冲持续时间，SDx_Dy 高电平/低电平</td><td>4</td><td></td><td></td></tr><tr><td>tsu （SDDV-SDCH） M0</td><td>SDx_Cy 变为高电平之前 SDx_Dy 有效的设置时间</td><td>2</td><td></td><td></td></tr><tr><td>th (SDCH-SDD) MO</td><td>SDx_Cy 变为高电平之后 SDx_Dy 等待的保持时间</td><td>2</td><td></td><td>TGPIOCLK</td></tr><tr><td colspan="3">模式1</td><td></td><td></td></tr><tr><td>tc (SDC) M1</td><td>周期时间，SDx_Cy</td><td>24</td><td></td><td>TGPIOCLK</td></tr><tr><td>tw (SDCH) M1</td><td>脉冲持续时间，SDx_Cy高电平</td><td>4</td><td>256</td><td>TGPIOCLK</td></tr><tr><td>tw (SDDHL) M1</td><td>脉冲持续时间，SDx_Dy 高电平/低电平</td><td></td><td></td><td>TGPIOCLK</td></tr><tr><td>tsu (SDDV-SDCL） M1</td><td>SDx_Cy变为低电平之前 SDx_Dy有效的建立时间</td><td>2</td><td></td><td>TGPIOCLK</td></tr><tr><td>tsu (SDCH-SDD) M1</td><td>SDx_Cy变为高电平之后 SDx_Dy有效的建立时间</td><td>2</td><td></td><td>TGPIOCLK</td></tr><tr><td>th (SDDV-SDCL) M1</td><td>SDx_Cy变为低电平之前SDx_Dy等待的保持时间</td><td>2</td><td></td><td>TGPIOCLK</td></tr><tr><td>th (SDCH-SDD) M1</td><td>SDx_Cy变为高电平之后SDx_Dy等待的保持时间</td><td>2</td><td></td><td>TGPIOCLK</td></tr><tr><td colspan="3">模式2</td><td></td><td></td></tr><tr><td>tc (SDD) M2</td><td>周期时间，SDx_Dy onfie</td><td colspan="2"></td><td></td></tr><tr><td>tw (SDDH) M2</td><td>脉冲持续时间，SDx_Dy高电平</td><td colspan="2">选项不可用</td><td></td></tr><tr><td colspan="4">模式3</td><td></td></tr><tr><td>tc (SDC) M3</td><td>周期时间，SDx_Cy</td><td>12</td><td>512</td><td>TGPIOCLK</td></tr><tr><td>tw (SDCHL) M3</td><td>脉冲持续时间，SDx_Cy高电平</td><td>4</td><td>256</td><td>TGPI0CLK</td></tr><tr><td>tw (SDDHL) M3</td><td>脉冲持续时间，SDx_Dy高电平/低电平</td><td>4</td><td></td><td>TGPI0CLK</td></tr><tr><td></td><td>SDx_Cy变为高电平之前SDx_Dy有效的建立时间</td><td>2</td><td></td><td>TGPIOCLK</td></tr><tr><td>th (SDCH-SDD) MB</td><td>SDx_Cy 变为高电平之后 SDx_Dy等待的保持时间</td><td>2</td><td></td><td>TGPIOCLK</td></tr></table>

# 9.9.6嵌入式向量生成器 (EPG)

嵌入式向量生成器(EPG）模块是一个可定制的向量和时钟生成器，可以满足许多需要简单向量生成器或周期性时钟生成器的测试和应用场景。EPG模块还可以用于捕获传入的串行数据流。EPG模块的特性如下：

时钟生成

独立的时钟生成和时钟分频  
可编程偏移量的同步时钟生成  
能够将生成的时钟当作外部调制器和SDFM内部解调器的时钟源

向量生成

独立的串行数据流生成1 串行数据流和相关的时钟生成1 相对于串行数据对时钟进行偏移1 同步的数据流，彼此之间具有可编程的偏移量一 可以生成通信外设的环回测试波形一 如果尚未内置，可作为诊断测试工具

EPG输出信号与芯片内的GPIO或其他外设相连接。EPG输入充当移位寄存器的输入，用于捕获传入的串行数据流。这时EPG可以认为是一个自定义的串行模块。EPG还能够生成用于为向量生成器提供新数据或通知生成向量完成的中断信号。

# 9.9.6.1框图

下图展示了EPG概述框图。其中，时钟生成器包含2个时钟生成模块，分别为CLKGENO和CLKGEN1；向量生成器包含1个向量生成模块，为SIGGEN0。

![](images/9cf3c01e3e215ef62e39fe11936ed1b68a2ad3aa0ead1d418ba926867ae48054.jpg)  
图9-49 EPG总体框图

# 9.9.7高级控制定时器 (TIM)

高级控制定时器（TIMx）由一个16位的自动装载计数器组成，它由一个可编程的预分频器驱动。它适合多种用途，包含测量输入信号的脉冲宽度（输入捕获），或者产生输出波形（输出比较、PWM、嵌入死区时间的互补PWM等）。

使用定时器预分频器和RCC时钟控制预分频器，可以实现脉冲宽度和波形周期从几个微秒到几个毫秒的调节。

TIMx定时器的功能包括：

16位向上、向下、向上/下自动装载计数器  
16位可编程（可以实时修改）预分频器，计数器时钟频率的分频系数为1～65535之间的任意数值

多达4个独立通道：

输入捕获  
输出比较  
PWM生成 (边沿或中心对齐模式)  
单脉冲模式输出

死区时间可编程的互补输出使用外部信号控制定时器和定时器互联的同步电路允许在指定数目的计数器周期之后更新定时器寄存器的重复计数器刹车输入信号可以将定时器输出信号置于复位状态或者一个已知状态如下事件发生时产生中断/DMA请求/触发ADC转换:

更新：计数器向上溢出/向下溢出，计数器初始化 (通过软件或者内部/外部触发)  
触发事件 (计数器启动、停止、初始化或者由内部/外部触发计数)  
输入捕获  
输出比较 NSE  
刹车信号输入 (刹车事件不可触发DMA请求)

支持针对定位的增量（正交）编码器和霍尔传感器电路触发输入作为外部时钟或者按周期的电流管理注：寄存器根据控制位的设定，在U（更新）事件时传送预加载寄存器的内容至工作寄存器

![](images/4f627f533ac0c6fe5af16f4f8493f8d1257bb889faa0926d873ec6b89a226fad.jpg)  
图9-50高级控制定时器框图

# 9.9.7.1 TIM 电气数据和时序

有关输入采样参数的说明，请参阅“通用输入时序要求”表。

# 9.9.7.1.1 TIM 时序要求

<table><tr><td colspan="3"></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="4">tw (CHx_IN)</td><td rowspan="3">捕获输入脉冲宽度</td><td>异步</td><td>2tc (TIMCLK)</td><td>exic</td><td rowspan="3">周期</td></tr><tr><td>同步</td><td>2tc (TIMCLK)</td><td></td></tr><tr><td>带滤波</td><td>1tc (TIMCLK)+tw (IQSW) (1)</td><td></td></tr></table>

(1）tw (IQsw)是一个最小滤波器采样窗口。

# 9.9.7.1.2 TIM开关特性

在建议运行条件下测得 (除非另有说明)

<table><tr><td colspan="2">参数</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td>tw (CHx_OUT)</td><td>脉冲持续时间，PWM×输出高电平/低电平</td><td>20</td><td></td><td>ns</td></tr><tr><td>td (BKIN)</td><td>刹车延迟时间 fider</td><td>30</td><td></td><td>ns</td></tr></table>

# 9.9.7.1.3刹车输入时序要求

<table><tr><td colspan="2"></td><td></td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td rowspan="3">tw (BKIN)</td><td rowspan="3">刹车输入最小电平宽度 ENS</td><td>异步</td><td>1tc (TIMCLK)</td><td></td><td>周期</td></tr><tr><td>同步</td><td>2tc (TIMCLK)</td><td></td><td>周期</td></tr><tr><td>带输入采样</td><td>1tc (TIMCLK）+tw (IQSW) (1)</td><td></td><td>周期</td></tr></table>

(1）tw (IQsw 是一个最小滤波器采样窗口。

# 9.10通信外设

# 9.10.1灵活控制器局域网 (FlexCAN)

FlexCAN模块是一个通信控制器，根据ISO11898-1标准和CAN2.0版本B协议规范来实现CAN协议。

通用方框图如图9-51所示，其中描述了在FlexCAN模块中实现的主要子块，包括：

· 一个用于存储消息缓冲区的相关联的内存接收全局掩码寄存器接收单独的掩码寄存器接收FIFO滤波器接收FIFO ID滤波器

CAN协议主要设计用作车辆串行数据总线，满足该领域的具体要求：

： 实时处理车辆在电磁干扰环境下的可靠运行成本效用  
. 所需带宽

FlexCAN模块是CAN协议规范、灵活数据速率（CANFD）协议和CAN2.0版本B协议的完整实现，它支持标准和扩展消息帧和高达64字节的长有效载荷，以更快的速率传输(高达8Mb/s一注意，此波特率只能在Rx和Tx数字引脚中达到，还取决于应用程序的物理层）。消息缓冲区存储在一个专用于FlexCAN模块的嵌入式RAM中。有关在芯片中配置的消息缓冲区的实际数量，请参阅特定于芯片的FlexCAN信息。

协议引擎（PE）子模块负责管理CAN总线上的串行通信：

请求RAM访问以接收和发送消息帧  
正在验证接收到的消息  
执行错误处理  
检测CAN FD消息

控制器主机接口（CHI）子模块管理针对接收和传输的消息缓冲区选择，处理CAN FD和非CAN FD消息格式的仲裁和ID匹配算法。总线接口单元 (BIU）子模块控制对内部接口总线的访问，以便建立与CPU和其他块的连接。时钟、地址和数据总线、中断输出、DMA和测试信号都可以通过BIU进行访问。

![](images/cdd42cc71304bb49cf3f2dbad60c4fe0c52136e94e2a9e90ade6f8b9662b3c34.jpg)  
图9-51FlexCAN 模块框图

# 9.10.2集成电路总线（12C1、I2C2)

I2C是一种支持作为主机或从机的I2C总线高效接口。本产品共有2个I2C模块，特性如下：

标准、快速、快速 $+$ 模式  
. 多主机支持，包括同步和仲裁。多主机节点意味着可以存在任意数量的主机。此外，主机和从机可以在发送数据过程中进行更改 (在发送STOP之后)  
. 时钟拉伸：有时多个I2C节点可能同时驱动线路。如果任何一个I2C节点驱动一根线为低电平，那么该线将是低电平。准备开始输出高电平的I2C节点可以通过检测线路是否为低电平，从而知道另一个I2C节点是否同时处于活动状态。1．当在SCL线上使用节点检测时，它被称为时钟拉伸，时钟拉伸被用作多个从机的I2C流动控制机制;2．当在SDA线上使用节点检测时，它被称为仲裁，并且仲裁确保一次只有一个I2C节点主机；

SMBus Alert和General Call寻址、7位和10位寻址软件复位、START字节和设备ID (也需要软件支持)

# I2C主机模式支持：

： 命令/发送FIFO，包含16个字节（8位发送数据 $^ +$ 3位命令)： 接收16个字节的FIFO (8位接收数据) 一： 命令FIFO将在启动START传输之前等待空闲的I2C总线 tial： 命令FIFO可以启动RSTART和STOP条件以及一个或多个主机接收器传输： STOP条件可以通过命令FIFO生成，也可以在发送FIFO为空时自动生成： 灵活接收匹配的数据，可以在数据匹配时产生中断和/或丢弃不必要的数据： 标志和可选中断信号，用于指示：STOP条件，仲裁丢失，意外NACK，FIFO错误支持可配置的总线空闲超时和引脚固定低电平超时

I2C从机模式支持：

独立的I2C从寄存器，以最大限度地减少主/从切换带来的软件开销  
： 支持7位或10位寻址、在地址匹配o到地址匹配1的范围内寻址、SMBus Alert和GeneralCall寻址发送数据寄存器，支持中断或DMA请求  
. 接收数据寄存器，支持中断或DMA请求软件可控制的ACK或NACK，在ACK/NACK位上具有可选的时钟拉伸可配置的时钟拉伸，以避免发送FIFO不足和接收FIFO溢出错误数据包传输结束时，产生标志和可选中断，STOP条件，或位错误检测

# 以下展示了I2C的总体框图：

![](images/684724e8db55cb2e926527ac282b039d01f93d4a36dfccf63c3d2cb104c1a156.jpg)  
图9-52I2C总体框图

# 9.10.2.1I2C电气数据和时序

必须选择符合I2C标准时序的上拉电阻。在大多数情况下， $2 . 2 \mathsf { k } \Omega$ 的总线至VDDIO总线电阻是足够的。要评估特定设计的上拉电阻值，请参阅I2C总线上拉电阻计算应用报告。

# 9.10.2.1.1I2C 时序要求

<table><tr><td>编号</td><td colspan="2">参数</td><td>最小值最大值</td><td></td><td>最小值</td><td>最大值</td><td>最小值</td><td>最大值</td><td rowspan="2">单位</td></tr><tr><td colspan="3"></td><td colspan="2">标准模式</td><td colspan="2">快速模式</td><td colspan="2">快速+模式</td></tr><tr><td>T0</td><td>fscl</td><td>SCL时钟频率</td><td>0</td><td>100</td><td>0</td><td>400</td><td>0</td><td>1000</td><td>kHz</td></tr><tr><td>T1</td><td>th (SDA-SCL） START</td><td>保持时间，启动条件，SDA 下降后SCL下降延迟</td><td>4.0</td><td></td><td>0.6</td><td></td><td></td><td></td><td>us</td></tr><tr><td>T2</td><td>tsu (SCL-SDA) START</td><td>建立时间、重复启动、SDA 下降前 SCL上升延迟</td><td>4.0</td><td></td><td>0.6 NDAR</td><td></td><td>0.26</td><td></td><td>us</td></tr><tr><td>T3</td><td>th (SCL-DAT)</td><td>SCL下降后数据的保持时间</td><td>0</td><td></td><td></td><td></td><td>0</td><td></td><td>us</td></tr><tr><td>T4</td><td>tsu (DAT-SCL)</td><td>SCL上升前数据的建立时间</td><td>250</td><td></td><td>100</td><td></td><td>50</td><td></td><td>ns</td></tr><tr><td>T5</td><td>tr (SDA)</td><td>SDA上升时间</td><td></td><td></td><td></td><td>300</td><td></td><td>120</td><td>ns</td></tr><tr><td>T6</td><td>tr (scCL)</td><td>SCL上升时间</td><td></td><td>1000 (1)</td><td></td><td>300</td><td></td><td>120</td><td>ns</td></tr><tr><td>T7</td><td>tr (SDA)</td><td>SDA下降时间</td><td></td><td>300</td><td></td><td>300</td><td></td><td>120</td><td>ns</td></tr><tr><td>T8</td><td>tf (scL)</td><td>SCL下降时间</td><td></td><td>300</td><td></td><td>300</td><td></td><td>120</td><td>ns</td></tr><tr><td>T9</td><td>tsu (SCL-SDA) STOP</td><td>建立时间，停止条件，SDA 上升前SCL上升延迟</td><td>4.0</td><td></td><td>0.6</td><td></td><td>0.26</td><td></td><td>us</td></tr><tr><td>T10</td><td>Cb</td><td>每条总线上的电容负载</td><td></td><td>400</td><td></td><td>400</td><td></td><td>550</td><td>pF</td></tr></table>

(1）为更大限度地缩短上升时间，建议在SDA和SCL总线线路上使用大约 $2 . 2 \mathsf { k } \Omega$ 的强上拉电阻。还建议匹配SCL和SDA引脚上使用的上拉电阻的值。

# 9.10.2.1.2I2C 时序图

![](images/8f580cbab5a4862a91ae04b8b162b1cec41922c8a8808728318255211e9fff58.jpg)  
图9-53I2C时序图

# 9.10.3集成电路总线 (PMBUS)

本产品集成了一个PMBUS模块。PMBUS模块在微控制器与符合PMBUS规范的设备之间提供接口。PMBUS基于SMBUS协议，其物理层与PMBUS总线兼容。阅读本章前，建议预先掌握PMBUS、SMBUS和I2C总线的相关规范。

特性如下:

支持I2C模式半双工同步操作支持主从模式  
. 支持7位和10位地址格式支持起始（START）、停止（STOP）、重新起始（RESTART）以及应答（ACK）信号的生成和检测支持标准模式（最大100Kbps）、快速模式（最大400Kbps）、快速 $: +$ 模式（最大1Mbps)16 字节的发送/接收缓冲  
. 尖峰滤波时间可编程SDA 保持时间可编程兼容 SMBUS 2.0 和 PMBUS 1.2支持DMA 操作支持中断和查询操作

# 9.10.3.1框图

以下展示了PMBUS的总体框图：

![](images/d83ea77afac1ab6273406349e88def588173825265731f439621da2a4ed4ab77.jpg)  
图9-54PMBUS总体框图

# 9.10.3.2PMBUS电气数据和时序

必须选择符合I2C标准时序的上拉电阻。在大多数情况下， $2 . 2 \mathsf { k } \Omega$ 的总线至VDDIO总线电阻是足够的。要评估特定设计的上拉电阻值，请参阅I2C总线上拉电阻计算应用报告。

# 9.10.3.2.1PMBUS 时序要求

<table><tr><td colspan="2">参数</td><td>最小值</td><td>最大值</td><td>最小值</td><td>最大值</td><td>最小值</td><td>最大值</td><td>单位</td></tr><tr><td colspan="2"></td><td colspan="2">标准模式</td><td colspan="2">快速模式</td><td colspan="2">快速+模式</td><td></td></tr><tr><td>fscL</td><td>SCL时钟频率</td><td>0</td><td>100</td><td>0</td><td>400</td><td>0</td><td>1000</td><td>kHz</td></tr><tr><td>th (SDA-SCL) START</td><td>保持时间，启动条件，SDA 下降后SCL下降延迟</td><td>4.0</td><td></td><td>0.6</td><td></td><td></td><td></td><td>μs</td></tr><tr><td>tsu (SCL-SDA） START</td><td>建立时间、重复启动、SDA 下降前 SCL上升延迟</td><td>4.0</td><td></td><td>0.6</td><td></td><td>0.26 XDAe</td><td></td><td>μs</td></tr><tr><td>th (SCL-DAT)</td><td>SCL下降后数据的保持时间</td><td>0</td><td></td><td>0 /</td><td></td><td>0</td><td></td><td>us</td></tr><tr><td>tsu (DAT-SCL)）</td><td>SCL上升前数据的建立时间</td><td>250</td><td>.</td><td>100</td><td></td><td>50</td><td></td><td>ns</td></tr><tr><td>tr (SDA)</td><td>SDA上升时间</td><td></td><td></td><td></td><td>300</td><td></td><td>120</td><td>ns</td></tr><tr><td>tr (scL)</td><td>SCL上升时间</td><td></td><td>1000 (1)</td><td></td><td>300</td><td></td><td>120</td><td>ns</td></tr><tr><td>tr (SDA)</td><td>SDA下降时间</td><td></td><td>300</td><td></td><td>300</td><td></td><td>120</td><td>ns</td></tr><tr><td>tr (scL)</td><td>SCL下降时间</td><td></td><td>300</td><td></td><td>300</td><td></td><td>120</td><td>ns</td></tr><tr><td>tsu (SCL-SDA) STOP</td><td>上升前 SCL上升延迟</td><td>4.0</td><td></td><td>0.6</td><td></td><td>0.26</td><td></td><td>us</td></tr><tr><td>Cb</td><td>每条总线上的电容负载</td><td></td><td>400</td><td></td><td>400</td><td></td><td>550</td><td>pF</td></tr></table>

(2）为更大限度地缩短上升时间，建议在SDA和SCL总线线路上使用大约 $1 2 . 2 \mathsf { k } \Omega$ 的强上拉电阻。还建议匹配SCL和SDA引脚上使用的上拉电阻的值。

# 9.10.3.2.2PMBUS 时序图

![](images/c1a79f4aed814aeb9dafcd5a641e7ed88601ccc394482e8d5b02189c4bc470ec.jpg)  
图9-55PMBUS运行在I2C模式的时序图

# 9.10.4通用异步收发器 (UART)

UART支持以下特性：

全双工，标准的不归零(NRZ）格式;

可编程波特率（13位模分频器），可配置从4倍到32倍的过采样率；

中断、DMA或轮询操作

■ 发送数据寄存器空，发送完成  
■ 接收数据寄存器满  
■ 接收溢出、奇偶校验错误、帧错误和噪声错误  
■ 空闲接收机检测  
■ 支持LIN间隔检测  
■ 接收数据匹配可编程数据帧结构  
■ 数据字符长度：7/8/9/10位;  
■ 校验位：无校验/奇校验/偶校验;■ 停止位长度：1/2位;

三种接收器唤醒方法：■ 空闲电平唤醒■ 地址标记唤醒■ 接收数据匹配自动地址匹配，以减少ISR开销：地址标记匹配空闲电平地址匹配地址匹配起止

可选的13位间隔字符生成/11位间隔字符检测;

可配置的空闲长度检测，支持1、2、4、8、16、32、64或128个空闲字符；

可选择的发送器输出和接收器输入极性；

可选择的IrDA1.4反相归零调制方案(RZI），支持可编程的脉冲宽度；

用于接收和发送的独立FIFO结构■ 接收和发送的FIFO深度都为16■ 单独的可配置的水位用于接收和发送请求

接收 FIFO非空的情况下，接收方可在配置的空闲字符之后使得接收数据寄存器满标志置位

UART支持发送或接收波特率高达5Mbps的数据。

![](images/2824765bf7fb969b426249a1c9897ea75e4773b415b72ba068f74aab462abcef.jpg)  
图9-56 UART发送框图

![](images/5f37031a34c4a1f6cb7f05d454a787ebca28805a6c4674e78932181cf1a8bd0c.jpg)  
图9-57UART接收框图

9.10.4.1波特率配置表 (UART 时钟频率为 200M 时)  

<table><tr><td>目标波特率 (bps)</td><td> SBR</td><td>OSR</td><td>实际波特率 (bps)</td><td>误差率</td></tr><tr><td>4800</td><td>1302</td><td>31</td><td>4800.3072</td><td>0.0064%</td></tr><tr><td>9600</td><td>651</td><td>31</td><td>9600.6144</td><td>0.0064%</td></tr><tr><td>19200</td><td>336</td><td>30</td><td>19201.2289</td><td>0.0064%</td></tr><tr><td>38400</td><td>168</td><td>30</td><td>38402.4578</td><td>0.0064%</td></tr><tr><td>57600</td><td>112</td><td>30</td><td>57603.6866</td><td>0.0064%</td></tr><tr><td>115200</td><td>56</td><td>30</td><td>115207.3733</td><td>0.0064%</td></tr><tr><td>230400</td><td>28</td><td>30</td><td>230414.7465</td><td>0.0064%</td></tr><tr><td>256000</td><td>71</td><td>10</td><td>256081.9462</td><td>0.0320%</td></tr><tr><td>460800</td><td>14</td><td>30</td><td>460829.4931</td><td>0.0064%</td></tr><tr><td>921600</td><td>7</td><td>30</td><td>921658.9862</td><td>0.0064%</td></tr><tr><td>1000000</td><td>8</td><td>24</td><td>1000000.0000</td><td>0.0000%</td></tr><tr><td>2000000</td><td>4</td><td>24</td><td>2000000.0000</td><td>0.0000%</td></tr><tr><td>5000000</td><td>2</td><td>19</td><td>5000000.0000 一</td><td>0.0000%</td></tr></table>

# 9.10.5串行外设接口 (SPI)

SPI支持全双工同步串行通信。SPI具有与多处理器和外围设备进行高速串行通信的功能。

SPI控制器支持以下特性：

传输功能

全双工通信能力一 支持使用 SPI_SIMO、SPI_SOMI、SPI_NCS 和 SPI_CLK实现 SPI串行通信（4线)一 支持使用 SPI_SIMO、SPI_SOMI、和 SPI_CLK实现时钟同步串行通信 (3线)一 通过编程可以配置为主机或者从机可配置的串行时钟极性和相位一 可进行只发送的操作 ?一 可进行只接收的操作

# 数据格式

4\~32 位传输，MSB/LSB 可选一 发送缓冲区大小/接收缓冲区大小：32位x16级FIFO发送/接收数据可以以字节为单位进行互换发送/接收数据可以倒置 人

# 比特率

作为主机运行时，片上波特率生成器将 SPICLK分频以生成 SPI_CLK。可以设置2到4096的分频比作为主机时，最高传输比特率可以达到50Mbps  
作为从机运行时，外部输入时钟用作串行时钟。  
作为从机时，最高传输比特率可以达到25Mbps

# 缓冲区配置

发送缓冲区和接收缓冲区是独立配置的 错误检测 模式故障检测 QN 欠载错误检测 超载错误检测 奇偶校验错误检测

# SPI_NCS 控制功能

可设置从 SPI_NCS输出有效到 SPI_CLK运行的延迟时间 (SPI_CLK延迟)

# NS800RT7P65

可设置从 SPI_CLK停止到 SPI_NCS 输出被无效的延迟时间 (SPI_NCS无效延迟)可设置下一次访问 SPI_NCS 输出的等待时间 (下一次访问延迟)1 可设置范围：1到8个SPI_CLK周期可设置连续传输中帧间的延迟1 SPI_NCS 极性改变功能

# 主机传输控制

可以依次进行由最多8条命令组成的循环传输可以通过向发送缓冲区写入数据来开始传输  
1 可以设置 SPI_NCS 无效时的SPI_SIMO 信号值  
-SPI_CLK 自动停止功能 (通过设置启用或禁用)

# 中断源

SPI接收缓冲区满  
SPI发送缓冲区空中断  
SPI通信结束中断  
SPI错误中断 (模式故障、欠载、超载、奇偶校验错误)  
SPI空闲中断

# 其他功能

有选择CMOS输出或开漏输出的功能SPI禁用（初始化）功能  
回环模式功能 SEC支持 DMA硬件触发

![](images/81b5441440edda6173b541bb4b013a8592decf98f7e3aa26f9416e7bc56a5828.jpg)  
图9-58 SPI系统框图

# 9.10.5.1 SPI时序

本节介绍SPI时序。更多有关SPI的信息，请参阅用户手册的“串行外设接口（SPI）”一章。

<table><tr><td colspan="3">参数</td><td>标志</td><td>最小</td><td>最大</td><td>单位*1</td><td>测试条件*2 C=30pF</td></tr><tr><td rowspan="8">SPI</td><td rowspan="2">SPI_CLK时钟 周期</td><td>主机</td><td rowspan="2">tsPcyc</td><td>2 (SPICLK≤100MHz) 4 （100MHz&lt;SPICLK≤ 200MHz)</td><td>4096</td><td rowspan="6"></td><td rowspan="6"></td></tr><tr><td>从机</td><td>4 (SPICLK≤100MHz) 6 (100MHz&lt;SPICLK≤ 150MHz) 8（150MHz&lt;SPICLK≤</td><td>4096</td></tr><tr><td rowspan="2">SPI_CLK时钟 高电平宽度</td><td>主机</td><td rowspan="2">tsPCKWH</td><td>200MHz) tsPcyc-tsPCKr- tsPCKf)</td><td rowspan="2">ns</td></tr><tr><td>2</td><td></td></tr><tr><td rowspan="2">SPI_CLK时钟 低电平宽度</td><td>从机</td><td rowspan="2">tsPCKWL</td><td>2 × tsPICLK</td><td rowspan="2"></td><td rowspan="2">ns</td></tr><tr><td>主机</td><td></td></tr><tr><td rowspan="3">SPI_CLK时钟 上升和下降 时间</td><td>从机</td><td rowspan="3">tsPCKf,</td><td></td><td>1</td><td></td></tr><tr><td>主机</td><td></td><td>5</td><td>ns</td></tr><tr><td>从机</td><td></td><td>1</td><td>μs</td></tr><tr><td rowspan="2">数据输入建 立时间</td><td>主机</td><td rowspan="2"></td><td>4</td><td>■</td><td rowspan="2">ns</td><td rowspan="2">图9-60 ~图9-63 C= 30pF</td></tr><tr><td>从机</td><td>5</td><td>■</td></tr><tr><td rowspan="2">数据输入保 持时间</td><td>主机（SPICLK分频 系数为2）</td><td>tHF</td><td>0</td><td></td><td rowspan="2">ns</td><td rowspan="2"></td></tr><tr><td>主机大PICLK分频 从机</td><td>tH tH 20</td><td>tsPICLK</td><td></td></tr><tr><td rowspan="2"></td><td>主机</td><td rowspan="2">tLEAD</td><td>N X tsPcyc-10*3</td><td>+100*3 N × tsPcyc</td><td rowspan="2">ns</td><td rowspan="2"></td></tr><tr><td></td><td>6×tsPICLK</td><td></td></tr><tr><td rowspan="4">时间 数据输出延</td><td rowspan="2">SPI_NCS 保持</td><td>主机</td><td rowspan="2">tLAG</td><td>N × tsPcyc - 10*4</td><td>- N ×tsPcyc +100*4</td><td rowspan="2">ns</td></tr><tr><td>从机</td><td>6 ×tsPICLK</td><td></td></tr><tr><td rowspan="2">迟 数据输出保</td><td>主机</td><td rowspan="2">toD</td><td>-</td><td>6.3 20</td><td rowspan="2">ns</td></tr><tr><td>从机 主机</td><td></td><td></td></tr><tr><td rowspan="2">持时间</td><td></td><td rowspan="2">toH</td><td>0</td><td></td><td rowspan="2">ns</td><td rowspan="2"></td></tr><tr><td>从机</td><td>0</td><td>-</td></tr></table>

# Subject to change without notice

<table><tr><td colspan="2">参数</td><td>标志</td><td>最小</td><td>最大</td><td>单位*1</td><td>测试条件*2</td></tr><tr><td rowspan="7"></td><td rowspan="2">连续传输延 迟</td><td>主机</td><td rowspan="2">tsPcyc + 2 × tsPICLK tTD</td><td>8 ×tsPcyc + 2 × tsPICLK</td><td>ns</td><td rowspan="6"></td></tr><tr><td>从机</td><td>6 × tsPICLK</td><td></td></tr><tr><td rowspan="2">SPI_SIMO和 SPI_SOMI的 上升和下降</td><td>主机</td><td></td><td>5</td><td>ns</td></tr><tr><td>从机</td><td>tDr, tDf，</td><td>1</td><td>μs</td></tr><tr><td rowspan="2">时间 SPI_NCS 的上 升和下降时 间</td><td>主机</td><td rowspan="2">tssLr,</td><td>5</td><td></td></tr><tr><td>从机 tstf,</td><td>1</td><td></td></tr><tr><td colspan="2">从机访问时间</td><td>tsA</td><td></td><td>2 × tsPIcLk +28</td><td rowspan="2">图9-64~图 9-650pF tons</td></tr><tr><td colspan="2">从机输出释放时间</td><td>tREL</td><td></td><td>2 × tsPICLk + 28 ns</td></tr></table>

注1：tsPICLK: SPI模块的时钟周期注2：SPI_SPDLR.SCKDL寄存器将N 设置为1到8。注3：SPI_SPDLR.SLNDL寄存器将N 设置为1到8。

![](images/826b89087e6afd2d09b41f39a4cb96bbea97d1570e1e209a8190e54832caa136.jpg)  
图9-59 SPI时钟时序

![](images/90bfc021026df3336935b6ddbd2439368e44d06b53858f0ce8820808bc99217e.jpg)  
图9-60当 $\mathsf { C P H A = 0 }$ 时，SPI主机时序

![](images/55eeb7ee61db29aa563dc963ca3446c29dd4e1e10ec835671cae9e435dc599b4.jpg)  
图9-61当 $\mathsf { C P H A = 0 }$ 且 SPICLK分频系数为2时，SPI主机时序

![](images/dd72fa81fecb5234ec6a52b6fd56d4ba024cf58921957d98f5dded4139956bf9.jpg)  
图9-62当 $\mathsf { C P H A = 1 }$ 时，SPI主机时序

![](images/1e67eb7d8a7d92ea9e85f18be5157bfde30e3c3c3917c5155721f955c527ccd3.jpg)  
图9-63当 $\mathsf { C P H A = 1 }$ 且 SPICLK分频系数为2时，SPI主机时序

![](images/ecda91443d5f9a1745e6d57a27b07fdfb283dabdad448773afcb247d953bf591.jpg)  
图9-64当 $\mathsf { C P H A = 0 }$ 时，SPI 从机时序

![](images/eaefe9f0fdd8dfeaefd74045bff1f2e5856be6ebefe0021a3a4333eb87a622c0.jpg)  
图9-65当CPHA=1时，SPI从机时序

# 9.10.6本地互连网络 (LIN)

此器件包含2个本地互连网络（LIN）模块。LIN模块遵循LIN规范包修订版2.1定义的LIN2.1标准。LIN是一种低成本串行接口，专为CAN协议实施成本太高的应用而设计，例如用于汽车应用中车内照明或车窗控制等舒适功能的小型子网。LIN标准基于UART串行数据连接格式。通信原理是单个主和多个从通过消息识别在任何网络节点之间实现多播传输。 S

LIN模块具有以下特性：  
1、在LIN和UART模式中，LIN的共同特点如下：  
支持小数波特率发生器;  
3种用于省电和配置寄存器锁定的工作模式：初始化、正常和睡眠;测试模式：回环模式;  
可屏蔽中断;  
2、LIN模式主要特点：  
支持 LIN 协议版本 1.3、2.0、2.1和 2.2;  
最高可达20kbit/s 的比特率（LIN 协议）；  
主/从模式;  
经典型和增强型校验和;  
用于发送/接收的单个8字节共享缓冲区;  
超时管理；  
标识符过滤器;  
DMA接口；  
支持最多16个标识符过滤器;  
主模式下具有自主消息处理功  
显性电平检测的唤醒事件  
高级LIN 错误检测；  
从机模式：自主帧头处理、自主发送/接收数据处理;  
标识符过滤器，用于在从模式下自主处理消息；  
用于计算波特率的单独时钟;  
LIN 模式下支持发送或接收波特率高达20kbps的数据。

3、UART模式主要特点：

全双工通信;  
用于计算波特率的单独时钟;  
波特率是由波特时钟、LINIBRR 和 LINFBRR 寄存器共同决定的;  
数据字长:8/9/13/16/17 位;  
校验位：奇校验，偶校验，无校验停止位长度：1/2/3位;  
4字节缓冲区用于接收，4字节缓冲区用于发送;  
用于超时管理的12位计数器；  
UART模式下支持发送或接收波特率高达 6Mbps的数据。

![](images/7ab1a7f9c3a1fbdb779b979d9948614fc53e30d307b0d0f79cf90cc588a672ce.jpg)  
图9-66LIN结构框图

9.10.6.1波特率配置表 (LIN 波特率时钟频率为 200M，过采样率为16时)  

<table><tr><td>目标波特率 (bps)</td><td> IBR</td><td>FBR</td><td>实际波特率 (bps)</td><td>误差率</td></tr><tr><td>4800</td><td>2604</td><td>3</td><td>4799.9616</td><td>0.0008%</td></tr><tr><td>9600</td><td>1302</td><td>1</td><td>9600.1536</td><td>0.0016%</td></tr><tr><td>19200</td><td>651</td><td>1</td><td>19199.3856</td><td>0.0032% S</td></tr><tr><td>38400</td><td>325</td><td>8</td><td>38402.4578</td><td>0.0064%</td></tr><tr><td>57600</td><td>217</td><td>0</td><td>57603.6866</td><td>0.0064%</td></tr><tr><td>115200</td><td>108</td><td>8</td><td>115207.3733</td><td>0.0064% Qns</td></tr><tr><td>230400</td><td>54</td><td>4</td><td>230414.7465</td><td>0.0064%</td></tr><tr><td>256000</td><td>48</td><td>13</td><td>256081.9462</td><td>0.0320%</td></tr><tr><td>460800</td><td>27</td><td>2</td><td>460829.4931</td><td>0.0064%</td></tr><tr><td>921600</td><td>13</td><td>9</td><td>921658.9862</td><td>0.0064%</td></tr><tr><td>1000000</td><td>12</td><td>8</td><td>1000000.0000</td><td>0.0000%</td></tr><tr><td>2000000</td><td>6</td><td>4</td><td>2000000.0000 O C</td><td>0.0000%</td></tr><tr><td>5000000</td><td>2</td><td>8</td><td>5000000.0000</td><td>0.0000%</td></tr><tr><td>6000000</td><td>2</td><td>1</td><td>6060606.0606</td><td>1.0101%</td></tr></table>

# 9.11扩展外设

# 9.11.1 四线式串行外设接口(QSPI)

四线式串行外设接口(QSPI)是一个存储器控制模块，主要用于和带 SPI接口的串行 ROM 进行通信。QSPI控制器支持以下特性：

通道数：1通道. SPI支持扩展SPI，二线式SPI和四线式SPI等多种协议支持SPI模式0和SPI模式3地址线宽度可选择8位/16位/24位/32位时序调整可通过时序调整以支持各种串行闪存FLASH读取读取可替代的指令代码数量可调的虚拟周期预读取功能状态查询功能SPI总线周期延长功能XIP控制功能直接通信功能

支持软件配置各种串行闪存指令和功能，包括擦除、写入、ID读取和掉电控制中断源错误中断

# Subject to change without notice

![](images/276f84d525cfc7257d8f1f8a03d1da6bcb1d80f81668fb9235ce3d507284ad7d.jpg)  
图9-67QSPI模块框图

# 9.11.1.1.1 QSPI 时序

<table><tr><td colspan="2">参数</td><td>标志</td><td>最小</td><td>最大</td><td>单位</td><td>测试条件</td></tr><tr><td rowspan="10">QSPI N</td><td>QSPI_CLK时钟周期</td><td>Canfig</td><td>2(QSPICLK≤100MHz) 4(100MHz&lt;QSPICLK≤ 200MHz) 6(200MHz&lt;QSPICLK≤ 300MHz) 8(300MHz&lt;QSPICLK≤</td><td>48</td><td>tQSPICLK</td><td rowspan="3">图9-68</td></tr><tr><td>E</td><td></td><td>400MHz)</td><td></td><td></td></tr><tr><td>QSPI_CLK时钟高电平宽度 QSPI_CLK时钟低电平宽度</td><td>tQswH</td><td>tQscyc × 0.4</td><td></td><td>ns</td></tr><tr><td>输入数据建立时间</td><td>tQsWL</td><td>tQscyc X 0.4</td><td>-</td><td>ns</td><td rowspan="9">图9-69</td></tr><tr><td>输入数据保持时间</td><td>tsu</td><td>8 0</td><td></td><td>ns</td></tr><tr><td>QSPI_NCS 建立时间</td><td>tH tLEAD*2</td><td>(N + 0.5) × tQscyc - 5</td><td></td><td>ns</td></tr><tr><td></td><td>tLAG*3</td><td>(N + 0.5) × tQScyc - 5</td><td>+05+100 +05+ 100</td><td>ns</td></tr><tr><td>QSPI_NCS 保持时间</td><td>toD</td><td></td><td></td><td>ns</td></tr><tr><td>输出数据延时 输出数据保持时间</td><td>toH</td><td>-3.3</td><td>4</td><td>ns</td></tr><tr><td></td><td></td><td></td><td>1</td><td>ns</td></tr><tr><td>连续传输延时</td><td>tTD</td><td>1</td><td>16</td><td>tQSPICLK</td></tr></table>

注1：tQSPICLk是QSPI模块的时钟周期注2：tLEAD 中的N 是在 QSPI_SFMSSC.SFMSLD 中设置注3：tLAG 中的N是在 QSPI_SFMSSC.SFMSHD 中设置

![](images/f16391352b4a3f51c2afae7985c1272ceb890cfecaeb0d1e473ee0bd443c10dd.jpg)  
图9-68 QSPI时钟时序

![](images/a0b13cf44fb7b075d61f0768e8a1cf80650aaae56cdee7f45a319a35f4e485c3.jpg)  
图9-69QSPI发送和接收时序

# 10 详细说明

# 10.1概述

NS800RT7P65D(s)系列是纳芯微NSSineTM实时微控制器系列中的一款高性能产品，其基于成熟、可靠的32位ArmCortex@-M7高性能内核开发，支持指令分支预测、DSP指令集、双精度FPU、内存保护MPU，同时搭载EMATH数学运算加速器，集成高性能模拟外设和实时控制单元，可提供最佳的实时信号链性能。该系列产品符合ISO 26262ASIL-B与IEC61508 SIL2功能安全标准，集成AES、HASH、TRNG 等信息安全外设。

该系列产品专为电力电子领域的高能效应用设计，其应用范围包括但不限于：高功率密度、高开关频率产品，支持使用 IGBT、GaN 和SiC的技术，常见的应用类型如下： X

： 电机驱动器  
： 电器混合动力、电动和动力总成系统太阳能和电动汽车充电数字电源、储能及逆变  
： 车身电子装置与照明  
. 测试与测量

本器件支持主频高达400MHz（工规 $/ \mathsf { T a } = - 4 0 { \sim } 1 0 5 ^ { \circ } \mathsf { C } ,$ ）或300MHz（车规 $/ \mathsf { T a } = - 4 0 { \sim } 1 2 5 ^ { \circ } \mathsf { C } ,$ ），可支持从片上Flash，TCM 或片上SRAM中运行浮点或定点代码。紧耦合内存TCM（最高128KB的ITCM和128KB的DTCM），可实现关键代码在TCM中的运行零等待，从而最大限度实现CPU的高算力。除此之外，关键代码也可以在SRAM中运行，芯片提供最高256KB的SRAM。当软件代码在Flash 中运行时，通过32KB的 L1-cache（指令和数据）加速，可以显著提升CPU的执行效率。

EMATH和MMATH（数学运算加速器）进一步增强了系统的数学运算性能，支持硬件执行三角函数、指数、对数、FFT、矩阵运算、FIR 滤波、单精度浮点乘加(MAC)等运算。

本器件包含高达1024KB且支持 ECC校验的嵌入式双区闪存，128KB的SRAM1和128KB的SRAM2均支持 ECC校验。同时每个内核均包含独立的128KBITCM和128KB DTCM，系统如果运行在ITCM或者DTCM上可以实现代码的零等待运行（所有TCM均支持ECC 校验）。

本产品每个内核均带有 16KB的 ICACHE和16KB 的 DCACHE，从而提高程序的执行效率。

高性能模拟子系统、实时控制外设、CPU、存储紧密耦合，从而提供更好的实时信号链性能。模拟子系统包含3个独立的12位ADC，可同时采集三路模拟信号，也可以同时对同一通道进行高速采样（过采样实现更高精度）；11组窗口模拟比较器(CMPSS，可在功率器件过压/过流时使ePWM快速关断，保护系统安全。最多支持36路ePWM通道，其中32路支持与频率无关的高分辨率模式，可控制多级功率拓扑；内置16 通道 Sigma-Delta 滤波器模块 SDFM；支持各种业界通用通信接口（如 SPI、UART、I2C/SMBus、I2C/PMBuS、LIN、CAN/CAN-FD、EMIF）连接，还提供了多个引脚复用选项，可实现灵活、高效的信号管脚布局；

支持丰富的片外存储器扩展接口(QSPI-FLASH）；

# NS800RT7P65

支持多达176管脚的封装形式，以满足对GPIO 管脚的更多需求。

本产品配合成熟的Keil，IAR和NovoStudio等调试开发软件，可以支持 $\complement / \complement + +$ 语言及汇编语言的在线快速开发与调试。

# 10.2内存

内存映射请参考用户手册章节5系统和存储概述。

# 10.3总线结构

本器件的主系统架构基于2个子系统：

. 一个64位AXI总线矩阵. 一个32位AHB总线矩阵

具体的描述请参考用户手册。

# 10.4 CPU 内核 (ARM M7)

Arm@Cortex-M7是一款高效、高性能嵌入式处理器，具有低中断延迟，低成本调试，并与现有Cortex-M配置文件处理器向后兼容。M7有一个有序的超标量管道，可以双重并发，包括加载/加载、加载/存储指令对，因为有多个内存接口。处理器支持的存储接口包括：

紧耦合内存Tightly-CoupledMemory，Memory（TCM）接口  
. 哈佛指令和数据缓存  
： AXI主设备（AXIM）接口 enti专用的低延迟AHB-Lite外设（AHBP）接口

AHB-Lite从（AHBS）接口提供DMA访问TCMs

# 10.4.1特性

该产品的CortexM7特性如下：

2/1× Cortex M7处理器:architecture Arm v7E-M and Thumb-2 ISA  
双精度floating point unit （FPU） FPv5  
64-bit AMBA4 AXI总线接口，32-bit AHB外设接口，32-bit AMBAAHB从接口  
16 KB instruction/16 KB data caches，支持ECC  
可配置TCM（默认128KBITCM/128KBDTCM），均支持ECC校验  
16个可配置区域的MPU  
non-maskable (NMI) $\scriptstyle + 2 4 0$ IRQs  
16种中断优先级 (4-bits)  
SWD和JTAG调试接口，最大8个breakpoints和4个watchpoints

# 10.4.2接口

AHBP 接口提供了适合低延迟系统的访问外围设备。它支持对未对齐内存的访问，对写入缓冲区进行缓冲多处理器系统的数据写入和独占访问传输。AHBS接口提供系统访问TCMs。AHBD 接口用来调试访问M7处理器和完整的内存映射。EPPB接口用来访问CoreSight兼容的调试和跟踪组件，在系统中连接到处理器。 （

ATB 接口输出用于调试的跟踪信息。ATB 接口兼容CoreSight架构。

TCM接口包括指令TCM和数据TCM接口，每个都有双字数据宽度。通过ITCM64位宽接口访问ITCM。通过D1TCM32位宽接口和D0TCM 32位宽接口访问DTCM。DTCM的访问被分割，使得低32bit总是访问D0TCM，高32bit总是访问 D1TCM。

Cross Trigger接口，处理器包括一个可选的交叉触发接口单元，其中包括一个适合使用交叉触发矩阵（Matrix）连接到外部CoreSight组件的接口。 e

AXIM 接口提供对外部存储器系统的高性能访问。

# 10.4.3功能说明

ARM M7的说明请参考相应ARM的技术手册。

# 10.5增强型运算加速器 (EMATH)

EMATH是一个针对DSP应用程序中常见计算的硬件加速器。在没有EMATH的传统MCU中，主CPU执行计算工作。当有更紧急的任务需要处理时，CPU必须将寄存器保存到堆栈中再处理其它任务，然后从堆栈中取回寄存器并继续计算工作。使用EMATH可以克服这种单任务流程。虽然传统的方法是顺序编写计算任务并预测条件分支，但鼓励用户将EMATH视为协处理器，通过重新排列任务并减少分支来允许多任务，从而加快计算处理速度。它由7个内部计算引擎组成： TS

变换（Transform）：在数学中，变换是一种将一个数学对象（如函数或向量）映射到另一个数学对象的操作。在数字信号处理中，常见的变换包括傅里叶变换、拉普拉斯变换和z变换等。方）表示的函数。常见的超越函数包括指数函数、对数函数、三角函数和双曲函数等。函数、余弦函数和正切函数等。 R双二阶IIR滤波器（Dual biquad IIRfilter）：在数字信号处理中，IIR是Infinite Impulse Response的缩写，意为无限脉冲响应。双二阶IIR滤波器是一种常见的IIR滤波器设计，它可以用来实现各种不同的频率响应，如低通、高通、带通和带阻等。 VN  
. 矩阵加速器(Matrixacelerator）：在计算机科学中，矩阵加速器是一种专门用于执行矩阵运算的硬件或软件单元，如矩阵加法、矩阵乘法和矩阵求逆等。FIR滤波器（FIRfilter）：在数字信号处理中，FIR是Finite Impulse Response的缩写，意为有限脉冲响应。FIR滤波器是一种常见的数字滤波器，它的特点是其脉冲响应在有限时间内归零。  
. CORDIC:CORDIC是一种用于计算三角函数、超越函数和其他数学函数的有效算法。它只需要加法、减法、位移和查表操作，因此在硬件实现上非常高效，常用于嵌入式系统和数字信号处理等领域。

EMATH的特性包括：

. 4x单精度浮点数乘加器(MATH)AHB主机接口-用于输入/计算/结果的数据读/写支持sin(x)、cos(x)、In(x)、e^(x)、e^(-x)、1/(x)、1/sqrt(x)、sqrt(x)，biquad(x)(使用两个MATH，可以并行运行两个)  
. FFT/iFFT/DCT/iDCT机制矩阵操作：Add，Sub，Dot，Prod，Mult， Inverse，Transpose，Scale卷积/相关/FIR/IIR  
·反正切/反双曲正切 (可以定制为计算仟何cORDIC函数)

EMATH具有用于存储输入/计算/结果的128位宽专用RAM，有4个2KB的存储器Bank (存储块)在EMATH的帮助下，可以释放Cortex-M7来执行其他任务。当EMATH正在执行分配的计算任务时，CPU可以准备下一个EMATH任务，从而产生EMATH任务的流水线结构。

# 10.6微运算加速器 (MMATH)

MMATH是一个针对DSP应用程序的硬件加速器。在传统MCU系统中，CPU执行计算任务。当有更紧急的任务需要处理时，CPU的计算将被打断。使用MMATH可以克服这种单任务流程，提高执行效率；不仅可以提高响应速度，还可以使MCU更早地进入睡眠状态而降低MCU的功耗。传统的方法是顺序编写计算任务并预测条件分支，推荐用户将MMATH视为协处理器，通过重新排列任务并减少分支来允许多任务，从而加快计算处理速度。MMATH内部集成硬件资源如下：

： 2个单精度浮点计算单元：可直接处理32位单精度浮点数。3种专用计算引擎：超越函数引擎，三角函数引擎，CORDIC 引擎。

MMATH结构框图如下所示：

![](images/88c5a32c140eb587b31f2d69e31123e79eda39146a7d850525b8943b66de2336.jpg)  
图10-1MMATH结构框图

MMATH可以在硬件上支持以下DSP典型应用中一些典型数学计算需求，从而可以累加进程并同时节省其他线程的CPU 时间。

. 运动感知三角函数。 ISEC语音识别离散余弦变换用于倒谱提取。神经网络架构的特定功能Logistic/Sigmoid函数用于感知器评估（对于统计分布分析也非常有用）。  
C 生物识别Arctan 及其他触发用于指纹识别。

# 10.7循环冗余校验 (CRC)

本芯片集成了2个支持16/32位自定义多项式的CRC校验计算单元，该计算单元将数据流作为输入，在生成多项式的控制下生成一个输出数。该输出数常应用于验证数据传输或数据存储的正确性和完整性。

本模块功能包括：

： 内置2个CRC 运算单元支持任意 CRC16/CRC32算法

支持自定义初值支持自定义多项式一 支持输入输出反转

支持3种输入数据位宽/ 8位、16位、32位

CRC计算单元结构框图如下：

![](images/57dad3778252d74d2361d5be830400ec9ede7608befe9fa4ffb3bf3b3c0b713a.jpg)  
图10-2CRC计算单元的结构框图

# 10.8循环冗余校验计算单元(BGCRC)

本芯片集成了2个支持多种CRC算法的CRC校验计算单元，该计算单元将数据流作为输入，在生成多项式的控制下生成一个输出数。该输出数常应用于验证数据传输或数据存储的正确性和完整性。

BGCRC 的主要特性如下：

支持2种输入数据位宽  
－8位、32位  
支持3种CRC8算法  
-CRC8、CRC8_ITU、CRC8_ROHC  
支持8种CRC16算法  
1 CRC16_IBM、CRC16_MAXIM、CRC16_USB、CRC16_MODBUS  
1 CRC16_X25、CRC16_CCITT、CRC16_CCITTFALSE、CRC16_XMODEM  
支持3种CRC32算法CRC32、CRC32C、CRC32_MPEG2  
支持监测模式

BGCRC计算单元的结构框图如下：

![](images/4cf96fb3140f5886e98a07f61a3f193e7362a0c4293b7aa769dc01aba7ca38ab.jpg)  
图10-3CRC计算单元的结构框图

# 10.9 增强型直接存储器访问模块 (eDMA)

增强型直接存储器访问模块（eDMA）是一种高度可编程的数据传输引擎，优化设计以尽量减少对主处理器的干预。它适用于数据大小在传输前已静态确定且不在数据包内定义的应用。eDMA模块的特性包括：

所有数据通过双地址传输进行传输：从源读取，写入目的地可编程的源地址和目标地址以及传输大小支持增强的寻址模式

32通道实现，在最小化主处理器的干预的情况下执行复杂的数据传输内部数据缓冲区，用作临时存储以支持16字节传输连接到矩阵开关，以实现数据移动的总线控制

传输控制描述符（TCD）支持两层嵌套的传输操作

每个通道在本地存储器中存储32字节的TCD内部数据传输循环由次循环字节传输计数来定义外部数据传输循环由主循环计数定义

通道激活通过以下三种方法之一进行:

软件启动 ge通过通道间链接机制启动以实现连续传输外设已配置好的硬件请求，每个通道支持一个硬件请求

固定优先级和轮询通道仲裁

通道完成通过可选的中断请求报告每个通道一个中断，可选择在主循环计数完成时触发每个通道可选的错误终止，并逻辑或形成一个错误中断发送到中断控制器

可选的散列/聚集DMA处理支持支持复杂数据结构支持通过软件取消传输

下图说明了eDMA模块基本数据结构。

![](images/c65852b38809a36760c9b2e3683b5f7a12e24d3542da849e034790c16e9d46ce.jpg)  
图10-4eDMA模块框图

# 10.10 直接存储器访问多路复用器模块 (DMAMUX)

直接内存访问多路复用器（DMAMUX）将DMA源（Source）路由到任意一个32个DMA通道（DMAChannel）。这一过程在下图中有所说明。 →

![](images/91e640e6520af702b064b7670ef1b9d21ec222d1d4fcf590a577a57a9039bfa9.jpg)  
图10-5 DMAMUX框图

# 10.10.1功能特点

DMAMUX模块支持以下功能

. 多达142个外设插槽可以路由到32个通道。  
O 32个独立可选的DMA通道。每个通道输出可以单独配置为始终开启(Alwayson），并且不依赖于任何外设插槽。32个独立通道支持触发（Trigger）功能。每个通道可以分配给可能的外设DMA插槽之一或始终开启（Always on）。

# 10.11器件引导模式

本节介绍了引导模式以及该器件支持的所有可用引导模式。引导ROM使用引导模式选择、通用输入/输出（GPIO）引脚来确定引导模式配置。

表 10-1展示了可供引导模式选择的引导引脚的选项

表 10-2展示了可供引导模式通信管脚的选项。用户可以选择对器件进行编程，以便自定义引导模式选择引脚GPIO。所有支持的外设引导模式都使用外设模块（UART，CAN等）。 十

# 10.11.1引导模式的通信方式的配置

根据复位解除前GPIO72/84的上下拉状态来选择用哪一种通信方式和引导程序进行通信。

表10-1本器件支持的引导模式通信方式  

<table><tr><td>引导程序通信方式</td><td>GPI072</td><td>GPI084</td><td>备注</td></tr><tr><td>NVR_BOOT</td><td>1</td><td>1</td><td>不和上位机通信，不更新Firm</td></tr><tr><td>UART</td><td>0</td><td>1</td><td>用本器件的UART模块和上位机通信</td></tr><tr><td>CAN</td><td>1</td><td>0 gentia</td><td>用本器件的CANFD 模块和上位机通信</td></tr><tr><td>保留</td><td>0</td><td></td><td>禁止设定这种情况</td></tr></table>

本器件在POR复位解除以后，会自动读取GPIO72/84的上下拉状态，来决定用哪一种通信方式和上位机进行通信。  
如果GPIO72/84配置成2'b11，则表示不需要本器件提供的引导模式来和上位机通信，会直接跳出引导程序从而执行用户程序。  
如果 GPIO72/84配置成2'b01，则会启动UART通信模块和上位机进行通信，从而进入引导程序。  
如果 GPIO72/84配置成2'b10，则会启动CANFD通信模块和上位机进行通信，从而进入引导程序。

# 10.11.2引导模式的通信端口的配置

根据用户选项字节(User Option Byte）的地址Ox1FFF840 地址里对应的BOOT_PIN[1:0]来选择用哪一组通信管脚和引导程序进行通信。

表10-2本器件支持的引导模式通信管脚  

<table><tr><td>BOOT_PIN</td><td>UART通信协议</td><td>CAN通信协议</td></tr><tr><td>2&#x27;b00</td><td>PF23 (UART1_TX) PF24 (UART1_RX)</td><td>PF23 (CANFD_TX) PF24 (CANFD_RX)</td></tr><tr><td>2&#x27;b01</td><td>PC20 (UART1_TX) PC21 (UART1_RX)</td><td>PA19 (CANFD_TX) PA18 (CANFD_RX) Rest</td></tr><tr><td>2&#x27;b10</td><td>PA29 (UART1_TX) PA28 (UART1_RX)</td><td>PA4 (CANFD_TX) PA5 (CANFD_RX)</td></tr><tr><td>2&#x27;b11(default)</td><td>PA12 (UART1_TX) PA13 (UART1_RX)</td><td>PA4 (CANFD_TX) PA10 (CANFD_RX)</td></tr></table>

本器件在POR复位解除以后，会自动加载用户选项字节（User Option Byte）的地址0x1FFF840地址里对应的BOOT_PIN[1:0]配置，来决定决定用哪一组GPIO口和上位机进行通信。 5

通信的GPIO口如表10-2所示。 (表10-2是全封装的GPIO配置，有些封装是不支持所有的GPIO，需要注意)请注意，引导程序中会占用通信协议所使用的模块。  
详细的BOOT引导程序请参考用户手册的BOOT/FLASH章节。

# 10.12可配置逻辑块 (CLB)

可配置逻辑块 （CLB）是一组模块的集合，这些模块使用软件进行互连，以实现自定义数字逻辑功能或增强现有的片上外设。CLB能够通过一组交叉开关互连来增强现有的外设，为现有的控制外设（例如增强型脉宽调制器（ePWM）、增强型采集模块（eCAP）和增强型正交编码器脉冲模块（eQEP））提供高度连接性。交叉开关还允许将CLB连接到外部GPIO引脚。通过这种方式，CLB可以配置为与器件外设交互以执行小型逻辑功能（例如比较器），或实现自定义串行数据交换协议。通过CLB，原本需要使用外部逻辑器件实现的功能现在可在芯片内实现。 . OCLB 外设是通过CLB工具进行配置的。更多有关CLB工具、可用示例、应用报告和用户指南的信息，请参阅软件包。.CLB 模块及其互连如图所示。 八

![](images/9118bd2611782c827afbe297fb8818f9d51b068432512a4bf61315cd454de012.jpg)  
图10-6CLB概述

# 10.13看门狗 (Watchdog)

本器件含有4个看门狗电路，一个是系统窗口看门狗（WWDG），一个是独立看门狗1（IWDG1）和一个独立看门狗2（IWDG2），还有一个NMIWDG（是集成在NMI模块中的）。

# 10.13.1系统窗口看门狗 (WWDG)

系统窗口看门狗（WWDG）用于检测软件故障的发生，通常由外部干扰或不可预见的逻辑条件产生，导致应用程序不能正常执行。看门狗电路在程序设定的时间周期超时时产生复位信号，除非程序在T6（WWDG_CR.T[6]）位被清除之前刷新递减计数器的值。计数器必须在一个设定的窗口中刷新，如果7位的递减计数器值（由WWDG_CR寄存器读出）在计数器达到窗口值之前刷新，则复位信号也会生成。

WWDG计数时钟由APB2时钟分频得到，分频系数可配置。WWDG最适合于要求看门狗在精确定时窗口内反应的应用。

# 10.13.1.1 WWDG 的主要功能：

可配置的自由运行递减计数器；

复位要因：

WWDG启用时，计数器的值小于0x40会产生复位；提前唤醒中断（EWI）：当提前唤醒中断使能时，且WWDG启用时，计数器的值等于 $0 { \times } 4 0$ 时产生一个提前唤醒中断。窗口看门狗定时器框图如下： fr

![](images/f201ea23cc46a1916edf574a858ffa1ecc0082b292620c5fe4246e436fa8a034.jpg)  
图10-7WWDG结构框图

# 10.13.2独立看门狗 (IWDG1)

独立看门狗定时器(IWDG1）是检测程序失控的使用独立的时钟（MIRC1）的看门狗定时器。

# 10.13.2.1IWDG1的主要功能:

<table><tr><td>项目</td><td>内容</td></tr><tr><td>计数时钟</td><td>MIRC1</td></tr><tr><td>时钟分频比</td><td>1/2/4/8/16/32/64/128/256/512/1024/2048/4096/8192分频</td></tr><tr><td>计数模式</td><td>14位计数器递减计数</td></tr><tr><td>计数开始条件</td><td></td></tr><tr><td>计数停止条件</td><td>复位 (递减计数器和寄存器返回初始值) 当发生下溢或刷新错误时 重新开始计数 (软件启动模式：刷新)</td></tr><tr><td>窗口功能</td><td>能设定窗口起始/结束位置 (刷新允许/禁止期间)</td></tr><tr><td>复位输出源</td><td>在递减计数器发生下溢时 (选择复位模式时) 在刷新允许期间外进行刷新 (刷新错误）时 (选择复位模式时)</td></tr><tr><td>中断请求输出源</td><td>在递减计数器发生下溢时 (选择中断模式时) 在刷新允许期间外进行刷新 (刷新错误）时 (选择中断模式时)</td></tr><tr><td>读计数值</td><td>能通过读IWDG1_SR寄存器，读递减计数器的计数值</td></tr><tr><td>软件启动模式（由 IWDG1寄存器控制)</td><td>选择刷新后的时钟分频比 (IWDG1_CR.CKS[3:0]位) 选择看门狗定时器的超时期间 (IWDG1_CR.TOPS[1:0]位) 选择看门狗定时器的窗口起始位置 (IWDG1_CR.RPSS[1:0]位) 选择看门狗定时器的窗口结束位置 (IWDG1_CR.RPES[1:0]位) 选择复位输出或者中断请求输出 (IWDG1_CR.RSTIRQS位) 选择在向低功耗模式转移时停止递减计数 (IWDG1_CR.SLCSTP 位)</td></tr></table>

IWDG1的结构框图如下图所示。

![](images/bbd363fe5386a06c87117f4c8ad0f22dfcd2ba3ae0134e9a207290471cf4cef5.jpg)  
图10-8IWDG1的结构框图

# 10.13.3独立看门狗 (IWDG2)

IWDG2的作用是为了防止软件系统在异常情况下，程序执行错误，导致系统异常工作或崩溃；而IWDG2复位可以帮助系统自动恢复。工作原理是软件系统出错时，在固定的时间（这个时间可以配置）产生一个复位或者中断，让程序重新执行或者按照中断服务程序执行，而不至于系统崩溃。从而增加了软件系统的安全性能。

IWDG2最适合于要求看门狗在主应用程序之外作为一个完全独立的进程运行，但定时精度限制较低的应用程序。

# 10.13.3.1 IWDG2主要功能

IWDG2模块是一个12位的向下计数的计数器，下溢时可产生中断或复位;  
IWDG2 使用 LIRC作为计数时钟，当IWDG2启动时，IWDG2会硬件开启对应的时钟;  
通过软件启动（写寄存器指定命令）开始计数的模式;  
IWDG2计数时钟可分频，分频系数为 $4 { \sim } 2 0 4 8$ 分频，默认128分频;  
刷新计数器和在软件启动模式下启动IWDG2计数器需要对IWDG2_KR寄存器写入指定命令；  
访问IWDG2_CR和 IWDG2_RLR寄存器有限制，增加安全性能，保护寄存器不被意外操作；  
RIWDG2;

IWDG2的结构框图如下图所示。

![](images/2d79da43786549bad7f2423d5415dfaac3c34895b36466f80e6c8c01642a1e92.jpg)  
图10-9IWDG2的结构框图

# 10.13.4 NMIWDG

NMIWDG计数器，16位的计数器，当任何一个FAIL标志位被置起的时候开始计数。当计数值达到周期值（NMIWDGPRD）的时候产生复位，复位系统。

当所有 FAIL标志以及NMIINT标志被清除的时候，计数器会清O，并且保持O，直到有FAIL标志被置起。

# 10.14 双路时钟比较器 (DCC)

双时钟比较器模块是专门用来校准或者监测时钟的电路。该模块分为两种模式，校准模式和监测模式。

校准模式：选择精准的时钟源来校准不精准的时钟，反复校准，直到被校准时钟源的频率达到精度要求。客户可以通过调整MIRC1/MIRC2/LIRC的 trim寄存器来获得比较精准的片上发振时钟。 C

监测模式：选择稳定的时钟源来监测系统工作时钟，在设定的监测周期下，监测系统工作时钟是否有失效的情况发生并产生中断或者系统复位。该监测模式主要用于选择一个稳定的时钟源作为参考时钟，在设定的时间周期下监测系统工作时钟的异常状态。该监测功能能够检测时钟的频率是否异常，一旦检知该异常，就产生系统复位或者产生中断。 t

# 10.14.1主要特性

校准模式

■ 26 种待校准时钟选择■ 26 种参考时钟选择■ 支持中断方式

# 监测模式

■ 26 种待监测时钟源26种参考时钟源□ 支持系统复位或者中断方式

# 10.14.1.1DCC 时钟源

<table><tr><td>DCC_CR.REFCLK_SEL[4:0] /DCC_CR.CALCLK_SEL[4:0]</td><td>CLOCK NAME</td></tr><tr><td>0x0</td><td>MIRC1</td></tr><tr><td>0x1</td><td>MIRC2</td></tr><tr><td>0x2</td><td>LIRC</td></tr><tr><td>0x3</td><td>HXT</td></tr><tr><td>0x4</td><td>PLL</td></tr><tr><td>0x5</td><td>INPUT15</td></tr><tr><td>0x6</td><td>INPUT16</td></tr><tr><td>0x7</td><td>AUXCLKIN</td></tr><tr><td>0x8</td><td>CPU1_SYSCLK</td></tr><tr><td>0x9</td><td>CPU2_SYSCLK</td></tr><tr><td>OxA</td><td>DMA1CLK</td></tr><tr><td>OxB</td><td>DMA2CLK</td></tr><tr><td>0xC</td><td>EPWMCLK</td></tr><tr><td>0xD</td><td>SPland UART Clock</td></tr><tr><td>OxE</td><td>ADC Clock</td></tr><tr><td>OxF</td><td>IWDG1CLK(CPU1)</td></tr><tr><td>Ox10</td><td>IWDG1CLK(CPU2)</td></tr><tr><td>0x11</td><td>IWDG2CLK</td></tr><tr><td>0x12</td><td>WWDGCLK(CPU1)</td></tr><tr><td>0x13</td><td>WWDGCLK(CPU2)</td></tr><tr><td>0x14</td><td>CAN1CLK</td></tr><tr><td>0x15</td><td>CANFD1CLK</td></tr><tr><td>0x16</td><td></td></tr><tr><td>0x17</td><td>CANFD2CLK</td></tr><tr><td></td><td>FLASH Clock</td></tr><tr><td>0x18 Nden</td><td>INPUT11</td></tr><tr><td>0x19</td><td>INPUT12</td></tr><tr><td>others</td><td>Reserved</td></tr></table>

# 10.15故障管理模块 (FMU)

FMU模块将来自整个芯片的异常事件或错误聚集到一个位置并进行监控，通过外部错误引脚(ERRORSTS）向外部设备上报芯片内部关键异常事件，也可以通过中断向处理器报告被监控信号的异常。外部错误引脚 (ERRORSTS）通常用作第二指示路径，以通过外部设备关闭（或复位）芯片。通过外部控制器将系统保持在安全状态。

通过外部控制器将系统保持在安全状态。

FMU可以监测以下类型的信号：

错误中断信号  
报警中断信号  
内存或逻辑电路的供电错误信号内存或逻辑电路的时钟错误信号芯片内其他安全机制报告的事件

# 10.15.1特性

最多可同时监控60路事件输入可支持电平事件和脉冲事件可通过芯片管脚输出芯片内故障状态输出芯片内故障状态持续时间可配置FMU 支持故障注入FMU内部关键寄存器冗余设计

# 10.16真随机数生成器 (TRNG)

真随机数生成器(True Random Number Generator）是一个硬件加速器模块，它根据随机数消耗模块或其他后处理函数的需要生成一个 512位的随机数。

TRNG 通过从一个随机噪声源收集比特来生成随机比特，这个随机噪声源是一个环形振荡器，它对使用TRNG的设备内的随机噪声(温度变化、电压变化、串扰和其他随机噪声）很敏感。这种噪声会在振荡器的周期内引起各种微小的变化。因此，如果在固定时间段对环形振荡器时钟周期的计数进行采样，每次采样的计数都会有所不同，利用大量样本中这一计数的变化可以生成随机比特。除了生成随机数之外，TRNG还会对其输出执行Poker、Monobit、long run、length1、length2、length3、length4、length5、.length $^ { 1 6 + }$ 等统计测试。

# 10.17高级加密标准模块 (HASH-AES)

HASH-AES引擎支持128位、192位或256位密钥进行加密和解密操作，符合FIPS（联邦信息处理标准，Federalnformation ProcessingStandards）197标准，可保护图像内容，加快数据加密或解密、数据完整性检查和来源证明的处理速度。

# 10.17.1AES功能

数据的加密和解密

AES 引擎峰值性能为0.5字节/时钟周期

AES 引擎支持128位、192位或256位密钥：

电子代码本（ECB）模式密码块链（CBC）模式计数器（CTR）模式

AES 引擎符合FIPS第197号出版物《高级加密标准》 (AES)AES 提供可编程功能，可选择小端或大端运行模式AES 引擎可使用处理器、DMA或模块自带AHB Master进行数据移动

模块自带AHBMaster只能用于加载数据到本模块 ti可使用DMA读出结果，基于DMA的结果读取是一种"触发"，因此应用程序必须正确设置大小

# 10.17.2 HASH功能

支持基于 SHA-1和 SHA-2 (256）的 HASH 运算。

SHA引擎每次处理512位（16个字）的数据块，SHA-1HASH处理每个数据块需要80个时钟周期，SHA-256 HASH处理每个数据块需要64个时钟周期。可根据需要处理任意多个数据块。最后一个数据块必须按照 SHA 模型进行格式化：

1．最后一个数据块必须少于或等于447位，如果超过，则必须创建一个额外的数据块2．在最后一位数据之后，添加一个"1"，然后再添加尽可能多的0，使其长度达到448位（因此0可能更多）。最后64比特包含整个数据的长度，以比特为单位，格式为字。

# 11封装信息

# 11.1 HLQFP176 封装信息

![](images/8690b0d19d8392869b526cc157ed56094e86cfec20b24c998bb2291be629c2c4.jpg)  
图11-1 HLQFP176 引脚

表 11-1HLQFP100 引脚参数  

<table><tr><td>符号</td><td>最小值</td><td>标准值</td><td>最大值</td></tr><tr><td>A</td><td></td><td></td><td>1.60</td></tr><tr><td>A1</td><td>0.05</td><td></td><td>0.15</td></tr><tr><td>A2</td><td>1.35</td><td>1.40</td><td>1.45</td></tr><tr><td>A3</td><td>0.59</td><td>0.64</td><td>0.69</td></tr><tr><td>b</td><td>0.18</td><td></td><td>0.26</td></tr><tr><td>b1</td><td>0.17</td><td>0.20</td><td>0.23</td></tr><tr><td>c</td><td>0.13</td><td></td><td>0.17</td></tr><tr><td>c1</td><td>0.12</td><td>0.13</td><td>0.14</td></tr><tr><td>D</td><td>25.80</td><td>26.00</td><td>26.20</td></tr><tr><td>D1</td><td>23.90</td><td>24.00</td><td>24.10</td></tr><tr><td>D2</td><td></td><td>7.06REF</td><td>Y</td></tr><tr><td>E</td><td>25.80</td><td>26.00</td><td>26.20</td></tr><tr><td>E1</td><td>23.90</td><td>24.00</td><td>24.10</td></tr><tr><td>E2</td><td></td><td>7.80REF</td><td></td></tr><tr><td>eB</td><td>25.05</td><td></td><td>25.25</td></tr><tr><td>e</td><td colspan="3">0.50BSC</td></tr><tr><td>L</td><td>0.45</td><td>0.60</td><td>0.75</td></tr><tr><td>L1</td><td>1.00REF</td><td></td><td></td></tr></table>

# 11.2 HLQFP100 封装信息

![](images/b5338b14c49648d30a23821d0152305e80139c151d48e5c888045d8ced805ef1.jpg)  
图11-2 HLQFP100 引脚

表 11-2 HLQFP100 引脚参数  

<table><tr><td>符号</td><td>最小值</td><td>标准值</td><td>最大值</td></tr><tr><td>A</td><td></td><td></td><td>1.60</td></tr><tr><td>A1</td><td>0.05</td><td></td><td>0.15</td></tr><tr><td>A2</td><td>1.35</td><td>1.40</td><td>1.45</td></tr><tr><td>A3</td><td>0.59</td><td>0.64</td><td>0.69</td></tr><tr><td>b</td><td>0.18</td><td></td><td>0.26</td></tr><tr><td>b1</td><td></td><td>0.20</td><td>0.23</td></tr><tr><td>c</td><td>0.17</td><td>0.13</td><td>0.17</td></tr><tr><td>c1</td><td>0.12</td><td>0.13</td><td>0.14</td></tr><tr><td>D</td><td>15.80</td><td>16.00</td><td>16.20 Re</td></tr><tr><td>D1</td><td>13.90</td><td>14.00</td><td>14.10</td></tr><tr><td>D2</td><td></td><td>5.00REF</td><td>Y</td></tr><tr><td>E</td><td>15.80</td><td>16.00</td><td>16.20</td></tr><tr><td>E1</td><td>13.90</td><td>14.00</td><td>14.10</td></tr><tr><td>E2</td><td></td><td>5.00REF 1</td><td></td></tr><tr><td>e</td><td colspan="3">0.50BSC ental</td></tr><tr><td>L</td><td>0.45</td><td></td><td>0.75</td></tr><tr><td>L1</td><td>1.00REF</td><td></td><td></td></tr><tr><td></td><td>0</td><td></td><td>7</td></tr></table>

# 11.3 订购信息一览表

<table><tr><td> Orderable Device</td><td> Status</td><td>Package Type</td><td> Pins</td><td>Package Qty</td><td>ECO Plan</td><td>Lead finish/ Ball material</td><td> MSL Peak Temp</td><td>Operation Temp (°C)</td></tr><tr><td>NS800RT7P65D-DHQFOY2</td><td>Develop</td><td>HLQFP</td><td>176</td><td>400</td><td>RoHS&amp; Green</td><td>NIPAAU</td><td>Level-3-26-C-168 HR</td><td>-40~105</td></tr><tr><td>NS800RT7P65S-DHQFOY2</td><td>Develop</td><td>HLQFP</td><td>176</td><td>400</td><td>RoHS &amp; Green</td><td>NIPAAU</td><td>Level-3-26-C-168 HR</td><td>-40~105</td></tr><tr><td>NS800RT7P65D-DHQFBY2</td><td>Develop</td><td>HLQFP</td><td>100</td><td>900</td><td>RoHS &amp; Green</td><td>NIPAAU</td><td>Level-3-26-C-168 HR</td><td>-40~105</td></tr><tr><td>NS800RT7P65S-DHQFBY2</td><td>Develop</td><td>HLQFP</td><td>100</td><td>900</td><td>RoHS &amp; Green</td><td>NIPAAU</td><td>Level-3-26-C-168 HR</td><td>-40~105</td></tr><tr><td>NS800RT7P65D-Q1HQFOY</td><td>Develop</td><td>HLQFP</td><td>176</td><td>400</td><td>RoHS&amp; Green</td><td>NIPAAU</td><td>Level-3-26-C-168 HR</td><td>-40~105</td></tr><tr><td>NS800RT7P65S-Q1HQFOY</td><td>Develop</td><td>HLQFP</td><td>176</td><td>400</td><td>RoHS &amp; Green</td><td>NIPAAU</td><td>Level-3-26-C-168 HR</td><td>-40~105</td></tr><tr><td>NS800RT7P65D-Q1HQFBY</td><td>Develop</td><td>HLQFP</td><td>100</td><td>900</td><td>RoHS&amp; Green</td><td>NIPAAU</td><td>Level-3-26-C-168 HR</td><td>-40~125</td></tr><tr><td>NS800RT7P65S-Q1HQFBY</td><td>Develop</td><td>HLQFP</td><td>100</td><td>900</td><td>RoHS&amp; Green</td><td>NIPAAU</td><td>Level-3-26-C-168 HR</td><td>-40~125</td></tr></table>

# 12修订记录

<table><tr><td>版本</td><td>日期</td><td>描述</td></tr><tr><td>0.50</td><td>2025/Jun</td><td>初版</td></tr><tr><td>0.61</td><td>2025/Aug</td><td>修改了部修改了部分描述和格式错误分描述和格式错误</td></tr></table>

# Subject to change without notice

# 重要声明

本文件中提供的信息不作为任何明示或暗示的担保或授权，包括但不限于对信息准确性、完整性，产品适销性、某特定用途方面的适用性或不侵犯任何第三方知识产权的陈述或保证。

客户应对其使用纳芯微的产品和应用自行负责，并确保应用的安全性。客户认可并同意：尽管任何应用的相关信息或支持仍可能由纳芯微提供，但将在产品及其产品应用中遵守纳芯微产品相关的所有法律、法规和相关要求。

本文件中提供的资源仅供经过技术培训的开发人员使用。纳芯微保留对所提供的产品和服务进行更正、修改、增强、改进或其他更改的权利。纳芯微仅授权客户将此资源用于开发所设计的整合了纳芯微产品的相关应用，不视为纳芯微以明示或暗示的方式授予任何知识产权许可。严禁为任何其他用途使用此资源，或对此资源进行未经授权的复制或展示。如因使用此资源而产生任何索赔、损害、成本、损失和债务等，纳芯微对此不承担任何责任。

有关应用、产品、技术的进一步信息，请与纳芯微电子联系（www.novosns.com）。

苏州纳芯微电子股份有限公司版权所有