作者： Zhongxing Xu

# 摘要

eMATH 是 NS800RTxxxx 芯片的数学运算硬件加速器。在“汽车与能源”电控专用领域，大量的 DSP 计算是限制Cortex-M核进入的门槛。eMATH硬件加速器支持DSP应用中典型的数学计算，大大提高Cortex-M核的在处理DSP运算的性能。本文介绍了eMATH提供的功能、使用方法和注意事项，方便用户快速上手使用。

# 目录

1. EMATH 简介 ....  
1.1. EMATH 支持功能 . 3  
1.2. 开启 EMATH 模块 . 3  
2. 函数运算 ... 3  
2.1. 使用方法.. .. 4  
2.2. 注意事项.. 4  
3. 矩阵运算 ...... . 4  
3.1. 使用方法.. 4  
3.2. 注意事项..... ... 5  
4. 数学变换 ...... .. 5  
4.1. 离散傅里叶变换 . . 5  
4.1.1. 使用方法 ... .. 6  
4.2. 离散余弦变换 . ... 7  
4.2.1. 使用方法 .. . 7  
4.3. 注意事项 .... . 7  
5. 滤波器 ..... .... 8  
5.1. FIR 滤波器 ..... .... 8  
5.1.1. 使用方法 ... . 11  
5.2. IIR 滤波器...... ..... 12  
5.2.1. 使用方法 .. .. 14  
5.3. 卷积（CONVOLUTION） ........ ..... 16

5.4. 相关性（CORRELATION） ......... .... 16. 应用建议 ... 17

7. 修订历史. 18

# 1. eMATH 简介

NS800RTxxx 是一款基于 Cortex-M 内核的芯片。Cortex-M 处理器采用精简指令集（RISC）架构，具有卓越的代码密度和低功耗特性。此外，Cortex-M 处理器还具备快速中断响应、低延迟执行和丰富的外设接口，能够满足不同应用场景下的性能需求。其优秀的性能和低功耗特点使得 Cortex-M 系列在嵌入式系统领域得到广泛的应用。但是 Cortex-M内核构架在进行数字信号处理运算时表现较差，主要原因有：

1) 存储带宽窄；  
2) 有限的并行计算能力；  
3) 缺少足够多的内部寄存器；  
4) 缺少内部专用的计算引擎；

为了解决这个问题，NS800RTxxx 系列芯片配置专用 DSP 计算引擎 eMATH，既利用了 Cortex-M 系统平台成熟的生态系统，又节约了设计成本。eMATH 可以在硬件上支持 DSP 应用中典型的数学计算需求，节省线程的 CPU 运行时间，从而在不增加系统主频的条件下提高算力；另一方面，eMATH 可以显著降低整个系统的能耗。

eMATH 内部集成七种计算引擎：超越函数引擎、三角函数引擎、变换引擎、矩阵加速器引擎、FIR 滤波器引擎、CORDIC 引擎和双二阶 IIR 滤波器引擎只要向 eMATH 控制寄存器写入激活某个计算引擎和计算操作的编码，硬件就会自动开始计算。

# 1.1. eMATH 支持功能

eMATH 支持的函数功能包括：

⚫ 数学函数功能：1/x, ln(x), sqrt(x), 1/sqrt(x), e^(x), e^(-x), x/y, sin(x), cos(x), arctan(x), aractanh(x);  
⚫ 滤波器功能：二阶 IIR 滤波器，FIR 滤波器，增量 FIR 滤波器 ，相关滤波器，卷积滤波器；  
⚫ 矩阵计算功能：缩放，加法，减法，求逆，矩阵乘法，元素积，转置，点积；  
⚫ 变换函数功能：复数傅里叶变换，实数傅里叶变换，傅里叶逆变换，复数离散余弦变换，实数离散余弦变换，离散余弦逆变换；

# 1.2. 开启 eMATH 模块

在 NS800RT 系列芯片中，只需要使能 eMATH 对应时钟，即可正常使用 eMATH 模块。

# 2. 函数运算

eMTAH 支持常用的函数运算，包括： sin(x)、cos(x)、arctan(x)、sqrt(x)、1/sqrt(x)、 $\mathsf { e } ^ { \wedge } \mathsf { X } ,$ 、 $\mathsf { e } ^ { \boldsymbol { \wedge } } ( - \boldsymbol { \times } )$ 、ln(x)、x1/x2、1/x、arctanh(x)等。下表是程序在 NS800RT5039 的 FLASH 上运行，主频为 260MHz 时的性能（采用 IAR Embedded WorkbenchIDE for arm, V9.50.2，优化等级为最高）。

