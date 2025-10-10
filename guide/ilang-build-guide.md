# ILAng 库完整构建指南

本文档详细记录了构建 ILAng (Instruction-Level Abstraction Language) 库的完整过程，包括遇到的所有问题和解决方案。

## 概述

ILAng 是 Princeton 大学开发的指令级抽象建模框架，是 IMDb 项目的核心依赖。我们需要从源码构建它。

## 前置条件

确保已完成 `build-environment-setup.md` 中的环境搭建。

## 构建步骤

### 1. 获取 ILAng 源码

```bash
cd ~
git clone https://github.com/Bo-Yuan-Huang/ILAng.git
cd ILAng
```

### 2. 修复编译问题

#### 问题1: 缺失头文件包含

**错误信息:**
```
/home/panlingfeng/ILAng/include/ilang/util/str_util.h:19:32: error: 'uint64_t' was not declared in this scope
```

**解决方案:**
编辑 `include/ilang/util/str_util.h` 文件，在头文件包含部分添加 `#include <cstdint>`：

```cpp
#include <algorithm>
#include <cstdint>        // 添加这一行
#include <functional>
#include <string>
#include <vector>
```

**完整的修复命令:**
```bash
# 备份原文件
cp include/ilang/util/str_util.h include/ilang/util/str_util.h.bak

# 修复文件 (手动编辑或使用 sed)
sed -i '/#include <algorithm>/a #include <cstdint>' include/ilang/util/str_util.h
```

### 3. 配置构建

```bash
mkdir -p build && cd build
cmake .. \
  -DCMAKE_CXX_FLAGS="-Wno-error -Wno-unused-result -Wno-maybe-uninitialized" \
  -DCMAKE_BUILD_TYPE=Release \
  -DILANG_BUILD_TEST=OFF
```

**参数说明:**
- `-DCMAKE_CXX_FLAGS=...`: 设置编译器标志，避免将警告视为错误
- `-DCMAKE_BUILD_TYPE=Release`: 构建发布版本，优化性能
- `-DILANG_BUILD_TEST=OFF`: 跳过测试构建，避免 GoogleTest 兼容性问题

### 4. 构建库

```bash
make -j2
```

**注意**: 使用 `-j2` 而不是 `-j4` 以避免在资源受限环境中的构建失败。

**预期输出:**
```
[ 100%] Built target ilang
```

### 5. 安装库

```bash
sudo make install
```

这会将库安装到系统路径:
- 库文件: `/usr/local/lib/libilang.so`
- 头文件: `/usr/local/include/ilang/`
- CMake 配置: `/usr/local/lib/cmake/ilang/`

### 6. 安装完整头文件

标准安装可能不包含所有头文件，需要手动复制:

```bash
sudo cp -r ~/ILAng/include/ilang/* /usr/local/include/ilang/
```

### 7. 更新动态链接库缓存

```bash
sudo ldconfig
```

## 验证安装

### 1. 检查库文件

```bash
ls -la /usr/local/lib/libilang.so
# 应该显示库文件存在
```

### 2. 检查头文件

```bash
ls -la /usr/local/include/ilang/ila/ast/expr.h
# 应该显示头文件存在
```

### 3. 检查 CMake 配置

```bash
ls -la /usr/local/lib/cmake/ilang/
# 应该显示 CMake 配置文件
```

## 常见构建问题及解决方案

### 问题1: GoogleTest 编译错误

**错误信息:**
```
cc1plus: all warnings being treated as errors
make[2]: *** [test/extern/googletest/googlemock/gtest/CMakeFiles/gtest.dir/build.make:76: ...] Error 1
```

**解决方案:**
使用 `-DILANG_BUILD_TEST=OFF` 跳过测试构建。

### 问题2: 编译器警告导致构建失败

**错误信息:**
```
warning: ignoring return value of 'int scanf(const char*, ...)' declared with attribute 'warn_unused_result'
```

**解决方案:**
使用编译器标志 `-Wno-error` 不将警告视为错误。

### 问题3: 头文件安装不完整

**现象:**
构建 IMDb 项目时报告找不到头文件如 `ilang/ila/ast/expr.h`。

**解决方案:**
手动复制所有头文件:
```bash
sudo cp -r ~/ILAng/include/ilang/* /usr/local/include/ilang/
```

### 问题4: 权限问题

**错误信息:**
```
file INSTALL cannot set permissions on "/usr/local/lib/libglog.so.0.4.0": Operation not permitted
```

**解决方案:**
确保使用 `sudo make install`。

## 构建脚本

为方便重复构建，可以使用以下脚本:

```bash
#!/bin/bash
# 文件: build-ilang.sh

set -e  # 遇到错误时退出

echo "开始构建 ILAng..."

# 检查是否存在源码目录
if [ ! -d "~/ILAng" ]; then
    echo "克隆 ILAng 源码..."
    cd ~
    git clone https://github.com/Bo-Yuan-Huang/ILAng.git
fi

cd ~/ILAng

echo "修复头文件问题..."
if ! grep -q "#include <cstdint>" include/ilang/util/str_util.h; then
    sed -i '/#include <algorithm>/a #include <cstdint>' include/ilang/util/str_util.h
    echo "已修复 str_util.h"
fi

echo "配置构建..."
mkdir -p build && cd build
cmake .. \
  -DCMAKE_CXX_FLAGS="-Wno-error -Wno-unused-result -Wno-maybe-uninitialized" \
  -DCMAKE_BUILD_TYPE=Release \
  -DILANG_BUILD_TEST=OFF

echo "开始编译..."
make -j2

echo "安装库文件..."
sudo make install

echo "安装完整头文件..."
sudo cp -r ~/ILAng/include/ilang/* /usr/local/include/ilang/

echo "更新链接库缓存..."
sudo ldconfig

echo "ILAng 构建完成!"
```

## 下一步

ILAng 构建完成后，请查看 `imdb-examples-build.md` 来构建和运行 IMDb 示例项目。