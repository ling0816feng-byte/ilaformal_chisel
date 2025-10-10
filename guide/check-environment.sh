#!/bin/bash

# 环境检查脚本
# 检查 IMDb-Archive 项目构建环境是否正确配置

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# 日志函数
log_info() {
    echo -e "${BLUE}[信息]${NC} $1"
}

log_success() {
    echo -e "${GREEN}[✅成功]${NC} $1"
}

log_warning() {
    echo -e "${YELLOW}[⚠️警告]${NC} $1"
}

log_error() {
    echo -e "${RED}[❌错误]${NC} $1"
}

# 检查命令是否存在
check_command() {
    if command -v $1 &> /dev/null; then
        local version=$($1 --version 2>/dev/null | head -1 || echo "版本信息不可用")
        log_success "$1 已安装 - $version"
        return 0
    else
        log_error "$1 未安装"
        return 1
    fi
}

# 检查文件是否存在
check_file() {
    if [ -f "$1" ]; then
        log_success "文件存在: $1"
        return 0
    else
        log_error "文件不存在: $1"
        return 1
    fi
}

# 检查目录是否存在
check_directory() {
    if [ -d "$1" ]; then
        local count=$(find "$1" -type f | wc -l)
        log_success "目录存在: $1 (包含 $count 个文件)"
        return 0
    else
        log_error "目录不存在: $1"
        return 1
    fi
}

# 主检查函数
main() {
    echo "========================================"
    echo "    IMDb-Archive 环境检查工具"
    echo "========================================"
    echo
    
    local errors=0
    
    # 1. 系统信息
    log_info "=== 系统信息 ==="
    echo "操作系统: $(lsb_release -d | cut -f2-)"
    echo "内核版本: $(uname -r)"
    echo "架构: $(uname -m)"
    echo "内存: $(free -h | grep '^Mem:' | awk '{print $2}')"
    echo
    
    # 2. 基本开发工具
    log_info "=== 基本开发工具 ==="
    check_command cmake || ((errors++))
    check_command gcc || ((errors++))
    check_command g++ || ((errors++))
    check_command make || ((errors++))
    check_command git || ((errors++))
    echo
    
    # 3. Python 环境
    log_info "=== Python 环境 ==="
    check_command python3 || ((errors++))
    if command -v python2 &> /dev/null; then
        log_success "python2 已安装 (用于旧脚本)"
    else
        log_warning "python2 未安装 (某些旧脚本可能需要)"
    fi
    echo
    
    # 4. 依赖库检查
    log_info "=== 依赖库检查 ==="
    
    # Z3 检查
    if check_command z3; then
        if z3 --version | grep -q "Z3"; then
            log_success "Z3 求解器工作正常"
        else
            log_warning "Z3 可能安装有问题"
            ((errors++))
        fi
    else
        ((errors++))
    fi
    
    # Boost 检查
    if ldconfig -p | grep -q libboost; then
        log_success "Boost 库已安装"
    else
        log_error "Boost 库未找到"
        ((errors++))
    fi
    
    # Bison 和 Flex
    check_command bison || ((errors++))
    check_command flex || ((errors++))
    echo
    
    # 5. ILAng 安装检查
    log_info "=== ILAng 安装检查 ==="
    
    # 库文件
    if check_file "/usr/local/lib/libilang.so"; then
        # 检查是否有版本化的符号链接
        if [ -f "/usr/local/lib/libilang.so.1" ]; then
            check_file "/usr/local/lib/libilang.so.1"
        else
            log_info "ILAng 库安装为单一 .so 文件（正常）"
        fi
    else
        ((errors++))
    fi
    
    # 头文件
    check_directory "/usr/local/include/ilang" || ((errors++))
    
    # CMake 配置文件
    check_directory "/usr/local/lib/cmake/ilang" || ((errors++))
    
    # 链接器缓存
    if ldconfig -p | grep -q ilang; then
        log_success "ILAng 库在链接器缓存中"
    else
        log_error "ILAng 库不在链接器缓存中，需要运行 'sudo ldconfig'"
        ((errors++))
    fi
    echo
    
    # 6. 项目结构检查
    log_info "=== 项目结构检查 ==="
    
    SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
    PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
    
    log_info "项目根目录: $PROJECT_ROOT"
    
    # 检查主要目录
    declare -a directories=(
        "$PROJECT_ROOT/tutorials/aes"
        "$PROJECT_ROOT/examples/FIFO-BMC"
        "$PROJECT_ROOT/examples/ALU"
        "$PROJECT_ROOT/cores"
        "$PROJECT_ROOT/accls"
    )
    
    for dir in "${directories[@]}"; do
        check_directory "$dir" || log_warning "可选目录缺失: $dir"
    done
    echo
    
    # 7. 已构建项目检查
    log_info "=== 已构建项目检查 ==="
    
    declare -a executables=(
        "$PROJECT_ROOT/tutorials/aes/build/AESExe|AES教程"
        "$PROJECT_ROOT/examples/FIFO-BMC/build/fifo_bmc|FIFO-BMC"
    )
    
    local built_projects=0
    for exe in "${executables[@]}"; do
        IFS='|' read -ra ADDR <<< "$exe"
        if [ -f "${ADDR[0]}" ]; then
            log_success "已构建: ${ADDR[1]}"
            ((built_projects++))
        else
            log_info "未构建: ${ADDR[1]}"
        fi
    done
    
    echo
    
    # 8. 快速功能测试
    log_info "=== 快速功能测试 ==="
    
    # 测试 Z3
    if printf "(declare-const x Int)\n(assert (> x 0))\n(check-sat)" | z3 -in 2>/dev/null | grep -q "sat"; then
        log_success "Z3 求解器功能正常"
    else
        log_error "Z3 求解器功能异常"
        ((errors++))
    fi
    
    # 测试编译器
    if echo 'int main(){return 0;}' | g++ -x c++ - -o /tmp/test_compile 2>/dev/null; then
        log_success "C++ 编译器功能正常"
        rm -f /tmp/test_compile
    else
        log_error "C++ 编译器功能异常"
        ((errors++))
    fi
    
    # 9. 总结
    echo
    echo "========================================"
    echo "    环境检查总结"
    echo "========================================"
    
    if [ $errors -eq 0 ]; then
        log_success "🎉 环境检查通过! 可以开始构建 IMDb-Archive 项目"
        echo
        log_info "下一步操作:"
        echo "  1. 运行 './guide/build-all-examples.sh' 构建所有示例"
        echo "  2. 或手动构建特定项目"
        echo "  3. 查看 guide/imdb-examples-build.md 了解详细构建说明"
        return 0
    else
        log_error "❌ 发现 $errors 个问题需要解决"
        echo
        log_info "建议操作:"
        echo "  1. 查看 guide/troubleshooting.md 寻找解决方案"
        echo "  2. 按照 guide/build-environment-setup.md 重新设置环境"
        echo "  3. 如果是 ILAng 问题，按照 guide/ilang-build-guide.md 重新构建"
        return 1
    fi
}

# 运行检查
main "$@"