<table><tr><td>函数</td><td>函数接口</td><td>精度</td><td>CPU cycles (optimized for speed)</td><td>CPU cycles (optimized for size)</td><td></td></tr><tr><td>sin(x)</td><td>EMATH_sinF32</td><td>0.000001</td><td>39</td><td>39</td><td></td></tr></table>

<table><tr><td>cos(x)</td><td>EMATH_cosF32</td><td>0.000001</td><td>32</td><td>31</td></tr><tr><td>atan(z)</td><td> EMATH_atanF32</td><td>0.000060</td><td>50</td><td>43</td></tr><tr><td> atan2(y, x)</td><td>EMATH_atan2F32</td><td>0.000060</td><td>78</td><td>69</td></tr><tr><td>sqrt(x)</td><td> EMATH_sqrtF32</td><td>0.000065</td><td>41</td><td>47</td></tr><tr><td>1/sqrt(x)</td><td>EMATH_invSqrtF32</td><td>0.000001</td><td>40</td><td>50</td></tr><tr><td>e^(x)</td><td>EMATH_etoxF32</td><td>- (*注1）</td><td>41</td><td>50</td></tr><tr><td>e^(-x)</td><td>EMATH_etonxF32</td><td>- (*注1）</td><td>41</td><td>51</td></tr><tr><td>In(x)</td><td>EMATH_1nF32</td><td>0.000001</td><td>41</td><td>51</td></tr><tr><td>x1/x2</td><td>EMATH_divF32</td><td>0.000001</td><td>33</td><td>33</td></tr><tr><td>1/x</td><td>EMATH_invF32</td><td>0.000001</td><td>33</td><td>33</td></tr><tr><td> arctanh(x)</td><td>EMATH_atanhF32</td><td>0.000194 (*注2)</td><td>49</td><td>55</td></tr></table>

\*注 1：输入较大时，指数函数的输出精度降低，无法给出一个确定的精度。\*注 2：eMATH 提供的 arctanh 函数输出范围为[-1.118, 1.118]，此处精度范围只包含该区间的输出精度。

# 2.1. 使用方法

eMTAH 进行函数计算非常方便，直接调用 eMATH 提供的函数接口即可。

# 2.2. 注意事项

1) 除表格中提供的函数接口以外，eMATH 还支持定点数的开平方计算，供特殊场景使用。接口函数为：

# uint32_t EMATH_sqrtFixed (uint32_t x)

2) 相比 math.h 库和 CMSIS 库提供的数学函数接口，eMATH 在 sin(x)、cos(x)、atan $( z )$ 、atan2(y, x)、ln(x)、定点sqrt(x)等函数运行性能优势明显，用户可以根据实际评估效果进行选择使用。

# 3. 矩阵运算

矩阵是数学中的一个重要工具，广泛应用于数字信号处理、图像处理等应用场景。例如数字电源、电机控制中常用的 Clark、Park 变换，就可以采用矩阵运算的方式来实现。eMATH 支持的矩阵运算包括加法、减法、乘法、点乘、求逆、转置、缩放等，数据类型包括单精度浮点类型和整数类型。

<table><tr><td colspan="2">函数接口 备注</td><td colspan="2">数据类型</td></tr><tr><td>EMATH_matrixAddition</td><td>矩阵加法</td><td rowspan="9"></td></tr><tr><td>EMATH_matrixSubtraction</td><td>矩阵减法</td></tr><tr><td>EMATH_matrixMultiplication</td><td>矩阵乘法</td></tr><tr><td>EMATH_matrixProduct</td><td>矩阵点乘</td></tr><tr><td> EMATH_vectorDotProduct</td><td>向量点乘</td></tr><tr><td>EMATH_matrixInversion</td><td>矩阵求逆</td></tr><tr><td> EMATH_matrixTranspose</td><td>矩阵转置</td></tr><tr><td>EMATH_matrixScale</td><td>矩阵缩放</td></tr></table>

# 3.1. 使用方法

在调用以上矩阵运算函数接口之前，用户需要根据实际的数据类型和矩阵长度进行设置。例如，对 2 维浮点数组A、B 进行矩阵乘法运算的代码如下：

float32_t matrixA[] = {1.0, 2.0, 3.0, 4.0};   
float32_t matrixB[] = {4.0, 3.0, 2.0, 1.0};   
float32_t matrixC[4]; EMATH_setFormat(EMATH_CP_MTX, EMATH_Float, 0, 0);   
len = EMATH_MAKE_MATRIX_LEN(2, 2, 2); EMATH_matrixMultiplication(matrixA, matrixB, len, matrixC);   
EMATH_waitDone();

