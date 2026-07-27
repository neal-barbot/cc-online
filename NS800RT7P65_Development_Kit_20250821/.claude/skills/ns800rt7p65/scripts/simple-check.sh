#!/bin/bash
# NS800RT7P65项目简单检查脚本

echo "🔍 NS800RT7P65项目检查"
echo "========================"

PROJECT_DIR="${1:-.}"
echo "检查目录: $PROJECT_DIR"

# 1. 检查基本目录结构
echo ""
echo "📁 检查目录结构..."
if [ -d "$PROJECT_DIR/src" ]; then
    echo "✅ src/ 目录存在"
else
    echo "❌ src/ 目录缺失"
fi

if [ -d "$PROJECT_DIR/inc" ]; then
    echo "✅ inc/ 目录存在"
else
    echo "❌ inc/ 目录缺失"
fi

# 2. 检查主程序文件
echo ""
echo "📝 检查主程序文件..."
if [ -f "$PROJECT_DIR/src/main.c" ]; then
    echo "✅ main.c 存在"

    # 检查是否包含NS800RT7P65相关头文件
    if grep -q "NS800RT7P65\|epwm.h\|sdfm.h\|eqep.h" "$PROJECT_DIR/src/main.c"; then
        echo "✅ 包含NS800RT7P65相关头文件"
    else
        echo "⚠️  未找到NS800RT7P65相关头文件"
    fi

    # 检查基础函数调用
    if grep -q "EPWM_set\|SDFM_enable\|EQEP_set" "$PROJECT_DIR/src/main.c"; then
        echo "✅ 包含外设初始化函数"
    else
        echo "⚠️  未找到外设初始化函数"
    fi
else
    echo "❌ main.c 不存在"
fi

# 3. 检查配置文件
echo ""
echo "⚙️  检查配置文件..."
if [ -f "$PROJECT_DIR/*.json" ]; then
    echo "✅ 找到JSON配置文件"
    for config_file in "$PROJECT_DIR"/*.json; do
        echo "  - $(basename "$config_file")"
    done
else
    echo "⚠️  未找到JSON配置文件"
fi

# 4. 检查SDK相关
echo ""
echo "📚 检查SDK..."
if [ -d "$PROJECT_DIR/../SDK" ]; then
    echo "✅ 找到SDK目录"
elif [ -d "$PROJECT_DIR/../../SDK" ]; then
    echo "✅ 找到SDK目录"
else
    echo "⚠️  未找到SDK目录，建议将项目放在SDK附近"
fi

# 5. 检查常见问题
echo ""
echo "🔍 检查常见问题..."
if [ -f "$PROJECT_DIR/src/main.c" ]; then
    # 检查硬编码的魔法数字
    if grep -E "(400000000|200000000)" "$PROJECT_DIR/src/main.c"; then
        echo "⚠️  发现硬编码的时钟频率，建议使用宏定义"
    fi

    # 检查缺少的错误处理
    if grep "EPWM_Init(" "$PROJECT_DIR/src/main.c" | grep -v "if"; then
        echo "⚠️  建议为外设初始化添加错误检查"
    fi
fi

echo ""
echo "========================"
echo "✅ 项目检查完成"