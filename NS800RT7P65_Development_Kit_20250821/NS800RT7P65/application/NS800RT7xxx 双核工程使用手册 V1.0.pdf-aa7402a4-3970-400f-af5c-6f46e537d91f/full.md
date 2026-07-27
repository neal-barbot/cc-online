# NS800RT7xxx双核工程使用手册

# NOVOSENSE纳芯微电子

REV: 1.0   
2025/7/30

$\circledcirc$ 2025 纳芯微电子本文档包含纳芯微电子的专有信息，未经授权，严禁复制或披露本文档包含的任何信息由于产品升级或其他原因，本文档内容会不定期进行更新

# Version History

<table><tr><td>Version</td><td>Description</td><td>Modifiedby</td><td>Date</td></tr><tr><td>1.0</td><td>Initial version</td><td>PC. JI</td><td>2025/7/30</td></tr><tr><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td></tr><tr><td></td><td></td><td></td><td></td></tr></table>

Checked By:_

Approved By:_

# 版权声明

本文档手册包含纳芯微电子的机密信息。禁止未经授权使用或披露本手册包含的信息。对因未经纳芯微电子授权而全部或部分披露此文档内容而给纳芯微电子带来的任何损失或损害，纳芯微电子将追究责任。

纳芯微电子保留对此处任何信息进行更改的权利，此处的信息如有变更，恕不另行通知。纳芯微电子对使用或依赖此处包含的信息不承担任何责任。

本数据手册的所有信息均“按原样”提供，不提供任何形式的明示、暗示、法定或其他形式的保证。纳芯微电子明确拒绝对适销性，非侵权性和针对特定用途的适用性方面的所有暗示保证。纳芯微电子对本手册可能使用、包含或提供的任何第三方软件不提供任何担保，并且用户同意仅向该等第三方寻求与此相关的任何担保索赔。纳芯微电子对于根据用户规格或为符合特定标准或公开论坛而产生的任何交付物，也不承担任何责任。

# 目录

版权声明 ..... 3  
1 概述 .....  
1.1 引言 .. 5  
2 双核的基本机制..... .6  
3 MDK-ARM 双核调试支持...  
4 IAR EW for Arm 双核调试支持... 3.1 使用 NSSinePad DAPLink 进行双核调试的步骤. .......................................... 12  
4.1 使用 NSSinePad DAPLink 进行双核调试的步骤.

# 1 概述

# 1.1 引言

本手册所述的适用产品（在本文中称为 NS800RT7xxx 微控制器）基于高性能 Arm®Cortex®-M7 32 位 RISC 内核。为了方便使用双核架构，NS800RT7xxx 系列控制器需要按照特定的要求进行开发。

本手册提供了在 NS800RT7xxx 微控制器上调试自定义应用程序的指南，涵盖以下方面：

$\bullet$ NS800RT7xxx 双核微控制器调试基本原理。

$\bullet$ 如何使用 NSSinePad DAPLink 通过 EWARM(IAR)、MDK-ARM(Keil)编译器工具链调试双核设备。

有关 NS800RT7xxx 微控制器的更多信息，请参考以下文档：

$\bullet$ NS800RT7xxx 系列数据手册  
$\bullet$ NS800RT7xxx 系列用户手册  
本手册中所支持的 NS800RT7xxx 系列双核型号，见下表 1。

表 1 NS800RT7xxx 双核型号  

<table><tr><td>通用系列</td><td>具体支持的产品型号</td></tr><tr><td>NS800RT7xxx</td><td>NS800RT7379D-DHQFOY2 NS800RT7P65D-DHQFOY2 一</td></tr></table>

# 2 双核的基本机制

多核处理一般存在 2 种主要的形式，分别是异构多核（内核不相同）或同构多核（内核相同）。

NS800RT7xxx 微控制器中的双核属于同构非对称双核。“同构”是因为双核是由 2 个Cortex-M7 内核构成。“非对称”是因为本质上 2 个内核之间分为主核心（master）和从核心（slave）。默认 CPU1 为 master，CPU2 为 slave。

当芯片启动时，CPU1 优先上电启动，这时 CPU2 处于 hold 状态，此时 CPU2 的 reset 没有释放。想让 CPU2 工作起来，需要 CPU1 先通过寄存器来释放 CPU2 的 reset，之后 CPU2 会从已经编译好的启动地址运行起来。

# 3 MDK-ARM 双核调试支持

为了避免兼容性问题，建议 MDK-ARM的版本是v5.40.

3.1 使用 NSSinePad DAPLink 进行双核调试的步骤

本节提供了使用 MDK-ARM v5.40 和 NSSinePad DAPLink 调试探针与 NS800RT7xxx 微控制器配合工作的分步说明。

# 注意：

在进行下面的操作前，请先安装 NS800RT7xxx 芯片支持（NOVOSENSE.NS800RT7XXX.x.x.x.pack） 。