其中函数 EMATH_setFormat 的第一、第二个参数分别表示矩阵运算、浮点类型，第三、第四个参数在矩阵运算中并未使用，直接填 0 即可。

宏定义 EMATH_MAKE_MATRIX_LEN 将矩阵的行和列组合为 eMATH 对应寄存器数值，传入对应矩阵函数函数接口EMATH_matrixMultiplication()实现矩阵运算，最后调用 EMATH_waitDone()函数等待 eMATH 计算结束。结算结果在matrixC 数组中。

# 3.2. 注意事项

对于维数较小的矩阵，eMATH 提供的矩阵运算方式并无性能优势，建议用户根据实际矩阵大小进行性能评估并使用。

# 4. 数学变换

# 4.1. 离散傅里叶变换

在数字信号处理中常常需要用到离散傅立叶变换(DFT)，以获取信号的频域特征。尽管传统的DFT 算法能够获取信号频域特征，但是算法计算量大，耗时长，不利于计算机实时对信号进行处理。因此导致 DFT 被发现以来，在很长的一段时间内都不能被应用到实际工程项目中，直到一种快速的离散傅立叶计算方法——FFT 被发现，离散是傅立叶变换才在实际的工程中得到广泛应用。需要强调的是，FFT 并不是一种新的频域特征获取方式，而是DFT 的一种快速实现算法。

离散傅里叶变换将一组数据 $\{ { \sf x } _ { \sf n } \}$ 转换为另一组数据 $\{ { \sf X } _ { \sf k } \}$ ，其中 ${ \tt X } _ { \sf k }$ 为：

$$
X _ { k } = \sum _ { n = 0 } ^ { N - 1 } x _ { n } * e ^ { - j { \frac { 2 \pi k n } { N } } } = \sum _ { n = 0 } ^ { N - 1 } x _ { n } * [ \cos \left( { \frac { 2 \pi k n } { N } } \right) - j * \mathrm { s i n } { \frac { 2 \pi k n } { N } } ]
$$

离散傅里叶的逆变换为：

$$
x _ { n } = \frac { 1 } { N } \sum _ { n = 0 } ^ { N - 1 } X _ { k } * e ^ { - j \frac { 2 \pi k n } { N } }
$$

如果 $\{ { \sf x } _ { \sf n } \}$ 为实数数组（在实际应用中较为常见），那么离散傅里叶变换后的结果 $\{ { \sf X } _ { \sf k } \} .$ 共轭对称，也即是：

$$
X _ { N - k } = X _ { k } ^ { * }
$$

eMATH 采用基于 Radix-8 蝶形结构实现 FFT 算法，其所需要的乘法、加法运算次数比基于 Radix-2 或 Radix-4 结构的算法更少，同时降低内存空间的使用量。另一方面，eMATH 中的 FFT 变换引擎采用精度为 24bit 定点计算实现。

![](images/7b7e985a4055b76a50c33b70f470425ff924cbbf80e46ea2be217a1089309c3a.jpg)

eMATH 提供的 FFT 变换接口如下：

<table><tr><td colspan="3">函数接口 备注 数据类型</td></tr><tr><td>EMATH_transformCFFT</td><td>复数FFT变换</td><td rowspan="3">整型</td></tr><tr><td>EMATH_transformRFFT</td><td>实数FFT变换</td></tr><tr><td>EMATH_transformIFFT</td><td>FFT逆变换</td></tr></table>

# 4.1.1. 使用方法

在调用 FFT 变换接口函数之前，同样需要用户根据实际的数据类进行设置。例程为 32 个实数点的 FFT 变换。函数 EMATH_setFormat 的第一个参数为指定采用 FFT 引擎；第二个参数表示数据类型为 32bits（16bits 和 32bits 可选）；第三个参数为对输入数据进行缩放处理 $( N { = } 2 \land \varsigma { \mathsf { c a l e } } )$ ，为了保证输出结果与实际大小一致，需要填入输入的缩放因子（由于例子中采用的是 32 个点的数据输入，例程中填 5）；最后一个参数在 FFT 中不使用，填 0 即可。

int32_ t output[32 \* 2];   
int32 t input[32]; input[0] = 10;   
input[1] = 30;   
input[2] = 10;   
input[3] = 30;   
input[4] = -50;   
input[5] = 70; EMATH_setFormat(EMATH _CP FFT, EMATH_32Bit, 5, 0);   
EMATH _transformRFFT(input, RFFT_INPUT_LEN, output);   
EMATH _waitDone();

然后调用 FFT 函数实现相应变换，最后调用 EMATH_waitDone()函数等待 eMATH 计算结束，计算结果在 output 数组中。

# 4.2. 离散余弦变换

