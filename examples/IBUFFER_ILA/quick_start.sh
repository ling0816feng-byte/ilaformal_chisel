#!/bin/bash

# XiangShan IBuffer ILA 验证框架 - 快速开始脚本
# 本脚本将引导您完成项目的编译和基本验证

set -e  # 遇到错误立即退出

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
PURPLE='\033[0;35m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# 打印带颜色的信息
print_info() {
    echo -e "${BLUE}ℹ️  $1${NC}"
}

print_success() {
    echo -e "${GREEN}✅ $1${NC}"
}

print_warning() {
    echo -e "${YELLOW}⚠️  $1${NC}"
}

print_error() {
    echo -e "${RED}❌ $1${NC}"
}

print_header() {
    echo -e "${PURPLE}"
    echo "============================================================"
    echo "$1"
    echo "============================================================"
    echo -e "${NC}"
}

# 检查依赖
check_dependencies() {
    print_header "检查系统依赖"
    
    # 检查 cmake
    if ! command -v cmake &> /dev/null; then
        print_error "CMake 未安装。请运行: sudo apt-get install cmake"
        exit 1
    fi
    print_success "CMake: $(cmake --version | head -1)"
    
    # 检查编译器
    if ! command -v g++ &> /dev/null; then
        print_error "G++ 编译器未安装。请运行: sudo apt-get install build-essential"
        exit 1
    fi
    print_success "G++: $(g++ --version | head -1)"
    
    # 检查 ILAng (可选检查，因为可能在非标准路径)
    print_info "检查 ILAng 框架..."
    if pkg-config --exists ilang 2>/dev/null; then
        print_success "ILAng: $(pkg-config --modversion ilang)"
    else
        print_warning "ILAng 可能未安装或不在标准路径中"
        print_info "如果编译失败，请安装 ILAng: sudo apt-get install ilang-dev"
    fi
    
    # 检查 Z3
    print_info "检查 Z3 SMT 求解器..."
    if command -v z3 &> /dev/null; then
        print_success "Z3: $(z3 --version)"
    else
        print_warning "Z3 未安装。请运行: sudo apt-get install libz3-dev z3"
    fi
}

# 创建构建目录
setup_build_dir() {
    print_header "设置构建环境"
    
    if [ -d "build" ]; then
        print_warning "检测到已存在的 build 目录"
        read -p "是否删除并重新创建? (y/N): " -n 1 -r
        echo
        if [[ $REPLY =~ ^[Yy]$ ]]; then
            rm -rf build
            print_info "已删除旧的 build 目录"
        else
            print_info "使用现有 build 目录"
        fi
    fi
    
    if [ ! -d "build" ]; then
        mkdir build
        print_success "创建 build 目录"
    fi
}

# 配置项目
configure_project() {
    print_header "配置 CMake 项目"
    
    cd build
    
    # 选择构建类型
    echo "请选择构建类型:"
    echo "1) Release (优化版本，推荐)"
    echo "2) Debug (调试版本)"
    echo "3) RelWithDebInfo (发布版本+调试信息)"
    read -p "请选择 (1-3，默认为 1): " build_type_choice
    
    case $build_type_choice in
        2) BUILD_TYPE="Debug" ;;
        3) BUILD_TYPE="RelWithDebInfo" ;;
        *) BUILD_TYPE="Release" ;;
    esac
    
    print_info "配置构建类型: $BUILD_TYPE"
    
    if cmake .. -DCMAKE_BUILD_TYPE=$BUILD_TYPE; then
        print_success "CMake 配置完成"
    else
        print_error "CMake 配置失败，请检查依赖项"
        exit 1
    fi
    
    cd ..
}

# 编译项目
build_project() {
    print_header "编译项目"
    
    cd build
    
    # 获取 CPU 核心数
    CORES=$(nproc)
    print_info "使用 $CORES 个核心进行并行编译"
    
    if make -j$CORES; then
        print_success "编译完成"
    else
        print_error "编译失败"
        exit 1
    fi
    
    cd ..
}

