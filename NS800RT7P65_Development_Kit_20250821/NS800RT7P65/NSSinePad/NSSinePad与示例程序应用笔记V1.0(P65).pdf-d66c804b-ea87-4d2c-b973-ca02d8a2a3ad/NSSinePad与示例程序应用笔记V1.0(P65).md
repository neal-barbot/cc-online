# NSSinePad 入门指南&

例程代码应用笔记

# NOVOSENSE纳芯微电子

REV: 1.0   
2025/7/30

$\circledcirc$ 2025 纳芯微电子本文档包含纳芯微电子的专有信息，未经授权，严禁复制或披露本文档包含的任何信息由于产品升级或其他原因，本文档内容会不定期进行更新

Version History   

<table><tr><td>Version</td><td>Description</td><td>Modified by</td><td>Date</td></tr><tr><td>1.0</td><td>Initial version</td><td>BL. Xiong&amp;J. Yang</td><td>2025/7/30</td></tr><tr><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td></tr></table>

# 版权声明

本数据手册包含纳芯微电子的机密信息。禁止未经授权使用或披露本手册包含的信息。对因未经纳芯微电子授权而全部或部分披露此文档内容而给纳芯微电子带来的任何损失或损害，纳芯微电子将追究责任。

纳芯微电子保留对此处任何信息进行更改的权利，此处的信息如有变更，恕不另行通知。纳芯微电子对使用或依赖此处包含的信息不承担任何责任。

本数据手册的所有信息均“按原样”提供，不提供任何形式的明示、暗示、法定或其他形式的保证。纳芯微电子明确拒绝对适销性，非侵权性和针对特定用途的适用性方面的所有暗示保证。纳芯微电子对本手册可能使用、包含或提供的任何第三方软件不提供任何担保，并且用户同意仅向该等第三方寻求与此相关的任何担保索赔。纳芯微电子对于根据用户规格或为符合特定标准或公开论坛而产生的任何交付物，也不承担任何责任。

Checked By:_

Approved By:_

# 目录

版权声明 ............... ...3  
1 NSSinePad 入门指南 .............. ......5  
1.1 简介 ... .5  
1.2 NSSinePad 的供电方式... ..6  
1.3 快速开始使用 NSSinePad. ..7  
2 例程代码环境搭建.... .................................................................................................. ..8  
2.1 MDK 环境搭建. .8  
2.2 PACK 包安装... ................................................................. .8  
2.3 MDK 环境配置.....  
3 例程代码使用 ............... ........................ 14

# 1 NSSinePad 入门指南

# 1.1 简介

NSSinePad-NS800RT7P65 是基于 NS800RT7P65 实时微控制器设计的旨在帮助用户快速开展芯片学习、评估等工作的低成本开发板。基于该开发板，用户可以方便使用 NS800RT7P65 实时微控制器的所有外设、内存。除实时微控制器芯片外，该开发板还具有板载CAN收发器（支持 CAN2.0B 及 CAN-FD）、一个 5V 编码器（eQEP）接口芯片及板载 DAP-Link 调试/仿真器。

开发板功能区域如图 1 所示。

![](images/1b32a293e9ade12595cb085395df03cdd9c0af8848802dd00e19e9989a454d1f.jpg)  
图 1

# 1.2 NSSinePad 的供电方式

NSSinePad 可以直接通过 USB Type-C 端口供电，也支持其它的供电方式。jlink 的供电方式如图 2 所示。

![](images/160a7627bef627fe76d9eac75a7da99c3deda4a1f4edfacc516fc2a7a3647b4b.jpg)

USB 供电电源产生及走向如图 3 所示。

![](images/fe8cf170c9ecbba2f1486a61bb91debdc2efb8d52ce659c82553931a7783f794.jpg)  
图 3

# 1.3 快速开始使用 NSSinePad

提前安装 Keil uVision V5.40.0.0 版本及芯片对应 PACK 安装程序（详细安装方法及 MDK环境配置详见第 2章描述）。NSSinePad 支持板载调试/仿真器（DAP-Link）以及外挂调试/仿真器（J-Link）。

基于板载调试/仿真器（DAP-Link）：

准备具有数据传输功能的 USB Type-C 线缆，将 NSSinePad 连接至电脑。

打开NSSinePad示例工程（示例工程代码介绍详见第3章描述）并按照第二章描述完成工程配置。

![](images/034862840c21292562cf1fb8e7161d090edf06dc3b03181e804dc814522e7817.jpg)

基于外挂调试/仿真器（J-Link）：