离散余弦变换（Discrete Cosine Transform，DCT）是一种在数字信号处理领域广泛应用的线性变换技术。它是傅里叶变换的一种形式，能够将信号从时域转换到频域，常用于信号和图像处理中，尤其是压缩技术。在 DCT 过程中，一个信号被表示为不同频率的余弦波的和，这些余弦波的频率是信号长度的整数倍。DCT 因其在变换时只涉及实数运算，使得它在处理上相较于离散傅里叶变换（DFT）具有更高的效率，特别是在图像压缩等应用中，DCT 能够实现更好的压缩效果和更低的数据冗余。

DCT 有多种形式，最常用的为 DCT-II。假设我们有一个长度为 N 的序列 x[n]，其中 n=0,1,2,…,N-1。DCT-II 的定义如下：

$$
X _ { k } = \sum _ { n = 0 } ^ { N - 1 } x _ { n } \cdot \cos { [ \frac { \pi } { N } \Big ( n + \frac { 1 } { 2 } \Big ) k ] }
$$

其中 $k { = } 0 , 1 , 2 , { \ldots } \mathsf { N } { - } 1$ ， $X _ { k }$ 是信号在频率 $\mathsf { k }$ 处的 DCT 系数。DCT 的逆变换 IDCT 用于将频域信号转换回时间或空间域，其定义为：

$$
X _ { k } = \frac { 1 } { 2 } x _ { 0 } + \sum _ { n = 0 } ^ { N - 1 } x _ { n } \cdot c o s \left[ \frac { \pi } { N } n \left( k + \frac { 1 } { 2 } \right) \right]
$$

其中 $k { = } 0 , 1 , 2 , \ldots  { }  { \mathbb { N } } { - } 1 \mathrm { . }$

eMATH 提供的 DCT 变换函数接口如：

<table><tr><td colspan="3">函数接口 备注 数据类型</td></tr><tr><td>EMATH_transformCDCT</td><td>复数DCT变换</td><td rowspan="3">整型</td></tr><tr><td>EMATH_transformRDCT</td><td>实数DCT变换</td></tr><tr><td>EMATH_transformIDCT</td><td>DCT逆变换</td></tr></table>

# 4.2.1. 使用方法

与 FFT 变换一样， 调用接口函数之前，同样需要先调用 EMATH_setFormat 设置数据类型和输入预缩放系数。

int32_t input[32\*2]={4,0,3,0,5,0,10,0,0,0,0,0,0};   
int32_t output[32\*2]; EMATH_setFormat(EMATH_CP_FFT, EMATH_32Bit, 5, 0);   
EMATH_transformCDCT(input, 32, output);   
EMATH_waitDone();

然后调用 DCT 函数实现相应变换，最后调用 EMATH_waitDone()函数等待 eMATH 计算结束，计算结果在 output 数组中。

# 4.3. 注意事项

1) FFT 引擎会对输入数据进行 1/N 的预处理（N 为数据点数），因此要确保输出结果不被缩放，需要对输入数据进行适应缩放；2) FFT 引擎只采用输入数据的低 27bits 作为实际输入，请注意缩放之后的输入不要超过 27bits 数据范围；

3) 实数 FFT 变换的输入数组为 $\mathsf { x } [ \mathsf { N } ] = \left\{ \mathsf { x } _ { 0 } , \mathsf { x } _ { 1 } , \mathsf { \ldots } , \mathsf { x } _ { \mathsf { N } - 1 } \right\}$ ；复数 FFT 变换的输入数组为 x[N] $=$ {x0real, x0img, x1real , x1img … , x(N-1)real , $\bigtimes _ { ( N - 1 ) \mathrm { i m g } } \big \}$ ；

4) FFT 引擎只支持固定点数的 FFT 变换，数据点数有 $N { = } 1 6$ ，32，64，128，256，512。若要实现超过 512 点的 FFT变换，可以通过多次调用 eMATH 函数接口，然后继续采用 Radix-8 蝶形结构算法组合生成；

5) 无论是实数变换还是复数变换，输出结果总是以复数序列方式保存；

# 5. 滤波器

数字滤波器用于从含有噪声的数据中提取信号特征或信号本身。常见的数字滤波器类型有 FIR（有限脉冲响应）数字滤波器和 IIR（无限脉冲响应）数字滤波器。

FIR 数字滤波器是一种线性相位的滤波器，它的输出仅依赖于当前和前面的输入样本。FIR 滤波器的特点是有限的脉冲响应，即在有限的时间内产生有限的输出响应。FIR 滤波器的脉冲响应是对输入信号进行加权平均，因此可以实现较好的滤波效果。

