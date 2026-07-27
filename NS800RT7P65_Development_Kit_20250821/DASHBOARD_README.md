# NS800RT7P65 PMSM电机控制系统可视化仪表盘

## 🎯 功能概述

基于Streamlit的Web界面，实时监控和可视化NS800RT7P65 PMSM电机控制系统的运行状态。

## 🚀 快速启动

### 方法1: 使用启动脚本
```bash
# 运行启动脚本
./start_dashboard.sh
```

### 方法2: 手动启动
```bash
# 安装依赖
pip3 install -r requirements.txt

# 启动仪表盘
streamlit run ns800rt7p65_dashboard.py
```

## 📱 界面功能

### 1. 控制面板 (左侧)
- **系统控制**: 启动/停止电机控制系统
- **PWM控制**: 调整频率、占空比等参数
- **电机控制**: 设置转矩和速度参考
- **仿真参数**: 配置噪声水平和更新率

### 2. 实时监控 (主面板)
- **状态指标**: 系统状态、转速、电流、温度
- **电流波形**: 三相实时电流显示
- **PWM波形**: 三相PWM调制波形
- **电机相量**: 3D电机相量可视化

### 3. 硬件状态监控
- **EPWM模块**: 三相逆变器状态
- **SDFM模块**: 电流采样状态
- **EQEP模块**: 编码器接口状态

### 4. 系统日志
- 实时系统事件日志
- 故障报警信息
- 操作历史记录

## 🔧 可视化特性

### 实时数据更新
```python
# 自动刷新频率可选择
update_rate = ["10ms", "50ms", "100ms", "500ms"]
auto_refresh = st.checkbox("🔄 自动刷新 (1秒)", value=True)
```

### 3D电机相量图
- 静止坐标系 (α, β, 0)
- 旋转电机相量
- 实时角度和幅值显示
- 基于Plotly 3D可视化

### 多通道波形显示
- 三相电流波形
- 三相PWM波形
- 实时数据更新
- 颜色编码区分

## 📊 数据模拟

### 电机数据模型
```python
# 三相电流模拟
ia = base_current * np.sin(2πt)
ib = base_current * np.sin(2πt - 2π/3)
ic = -ia - ib  # 三相平衡

# 功率计算
power = voltage * current
```

### 温度模拟
```python
# 基于电流的温升模型
temperature = 25°C + (current / 20A) * 15°C
```

## 🎨 界面设计

### 响应式布局
- 宽屏显示适配
- 移动端友好
- 自动调整组件大小

### 深色主题
```css
.metric-container {
    background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
    padding: 15px;
    border-radius: 10px;
}
```

### 状态颜色编码
- 🟢 **正常**: `status-ok` - 系统正常运行
- 🟡 **警告**: `status-warning` - 接近阈值
- 🔴 **错误**: `status-error` - 超出限制

## 🔌 接口说明

### 控制接口
- **PWM频率**: 5-50kHz 可调
- **占空比**: 0-100% 精确控制
- **转矩参考**: 0-100% 范围
- **速度参考**: 0-3000 RPM

### 监控范围
- **电机转速**: 0-3000 RPM
- **电流检测**: ±25A
- **温度监控**: 0-100°C
- **功率计算**: 实时功率计算

## 🛠️ 技术实现

### 数据流架构
```
Streamlit 前端
    ↓ (WebSocket)
Python 后端
    ↓
实时数据处理
    ↓
可视化图表
```

### 实时更新机制
```python
# Session状态管理
st.session_state.motor_data['ia'] = current_value
st.session_state.pwm_data['frequency'] = pwm_freq

# 自动刷新
if auto_refresh:
    st.rerun()  # 重新加载页面
```

### 图表库集成
```python
import plotly.graph_objects as go
import plotly.express as px
import numpy as np
import pandas as pd
```

## 📊 性能指标

### 系统要求
- **Python**: 3.7+
- **Streamlit**: 1.28+
- **内存**: 最小512MB
- **CPU**: 支持Web浏览器的任意CPU

### 显示性能
- **刷新率**: 高达10次/秒
- **响应时间**: <100ms
- **数据点数**: 每条曲线1000点
- **并发用户**: 支持多用户同时访问

## 🎯 使用场景

### 开发调试
- 实时监控电机状态
- 调试PWM参数
- 验证保护功能
- 分析系统性能

### 教学演示
- PMSM控制算法可视化
- 三相变换原理展示
- FOC算法实时演示
- 故障保护机制演示

### 监控中心
- 远程电机状态监控
- 数据采集和记录
- 异常状态报警
- 历史数据分析

## 🔄 扩展功能

### 数据记录
```python
# 添加数据记录功能
def log_motor_data():
    timestamp = datetime.now()
    data = {
        'timestamp': timestamp,
        'ia': ia,
        'ib': ib,
        'ic': ic,
        'speed': speed,
        'power': power
    }
    # 保存到文件或数据库
```

### 遥警系统
```python
# 添加报警功能
def check_alarms():
    if current > MAX_CURRENT:
        st.error("⚠️ 过流报警!")
    if temperature > MAX_TEMPERATURE:
        st.error("🔥 过热报警!")
```

## 📞 故障排除

### 常见问题

**Q: 仪表盘无法启动**
- 检查Python3是否安装
- 确保依赖包已安装
- 验证端口8501是否被占用

**Q: 数据不更新**
- 确保选择了"自动刷新"
- 检查Python脚本无错误
- 查看浏览器控制台日志

**Q: 图表显示异常**
- 检查Plotly版本
- 验证数据格式正确性
- 确认网络连接正常

### 调试模式
```bash
# 启用调试模式
streamlit run --logger.level debug ns800rt7p65_dashboard.py

# 查看详细日志
tail -f ~/.streamlit/logs/*.log
```

## 🚀 开始使用

1. **安装依赖**
   ```bash
   pip3 install -r requirements.txt
   ```

2. **启动仪表盘**
   ```bash
   ./start_dashboard.sh
   ```

3. **打开浏览器**
   访问 `http://localhost:8501`

4. **开始监控**
   - 调整控制参数
   - 观察实时数据
   - 分析系统状态

---

**⚡ 享受可视化的电机控制体验！**