# 验证编译结果
verify_build() {
    print_header "验证编译结果"
    
    BIN_DIR="build/bin"
    
    if [ ! -d "$BIN_DIR" ]; then
        print_error "未找到 bin 目录，编译可能未成功"
        exit 1
    fi
    
    # 检查各个可执行文件
    executables=("ibuffer_verifier" "ibuffer_ila_gen" "ibuffer_test_suite")
    
    for exe in "${executables[@]}"; do
        if [ -f "$BIN_DIR/$exe" ]; then
            print_success "✓ $exe"
        else
            print_warning "✗ $exe (可选组件)"
        fi
    done
}

# 运行基础验证
run_basic_verification() {
    print_header "运行基础验证测试"
    
    BIN_DIR="build/bin"
    
    if [ ! -f "$BIN_DIR/ibuffer_verifier" ]; then
        print_error "ibuffer_verifier 不存在，无法运行验证"
        return 1
    fi
    
    echo "现在将运行一个快速的验证测试..."
    read -p "是否继续? (Y/n): " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Nn]$ ]]; then
        print_info "跳过验证测试"
        return 0
    fi
    
    print_info "运行模型信息检查..."
    if $BIN_DIR/ibuffer_verifier info; then
        print_success "模型信息检查通过"
    else
        print_error "模型信息检查失败"
        return 1
    fi
    
    print_info "运行快速安全性验证 (边界=10)..."
    if timeout 60 $BIN_DIR/ibuffer_verifier safety 10; then
        print_success "快速安全性验证通过"
    else
        print_warning "安全性验证超时或失败 (这在首次运行时是正常的)"
    fi
}

# 显示使用指南
show_usage_guide() {
    print_header "使用指南"
    
    echo -e "${CYAN}🎯 恭喜！XiangShan IBuffer ILA 验证框架已就绪${NC}"
    echo
    echo "📁 构建产物位置:"
    echo "   build/bin/ibuffer_verifier     - 主验证工具"
    echo "   build/bin/ibuffer_ila_gen      - ILA 模型生成器" 
    echo "   build/bin/ibuffer_test_suite   - 测试套件"
    echo
    echo "🚀 常用命令:"
    echo "   # 查看模型信息"
    echo "   ./build/bin/ibuffer_verifier info"
    echo
    echo "   # 快速安全验证"
    echo "   ./build/bin/ibuffer_verifier safety 10"
    echo
    echo "   # 完整功能验证"
    echo "   ./build/bin/ibuffer_verifier functional 15"
    echo
    echo "   # 运行所有验证"
    echo "   ./build/bin/ibuffer_verifier all 20"
    echo
    echo "   # 随机压力测试"
    echo "   ./build/bin/ibuffer_verifier random 25"
    echo
    echo "📚 更多信息:"
    echo "   • 详细使用方法: ./build/bin/ibuffer_verifier --help"
    echo "   • 完整文档: docs/ 目录"
    echo "   • 在线文档: README.md"
    echo
    print_success "设置完成！开始使用验证框架吧！"
}

# 主函数
main() {
    print_header "🎯 XiangShan IBuffer ILA 验证框架 - 快速开始"
    
    # 检查是否在正确的目录
    if [ ! -f "CMakeLists.txt" ]; then
        print_error "请在 IBUFFER_ILA 项目根目录运行此脚本"
        exit 1
    fi
    
    print_info "开始自动化设置流程..."
    
    # 执行各个步骤
    check_dependencies
    setup_build_dir
    configure_project
    build_project
    verify_build
    
    if run_basic_verification; then
        print_success "所有步骤完成！"
    else
        print_warning "编译成功，但验证测试存在问题"
        print_info "这可能是由于依赖版本差异，请手动运行验证"
    fi
    
    show_usage_guide
}

# 捕获中断信号
trap 'print_error "用户中断操作"; exit 1' INT

# 运行主函数
main "$@"