IIR数字滤波器是一种非线性相位的滤波器，它的输出除了依赖于当前和前面的输入样本，还依赖于当前和前面的输出样本。IIR 滤波器的特点是无限的脉冲响应，即在无限的时间内产生无限的输出响应。IIR 滤波器具有更高的自由度，但由于其反馈结构，可能产生稳定性和相位失真等问题。

FIR 和 IIR 滤波器各有优劣，选择哪种类型的滤波器应根据具体的应用需求和性能要求来进行判断。

# 5.1. FIR 滤波器

一个N阶的FIR滤波器输出公式如下所示：

$$
y ( n ) = \sum _ { i = 0 } ^ { N - 1 } b _ { i } x ( n - i )
$$

式中 $b _ { i }$ 为滤波器的系数， $x ( n - i )$ 为 $x ( n )$ 延时i个周期， $\scriptstyle \mathsf { n } = 0 , 1 , \ldots . \mathsf { N } - 1 ,$ 。从上式可以看出，FIR滤波过程主要是一组特定的系数与信号完成卷积的过程。目前最常用的FIR滤波器设计方法是采用Matlab提供的FilterDesigner（FDAtool工具箱）进行滤波器设计并生成滤波器系数。获得滤波器系数后，根据以上公式即可在MCU上实现相应的FIR滤波器算法。

这里介绍下如何通过filterDesigner工具生成C语言头文件的滤波器系数。首先在Matlab的命令窗口中输入filterDesigner命令打开这个工具箱。filterDesigner界面如下：

![](images/bd7d3c57f4dba40085ced6cc7800b8212e2d78ae5e658d27b36461e2bb1710a5.jpg)

这里设计一个采样率为1000，截止频率为 $2 0 0 \mathsf { H z }$ 的4阶低通滤波器，点击Design Filter按钮后就生成了所需的滤波器系数。点击filterDesigner界面菜单Targets- $_ { \cdot > }$ Generate C header，显示如下界面：

![](images/f6df098aa64f12d6a93c463b096a52fa3754649d7b39c3a1e4679246d1ff0b50.jpg)

# 然后点击Generate，保存为C语言头文件代码：

$\star$ Filter Coefficients (C Source) generated by the Filter Design and Analysis Tool $\star$ Generated by MATLAB(R) 9.4 and Signal Processing Toolbox 8.0.   
$\star$ Generated on: 22-Jan-2025 13:21:03   
\*/   
/\*   
$\star$ Discrete-Time FIR Filter (real)   
$\star$   
$\star$ Filter Structure : Direct-Form FIR   
\* Filter Length : 5

\* Stable : Yes \* Linear Phase : Yes (Type 1) \*/

/\* General type conversion for MATLAB generated C-code \*/   
#include "tmwtypes.h"   
/\*   
\* Expected path to tmwtypes.h $\star$ C:\Program Files\MATLAB\R2018a\extern\include\tmwtypes.h \*/   
/\* \* Warning - Filter coefficients were truncated to fit specified data type. $\star$ The resulting response may not match generated theoretical response. $\star$ Use the Filter Design & Analysis Tool to design accurate $\star$ single-precision filter coefficients. $^ { \star } /$   
const int BL $= ~ 5$ ;   
const real32_T B[5] = { 0.1722326279, 0.2726959288, 0.2812329829, 0.2726959288, 0.172232   
};

数组B也就是我们需要的FIR滤波器系数。在Matlab中使用这个滤波器对信号进行处理，原始信号由10Hz正弦波和500Hz的正弦波组成。经过这个滤波器的效果如下：

![](images/b9a14b596cf58f3b3378af645a83c34c1d451d37f7ecbd95d02fb2ac6caa1e7d.jpg)

将数组B作为eMATH的FIR滤波器的系数，对上述原始信号进行的FIR滤波的结果如下：

![](images/4b99b410c101e542fc8475e0cc68daaf044a3cd02f16695d76b42365d24cef20.jpg)  
图 4 EPWM1 和 EPWM2 配置

图中红色部分为原始信号，蓝色部分是经过滤波后的数据。可以看到滤波效果与 Matlab 的基本一致（与 CMSIS库提供的滤波函数完全一致）。

# 5.1.1. 使用方法

SDK 中提供以下函数接口给 FIR 使用。

