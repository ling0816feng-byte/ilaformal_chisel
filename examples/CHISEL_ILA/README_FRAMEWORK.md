# Chisel ILA Formal Verification Framework

一个用于Chisel硬件设计形式化验证的综合框架，基于指令级抽象(ILA)和有界模型检查(BMC)技术。

## 🎯 项目概述

本框架将原有的CHISEL_ILA项目改造为一个通用的Chisel设计验证平台，支持多种硬件模块的形式化验证。

### 核心特性

- **模块化设计**: 支持多种Chisel模块类型的验证
- **可扩展架构**: 易于添加新的硬件设计验证
- **自动化验证**: 一键式批量验证多个设计
- **详细报告**: 提供清晰的验证结果和反例跟踪
- **向后兼容**: 保留原始FIFO验证功能

## 🏗️ 项目结构

```
CHISEL_ILA/
├── CMakeLists.txt                  # 构建配置
├── README.md                       # 项目文档
├── cmake/
│   └── FindZ3.cmake               # Z3定理证明器查找脚本
└── src/
    ├── main.cc                    # 原始FIFO验证程序(向后兼容)
    ├── main_simple.cc             # 新框架主程序
    ├── chisel_ila_fifo.h         # FIFO的ILA模型定义
    ├── chisel_util.h              # BMC验证工具函数
    ├── chisel_ila_framework.h     # 通用框架定义(高级版本)
    └── chisel_examples.h          # 示例模块定义(高级版本)
```

## 🚀 快速开始

### 系统要求

- **ILAng**: 指令级抽象框架
- **Z3**: Microsoft Z3定理证明器
- **CMake**: 构建系统 (版本 ≥ 3.12)
- **GCC/Clang**: C++17兼容编译器

### 构建

```bash
# 克隆并进入项目目录
cd examples/CHISEL_ILA

# 创建构建目录并配置
mkdir build && cd build
cmake ..

# 编译
make

# 现在您有两个可执行文件：
# - chisel_fifo_bmc (原始FIFO验证)
# - chisel_verifier (新框架)
```

### 基本使用

#### 1. 使用新框架验证

```bash
# 验证所有模块
./chisel_verifier all 20

# 验证特定模块
./chisel_verifier ChiselFifoUnprotected 15
./chisel_verifier ChiselFifoProtected 20
./chisel_verifier ChiselFifoPointerBased 15

# 查看帮助
./chisel_verifier
```

#### 2. 使用原始程序验证(向后兼容)

```bash
./chisel_fifo_bmc 20
```

## 📊 支持的验证模块

### 1. ChiselFifoUnprotected
- **目的**: 演示无保护FIFO的漏洞
- **预期结果**: 发现溢出/下溢漏洞
- **用途**: 安全性分析教学示例

### 2. ChiselFifoProtected  
- **目的**: 验证带保护机制的安全FIFO
- **预期结果**: 通过所有安全性检查
- **特性**: 使用计数器进行溢出/下溢保护

### 3. ChiselFifoPointerBased
- **目的**: 验证基于指针比较的FIFO保护方案
- **预期结果**: 通过所有安全性检查  
- **特性**: 使用指针算术检测满/空状态

## 🔧 框架架构

### 核心组件

#### 1. ChiselModuleVerifier (抽象基类)
```cpp
class ChiselModuleVerifier {
public:
    virtual std::string getModuleName() const = 0;
    virtual Ila createILAModel(const std::string& instance_name) const = 0;
    virtual bool verifyModule(int bound) const = 0;
};
```

#### 2. SimpleVerificationEngine (验证引擎)
- 管理所有模块验证器
- 提供批量验证功能
- 生成详细验证报告

### 扩展框架

要添加新的Chisel模块验证：

1. **创建模块验证器**:
```cpp
class MyModuleVerifier : public ChiselModuleVerifier {
public:
    std::string getModuleName() const override {
        return "MyChiselModule";
    }
    
    Ila createILAModel(const std::string& instance_name) const override {
        // 创建您的ILA模型
        return my_module_ila_model(instance_name);
    }
    
    bool verifyModule(int bound) const override {
        // 实现您的验证逻辑
        return verify_my_module(createILAModel("test"), bound);
    }
};
```

2. **注册到验证引擎**:
```cpp
// 在SimpleVerificationEngine构造函数中
verifiers_.push_back(std::make_unique<MyModuleVerifier>());
```

## 📈 验证结果解释

### 成功案例 (✅ PASS)
- 在指定边界内未发现安全属性违反
- 验证机制有效防止了已知漏洞
- 无反例跟踪文件生成

### 失败案例 (❌ FAIL 或 ⚠️ EXPECTED)  
- 发现安全属性违反的反例
- 生成跟踪文件包含具体的失败场景
- 对于故意包含漏洞的模块，这是预期结果

### 跟踪文件分析
- `chisel_overflow.trace`: 溢出反例
- `chisel_underflow.trace`: 下溢反例
- 包含Z3求解器的具体变量赋值

## 🛠️ 高级特性

### Make目标

```bash
make                    # 构建两个可执行文件
make verify            # 运行原始FIFO验证
make verify_framework  # 运行框架验证所有模块
make verify_fifo      # 运行FIFO示例验证
make verify_extensive # 运行大边界原始验证
make clean_traces     # 清理跟踪文件
```

### 性能调优

- **边界选择**: 
  - 测试: 5-15步
  - 常规验证: 15-30步  
  - 深度分析: 30-100步

- **优化选项**:
  - Release构建: `cmake -DCMAKE_BUILD_TYPE=Release ..`
  - 并行验证: 可同时运行不同模块

## 🎓 教学用途

本框架特别适用于：

- **形式化验证教学**: 展示BMC方法
- **硬件安全分析**: 对比安全/不安全设计
- **Chisel设计验证**: 实际工程验证流程
- **研究平台**: 可扩展的验证基础设施

## 🔍 故障排除

### 编译问题
- 确保安装了ILAng和Z3
- 检查C++17编译器支持
- 验证CMake版本 ≥ 3.12

### 运行时问题  
- 验证过慢: 降低BMC边界
- 内存不足: 使用较小边界或分批验证
- 找不到反例: 增加边界或检查属性定义

## 🤝 贡献指南

欢迎扩展此框架！您可以：

1. 添加新的Chisel模块验证器
2. 改进验证算法和性能
3. 增强报告和可视化功能
4. 添加更多验证属性类型
5. 提供更多教学示例

## 📄 许可证

本项目遵循与IMDb-Archive仓库相同的许可证条款。

## 🙏 致谢

- **ILAng开发团队**: 提供验证框架
- **Z3开发团队**: 提供定理证明器
- **原始FIFO-BMC示例**: 提供验证方法基础
- **Chisel社区**: 提供现代硬件设计语言

---

*这个框架展示了如何将具体的验证示例转化为通用的、可扩展的形式化验证平台，为Chisel硬件设计提供强有力的质量保证！*