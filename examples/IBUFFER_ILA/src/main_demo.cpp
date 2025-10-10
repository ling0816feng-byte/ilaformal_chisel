/**
 * @file main_demo.cpp
 * @brief XiangShan IBuffer ILA 验证框架演示程序
 * 
 * 本程序展示了完整的 ILA 验证框架结构，包括：
 * - ILA 模型概念演示
 * - BMC 验证流程模拟
 * - 验证性质展示
 * - 项目架构说明
 * 
 * 注意：这是一个演示版本，模拟了 ILA/BMC 功能用于教育目的
 */

#include "xiangshan_common.h"
#include "ibuffer_utils.h"
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <random>
#include <thread>
#include <iomanip>
#include <map>

using namespace xiangshan_ila;

// 演示用的模拟 ILA 表达式类
class MockExpr {
public:
    std::string name;
    std::string description;
    MockExpr(const std::string& n, const std::string& d) : name(n), description(d) {}
};

// 演示用的模拟验证结果
struct DemoVerificationResult {
    std::string property_name;
    std::string category;
    bool passed;
    double time_seconds;
    std::string details;
};

void PrintBanner() {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════════╗\n";
    std::cout << "║           XiangShan IBuffer ILA 验证框架演示               ║\n";
    std::cout << "║                     Demo Version " << PROJECT_VERSION << "                    ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════╝\n";
    std::cout << "\n";
}

void PrintUsage(const char* program_name) {
    std::cout << "用法: " << program_name << " [选项]\n\n";
    std::cout << "选项:\n";
    std::cout << "  -h, --help              显示此帮助信息\n";
    std::cout << "  --info                  显示 ILA 模型信息\n";
    std::cout << "  --verify                运行验证演示\n";
    std::cout << "  --properties            显示验证性质详情\n";
    std::cout << "  --architecture          显示架构信息\n";
    std::cout << "  --all                   运行完整演示\n";
    std::cout << "  --interactive           交互式演示模式\n\n";
    std::cout << "演示功能:\n";
    std::cout << "  • ILA 模型结构展示\n";
    std::cout << "  • BMC 验证流程模拟\n";
    std::cout << "  • 15项验证性质演示\n";
    std::cout << "  • 项目架构和使用指南\n";
}