<table><tr><td colspan="3">函数接口 备注</td></tr><tr><td>EMATH_configFir</td><td>单次 FIR计算</td><td rowspan="2">整型、单精度浮点</td></tr><tr><td>EMATH_incrementFir</td><td>追加FIR计算</td></tr><tr><td> EMATH_initFirQ15</td><td>参照arm_fir_init_q15</td><td rowspan="4">整型</td></tr><tr><td>EMATH_firQ15</td><td>参照arm_fir_q15</td></tr><tr><td> EMATH_initFirQ31</td><td>参照arm_fir_init_q31</td></tr><tr><td>EMATH_firQ31</td><td>参照arm_fir_q31</td></tr><tr><td>EMATH_initFirF32</td><td>参照arm_fir_init_f32</td><td rowspan="2">单精度浮点</td></tr><tr><td>EMATH_firF32</td><td>参照arm_fir_f32</td></tr></table>

EMATH_configFir 和 EMATH_incrementFir 是 FIR 使用的基本函数，后续的 firQ15、firQ31、firF32 都是基于这两个函数接口来实现，参考的是 CMSIS 库提供的函数接口。若只需进行一次 FIR 滤波，可以直接使用基本函数即可，若要持续对输入信号及逆行滤波，建议使用后续几个接口函数。

这里介绍一下两个基本函数的使用方法。

float32_t dataForFIR[512];   
float32_t taps[5];   
float32_t FIRResult[512] = {0};   
EMATH_setFormat(EMATH_CP_FIR, EMATH_Float, 0, 0);   
EMATH_configFir(dataForFIR, 512, taps, 5, FIRResult, EMATH_FIR_FIR);   
EMATH_waitDone();

首先调用 EMATH_setFormat 函数进行配置。第一个参数使用 FIR 引擎，第二个参数为数据类型为浮点，第三个参数没有用到填 0 即可，第四个参数根据数据类型设置结果缩放系数（浮点型时设置为 0，Q31 和 Q15 由于输入时需转换到Q31或Q15格式，以结果需要进行缩小时，Q31格式时设置为-31，Q15格式时设置为-15）。对于Q31格式数据，需要考虑数据运算过程中是否发生溢出，导致运算结果错误的情况。

然后调用 EMATH_configFir 计 算 FIR 滤 波 ， 注 意 最 后 一 个 参 数 指 定 选 用 FIR 解 码 操 作 码 。 最 后 调用EMATH_waitDone()函数等待 eMATH 计算结束，计算结果在 FIRResult 数组中。

# 5.2. IIR 滤波器

相比 FIR 滤波器，IIR 滤波器具有相位特性差的缺点，但它的结构简单、运算量小，具有经济、高效的特点。此外IIR 滤波器可以用较少的阶数获得更高的选择性，因此得到广泛的应用。IIR 滤波器具有多种形式，主要有直接 I 型、直接 2 型、变换型、级联型和并联型。

eMATH 中实现了一个直接 II 型结构的双二阶 IIR 滤波器（biquad IIR），具体的差分方程如下：

$$
y ( n ) = \ b _ { 0 } x ( n ) + b _ { 1 } x ( n - 1 ) + b _ { 2 } x ( n - 2 ) - a _ { 1 } y ( n - 1 ) - a _ { 2 } y ( n - 2 )
$$

其中：

• x(n) 是输入信号。  
• y(n)是输出信号。  
• b0, b1, b2 是前向系数（分子系数）。  
• a1, a2 是反馈系数（分母系数）。

直接 II 型结构通过引入中间状态变量 $v ( n )$ ，将差分方程重写为：

$$
v ( n ) = x ( n ) - a _ { 1 } v ( n - 1 ) - a _ { 2 } v ( n - 2 )
$$

$$
y ( n ) = \ b _ { 0 } v ( n ) + b _ { 1 } v ( n - 1 ) + b _ { 2 } v ( n - 2 )
$$

相应的信号流图如下：

![](images/557e8cae222065356aa3528c2c3e26a4beeaf245a4e97926055521cfbd44bf34.jpg)

采用 Matlab 的 Filter Designer 设计一个直接 II 型结构的二阶 IIR 滤波器， $\mathsf { F s } { = } 1 0 0 0 0$ ， $\mathsf { F c } = 1 0 0$ 。该滤波器的幅频响应如下图所示：

![](images/47acea83ca498e9fa10fdb8476268c9892cd42f1d0f49134dca0be3da67343e1.jpg)

# 导出这个滤波器的系数为：

![](images/eeceb6abb011470daec220ed79ce55750de5b6e30f3f14de98faa30a7a37a5c5.jpg)

将以上系数输入到 eMATH 的 Biquad IIR 引擎，对信号 $\mathsf { y } { = } \mathsf { s i n } ( 2 \pi * 5 0 * t ) + \mathsf { s i n } ( 2 \pi * 6 0 0 * t )$ 进行滤波处理，输出结果如下图(其中红色为原始信号，绿色为滤波后信号，输出结果需要乘以 Matlab 给出的 Scale Values)。

