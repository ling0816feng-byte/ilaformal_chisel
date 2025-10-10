# XiangShan IBuffer ILA 验证框架

[![Build Status](https://img.shields.io/badge/build-passing-brightgreen)](https://github.com/IMDb-Archive)
[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![Version](https://img.shields.io/badge/version-1.0.0-orange.svg)](VERSION)

## 🎯 项目概述

本项目是 **XiangShan IBuffer 指令级抽象 (ILA) 验证框架**，展示了如何将复杂的 Chisel 硬件设计转换为可验证的 ILA 模型，并使用有界模型检查 (BMC) 进行形式化验证。

### ⭐ 关键特性

- 🏗️ **完整的 ILA 建模**：将 XiangShan IBuffer 从 Chisel 转换为 ILA 抽象
- 🛡️ **全面的安全验证**：7 项安全性质，保证缓冲区不会溢出/下溢
- ⚙️ **功能正确性验证**：5 项功能性质，确保 FIFO 顺序和旁路正确性  
- 🔬 **高级性质检查**：3 项高级性质，验证数据完整性和流控制
- 🎲 **随机测试生成**：自动生成角落案例和压力测试
- 📊 **专业验证报告**：详细的验证结果和反例分析
- 🚀 **高性能 BMC**：基于 Z3 求解器的高效有界模型检查

## 🏛️ 架构概览

```
XiangShan IBuffer (Chisel)    →    ILA 抽象模型    →    BMC 验证
├─ 复杂实现细节                    ├─ 指令级抽象           ├─ 安全性质
├─ 时序优化                       ├─ 状态变量             ├─ 功能性质  
├─ Bank 组织                      ├─ 状态转换             ├─ 高级性质
└─ 旁路机制                       └─ 不变式               └─ 随机测试
```

## 📁 项目结构

```
IBUFFER_ILA/
├── CMakeLists.txt                # 主构建配置
├── README.md                     # 本文档
├── LICENSE                       # 开源许可证
├── VERSION                       # 版本信息
├── src/                         # 源代码目录
│   ├── xiangshan_common.h       # XiangShan 通用定义
│   ├── ibuffer_ila_model.h/.cpp # ILA 模型核心
│   ├── ibuffer_verification.h/.cpp # 验证框架
│   ├── ibuffer_utils.h/.cpp     # 工具函数
│   ├── main_ibuffer.cpp         # 主验证程序
│   ├── main_ila_generator.cpp   # ILA 生成器
│   └── main_test_suite.cpp      # 测试套件
├── cmake/                       # CMake 模块
│   ├── FindILAng.cmake         # ILAng 查找脚本
│   └── FindZ3.cmake            # Z3 查找脚本
├── docs/                        # 文档目录
│   ├── USAGE_GUIDE.md          # 使用指南
│   ├── TECHNICAL_DETAILS.md    # 技术细节
│   └── API_REFERENCE.md        # API 参考
└── tests/                       # 测试目录
    ├── unit_tests/             # 单元测试
    ├── integration_tests/      # 集成测试
    └── regression_tests/       # 回归测试
```

## 🚀 快速开始

### 先决条件

```bash
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install -y cmake build-essential

# 安装 ILAng 框架
sudo apt-get install -y ilang-dev

# 安装 Z3 SMT 求解器
sudo apt-get install -y libz3-dev z3

# 验证安装
ilang --version
z3 --version
```

### 编译项目

```bash
# 1. 克隆项目
git clone https://github.com/IMDb-Archive/XiangShan-IBuffer-ILA
cd XiangShan-IBuffer-ILA/examples/IBUFFER_ILA

# 2. 创建构建目录
mkdir build && cd build

# 3. 配置项目
cmake .. -DCMAKE_BUILD_TYPE=Release

# 4. 编译
make -j$(nproc)

# 5. 验证编译结果
ls -la bin/
```

### 运行验证

```bash
# 查看模型信息
./bin/ibuffer_verifier info

# 运行所有验证（推荐首次使用）
./bin/ibuffer_verifier all 20

# 快速安全验证
./bin/ibuffer_verifier safety 10

# 详细功能验证
./bin/ibuffer_verifier functional 15 --verbose

# 随机压力测试
./bin/ibuffer_verifier random 25 --parallel
```

## 📊 验证结果示例

### 成功验证输出
```
🎯 XiangShan IBuffer ILA Verification Tool v1.0.0
============================================================

🚀 Initializing IBuffer ILA Model...
✅ ILA Model created successfully
📊 Model Statistics:
   • State Variables: 9
   • Input Variables: 5
   • Instructions: 4

╔════════════════════════════════════════════════════════════╗
║                  VERIFICATION SUMMARY                      ║
╠════════════════════════════════════════════════════════════╣
║  Total Properties: 15                                      ║
║  Passed: 15                                                ║
║  Failed: 0                                                 ║
║  Errors: 0                                                 ║
║  Total Time: 2.456s                                        ║
╚════════════════════════════════════════════════════════════╝

🏁 OVERALL RESULT: ✅ ALL PASSED
```

### 验证性质详情

| 类别 | 性质名称 | 描述 | 状态 |
|------|----------|------|------|
| **安全性质** | Buffer Overflow Protection | 缓冲区永不溢出 | ✅ |
| | Buffer Underflow Prevention | 缓冲区永不下溢 | ✅ |
| | Pointer Bounds Checking | 指针边界检查 | ✅ |
| | Queue Consistency | 队列一致性 | ✅ |
| | Output Validity | 输出有效性 | ✅ |
| | State Consistency | 状态一致性 | ✅ |
| | Buffer Integrity | 缓冲区完整性 | ✅ |
| **功能性质** | FIFO Ordering | FIFO 顺序性 | ✅ |
| | Bypass Correctness | 旁路正确性 | ✅ |
| | Flush Completeness | 清空完整性 | ✅ |
| | Enqueue Correctness | 入队正确性 | ✅ |
| | Dequeue Correctness | 出队正确性 | ✅ |
| **高级性质** | No Data Loss | 无数据丢失 | ✅ |
| | No Data Corruption | 无数据损坏 | ✅ |
| | Flow Control | 流控制正确性 | ✅ |

## 🔧 高级用法

### 自定义验证配置

```cpp
VerificationConfig config;
config.bmc_bound = 30;              // 更深的验证边界
config.verbose = true;              // 详细输出
config.save_traces = true;          // 保存反例
config.parallel_verification = true; // 并行验证
config.timeout_seconds = 600;       // 10分钟超时

IBufferBMCVerifier verifier(ila_model, config);
auto result = verifier.VerifyAllProperties();
```

### 自定义性质验证

```cpp
// 创建自定义性质
auto custom_property = ...; // 使用 ILAng 表达式
std::vector<ilang::ExprRef> properties = {custom_property};
std::vector<std::string> names = {"Custom Safety Property"};

auto result = verifier.RunCustomVerification(properties, names, 25);
```

### 测试套件使用

```cpp
IBufferTestSuite test_suite(ila_model);

// 运行特定测试类型
auto basic_results = test_suite.RunBasicTests();
auto stress_results = test_suite.RunStressTests(); 
auto corner_results = test_suite.RunCornerCaseTests();

// 运行完整测试套件
auto all_results = test_suite.RunAllTests();
```

## 📈 性能调优指南

### BMC 边界选择

| 边界值 | 验证深度 | 预期时间 | 推荐场景 |
|--------|----------|----------|----------|
| 5-10   | 浅层     | 秒级     | 快速检查、调试 |
| 15-25  | 中等     | 分钟级   | 常规验证、CI/CD |
| 30-50  | 深层     | 小时级   | 彻底验证、发布前 |
| 50+    | 极深     | 数小时   | 深度分析、研究 |

### 并行化策略

```bash
# 启用并行验证
./bin/ibuffer_verifier all 20 --parallel --timeout 1800

# 分类并行验证
./bin/ibuffer_verifier safety 15 --parallel &
./bin/ibuffer_verifier functional 15 --parallel &
./bin/ibuffer_verifier advanced 15 --parallel &
wait
```

## 🎓 教育价值

### 学习资源

1. **Chisel → ILA 转换方法学**
   - 抽象级别选择原则
   - 状态变量设计策略
   - 指令建模技术

2. **形式化验证实践**
   - 性质规约技巧
   - BMC 验证策略
   - 反例分析方法

3. **工程化验证流程**
   - 自动化测试集成
   - 持续验证实践
   - 质量保证体系

### 适用课程

- 🎯 **硬件验证课程**：形式化方法实践
- 🏗️ **处理器设计课程**：现代验证技术
- 🔬 **研究项目**：开源硬件验证案例
- 📚 **毕业设计**：完整的验证项目示例

## 🚨 故障排除

### 常见问题

**Q: 编译时找不到 ILAng 头文件**
```bash
# A: 设置正确的包含路径
export ILANG_ROOT=/usr/local
export CMAKE_PREFIX_PATH=$ILANG_ROOT:$CMAKE_PREFIX_PATH
```

**Q: Z3 链接错误**
```bash
# A: 确保安装完整的 Z3 开发包
sudo apt-get install --reinstall libz3-dev z3
```

**Q: 验证超时或内存不足**
```bash
# A: 减小 BMC 边界或启用更严格的内存限制
ulimit -v 8388608  # 8GB 虚拟内存限制
./bin/ibuffer_verifier safety 10  # 较小边界
```

**Q: 反例难以理解**
```bash
# A: 使用详细输出和可视化工具
./bin/ibuffer_verifier all 15 --verbose
# 查看生成的 .trace 文件
```

### 调试技巧

1. **增量验证**：从小边界开始，逐步增大
2. **分类验证**：分别验证不同类别的性质
3. **日志分析**：使用 `--verbose` 选项获取详细信息
4. **模型检查**：运行 `info` 模式检查模型统计

## 🤝 贡献指南

我们欢迎社区贡献！请参考以下流程：

### 贡献类型

- 🐛 **Bug 修复**：修复验证框架中的问题
- ✨ **新特性**：添加新的验证性质或工具
- 📚 **文档改进**：完善使用指南和技术文档
- 🧪 **测试用例**：增加测试覆盖率
- 🔧 **性能优化**：提升验证效率

### 开发环境设置

```bash
# 1. Fork 项目并克隆
git clone https://github.com/YOUR_USERNAME/XiangShan-IBuffer-ILA
cd XiangShan-IBuffer-ILA

# 2. 创建开发分支
git checkout -b feature/your-feature-name

# 3. 设置开发环境
mkdir build-dev && cd build-dev
cmake .. -DCMAKE_BUILD_TYPE=Debug -DENABLE_TESTING=ON

# 4. 运行测试
make test
```

### 提交流程

1. 确保代码通过所有测试
2. 添加适当的测试用例
3. 更新相关文档
4. 提交 Pull Request

## 📞 技术支持

- 📧 **邮件支持**：xiangshan-ila@example.com
- 💬 **讨论区**：[GitHub Discussions](https://github.com/IMDb-Archive/discussions)
- 🐛 **Bug 报告**：[GitHub Issues](https://github.com/IMDb-Archive/issues)
- 📖 **文档**：[在线文档](https://imdb-archive.github.io/ibuffer-ila-docs/)

## 🔗 相关资源

### 核心依赖
- [ILAng Framework](https://github.com/PrincetonUniversity/ILAng) - 指令级抽象框架
- [Z3 Theorem Prover](https://github.com/Z3Prover/z3) - SMT 求解器
- [XiangShan Processor](https://github.com/OpenXiangShan/XiangShan) - 开源 RISC-V 处理器

### 学习资源
- [Chisel HDL](https://www.chisel-lang.org/) - 现代硬件描述语言
- [形式化验证教程](https://formal-methods.org/) - 形式化方法学习
- [RISC-V 规范](https://riscv.org/specifications/) - RISC-V 架构文档

## 📄 许可证

本项目采用 MIT 许可证 - 详见 [LICENSE](LICENSE) 文件。

## 🏆 致谢

- 感谢 **中科院计算所** 和 **鹏城实验室** 开源 XiangShan 处理器
- 感谢 **Princeton University** 开发 ILAng 框架  
- 感谢 **Microsoft Research** 开发 Z3 求解器
- 感谢所有为开源硬件验证生态贡献的开发者

---

**⭐ 如果这个项目对您有帮助，请给我们一个 Star！**

[![GitHub stars](https://img.shields.io/github/stars/IMDb-Archive/XiangShan-IBuffer-ILA?style=social)](https://github.com/IMDb-Archive/XiangShan-IBuffer-ILA)