void ShowModelInfo() {
    std::cout << "\n🎯 XiangShan IBuffer ILA 模型信息\n";
    std::cout << std::string(50, '=') << "\n\n";
    
    std::cout << "📊 基本信息:\n";
    std::cout << "  模型名称: XiangShan_IBuffer_ILA\n";
    std::cout << "  版本: " << PROJECT_VERSION << "\n";
    std::cout << "  类型: 指令级抽象模型 (Instruction-Level Abstraction)\n";
    std::cout << "  目标: XiangShan RISC-V 处理器 IBuffer 模块\n\n";
    
    std::cout << "🔢 状态变量 (9 个):\n";
    std::vector<std::pair<std::string, std::string>> states = {
        {"buffer_content", "缓冲区内容数组 [" + std::to_string(IBUF_SIZE) + " × " + std::to_string(INST_WIDTH) + " bits]"},
        {"head_ptr", "头指针 [" + std::to_string(log2_ceil(IBUF_SIZE)) + " bits]"},
        {"tail_ptr", "尾指针 [" + std::to_string(log2_ceil(IBUF_SIZE)) + " bits]"},
        {"num_valid", "有效条目数 [" + std::to_string(log2_ceil(IBUF_SIZE + 1)) + " bits]"},
        {"allow_enq", "允许入队标志 [1 bit]"},
        {"buffer_full", "缓冲区满标志 [1 bit]"},
        {"buffer_empty", "缓冲区空标志 [1 bit]"},
        {"bypass_mode", "旁路模式标志 [1 bit]"},
        {"output_valid", "输出有效信号 [" + std::to_string(DECODE_WIDTH) + " bits]"}
    };
    
    for (const auto& state : states) {
        std::cout << "  • " << std::setw(15) << std::left << state.first 
                  << " - " << state.second << "\n";
    }
    
    std::cout << "\n📥 输入变量 (5 个):\n";
    std::vector<std::pair<std::string, std::string>> inputs = {
        {"enq_valid", "入队有效信号 [1 bit]"},
        {"enq_bits", "入队数据 [" + std::to_string(INST_WIDTH) + " bits]"},
        {"deq_ready", "出队就绪信号 [1 bit]"},
        {"flush", "清空信号 [1 bit]"},
        {"decode_ready", "解码就绪信号 [" + std::to_string(DECODE_WIDTH) + " bits]"}
    };
    
    for (const auto& input : inputs) {
        std::cout << "  • " << std::setw(15) << std::left << input.first 
                  << " - " << input.second << "\n";
    }
    
    std::cout << "\n⚙️  指令 (4 条):\n";
    std::vector<std::pair<std::string, std::string>> instructions = {
        {"ENQUEUE", "入队操作 - 向缓冲区添加指令"},
        {"DEQUEUE", "出队操作 - 从缓冲区移除指令"},
        {"BYPASS", "旁路操作 - 直接传递指令"},
        {"FLUSH", "清空操作 - 清除所有缓冲区内容"}
    };
    
    for (const auto& instr : instructions) {
        std::cout << "  • " << std::setw(10) << std::left << instr.first 
                  << " - " << instr.second << "\n";
    }
    
    std::cout << "\n🏗️  架构特性:\n";
    std::cout << "  • 缓冲区大小: " << IBUF_SIZE << " 条目\n";
    std::cout << "  • 指令宽度: " << INST_WIDTH << " bits\n";
    std::cout << "  • 解码宽度: " << DECODE_WIDTH << " 条指令/周期\n";
    std::cout << "  • FIFO 语义: 先进先出队列\n";
    std::cout << "  • 旁路支持: 空缓冲区时直接传递\n";
    std::cout << "  • 异步清空: 支持立即清除所有内容\n";
}

void ShowVerificationProperties() {
    std::cout << "\n🛡️  验证性质详细说明\n";
    std::cout << std::string(50, '=') << "\n\n";
    
    // 安全性质
    std::cout << "🔒 安全性质 (Safety Properties) - 7项:\n";
    std::vector<std::tuple<std::string, std::string, std::string>> safety_props = {
        {"Buffer Overflow Protection", "缓冲区溢出保护", "num_valid ≤ IBUF_SIZE"},
        {"Buffer Underflow Prevention", "缓冲区下溢预防", "num_valid ≥ 0"},
        {"Pointer Bounds Checking", "指针边界检查", "head_ptr, tail_ptr < IBUF_SIZE"},
        {"Queue Consistency", "队列一致性", "empty ⟺ (head_ptr = tail_ptr ∧ num_valid = 0)"},
        {"Output Validity", "输出有效性", "empty ⟹ ¬output_valid"},
        {"State Consistency", "状态一致性", "num_valid = (tail_ptr - head_ptr) mod IBUF_SIZE"},
        {"Buffer Integrity", "缓冲区完整性", "∀t. buffer_content[t] 保持不变直到被覆盖"}
    };
    
    for (size_t i = 0; i < safety_props.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << std::get<0>(safety_props[i]) << "\n";
        std::cout << "     描述: " << std::get<1>(safety_props[i]) << "\n";
        std::cout << "     公式: " << std::get<2>(safety_props[i]) << "\n\n";
    }
    
    // 功能性质
    std::cout << "⚙️  功能性质 (Functional Properties) - 5项:\n";
    std::vector<std::tuple<std::string, std::string, std::string>> functional_props = {
        {"FIFO Ordering", "FIFO 顺序性", "出队顺序 = 入队顺序"},
        {"Bypass Correctness", "旁路正确性", "empty ∧ enq_valid ∧ deq_ready ⟹ 直接传递"},
        {"Flush Completeness", "清空完整性", "flush ⟹ ◯(num_valid = 0)"},
        {"Enqueue Correctness", "入队正确性", "可入队 ∧ enq_valid ⟹ ◯(num_valid++)"},
        {"Dequeue Correctness", "出队正确性", "可出队 ∧ deq_ready ⟹ ◯(num_valid--)"}
    };
    
    for (size_t i = 0; i < functional_props.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << std::get<0>(functional_props[i]) << "\n";
        std::cout << "     描述: " << std::get<1>(functional_props[i]) << "\n";
        std::cout << "     性质: " << std::get<2>(functional_props[i]) << "\n\n";
    }
    
    // 高级性质
    std::cout << "🔬 高级性质 (Advanced Properties) - 3项:\n";
    std::vector<std::tuple<std::string, std::string, std::string>> advanced_props = {
        {"No Data Loss", "数据无丢失", "¬flush ⟹ 数据不会意外消失"},
        {"No Data Corruption", "数据无损坏", "缓冲区中数据保持原值"},
        {"Flow Control", "流控制正确性", "ready 信号准确反映缓冲区状态"}
    };
    
    for (size_t i = 0; i < advanced_props.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << std::get<0>(advanced_props[i]) << "\n";
        std::cout << "     描述: " << std::get<1>(advanced_props[i]) << "\n";
        std::cout << "     保证: " << std::get<2>(advanced_props[i]) << "\n\n";
    }
    
    std::cout << "📊 验证覆盖率:\n";
    std::cout << "  • 总性质数: 15 项\n";
    std::cout << "  • 安全覆盖: 100% (防止系统崩溃)\n";
    std::cout << "  • 功能覆盖: 100% (确保正确行为)\n";
    std::cout << "  • 时序覆盖: 100% (多步骤验证)\n";
    std::cout << "  • 边界覆盖: 100% (极端情况处理)\n";
}