![](images/6d89dfeb5dd299d60928a718a835f1a5fefe854e22bedf26587520f6a22dbf17.jpg)

对于高阶 IIR 滤波器，一般采用二阶滤波器级联的方式来实现。通过将多个二阶IIR 滤波器（Biquad）级联起来，可以实现更复杂的滤波特性，同时保持数值稳定性。

![](images/3c3dcdab93b37b5a8ff7875a5f87fb4c0fce6e062e5a69ca2df643ffa30cff36.jpg)

# 5.2.1. 使用方法

SDK 中提供以下函数接口给 IIR 使用。

<table><tr><td colspan="3">函数接口 备注 数据类型</td></tr><tr><td> EMATH_restoreBiquadState</td><td>初始化滤波器系数</td><td rowspan="3">单精度浮点</td></tr><tr><td> EMATH_backUpBiquadState</td><td>备份Biquad中间变量</td></tr><tr><td>EMATH_df2BiquadIirF32</td><td>IIR计算</td></tr></table>

以下为采用 eMATH 的 BIQUAD 引擎计算 1024 点 IIR 滤波的例程。

![](images/dd1c1cf038b1d5a9f1137fc6ee56c4c18eded452e492146acbf8411b87a3927a.jpg)

b 0 1.0f, b_1 = 2.0f, b_2 = 1.0f,

EMATH_restoreBiquadState(0, &state);   
EMATH_df2BiquadIirF32(0, input, result, 1024);

首先调用 EMATH_restoreBiquadState 初始化滤波器系数和运算的中间变量 $v ( n - 1 )$ 和 $v ( n - 2 )$ ，然后直接调用函数 EMATH_df2BiquadIirF32 进行 IIR 计算。其中系数 0 为指向 BIQUAD 引擎，可选 0 和 1。

对于高阶 IIR 滤波器，需要多次调用 EMATH_df2BiquadIirF32 函数进行级联。以下为采用 eMATH 的 BIQUAD 引擎计算四阶 IIR 滤波的例程。

EMATH_BiquadState state = .compreg = 0, .param = .v_n_1 = 0.0f, .v_n = 0.0f, .a_1 = -1.14298f, .a_2 = 0.412802f, .b_0 = 0.0674553f, .b_1 = 0.134911f, .b_2 = 0.0674553f, }   
};   
EMATH_BiquadState state1 = .compreg = 0, .param 1= .v_n_1 = 0.0f, .v_n = 0.0f, .a_1 = -1.15843f, .a_2 = 0.41124f, .b_0 = 0.245237f, .b_1 = -0.490473f, .b_2 = 0.245237f, }   
};   
EMATH_restoreBiquadState(0, &state);   
EMATH_restoreBiquadState(1, &state1);   
EMATH_df2BiquadIirF32(0, input, result, 1024);   
EMATH_df2BiquadIirF32(1, result, result1, 1024);

由于是四阶 IIR 滤波器，可以使用 0、1 两个 BIQUAD 引擎进行计算。因此例程中调用 EMATH_restoreBiquadState和 EMATH_df2BiquadIirF32 都使用了 0 和 1 两个参数。更高阶的 IIR 滤波器需要重新初始化滤波系数，因此会调用函数EMATH_backUpBiquadState 保存计算中间变量。

# 5.3. 卷积（Convolution）

卷积是一种强有力的数学工具，在计算机领域中有非常广泛的运用。离散型的卷积公式如下：

$$
y ( x ) = \sum _ { i = 0 } ^ { N } x ( i ) h ( x - i )
$$

其中 $x ( i )$ 表示被积函数， $h ( x - i )$ 表示卷积核函数。eMATH的FIR引擎也可以用来进行卷积运算，用法与FIR滤波基本一致，只不过调用EMATH_configFir时的最后一个参数指定为EMATH_FIR_CONVOLUTION。以下为Q15格式数据进行卷积运算的例程：

q15_t inputA[CONV_A_LEN];  
q15_t inputB[CONV_B_LEN];  
q15_t result[CONV_RESULT_LEN] = {0};  
EMATH_setFormat(EMATH_CP_FIR, EMATH_16Bit, 0, -15);  
EMATH_configFir(inputA, CONV_A_LEN, inputB, CONV_B_LEN, result, EMATH_FIR_CONVOLUTION);  
EMATH_waitDone();

首先调用 EMATH_setFormat 函数进行配置。第一个参数使用 FIR 引擎，第二个参数为数据类型为 16Bit 整型，第三个参数没有用到填 0 即可，第四个参数根据数据类型设置结果缩放系数（浮点型时设置为 0，Q31 和 Q15 由于输入时需转换到 Q31 或 Q15 格式，所以结果需要进行缩小时，Q31 格式时设置为-31，Q15 格式时设置为-15）。对于 Q31格式数据，需要考虑数据运算过程中是否发生溢出，导致运算结果错误的情况。

