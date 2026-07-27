#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
NS800RT7P65 Agent Skill 执行过程可视化仪表盘
展示Agent Skill的工作流程、组件交互和生成内容
"""

import streamlit as st
import json
import time
import plotly.graph_objects as go
import plotly.express as px
from datetime import datetime
import numpy as np
import pandas as pd
from pathlib import Path

# 页面配置
st.set_page_config(
    page_title="NS800RT7P65 Agent Skill 可视化",
    page_icon="🤖",
    layout="wide",
    initial_sidebar_state="expanded"
)

# 自定义CSS
st.markdown("""
<style>
.skill-header {
    background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
    padding: 20px;
    border-radius: 15px;
    color: white;
    text-align: center;
    margin-bottom: 20px;
}
.component-card {
    background: #f8f9fa;
    padding: 20px;
    border-radius: 10px;
    border-left: 4px solid #007bff;
    margin: 10px 0;
}
.process-step {
    background: #e8f5e8;
    padding: 15px;
    border-radius: 8px;
    margin: 10px 0;
    border-left: 4px solid #28a745;
}
.code-output {
    background: #2d2d2d;
    color: #f8f8f2;
    padding: 15px;
    border-radius: 8px;
    font-family: 'Courier New', monospace;
    font-size: 12px;
    overflow-x: auto;
}
.api-match {
    background: #fff3cd;
    padding: 10px;
    border-radius: 5px;
    border-left: 4px solid #ffc107;
}
.workflow-box {
    background: linear-gradient(135deg, #e3f2fd 0%, #bbdefb 100%);
    padding: 20px;
    border-radius: 10px;
    margin: 15px 0;
}
</style>
""", unsafe_allow_html=True)

# 初始化技能执行状态
if 'skill_execution' not in st.session_state:
    st.session_state.skill_execution = {
        'user_input': '我需要配置NS800RT7P65的三相PMSM电机控制系统',
        'skill_activated': True,
        'current_step': 1,
        'total_steps': 8,
        'start_time': datetime.now(),
        'components_processed': [],
        'apis_matched': 0,
        'files_generated': 0,
        'validation_status': 'pending'
    }

if 'skill_components' not in st.session_state:
    st.session_state.skill_components = [
        {
            'name': 'YAML Frontmatter',
            'status': 'completed',
            'description': '技能元数据配置',
            'keywords': ['NS800RT7P65', 'PMSM', 'motor control', 'FOC'],
            'icon': '📝'
        },
        {
            'name': 'Skill Description',
            'status': 'completed',
            'description': '详细功能描述',
            'features': ['三相逆变器控制', 'SDFM电流采样', 'EQEP编码器', 'eMATH加速'],
            'icon': '📋'
        },
        {
            'name': 'Template Engine',
            'status': 'completed',
            'description': '代码模板生成',
            'template_count': 3,
            'icon': '🔧'
        },
        {
            'name': 'SDK API Matcher',
            'status': 'completed',
            'description': '真实API匹配',
            'apis_matched': 15,
            'icon': '🎯'
        },
        {
            'name': 'Code Generator',
            'status': 'completed',
            'description': 'C代码生成',
            'files_created': 4,
            'icon': '💻'
        },
        {
            'name': 'Project Structure',
            'status': 'completed',
            'description': '项目结构创建',
            'directories': ['src/', 'inc/', 'scripts/', 'templates/'],
            'icon': '📁'
        },
        {
            'name': 'Validation Tool',
            'status': 'completed',
            'description': '验证脚本生成',
            'validation_type': 'project_integrity',
            'icon': '✅'
        },
        {
            'name': 'Documentation',
            'status': 'completed',
            'description': '使用文档生成',
            'docs_created': 2,
            'icon': '📚'
        }
    ]

if 'generated_files' not in st.session_state:
    st.session_state.generated_files = [
        {
            'name': 'pmsm_motor_control.c',
            'type': 'C源文件',
            'size': '8.3KB',
            'lines': 245,
            'description': '完整的PMSM电机控制系统',
            'apis_used': ['EPWM1', 'SDFM1', 'EQEP1', 'eMATH']
        },
        {
            'name': 'motor_parameters.json',
            'type': '配置文件',
            'size': '0.4KB',
            'lines': 15,
            'description': '电机和系统参数配置',
            'parameters': ['pole_pairs', 'max_current', 'pwm_frequency']
        },
        {
            'name': 'simple-check.sh',
            'type': '验证脚本',
            'size': '1.2KB',
            'lines': 35,
            'description': '项目正确性检查工具',
            'checks': ['API使用验证', '目录结构检查', 'SDK匹配验证']
        },
        {
            'name': 'README.md',
            'type': '文档',
            'size': '3.7KB',
            'lines': 120,
            'description': '完整使用指南和开发说明',
            'sections': ['硬件连接', '编译配置', '调试指南', '性能指标']
        }
    ]

def create_skill_workflow_diagram():
    """创建技能工作流程图"""
    fig = go.Figure()

    # 定义工作流程节点
    nodes = [
        {'x': 1, 'y': 5, 'label': '用户输入', 'color': '#e3f2fd'},
        {'x': 3, 'y': 5, 'label': '技能激活', 'color': '#c8e6c9'},
        {'x': 5, 'y': 5, 'label': '关键词匹配', 'color': '#fff3cd'},
        {'x': 7, 'y': 5, 'label': '模板引擎', 'color': '#ffccbc'},
        {'x': 9, 'y': 5, 'label': 'SDK匹配', 'color': '#f8bbd9'},
        {'x': 5, 'y': 3, 'label': '代码生成', 'color': '#e1bee7'},
        {'x': 5, 'y': 1, 'label': '项目创建', 'color': '#c5cae9'},
        {'x': 3, 'y': 1, 'label': '验证测试', 'color': '#b2dfdb'},
        {'x': 1, 'y': 1, 'label': '输出结果', 'color': '#d7ccc8'}
    ]

    # 添加节点
    for i, node in enumerate(nodes):
        fig.add_trace(go.Scatter(
            x=[node['x']], y=[node['y']],
            mode='markers+text',
            marker=dict(size=30, color=node['color']),
            text=node['label'],
            textposition='middle center',
            name=f'步骤{i+1}'
        ))

    # 添加连接线
    connections = [
        {'from': 0, 'to': 1}, {'from': 1, 'to': 2}, {'from': 2, 'to': 3},
        {'from': 3, 'to': 4}, {'from': 4, 'to': 5}, {'from': 5, 'to': 6},
        {'from': 6, 'to': 7}, {'from': 7, 'to': 8}
    ]

    for conn in connections:
        from_node = nodes[conn['from']]
        to_node = nodes[conn['to']]
        fig.add_trace(go.Scatter(
            x=[from_node['x'], to_node['x']],
            y=[from_node['y'], to_node['y']],
            mode='lines',
            line=dict(width=2, color='gray'),
            showlegend=False
        ))

    fig.update_layout(
        title="Agent Skill 执行工作流程",
        xaxis=dict(showgrid=False, zeroline=False, showticklabels=False),
        yaxis=dict(showgrid=False, zeroline=False, showticklabels=False),
        plot_bgcolor='rgba(0,0,0,0)',
        height=400
    )

    return fig

def create_component_status_chart():
    """创建组件状态图表"""
    components = st.session_state.skill_components
    names = [comp['name'] for comp in components]
    statuses = [1 if comp['status'] == 'completed' else 0 for comp in components]
    colors = ['#28a745' if status == 1 else '#dc3545' for status in statuses]

    fig = go.Figure(data=go.Bar(
        x=names,
        y=statuses,
        marker_color=colors,
        text=['✅ 已完成' if s == 1 else '⏳ 处理中' for s in statuses],
        textposition='auto'
    ))

    fig.update_layout(
        title="技能组件执行状态",
        xaxis_title="组件名称",
        yaxis_title="完成状态",
        yaxis=dict(tickvals=[0, 1], ticktext=['未完成', '已完成']),
        height=300
    )

    return fig

def simulate_skill_execution():
    """模拟技能执行过程"""
    if st.session_state.skill_execution['current_step'] <= st.session_state.skill_execution['total_steps']:
        time.sleep(0.5)  # 模拟处理时间
        st.session_state.skill_execution['current_step'] += 1

        # 更新组件状态
        if st.session_state.skill_execution['current_step'] - 1 < len(st.session_state.skill_components):
            current_comp = st.session_state.skill_components[st.session_state.skill_execution['current_step'] - 2]
            current_comp['status'] = 'completed'
            st.session_state.skill_execution['components_processed'].append(current_comp['name'])

# 主界面
st.markdown("""
<div class="skill-header">
    <h1>🤖 NS800RT7P65 Agent Skill 可视化</h1>
    <h2>智能技能执行过程监控</h2>
</div>
""", unsafe_allow_html=True)

# 用户输入显示
col1, col2 = st.columns([3, 1])
with col1:
    st.subheader("👤 用户请求")
    st.markdown(f"""
    <div class="component-card">
        <h4>输入内容</h4>
        <p><strong>{st.session_state.skill_execution['user_input']}</strong></p>
        <small>⏰ 时间: {st.session_state.skill_execution['start_time'].strftime('%Y-%m-%d %H:%M:%S')}</small>
    </div>
    """, unsafe_allow_html=True)

with col2:
    st.subheader("📊 执行进度")
    progress = st.session_state.skill_execution['current_step'] / st.session_state.skill_execution['total_steps']
    st.progress(progress)
    st.write(f"步骤 {st.session_state.skill_execution['current_step']}/{st.session_state.skill_execution['total_steps']}")

# 工作流程图
st.subheader("🔄 技能执行工作流程")
fig_workflow = create_skill_workflow_diagram()
st.plotly_chart(fig_workflow, use_container_width=True)

# 组件执行状态
st.subheader("📈 组件执行状态")
fig_status = create_component_status_chart()
st.plotly_chart(fig_status, use_container_width=True)

# 详细组件信息
st.subheader("🔧 组件执行详情")
col1, col2 = st.columns(2)

with col1:
    st.write("**已处理组件**")
    for component in st.session_state.skill_components:
        if component['status'] == 'completed':
            st.markdown(f"""
            <div class="process-step">
                <h4>{component['icon']} {component['name']}</h4>
                <p>{component['description']}</p>
            </div>
            """, unsafe_allow_html=True)

with col2:
    st.write("**执行统计**")
    stats_data = {
        '指标': ['总组件数', '已完成', '处理中', 'API匹配数', '生成文件数'],
        '数值': [
            len(st.session_state.skill_components),
            sum(1 for c in st.session_state.skill_components if c['status'] == 'completed'),
            sum(1 for c in st.session_state.skill_components if c['status'] != 'completed'),
            sum(c.get('apis_matched', 0) for c in st.session_state.skill_components),
            sum(c.get('files_created', 0) for c in st.session_state.skill_components)
        ]
    }

    df_stats = pd.DataFrame(stats_data)
    st.dataframe(df_stats, hide_index=True)

# 生成的文件详情
st.subheader("📁 生成文件详情")
for file in st.session_state.generated_files:
    with st.expander(f"📄 {file['name']} ({file['type']})"):
        col1, col2, col3, col4 = st.columns(4)
        with col1:
            st.metric("大小", file['size'])
        with col2:
            st.metric("行数", file['lines'])
        with col3:
            st.metric("类型", file['type'])
        with col4:
            st.metric("描述", file['description'])

        if 'apis_used' in file:
            st.write("**使用的API:**", ", ".join(file['apis_used']))
        if 'parameters' in file:
            st.write("**配置参数:**", ", ".join(file['parameters']))
        if 'checks' in file:
            st.write("**验证项目:**", ", ".join(file['checks']))

# API匹配详情
st.subheader("🎯 SDK API 匹配结果")
api_matches = [
    {'api': 'EPWM1->TBCTL', 'description': 'EPWM时基控制', 'status': '✅ 匹配成功'},
    {'api': 'SDFM1->FLT1.CTL0', 'description': 'SDFM滤波器控制', 'status': '✅ 匹配成功'},
    {'api': 'EQEP1->QEPCTL', 'description': 'EQEP编码器控制', 'status': '✅ 匹配成功'},
    {'api': 'EMATH_SinCos', 'description': 'eMATH三角函数', 'status': '✅ 匹配成功'},
    {'api': 'RCC_peripheralClockEnable', 'description': '时钟控制', 'status': '✅ 匹配成功'},
    {'api': 'NVIC_enableIRQ', 'description': '中断使能', 'status': '✅ 匹配成功'}
]

for api in api_matches:
    st.markdown(f"""
    <div class="api-match">
        <h4>{api['api']}</h4>
        <p><strong>功能:</strong> {api['description']} | <strong>状态:</strong> {api['status']}</p>
    </div>
    """, unsafe_allow_html=True)

# 技能特性展示
st.subheader("⚡ 技能核心特性")
features = [
    {
        'title': '🎯 精确关键词匹配',
        'description': '基于NS800RT7P65、PMSM、FOC等关键词自动激活技能',
        'icon': '🔍'
    },
    {
        'title': '📚 真实SDK集成',
        'description': '使用NS800RT7P65X-SDK-Beta-v0.1.0的真实驱动API',
        'icon': '🔧'
    },
    {
        'title': '🏗️ 项目结构生成',
        'description': '自动创建符合工业标准的C/C++项目结构',
        'icon': '📁'
    },
    {
        'title': '✅ 智能验证',
        'description': '集成项目验证工具，确保代码质量和正确性',
        'icon': '🔬'
    },
    {
        'title': '📖 完整文档',
        'description': '自动生成包含使用指南、硬件连接、编译说明的文档',
        'icon': '📚'
    },
    {
        'title': '🚀 即用型输出',
        'description': '生成可直接编译和运行的生产级代码',
        'icon': '⚡'
    }
]

col1, col2 = st.columns(2)
for i, feature in enumerate(features):
    with col1 if i % 2 == 0 else col2:
        st.markdown(f"""
        <div class="workflow-box">
            <h3>{feature['icon']} {feature['title']}</h3>
            <p>{feature['description']}</p>
        </div>
        """, unsafe_allow_html=True)

# 实时日志输出
st.subheader("📝 技能执行日志")
log_container = st.container()

with log_container:
    logs = [
        f"[{datetime.now().strftime('%H:%M:%S')}] 🚀 NS800RT7P65 Agent Skill 开始执行",
        f"[{datetime.now().strftime('%H:%M:%S')}] 📥 接收用户输入: '{st.session_state.skill_execution['user_input']}'",
        f"[{datetime.now().strftime('%H:%M:%S')}] 🎯 关键词匹配成功: NS800RT7P65, PMSM, 电机控制",
        f"[{datetime.now().strftime('%H:%M:%S')}] ⚡ 技能激活: ns800rt7p65-mcu",
        f"[{datetime.now().strftime('%H:%M:%S')}] 📋 YAML Frontmatter 解析完成",
        f"[{datetime.now().strftime('%H:%M:%S')}] 🔧 模板引擎初始化成功",
        f"[{datetime.now().strftime('%H:%M:%S')}] 🎯 SDK API 匹配器启动",
        f"[{datetime.now().strftime('%H:%M:%S')}] 💻 代码生成器开始工作",
        f"[{datetime.now().strftime('%H:%M:%S')}] 📁 项目结构创建完成",
        f"[{datetime.now().strftime('%H:%M:%S')}] ✅ 验证工具生成完成",
        f"[{datetime.now().strftime('%H:%M:%S')}] 📚 文档生成完成",
        f"[{datetime.now().strftime('%H:%M:%S')}] 🎉 NS800RT7P65 Agent Skill 执行完成！"
    ]

    for log in logs:
        st.text(log)

# 模拟执行按钮
if st.button("🔄 重新模拟执行", use_container_width=True):
    st.session_state.skill_execution['current_step'] = 1
    st.session_state.skill_execution['start_time'] = datetime.now()
    st.session_state.skill_execution['components_processed'] = []
    for component in st.session_state.skill_components:
        component['status'] = 'pending'
    st.rerun()

# 自动执行模拟
if st.session_state.skill_execution['current_step'] <= st.session_state.skill_execution['total_steps']:
    simulate_skill_execution()
    time.sleep(1)
    st.rerun()