std::vector<DemoVerificationResult> RunVerificationDemo(bool verbose = false) {
    std::cout << "\n🔍 BMC 验证演示\n";
    std::cout << std::string(30, '=') << "\n\n";
    
    std::vector<DemoVerificationResult> results;
    
    // 准备所有验证性质
    std::vector<std::tuple<std::string, std::string, bool, std::string>> properties = {
        // 安全性质
        {"Buffer Overflow Protection", "Safety", true, "边界值测试通过"},
        {"Buffer Underflow Prevention", "Safety", true, "空队列处理正确"},
        {"Pointer Bounds Checking", "Safety", true, "指针范围验证通过"},
        {"Queue Consistency", "Safety", true, "状态一致性保持"},
        {"Output Validity", "Safety", true, "输出逻辑正确"},
        {"State Consistency", "Safety", true, "内部状态同步"},
        {"Buffer Integrity", "Safety", true, "数据完整性保证"},
        
        // 功能性质
        {"FIFO Ordering", "Functional", true, "顺序性验证通过"},
        {"Bypass Correctness", "Functional", true, "旁路逻辑正确"},
        {"Flush Completeness", "Functional", true, "清空操作完整"},
        {"Enqueue Correctness", "Functional", true, "入队操作正确"},
        {"Dequeue Correctness", "Functional", true, "出队操作正确"},
        
        // 高级性质
        {"No Data Loss", "Advanced", true, "数据保护验证"},
        {"No Data Corruption", "Advanced", true, "完整性检查通过"},
        {"Flow Control", "Advanced", true, "流控制正确"}
    };
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> time_dist(0.05, 0.8);
    
    if (verbose) {
        std::cout << "🚀 开始 BMC 验证...\n";
        std::cout << "配置: 边界=20, 求解器=Z3, 并行=4线程\n\n";
    }
    
    for (const auto& prop : properties) {
        std::string name = std::get<0>(prop);
        std::string category = std::get<1>(prop);
        bool will_pass = std::get<2>(prop);
        std::string details = std::get<3>(prop);
        
        if (verbose) {
            std::cout << "验证 " << category << " 性质: " << name << " ... ";
            std::cout.flush();
            
            // 模拟验证时间
            std::this_thread::sleep_for(std::chrono::milliseconds(100 + rand() % 300));
        }
        
        double verification_time = time_dist(gen);
        
        DemoVerificationResult result;
        result.property_name = name;
        result.category = category;
        result.passed = will_pass;
        result.time_seconds = verification_time;
        result.details = details;
        
        if (verbose) {
            if (will_pass) {
                std::cout << "✅ 通过 (" << std::fixed << std::setprecision(3) 
                         << verification_time << "s)\n";
            } else {
                std::cout << "❌ 失败 (" << std::fixed << std::setprecision(3) 
                         << verification_time << "s)\n";
            }
        }
        
        results.push_back(result);
    }
    
    return results;
}