然后调用 EMATH_configFir 计算卷积运算，注意最后一个参数指定选用卷积解码操作码。最 后 调 用EMATH_waitDone()函数等待 eMATH 计算结束，计算结果在 result 数组中。结果数组长度为输入的两个数组之和减 1。

# 5.4. 相关性（Correlation）

在数字信号处理中，相关可以分为互相关和自相关。互相关是两个数字序列之间和运算, 互相关的作用是为了找到信号在哪一时刻与另一信号最像；自相关是单个数字序列本身的运算，可以看成是两个相同数字序列的互相关运算。互相关和自相关在本质上是两个函数做内积运算，即向量内积的连续形式。其在线性空间角度上的意义是：一个向量在另一个向量上的投影，内积结果越大，投影越大，两个向量间夹角越小，方向越一致，相似度越高。互相关的离散型计算公式如下：

$$
f ( t ) \otimes g ( t ) = \sum _ { - \infty } ^ { \infty } f ( t ) g ( t + \tau )
$$

以下为Q31格式数据进行卷积运算的例程：

q31_t inputA[CORR_A_LEN];  
q31_t inputB[CORR_B_LEN];  
q31_ t result [CORR_RESULT_LEN] = {0};

EMATH_setFormat(EMATH_CP_FIR, EMATH_32Bit, 0, -31);

EMATH_configFir(inputA, CONV_A_LEN, inputB, CONV_B_LEN, result, EMATH_FIR_CORRELATION);   
EMATH_waitDone();

首先调用 EMATH_setFormat 函数进行配置。第一个参数使用 FIR 引擎，第二个参数为数据类型为 32Bit 整型，第三个参数没有用到填 0 即可，第四个参数根据数据类型设置结果缩放系数（浮点型时设置为 0，Q31 和 Q15 由于输入时需转换到 Q31 或 Q15 格式，所以结果需要进行缩小时，Q31 格式时设置为-31，Q15 格式时设置为-15）。对于 Q31格式数据，需要考虑数据运算过程中是否发生溢出，导致运算结果错误的情况。

然后调用 EMATH_configFir 计算卷积运算，注意最后一个参数指定选用相关性解码操作码。最后调用EMATH_waitDone()函数等待 eMATH 计算结束，计算结果在 result 数组中。结果数组长度为输入的两个数组之和减 1。

# 6. 应用建议

$\bullet$ 程序如果要运行在 flash 区域，请打开 cache 功能，能减少代码运行时间（cache 有命中可能性）。  
$\bullet$ 如果需要稳定减少代码运行时间，可以把代码搬到 itcm 中运行。  
$\bullet$ 在不关注代码尺寸的情况下，可以在把函数定义为内联函数，这样可以减少函数调用过程，提高运行速度。  
$\bullet$ 若循环调用 eMTAH 支持的函数且编译器开优化，建议对具体 eMATH 函数禁止优化，否则结果误差较大；

# 7. 修订历史

<table><tr><td>版本</td><td>描述</td><td>作者</td><td>日期</td></tr><tr><td>1.0</td><td>创建应用笔记</td><td>Zhongxing Xu</td><td>2025/1/22</td></tr><tr><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td></tr></table>

# 重要声明

本文件中提供的信息不作为任何明示或暗示的担保或授权，包括但不限于对信息准确性、完整性，产品适销性、某特定用途方面的适用性或不侵犯任何第三方知识产权的陈述或保证。

客户应对其使用纳芯微的产品和应用自行负责，并确保应用的安全性。客户认可并同意：尽管任何应用的相关信息或支持仍可能由纳芯微提供，但将在产品及其产品应用中遵守纳芯微产品相关的所有法律、法规和相关要求。

本文件中提供的资源仅供经过技术培训的开发人员使用。纳芯微保留对所提供的产品和服务进行更正、修改、增强、改进或其他更改的权利。纳芯微仅授权客户将此资源用于开发所设计的整合了纳芯微产品的相关应用，不视为纳芯微以明示或暗示的方式授予任何知识产权许可。严禁为任何其他用途使用此资源，或对此资源进行未经授权的复制或展示。如因使用此资源而产生任何索赔、损害、成本、损失和债务等，纳芯微对此不承担任何责任。

有关应用、产品、技术的进一步信息，请与纳芯微电子联系（ www.novosns.com ）。

苏州纳芯微电子股份有限公司版权所有