在此示例中，以SDK中..\examples\device_support\ns800rt737x\multicore_examples\sema_shared_peripheral 项目来说明。

1. 首先，打开 sema_shared_peripheral.uvmpw 多核工作空间。界面显示如下图 1：

![](images/c66a13d12d0529f027a0333afe6b0e0ca3a82adb6d040bf6680b6491ee116484.jpg)  
图 1

这 时 在 工 程 中 可 以 在 左 侧 “Project” 这 栏 可 以 看 到 2 个 工 程 ， 分 别 是“sema_shared_peripheral_cpu1”和“sema_shared_peripheral_cpu2”。此时，在当前工作空间中处于“Active”状态的是“sema_shared_peripheral_cpu1”工程，特征在图1 中已用红框做了标注。

2. 通过编译器工具栏中的“Option for Target...”选项打开下图 2 中的界面检查调试配置是否正确。重点检查“Debug”标签下，是否选择了 CMSIS-DAP，并通过“Settings”，进一步检查是否已选择正确的“NSSinePad DAPLink v2”调试器，最后检查“AP”选项是否是“0x00”。这里解释一下“AP”的意思就是“访问端口”的意思，“0x00”端口是 CPU1 使用的，所以不要选错。

![](images/ee56a6d84c961b67e9e51e920c90694fc97d39d03c1cea227cc7f33997a3d270.jpg)  
图 2

编译代码。这里说明一下，因为双核的 MCU 需要每个核心都要烧录代码，所以编译代码原则上是需要做 2 次的。但是，这里使用了“sema_shared_peripheral.uvmpw”多核工作空间，那么就可以使用编译器自带的“Batch Build”一次编译好 2 个工程的代码，见下图3。

![](images/7f456a74cb488c0d96e4a8f4fb4ec5674b4ae0e5aaa0a28ea9455ab103406905.jpg)  
图 3

3. 由于双核在线调试需要观察 2 个界面。再次“sema_shared_peripheral.uvmpw”。从左侧“Project”选择“sema_shared_peripheral_cpu2”工程，然后右键出现“Setas Active Project”，如下图 4。

![](images/7fd4150fc17a8651c660603d779b392ab4b69e1988999cd9d7862248b9e5f97b.jpg)  
图 4

选择后，再次观察工程，此时最上边状态栏显示“sema_shared_peripheral_cpu2”，这时重复步骤2中的操作，检查一下在线仿真的配置，见下图 5。

![](images/1f056feb8645af9c0911f85ee3c70b416747ff8d1113f6b1a74ad891bc091a40.jpg)  
图 5

此时可以看到 CPU2 工程配置“AP”的号码是“ $0 \mathrm { x } 0 2 ^ { \prime \prime }$ 。

4 回到“sema_shared_peripheral_cpu1”的工程环境，此时点击下图 6 中“Debug...”按键，开始烧录并进入到在线调试界面。

![](images/cbe20206940cc9ffc0159393927c46e5614192b5fcab0f59cd6936801a3b9a81.jpg)  
图 6

进入到下图 7 的界面后，先将 CPU1 运行起来。CPU1 运行后会释放 CPU2 的 reset。

![](images/e25f7eefe87e6f353e065292c7b38978793a6967f68aadff9d8e3c7fdaf826cf.jpg)  
图 7

5. 再回到“sema_shared_peripheral_cpu2”的工程环境，重复步骤 4 中相同的操作。此时，可以看到图8中 CPU2也进入到了在线调试的界面中了。此时，就可以点工具栏中“Run”按键，让CPU2 运行起来。

![](images/809c03e66a76553775bf1eb3c5e6973e2f1f71c356e1192f7a86b2e7ce42b946.jpg)  
图 8

6. 这里需要说明的是，在代码中打断点要先“Stop” 一下工程。如下图 9。要注意CPU1的工作空间中的“RST”复位会复位 2个核心，而CPU2 工作空间中的“RST”复位只会复位 CPU2 的核心。同时，还要强调的是，如果在 CPU1工作空间手动操作“RST”复位后，这时不要去操作CPU2的工作空间，因为这时候如果操作 CPU2 的空间会因为CPU2 被hold住而导致调试器找不到核心而产生报错。要操作 CPU2，必须让CPU1运行起来，或者 CPU1工作空间单步调试到“CPU1_releaseCpu2Proc()”函数以后，才能再去操作 CPU2 的工作空间。

![](images/4cbb23fd2528f3fa2eb5da5224caffb787f0ce6d6771677b91532126039122d0.jpg)  
图 9

7. 退出调试界面。先在“sema_shared_peripheral_cpu2”工作空间中点击下图 10 的按钮退出，然后再去“sema_shared_peripheral_cpu1”工作空间中退出调试。

![](images/297483e19e67eaf0296d41c06f100eb46d6317c8bb768b359bb2340ddaba3f2e.jpg)  
图 10