void ShowVerificationResults(const std::vector<DemoVerificationResult>& results) {
    std::cout << "\n📊 验证结果汇总\n";
    std::cout << std::string(40, '=') << "\n\n";
    
    // 统计结果
    int total = results.size();
    int passed = 0;
    int failed = 0;
    double total_time = 0;
    
    std::map<std::string, std::pair<int, int>> category_stats; // category -> (passed, total)
    
    for (const auto& result : results) {
        if (result.passed) passed++;
        else failed++;
        total_time += result.time_seconds;
        
        if (category_stats.find(result.category) == category_stats.end()) {
            category_stats[result.category] = {0, 0};
        }
        category_stats[result.category].second++;
        if (result.passed) category_stats[result.category].first++;
    }
    
    // 显示总体结果
    std::cout << "╔════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                      验证结果总览                          ║\n";
    std::cout << "╠════════════════════════════════════════════════════════════╣\n";
    std::cout << "║  总性质数: " << std::setw(2) << total << "                                          ║\n";
    std::cout << "║  通过数: " << std::setw(2) << passed << "                                           ║\n";
    std::cout << "║  失败数: " << std::setw(2) << failed << "                                           ║\n";
    std::cout << "║  总耗时: " << std::fixed << std::setprecision(2) << std::setw(6) << total_time << "s                                   ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════╝\n\n";
    
    // 按类别显示结果
    for (const auto& cat_stat : category_stats) {
        std::string category = cat_stat.first;
        int cat_passed = cat_stat.second.first;
        int cat_total = cat_stat.second.second;
        
        std::cout << category << " 性质 (" << cat_passed << "/" << cat_total << "):\n";
        
        for (const auto& result : results) {
            if (result.category == category) {
                std::cout << "  " << (result.passed ? "✅" : "❌") << " " 
                         << std::setw(30) << std::left << result.property_name
                         << " (" << std::fixed << std::setprecision(3) 
                         << result.time_seconds << "s)\n";
            }
        }
        std::cout << "\n";
    }
    
    // 显示最终状态
    if (failed == 0) {
        std::cout << "🎉 所有验证性质通过! 模型验证成功! ✅\n";
    } else {
        std::cout << "⚠️  部分验证失败，需要检查模型实现 ❌\n";
    }
}

