#!/bin/bash

# IMDb-Archive 项目自动化构建脚本
# 版本: 1.0
# 作者: 基于今日构建经验创建
# 用途: 自动构建 IMDb 项目的主要示例

set -e  # 遇到错误时立即退出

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
    echo -e "${GREEN}[成功]${NC} $1"
}

log_warning() {
    echo -e "${YELLOW}[警告]${NC} $1"
}

log_error() {
    echo -e "${RED}[错误]${NC} $1"
}

# 检查命令是否存在
check_command() {
    if ! command -v $1 &> /dev/null; then
        log_error "$1 命令未找到，请先安装相关依赖"
        return 1
    fi
    return 0
}

# 环境检查函数
check_environment() {
    log_info "检查构建环境..."
    
    # 检查基本命令
    check_command cmake || return 1
    check_command gcc || return 1
    check_command g++ || return 1
    
    # 检查 ILAng 安装
    if [ ! -f "/usr/local/lib/libilang.so" ]; then
        log_error "ILAng 库未安装，请先完成 ILAng 构建"
        return 1
    fi
    
    if [ ! -d "/usr/local/include/ilang" ]; then
        log_error "ILAng 头文件未安装，请先完成 ILAng 安装"
        return 1
    fi
    
    log_success "环境检查通过"
    return 0
}

# 构建单个项目
build_project() {
    local project_path=$1
    local project_name=$2
    
    if [ ! -d "$project_path" ]; then
        log_warning "项目路径不存在: $project_path"
        return 1
    fi
    
    log_info "构建 $project_name..."
    
    cd "$project_path"
    
    # 创建并进入构建目录
    mkdir -p build
    cd build
    
    # 配置项目
    if ! cmake .. -DCMAKE_PREFIX_PATH=/usr/local; then
        log_error "CMake 配置失败: $project_name"
        return 1
    fi
    
    # 编译项目
    if ! make -j2; then
        log_error "编译失败: $project_name"
        return 1
    fi
    
    log_success "$project_name 构建完成"
    return 0
}

# 测试可执行文件
test_executable() {
    local exe_path=$1
    local test_args=$2
    local project_name=$3
    
    if [ ! -f "$exe_path" ]; then
        log_warning "$project_name 可执行文件不存在: $exe_path"
        return 1
    fi
    
    log_info "测试 $project_name..."
    
    cd "$(dirname "$exe_path")"
    
    # 运行测试（设置超时防止卡死）
    if timeout 60s "$exe_path" $test_args > /dev/null 2>&1; then
        log_success "$project_name 测试通过"
        return 0
    else
        local exit_code=$?
        if [ $exit_code -eq 124 ]; then
            log_warning "$project_name 测试超时（可能正常，某些验证需要较长时间）"
        else
            log_warning "$project_name 测试失败（退出码: $exit_code）"
        fi
        return 1
    fi
}

# 主函数
main() {
    log_info "开始 IMDb-Archive 项目自动化构建"
    
    # 获取项目根目录
    SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
    PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
    
    log_info "项目根目录: $PROJECT_ROOT"
    
    # 环境检查
    if ! check_environment; then
        log_error "环境检查失败，构建中止"
        exit 1
    fi
    
    # 定义要构建的项目
    declare -a projects=(
        "$PROJECT_ROOT/tutorials/aes|AES教程"
        "$PROJECT_ROOT/examples/FIFO-BMC|FIFO-BMC"
        "$PROJECT_ROOT/examples/ALU|ALU示例"
        "$PROJECT_ROOT/uncores/lmac|LMAC以太网控制器"
    )
    
    # 构建统计
    local total_projects=${#projects[@]}
    local successful_builds=0
    local failed_builds=0
    
    # 构建所有项目
    for project in "${projects[@]}"; do
        IFS='|' read -ra ADDR <<< "$project"
        local path="${ADDR[0]}"
        local name="${ADDR[1]}"
        
        if build_project "$path" "$name"; then
            ((successful_builds++))
        else
            ((failed_builds++))
        fi
        
        echo  # 空行分隔
    done
    
    # 测试主要可执行文件
    log_info "开始功能测试..."
    
    declare -a tests=(
        "$PROJECT_ROOT/tutorials/aes/build/AESExe|Solver=Z3|AES教程"
        "$PROJECT_ROOT/examples/FIFO-BMC/build/fifo_bmc|5|FIFO-BMC"
    )
    
    local successful_tests=0
    
    for test in "${tests[@]}"; do
        IFS='|' read -ra ADDR <<< "$test"
        local exe_path="${ADDR[0]}"
        local args="${ADDR[1]}"
        local name="${ADDR[2]}"
        
        if test_executable "$exe_path" "$args" "$name"; then
            ((successful_tests++))
        fi
    done
    
    # 构建总结
    echo
    log_info "================ 构建总结 ================"
    log_info "项目总数: $total_projects"
    log_success "构建成功: $successful_builds"
    [ $failed_builds -gt 0 ] && log_error "构建失败: $failed_builds" || log_info "构建失败: 0"
    log_success "测试通过: $successful_tests"
    
    if [ $failed_builds -eq 0 ]; then
        log_success "🎉 所有项目构建成功!"
        return 0
    else
        log_warning "⚠️  部分项目构建失败，请检查错误信息"
        return 1
    fi
}

# 显示帮助信息
show_help() {
    echo "IMDb-Archive 自动化构建脚本"
    echo
    echo "用法: $0 [选项]"
    echo
    echo "选项:"
    echo "  -h, --help     显示此帮助信息"
    echo "  -c, --check    仅进行环境检查"
    echo "  -t, --test     仅运行测试（跳过构建）"
    echo
    echo "示例:"
    echo "  $0              # 完整构建和测试"
    echo "  $0 --check     # 仅检查环境"
    echo "  $0 --test      # 仅运行测试"
}

# 参数处理
case "${1:-}" in
    -h|--help)
        show_help
        exit 0
        ;;
    -c|--check)
        check_environment
        exit $?
        ;;
    -t|--test)
        # 仅运行测试逻辑
        log_info "仅运行测试..."
        PROJECT_ROOT="$(dirname "$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)")"
        
        declare -a tests=(
            "$PROJECT_ROOT/tutorials/aes/build/AESExe|Solver=Z3|AES教程"
            "$PROJECT_ROOT/examples/FIFO-BMC/build/fifo_bmc|5|FIFO-BMC"
        )
        
        successful_tests=0
        for test in "${tests[@]}"; do
            IFS='|' read -ra ADDR <<< "$test"
            if test_executable "${ADDR[0]}" "${ADDR[1]}" "${ADDR[2]}"; then
                ((successful_tests++))
            fi
        done
        
        log_info "测试完成，通过: $successful_tests/${#tests[@]}"
        exit 0
        ;;
    "")
        # 没有参数，运行主函数
        main
        exit $?
        ;;
    *)
        log_error "未知参数: $1"
        echo "使用 -h 或 --help 查看帮助信息"
        exit 1
        ;;
esac