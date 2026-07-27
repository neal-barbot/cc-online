#!/bin/bash
# NS800RT7P65 PMSM电机控制系统仪表盘启动脚本

echo "🚀 启动NS800RT7P65 PMSM电机控制系统可视化仪表盘"
echo "================================================="

# 检查Python环境
if ! command -v python3 &> /dev/null; then
    echo "❌ Python3 未安装"
    echo "请先安装Python3: brew install python3"
    exit 1
fi

# 检查Streamlit
if ! python3 -c "import streamlit" &> /dev/null; then
    echo "📦 安装Streamlit..."
    pip3 install streamlit plotly numpy pandas
fi

# 检查配置文件
if [ ! -f "motor_parameters.json" ]; then
    echo "⚠️  创建默认配置文件..."
    cat > motor_parameters.json << 'EOF'
{
  "project": {
    "name": "NS800RT7P65_PMSM_Control",
    "description": "三相PMSM电机控制系统",
    "version": "1.0.0"
  },
  "motor": {
    "type": "PMSM",
    "pole_pairs": 4,
    "max_current": 20.0,
    "max_speed": 3000,
    "rated_power": 2000
  },
  "system": {
    "system_clock": 200000000,
    "pwm_frequency": 20000,
    "dc_bus_voltage": 48.0,
    "current_sampling_rate": 10000
  }
}
EOF
    echo "✅ 默认配置文件创建完成"
fi

# 启动Streamlit仪表盘
echo "🚀 启动仪表盘..."
echo "📱 访问地址: http://localhost:8501"
echo "🛑 使用 Ctrl+C 停止服务"
echo ""

python3 ns800rt7p65_dashboard.py