准备 J-Link 调试/仿真器，并将调试/仿真器的 GND/TDI/TDO/PWR 信号端子与 NSSinePad对应信号端子相连，然后将调试/仿真器连接至电脑。

打开NSSinePad示例工程（示例工程代码介绍详见第3章描述）并按照第二章描述完成工程配置。

![](images/1f1962583e302548b9d248a83d115c5d82a4a3e7f53c94b53b8f9a2a8b968031.jpg)

# 2 例程代码环境搭建

# 2.1 MDK 环境搭建

本示例代码支持 Keil uVision V5.40.0.0, 工具链如下图:

![](images/8b0eb4e4fe74275d3fc9b1cd55eccf676b17c631c897657278da841fd2f47418.jpg)  
图 4

# 2.2 PACK 包安装

1. 双击运行 NOVOSENSE.NS800RT7XXX.X.X.X.pack  
2. 选择安装目录后，点击 next

![](images/c53f8d1f5e63829bb3744b08841e5630f611b7199441abba6baf8f1177ecd208.jpg)  
图 5

# 3. 等待自动安装

![](images/30f1f56865bc4d3f67b2286c11c565a5a972939b5133a28ba8c59af7955dd3c0.jpg)  
图 6

4. 安装完成点击 Finish，退出安装

![](images/cee542889a214897b7e4fb602e3fd1862440a0758a6060a4996f58e7d3e7288c.jpg)  
图 7

# 2.3 MDK 环境配置

1. 进入 MDK, 点击魔法棒，见图 8

![](images/f9721047ce2d5d9d63ab49186a61ca61d04bf4b908137bbddda72f27c046238b.jpg)  
图 8

# 2. 选择器件：进入 device 界面，选器件 NS800RT7P65X,例如

![](images/6107056abedf0a70d0953670df3e1556925d7a8af3f3db3d39a3f4100c078ec4.jpg)  
图 9

3. 选择仿真器：进入 debug 界面， 配置仿真器为 CMSIS-DAP Debugger（使用板载调试/仿真器）或 J-LINK/J-TRACE Cortex（使用外挂调试/仿真器）

![](images/5164e2e3fa46bf8e9494ae3946a98054208a150d0516f2a09f31cd2bf80803fb.jpg)  
(A) 选择 DAP-Link

![](images/57e19f6644e9f764f2b8ec16a33231dc2e8101bf22e650a6a89ca65dc705263a.jpg)  
图 10

4. 选择 SWD 仿真接口：点击图 10 settings 按键, Port 选择为 SW，见图 11

![](images/cbdb21a3214e5f08155fb2e5e0e53615ac8a1e04bee1dd467ef20a91bfee6b88.jpg)  
(A) 选择 DAP-Link

![](images/4c67c9f03e22daafd0d35cf941f372041933a50874785b5bdf38ed50a49c10fa.jpg)  
图 11

5. 配置 FLASH 下载：点击图 12 中箭头所示，进入 Flash Download 界面， 配置 RAM forAlgorithm 区为 $0 { \times } 2 0 1 2 0 0 0 0$ , size 为 $0 \times 2 0 0 0 ;$ 配置 Programming Algorithm 为NS800RT50XX 512KB Flash;

![](images/4b1d2ae3c64ba3145e3db103c96bb3589d5f9d2f084fa5022b41f291beeb3eb0.jpg)  
图 12

6. 确认空间配置：点击魔法棒后进入 Target 界面（见图 13 中红色箭头）。

对应地址空间分别如下:   
IROM1: FLASH   
IRAM1: DTCM   
IRAM2: ITCM RAM1: SRAM1   
RAM2: SRAM2   
具体空间地址可参考规格书。

![](images/ecf770e8634b1125495404caed65968e47c2e212a07db9658f1a382bb336d2f3.jpg)  
图 13

7. 配置 scatter 文件：点击魔法棒后进入 linker 界面（见下图红色箭头）。分散加载文件选用 Example_V1.sct 即可。

![](images/1d4265c6a53271c6121df20cc76df26a8ab23129b129f29d3f1d0173e79ce35c.jpg)  
图 14

8. 其他设置如优化等级，头文件路径工程已配置完成，采取默认设置即可。

9. 环境配置到此结束。

# 3 例程代码使用

![](images/c0af1d765630767b0dbb2c10838bdf79658ee7b6803075c5fe0ba5454cba7a8b.jpg)  
需要参考 SDK 压缩包中的 readme 文件进行相关操作，如下图 15：  
图 15