# 4 IAR EW for Arm 双核调试支持

为了避免兼容性问题，建议 IAR EW for Arm 的版本是 v9.50.2.

# 4.1 使用 NSSinePad DAPLink 进行双核调试的步骤

本节提供了使用 IAR EW for Arm v9.50.2 和 NSSinePad DAPLink 调试探针与 NS800RT7xxx微控制器配合工作的分步说明。

# 注意：

在进行下面的操作前，请先联系我们的市场或者销售人员，索要配套的 pack 环境包。

在此示例中，以SDK中..\examples\device_support\ns800rt737x\multicore_examples\sema_shared_peripheral项目来说明。

1. 首先，打开 sema_shared_peripheral.eww 多核工作空间。界面显示如下图 11：

![](images/6d2bbda361d615b0552c7f3e67994a684e9ef49c7101e01310df085f88107cf5.jpg)  
图 11

这 时 在 工 程 中 可 以 在 左 侧 “ Workspace ” 这 栏 可 以 看 到 2 个 工 程 ， 分 别 是  
“ sema_shared_peripheral_cpu1-Release ” 和 “ sema_shared_peripheral_cpu2-  
Release” ”。

此时，在当前工作空间中处于“Active”状态的是“sema_shared_peripheral_cpu1-Release”工程，特征在图 1中已用红框做了标注。

2. 在“sema_shared_peripheral_cpu1-Release”工程上，右键选择“Option...”。检查在线调试相关配置，先看“Debugger”下面“Setup”标签页是否显示“CMSISDAP”，见图 12。再看“CMSIS DAP”下面“Interface”标签下面的 CPU 选择，见下图 13。

![](images/e74c0f3d1c6773e6231c273d57c9f6844dcf8b8bac0b1b8a0f07e8a995e76229.jpg)  
图 12

在图 13 中可以看到 CPU1 选择的是“CM7_0”。

![](images/827d3e1b97de68e4266a3b220ed2ac13a094970c60b94521f2151247e9d62c27.jpg)  
图 13

编译代码。这里同前文，因为双核的 MCU 需要每个核心都要烧录代码，所以编译代码原则上是需要做 2 次的。但是，这里使用了“sema_shared_peripheral.eww”多核工作空间，那么就可以使用编译器自带的“Batch Build”一次编译好2个工程的代码，见下图14和图15。

![](images/d8c1ba34574a01a47493ffe9fd30d8722e1ee8f413ecd8b5db313ebf58db7cc0.jpg)  
图 14

在“Batch Build”界面使用“Make”和“Rebuild all”都可以。

![](images/2987615f8e3d1e40c120f50e06475b535ce618ab063a238721fa1ac6054f378b.jpg)  
图 15

3. 双核进入在线调试界 IAR 相比 Keil 会简单很多。在正确操作完步骤 2 后，直接点工具栏 中 的 “Download and Debug” 按 钮 ，IAR 会 自 动 启 动 CPU2 的 工 作 空 间“sema_shared_peripheral_cpu2-Release”，然后自动烧录并进入到双核的在线调试界面，见下图16.

![](images/e2b540171761df92bec1062ab0c7b13ea81426f414c3b01c3e9c5118e76410e7.jpg)  
图 16

通过图16右上角的标识符号我们可以看到，双核当前在线调试的状态是“0代表CPU1处于停止状态”和“1代表 CPU2处于 hold状态”。  
在点击工具栏中“Go”按键后，双核的 2个工作空间会同时运行起来，这时再看右上角的标识符号，此刻双核在线调试的状态是“0代表CPU1处于运行状态”和“1代表CPU2处于运行状态”，见下图 17。

![](images/42d7095ef806353246b2c70adcf61cce46528b42d24fd1abde5b6359cff43ec2.jpg)  
图 17

4. 这里同样需要说明的是，在代码中打断点要先“Break”一下工程。如下图 9。要注意CPU1的工作空间中的“Reset”复位会复位 2个核心，而CPU2 工作空间中的“Reset”复位只会复位 CPU2 的核心。

同样，也还要强调的是，如果在 CPU1工作空间手动操作“RST”复位后，这时不要去操作CPU2的工作空间，因为这时候如果操作 CPU2的空间会因为CPU2 被hold住而导致调试器找不到核心而产生报错。要操作 CPU2，必须让CPU1运行起来，或者 CPU1 工作空间单步调试到“CPU1_releaseCpu2Proc()”函数以后，才能再去操作 CPU2 的工作空间。

![](images/a059ee7162b1388d89d14333947bff234f4765a4eb499352ec47988be1630b1d.jpg)  
图 18

5. 退出调试界面。直接在“sema_shared_peripheral_cpu1-Release”工作空间中点击上图 18 中的“Stop”按钮退出，“sema_shared_peripheral_cpu2-Release”的工作空间会自动退出并关闭。