# IMDb 示例项目构建指南

本文档详细说明如何构建和运行 IMDb (ILA Model Database) 项目中的各种示例。

## 前置条件

确保已完成:
1. `build-environment-setup.md` - 环境搭建
2. `ilang-build-guide.md` - ILAng 库构建和安装

## 项目结构概览

IMDb 项目包含以下主要组件:

```
IMDb-Archive/
├── tutorials/          # 教程示例
│   └── aes/            # AES 加密算法验证教程
├── examples/           # 基础示例
│   ├── FIFO-BMC/      # FIFO 边界模型检查
│   ├── ALU/           # ALU 算术逻辑单元
│   ├── Simple-Pipe/   # 简单流水线
│   └── Spec-Pipe/     # 规约流水线
├── cores/             # 处理器核心模型
│   ├── 8051/          # 8051 微控制器
│   ├── RISC-V/        # RISC-V 处理器
│   ├── PTX/           # NVIDIA PTX 并行线程执行
│   └── NyILA/         # NyILA GPU
├── accls/             # 硬件加速器模型
│   ├── AES/           # AES 加速器
│   ├── GB-Halide/     # Halide 高性能计算
│   ├── NVDLA/         # NVIDIA 深度学习加速器
│   ├── RBM/           # 受限玻尔兹曼机
│   └── SHA/           # SHA 哈希算法
└── uncores/           # 非核心组件
    ├── lmac/          # 以太网 MAC 控制器
    └── Piton-pmesh/   # Piton mesh 网络
```

## 构建示例项目

### 1. AES 教程 (推荐入门)

AES 教程是一个完整的 ILA 建模和验证示例。

```bash
cd ~/IMDb-Archive/tutorials/aes
mkdir -p build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/usr/local
make -j2
```

**运行示例:**
```bash
./AESExe Solver=Z3
```

**预期输出:**
程序会运行 AES 算法的 ILA 模型验证过程。

### 2. FIFO-BMC 边界模型检查

FIFO-BMC 演示了如何使用 ILAng 进行边界模型检查(BMC)。

```bash
cd ~/IMDb-Archive/examples/FIFO-BMC
mkdir -p build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/usr/local
make -j2
```

**运行示例:**
```bash
./fifo_bmc 10
```

**预期输出:**
```
ILA Constructed for FIFO (w.o protection)
ILA Constructed for FIFO (w. protection)
BMC bound:10
Checking:FIFO (w.o protection)
Check failed: FIFO (w.o protection) can underflow at step 1
Trace saved at underflow.trace.
Checking:FIFO (w. protection)
FIFO (w. protection) will not under/overflow
Check completed!
```

这个结果表明:
- 没有保护的 FIFO 在第1步可能发生下溢
- 有保护的 FIFO 是安全的
- 生成了跟踪文件用于分析错误

**查看跟踪文件:**
```bash
head -20 underflow.trace
```

### 3. 其他示例构建

大多数 C++ 示例遵循相同的构建模式:

```bash
cd [示例目录]
mkdir -p build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/usr/local
make -j2
```

## Python 脚本示例

项目中也包含一些 Python 脚本，但大多数是为 Python 2.7 编写的。

### 8051 微控制器模型

```bash
cd ~/IMDb-Archive/cores/8051
# 注意: 这些脚本需要 Python 2.7，在 Python 3 下可能无法运行
python3 uc8051syn.py  # 可能会报错
```

### ALU 示例

```bash
cd ~/IMDb-Archive/examples/ALU
python3 alu.py
```

## 验证构建结果

### 1. 检查可执行文件

成功构建后应该看到:
```bash
ls -la ~/IMDb-Archive/tutorials/aes/build/AESExe
ls -la ~/IMDb-Archive/examples/FIFO-BMC/build/fifo_bmc
```

### 2. 运行快速测试

```bash
# 测试 AES 教程
cd ~/IMDb-Archive/tutorials/aes/build
./AESExe Solver=Z3

# 测试 FIFO-BMC
cd ~/IMDb-Archive/examples/FIFO-BMC/build
./fifo_bmc 5
```

## 高级示例

### LMAC 以太网控制器

LMAC 是一个更复杂的验证示例:

```bash
cd ~/IMDb-Archive/uncores/lmac
mkdir -p build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/usr/local
make -j2
```

### RISC-V 处理器模型

RISC-V 模型展示了完整处理器的 ILA 建模:

```bash
cd ~/IMDb-Archive/cores/RISC-V/RISC-V-Spec
mkdir -p build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/usr/local
make -j2
```

## 常见构建问题

### 问题1: CMake 找不到 ILAng

**错误信息:**
```
CMake Error at CMakeLists.txt:23 (find_package):
  By not providing "Findilang.cmake" in CMAKE_MODULE_PATH this project has
  asked CMake to find a package configuration file provided by "ilang", but
  CMake did not find one.
```

**解决方案:**
确保使用 `-DCMAKE_PREFIX_PATH=/usr/local` 参数。

### 问题2: 头文件找不到

**错误信息:**
```
fatal error: ilang/ila/ast/expr.h: No such file or directory
```

**解决方案:**
确保已完整安装 ILAng 头文件:
```bash
sudo cp -r ~/ILAng/include/ilang/* /usr/local/include/ilang/
```

### 问题3: 链接错误

**错误信息:**
```
undefined reference to `ilang::...`
```

**解决方案:**
确保已正确安装 ILAng 库并更新了链接缓存:
```bash
sudo ldconfig
```

## 自动化构建脚本

创建一个脚本来构建所有主要示例:

```bash
#!/bin/bash
# 文件: build-all-examples.sh

set -e

echo "构建所有 IMDb 示例..."

# AES 教程
echo "构建 AES 教程..."
cd ~/IMDb-Archive/tutorials/aes
mkdir -p build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/usr/local
make -j2

# FIFO-BMC
echo "构建 FIFO-BMC..."
cd ~/IMDb-Archive/examples/FIFO-BMC
mkdir -p build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/usr/local
make -j2

# LMAC
echo "构建 LMAC..."
cd ~/IMDb-Archive/uncores/lmac
mkdir -p build && cd build
cmake .. -DCMAKE_PREFIX_PATH=/usr/local
make -j2

echo "所有示例构建完成!"
```

## 学习建议

### 入门顺序

1. **FIFO-BMC**: 理解边界模型检查的基本概念
2. **AES 教程**: 学习完整的验证流程
3. **Simple-Pipe**: 了解流水线处理器建模
4. **RISC-V**: 深入学习完整处理器建模

### 理解 ILA 概念

- **ILA (Instruction-Level Abstraction)**: 指令级抽象建模方法
- **BMC (Bounded Model Checking)**: 有界模型检查
- **SMT (Satisfiability Modulo Theories)**: 可满足性模理论
- **Z3**: Microsoft 开发的 SMT 求解器

## 下一步

成功构建示例后，你可以:
1. 查看 `troubleshooting.md` 了解更多问题解决方案
2. 修改示例代码来学习 ILA 建模
3. 创建自己的 ILA 模型
4. 探索更高级的验证技术