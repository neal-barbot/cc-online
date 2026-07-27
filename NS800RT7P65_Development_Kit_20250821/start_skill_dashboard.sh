#!/bin/bash
# NS800RT7P65 Agent Skill 执行过程可视化仪表盘启动脚本

echo "🤖 启动NS800RT7P65 Agent Skill 可视化仪表盘"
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

# 关闭可能占用端口的进程
echo "🔧 检查并清理端口占用..."
lsof -ti:8502 | xargs kill -9 2>/dev/null || echo "端口8502未被占用"

# 启动Streamlit仪表盘
echo "🚀 启动Skill过程可视化仪表盘..."
echo "📱 访问地址: http://localhost:8502"
echo "🛑 使用 Ctrl+C 停止服务"
echo ""

python3 -m streamlit run skill_process_dashboard.py --server.port 8502 --server.headless true