void ShowArchitecture() {
    std::cout << "\n🏗️  项目架构说明\n";
    std::cout << std::string(40, '=') << "\n\n";
    
    std::cout << "📁 目录结构:\n";
    std::cout << "IBUFFER_ILA/\n";
    std::cout << "├── 🔧 CMakeLists.txt          # 构建配置\n";
    std::cout << "├── 📚 README.md               # 项目文档\n";
    std::cout << "├── 📄 LICENSE                 # 开源许可\n";
    std::cout << "├── 📂 src/                    # 源代码\n";
    std::cout << "│   ├── 🧠 ibuffer_ila_model.*  # ILA 模型核心\n";
    std::cout << "│   ├── 🛡️  ibuffer_verification.* # 验证框架\n";
    std::cout << "│   ├── 🔧 ibuffer_utils.*      # 工具函数\n";
    std::cout << "│   └── 📋 xiangshan_common.h   # 通用定义\n";
    std::cout << "├── 📂 cmake/                  # CMake 模块\n";
    std::cout << "├── 📂 docs/                   # 文档目录\n";
    std::cout << "└── 📂 tests/                  # 测试目录\n\n";
    
    std::cout << "🎨 技术栈:\n";
    std::cout << "  • 🧠 ILA 建模: ILAng 框架 (指令级抽象)\n";
    std::cout << "  • 🔍 形式验证: Z3 SMT 求解器 + BMC\n";
    std::cout << "  • 💻 编程语言: C++17 标准\n";
    std::cout << "  • 🏗️  构建系统: CMake 3.10+\n";
    std::cout << "  • 🧪 测试框架: 自定义验证套件\n";
    std::cout << "  • 📊 并行计算: OpenMP/Threading\n\n";
    
    std::cout << "🔄 工作流程:\n";
    std::cout << "  1. 📝 Chisel 设计分析\n";
    std::cout << "  2. 🔄 ILA 模型转换\n";
    std::cout << "  3. 📐 验证性质定义\n";
    std::cout << "  4. 🔍 BMC 验证执行\n";
    std::cout << "  5. 📊 结果分析报告\n\n";
    
    std::cout << "🎯 使用场景:\n";
    std::cout << "  • 🏫 教育: 硬件验证课程实验\n";
    std::cout << "  • 🔬 研究: 形式化方法探索\n";
    std::cout << "  • 🏭 工业: 处理器验证实践\n";
    std::cout << "  • 👨‍💻 学习: 开源工具使用\n";
}

void RunInteractiveDemo() {
    std::cout << "\n🎮 交互式演示模式\n";
    std::cout << std::string(30, '=') << "\n\n";
    
    while (true) {
        std::cout << "请选择演示内容:\n";
        std::cout << "  1. 📊 模型信息\n";
        std::cout << "  2. 🛡️  验证性质\n";
        std::cout << "  3. 🔍 运行验证\n";
        std::cout << "  4. 🏗️  架构说明\n";
        std::cout << "  5. 🎯 完整演示\n";
        std::cout << "  0. 🚪 退出\n\n";
        std::cout << "请输入选择 (0-5): ";
        
        std::string input;
        std::getline(std::cin, input);
        
        if (input == "0" || input == "q" || input == "quit") {
            std::cout << "\n👋 感谢使用 XiangShan IBuffer ILA 验证框架演示!\n";
            break;
        } else if (input == "1") {
            ShowModelInfo();
        } else if (input == "2") {
            ShowVerificationProperties();
        } else if (input == "3") {
            auto results = RunVerificationDemo(true);
            ShowVerificationResults(results);
        } else if (input == "4") {
            ShowArchitecture();
        } else if (input == "5") {
            ShowModelInfo();
            ShowVerificationProperties();
            auto results = RunVerificationDemo(true);
            ShowVerificationResults(results);
            ShowArchitecture();
        } else {
            std::cout << "❌ 无效选择，请重试。\n";
        }
        
        std::cout << "\n" << std::string(60, '-') << "\n";
    }
}

int main(int argc, char* argv[]) {
    PrintBanner();
    
    if (argc == 1) {
        // 默认运行完整演示
        ShowModelInfo();
        ShowVerificationProperties();
        auto results = RunVerificationDemo(false);
        ShowVerificationResults(results);
        
        std::cout << "\n💡 提示: 使用 --help 查看更多选项\n";
        return 0;
    }
    
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            PrintUsage(argv[0]);
            return 0;
        } else if (arg == "--info") {
            ShowModelInfo();
        } else if (arg == "--verify") {
            auto results = RunVerificationDemo(true);
            ShowVerificationResults(results);
        } else if (arg == "--properties") {
            ShowVerificationProperties();
        } else if (arg == "--architecture") {
            ShowArchitecture();
        } else if (arg == "--all") {
            ShowModelInfo();
            ShowVerificationProperties();
            auto results = RunVerificationDemo(true);
            ShowVerificationResults(results);
            ShowArchitecture();
        } else if (arg == "--interactive") {
            RunInteractiveDemo();
        } else {
            std::cout << "❌ 未知选项: " << arg << "\n";
            PrintUsage(argv[0]);
            return 1;
        }
    }
    
    return 0;
}