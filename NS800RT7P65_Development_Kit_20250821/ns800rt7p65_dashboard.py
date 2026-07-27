#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
NS800RT7P65 PMSM电机控制系统可视化仪表盘
使用Streamlit展示电机控制系统的实时状态和配置
"""

import streamlit as st
import json
import time
import plotly.graph_objects as go
import plotly.express as px
from datetime import datetime
import numpy as np
import pandas as pd

# 页面配置
st.set_page_config(
    page_title="NS800RT7P65 PMSM电机控制系统",
    page_icon="⚡",
    layout="wide",
    initial_sidebar_state="expanded"
)

# 自定义CSS
st.markdown("""
<style>
.metric-container {
    background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
    padding: 15px;
    border-radius: 10px;
    color: white;
    box-shadow: 0 4px 15px rgba(0,0,0,0.1);
}
.status-ok {
    background: linear-gradient(135deg, #00b09b 0%, #96c93d 100%);
}
.status-warning {
    background: linear-gradient(135deg, #f39c12 0%, #f39c12 100%);
}
.status-error {
    background: linear-gradient(135deg, #e74c3c 0%, #c0392b 100%);
}
.hardware-card {
    background: #f8f9fa;
    padding: 20px;
    border-radius: 10px;
    border-left: 4px solid #007bff;
    margin: 10px 0;
}
</style>
""", unsafe_allow_html=True)

# 初始化会话状态
if 'motor_data' not in st.session_state:
    st.session_state.motor_data = {
        'ia': 0.0,
        'ib': 0.0,
        'ic': 0.0,
        'speed': 0.0,
        'angle': 0.0,
        'rpm': 0.0,
        'torque': 0.0,
        'power': 0.0
    }

if 'pwm_data' not in st.session_state:
    st.session_state.pwm_data = {
        'duty_a': 50.0,
        'duty_b': 50.0,
        'duty_c': 50.0,
        'frequency': 20000,
        'period': 9999
    }

if 'system_status' not in st.session_state:
    st.session_state.system_status = {
        'pwm_enabled': True,
        'current_sampling': True,
        'encoder_enabled': True,
        'fault_status': 'Normal',
        'temperature': 25.0,
        'dc_voltage': 48.0,
        'max_current': 0.0
    }

def load_motor_parameters():
    """加载电机参数配置"""
    try:
        with open('motor_parameters.json', 'r', encoding='utf-8') as f:
            return json.load(f)
    except FileNotFoundError:
        return {
            "motor": {
                "type": "PMSM",
                "pole_pairs": 4,
                "max_current": 20.0,
                "max_speed": 3000,
                "rated_power": 2000
            }
        }

def calculate_power(voltage, current):
    """计算功率"""
    return abs(voltage * current)

def generate_pwm_waveform():
    """生成PWM波形"""
    t = np.linspace(0, 0.0001, 1000)  # 100μs时间轴

    freq = st.session_state.pwm_data['frequency']
    period = 1.0 / freq

    # 三相PWM波形 (相移120度)
    duty_a = st.session_state.pwm_data['duty_a'] / 100.0
    duty_b = st.session_state.pwm_data['duty_b'] / 100.0
    duty_c = st.session_state.pwm_data['duty_c'] / 100.0

    phase_shift = 2 * np.pi / 3

    pwm_a = np.where((t % period) < (period * duty_a), 5.0, 0.0)
    pwm_b = np.where((t % period) < (period * duty_b), 5.0, 0.0)
    pwm_c = np.where((t % period) < (period * duty_c), 5.0, 0.0)

    return t, pwm_a, pwm_b, pwm_c

def create_3d_coordinate_system():
    """创建3D坐标系用于电机相量显示"""
    # 生成3D向量
    theta = np.linspace(0, 2*np.pi, 100)

    # 静止坐标系到旋转坐标系
    alpha = 1.0
    beta = np.sqrt(3) / 2.0
    alpha_rot = alpha * np.cos(theta)
    beta_rot = beta * np.sin(theta)

    return theta, alpha_rot, beta_rot

# 页面标题和介绍
st.title("⚡ NS800RT7P65 PMSM电机控制系统仪表盘")
st.markdown("""
### 🔧 基于NS800RT7P65X-SDK-Beta-v0.1.0的三相永磁同步电机控制系统
实时监控电机状态、PWM波形和控制参数
""")

# 侧边栏控制面板
with st.sidebar:
    st.header("⚙️ 控制面板")

    # 系统控制
    st.subheader("🚀 系统控制")
    if st.button("启动系统", type="primary", use_container_width=True):
        st.session_state.system_status['pwm_enabled'] = True
        st.success("✅ 电机控制系统已启动")

    if st.button("停止系统", type="secondary", use_container_width=True):
        st.session_state.system_status['pwm_enabled'] = False
        st.warning("⏸️ 电机控制系统已停止")

    st.divider()

    # PWM控制
    st.subheader("📊 PWM控制")
    pwm_freq = st.slider("PWM频率 (Hz)", 5000, 50000,
                           st.session_state.pwm_data['frequency'], 1000)
    st.session_state.pwm_data['frequency'] = pwm_freq
    st.session_state.pwm_data['period'] = 1.0 / pwm_freq

    col1, col2, col3 = st.columns(3)
    with col1:
        st.session_state.pwm_data['duty_a'] = st.slider("A相占空比 (%)", 0, 100,
                                                   int(st.session_state.pwm_data['duty_a']))
    with col2:
        st.session_state.pwm_data['duty_b'] = st.slider("B相占空比 (%)", 0, 100,
                                                   int(st.session_state.pwm_data['duty_b']))
    with col3:
        st.session_state.pwm_data['duty_c'] = st.slider("C相占空比 (%)", 0, 100,
                                                   int(st.session_state.pwm_data['duty_c']))

    st.divider()

    # 电机控制
    st.subheader("🎛️ 电机控制")
    torque_ref = st.slider("转矩参考 (%)", 0, 100, 50)
    speed_ref = st.slider("速度参考 (RPM)", 0, 3000, 1500)

    # 模拟电机响应
    if st.button("应用控制", use_container_width=True):
        st.session_state.motor_data['torque'] = torque_ref
        st.session_state.motor_data['speed'] = speed_ref
        st.success(f"✅ 设置转矩: {torque_ref}%, 速度: {speed_ref} RPM")

    st.divider()

    # 仿真参数
    st.subheader("🔬 仿真参数")
    noise_level = st.slider("噪声水平 (%)", 0, 20, 5)
    update_rate = st.select_slider("更新率",
                                    ["10ms", "50ms", "100ms", "500ms"], "100ms")

# 主显示区域
# 状态指标
col1, col2, col3, col4 = st.columns(4)

with col1:
    status_color = "status-ok" if st.session_state.system_status['pwm_enabled'] else "status-error"
    st.markdown(f"""
    <div class="metric-container {status_color}">
        <h3>系统状态</h3>
        <h2>{'运行中' if st.session_state.system_status['pwm_enabled'] else '已停止'}</h2>
    </div>
    """, unsafe_allow_html=True)

with col2:
    speed_val = st.session_state.motor_data['rpm']
    st.markdown(f"""
    <div class="metric-container">
        <h3>电机转速</h3>
        <h2>{speed_val:.0f} RPM</h2>
    </div>
    """, unsafe_allow_html=True)

with col3:
    current_val = st.session_state.system_status['max_current']
    current_color = "status-ok" if current_val < 20 else "status-warning" if current_val < 25 else "status-error"
    st.markdown(f"""
    <div class="metric-container {current_color}">
        <h3>最大电流</h3>
        <h2>{current_val:.1f} A</h2>
    </div>
    """, unsafe_allow_html=True)

with col4:
    temp_val = st.session_state.system_status['temperature']
    temp_color = "status-ok" if temp_val < 70 else "status-warning" if temp_val < 85 else "status-error"
    st.markdown(f"""
    <div class="metric-container {temp_color}">
        <h3>系统温度</h3>
        <h2>{temp_val:.1f}°C</h2>
    </div>
    """, unsafe_allow_html=True)

# 实时数据显示
st.divider()
st.subheader("📈 实时数据监控")

# 模拟实时数据更新
if st.session_state.system_status['pwm_enabled']:
    # 模拟电机数据
    time_factor = time.time() % 10
    base_current = st.session_state.motor_data['torque'] * 0.3

    st.session_state.motor_data['ia'] = base_current * np.sin(2 * np.pi * time_factor) + np.random.normal(0, 0.1)
    st.session_state.motor_data['ib'] = base_current * np.sin(2 * np.pi * time_factor - 2*np.pi/3) + np.random.normal(0, 0.1)
    st.session_state.motor_data['ic'] = -st.session_state.motor_data['ia'] - st.session_state.motor_data['ib'] + np.random.normal(0, 0.1)

    st.session_state.motor_data['angle'] = (time_factor * st.session_state.motor_data['speed'] * 2 * np.pi / 60) % (2 * np.pi)
    st.session_state.motor_data['power'] = calculate_power(48.0, base_current)

    st.session_state.system_status['max_current'] = max(abs(st.session_state.motor_data['ia']),
                                                        abs(st.session_state.motor_data['ib']),
                                                        abs(st.session_state.motor_data['ic']))

    # 温度模拟
    st.session_state.system_status['temperature'] = 25 + (st.session_state.system_status['max_current'] / 20.0) * 15

# 创建实时数据图表
col1, col2 = st.columns(2)

with col1:
    st.subheader("📊 三相电流波形")

    # 生成时间序列数据
    times = []
    ia_data = []
    ib_data = []
    ic_data = []

    for i in range(100):
        t = i * 0.001
        times.append(t)
        ia_data.append(st.session_state.motor_data['ia'] * np.sin(100 * np.pi * t))
        ib_data.append(st.session_state.motor_data['ib'] * np.sin(100 * np.pi * t - 2*np.pi/3))
        ic_data.append(st.session_state.motor_data['ic'] * np.sin(100 * np.pi * t + 2*np.pi/3))

    fig_current = go.Figure()
    fig_current.add_trace(go.Scatter(x=times, y=ia_data, name='A相电流', line=dict(color='red')))
    fig_current.add_trace(go.Scatter(x=times, y=ib_data, name='B相电流', line=dict(color='green')))
    fig_current.add_trace(go.Scatter(x=times, y=ic_data, name='C相电流', line=dict(color='blue')))

    fig_current.update_layout(
        title="三相实时电流波形",
        xaxis_title="时间 (s)",
        yaxis_title="电流 (A)",
        hovermode='x unified',
        template='plotly_dark'
    )

    st.plotly_chart(fig_current, use_container_width=True)

with col2:
    st.subheader("⚡ PWM波形显示")

    # 生成PWM波形
    t, pwm_a, pwm_b, pwm_c = generate_pwm_waveform()

    fig_pwm = go.Figure()
    fig_pwm.add_trace(go.Scatter(x=t, y=pwm_a, name='A相PWM', line=dict(color='red', width=2)))
    fig_pwm.add_trace(go.Scatter(x=t, y=pwm_b, name='B相PWM', line=dict(color='green', width=2)))
    fig_pwm.add_trace(go.Scatter(x=t, y=pwm_c, name='C相PWM', line=dict(color='blue', width=2)))

    fig_pwm.update_layout(
        title=f"三相PWM波形 ({st.session_state.pwm_data['frequency']}Hz)",
        xaxis_title="时间 (s)",
        yaxis_title="电压 (V)",
        yaxis=dict(range=[-1, 6]),
        hovermode='x unified',
        template='plotly_dark'
    )

    st.plotly_chart(fig_pwm, use_container_width=True)

# 电机状态可视化
st.divider()
st.subheader("🎯 电机状态可视化")

# 3D电机相量图
theta, alpha_rot, beta_rot = create_3d_coordinate_system()

motor_magnitude = np.sqrt(alpha_rot**2 + beta_rot**2) * st.session_state.motor_data['torque'] / 100.0

fig_3d = go.Figure()

# 添加静止坐标系
fig_3d.add_trace(go.Scatter3d(
    x=alpha_rot, y=beta_rot, z=np.zeros_like(theta),
    mode='lines',
    name='静止坐标系',
    line=dict(color='gray', dash='dash')
))

# 添加旋转相量
current_alpha = motor_magnitude * np.cos(time.time() * 2 * np.pi)
current_beta = motor_magnitude * np.sin(time.time() * 2 * np.pi)

fig_3d.add_trace(go.Scatter3d(
    x=[0, current_alpha],
    y=[0, current_beta],
    z=[0, 0],
    mode='lines+markers',
    name='电机相量',
    line=dict(color='red', width=4),
    marker=dict(size=8, color='red')
))

fig_3d.update_layout(
    title="电机相量可视化",
    scene=dict(
        xaxis_title='α轴',
        yaxis_title='β轴',
        zaxis_title='0轴',
        camera=dict(eye=dict(x=1.5, y=1.5, z=1.5))
    ),
    template='plotly_dark'
)

st.plotly_chart(fig_3d, use_container_width=True)

# 硬件状态监控
st.divider()
st.subheader("🔧 硬件状态监控")

hardware_status = [
    {
        'name': 'EPWM1 (A相)',
        'status': '正常' if st.session_state.system_status['pwm_enabled'] else '停止',
        'frequency': f"{st.session_state.pwm_data['frequency'] / 1000:.0f}kHz",
        'duty_cycle': f"{st.session_state.pwm_data['duty_a']}%"
    },
    {
        'name': 'EPWM2 (B相)',
        'status': '正常' if st.session_state.system_status['pwm_enabled'] else '停止',
        'frequency': f"{st.session_state.pwm_data['frequency'] / 1000:.0f}kHz",
        'duty_cycle': f"{st.session_state.pwm_data['duty_b']}%"
    },
    {
        'name': 'EPWM3 (C相)',
        'status': '正常' if st.session_state.system_status['pwm_enabled'] else '停止',
        'frequency': f"{st.session_state.pwm_data['frequency'] / 1000:.0f}kHz",
        'duty_cycle': f"{st.session_state.pwm_data['duty_c']}%"
    },
    {
        'name': 'SDFM电流采样',
        'status': '正常' if st.session_state.system_status['current_sampling'] else '停止',
        'resolution': '16位',
        'osr': '256'
    },
    {
        'name': 'EQEP编码器',
        'status': '正常' if st.session_state.system_status['encoder_enabled'] else '停止',
        'resolution': '1000 PPR',
        'mode': '正交编码'
    }
]

for hardware in hardware_status:
    status_icon = "✅" if '正常' in hardware['status'] else "❌"

    st.markdown(f"""
    <div class="hardware-card">
        <h4>{status_icon} {hardware['name']}</h4>
        <p><strong>状态:</strong> {hardware['status']}</p>
        {'<p><strong>频率:</strong> ' + hardware['frequency'] if 'frequency' in hardware else ''}
        {'<p><strong>占空比:</strong> ' + hardware['duty_cycle'] if 'duty_cycle' in hardware else ''}
        {'<p><strong>分辨率:</strong> ' + hardware['resolution'] if 'resolution' in hardware else ''}
        {'<p><strong>OSR:</strong> ' + hardware['osr'] if 'osr' in hardware else ''}
        {'<p><strong>模式:</strong> ' + hardware['mode'] if 'mode' in hardware else ''}
    </div>
    """, unsafe_allow_html=True)

# 系统日志
st.divider()
st.subheader("📝 系统日志")

log_container = st.container()
with log_container:
    log_messages = [
        f"[{datetime.now().strftime('%H:%M:%S')}] 🚀 NS800RT7P65 PMSM电机控制系统启动",
        f"[{datetime.now().strftime('%H:%M:%S')}] 📊 PWM频率: {st.session_state.pwm_data['frequency']} Hz",
        f"[{datetime.now().strftime('%H:%M:%S')}] 🎛️ 电机状态: 运行中, 转速: {st.session_state.motor_data['rpm']:.0f} RPM",
        f"[{datetime.now().strftime('%H:%M:%S')}] ⚡ 最大电流: {st.session_state.system_status['max_current']:.2f}A",
        f"[{datetime.now().strftime('%H:%M:%S')}] 🌡️ 系统温度: {st.session_state.system_status['temperature']:.1f}°C",
        f"[{datetime.now().strftime('%H:%M:%S')}] 🔋 故障状态: {st.session_state.system_status['fault_status']}",
        f"[{datetime.now().strftime('%H:%M:%S')}] ⚡ 输出功率: {st.session_state.motor_data['power']:.1f}W"
    ]

    for message in log_messages:
        st.text(message)

# 底部状态栏
st.divider()

col1, col2, col3 = st.columns(3)

with col1:
    st.info(f"🔧 Skill版本: NS800RT7P65-mcu v1.0")
with col2:
    st.info(f"📊 SDK版本: NS800RT7P65X-SDK-Beta-v0.1.0")
with col3:
    st.info(f"🕒 更新时间: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")

# 自动刷新选项
auto_refresh = st.checkbox("🔄 自动刷新 (1秒)", value=True)

if auto_refresh:
    time.sleep(1)
    st.rerun()