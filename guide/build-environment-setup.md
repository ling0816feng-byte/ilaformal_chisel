# 环境搭建详细步骤

本文档记录了在 Ubuntu 24.04 LTS (WSL2) 环境中搭建 IMDb 项目开发环境的完整过程。

## 系统要求

- **操作系统**: Ubuntu 24.04 LTS (推荐使用 WSL2)
- **内存**: 至少 4GB RAM (推荐 8GB+)
- **磁盘空间**: 至少 5GB 可用空间
- **网络**: 需要互联网连接下载依赖

## 基础工具安装

### 1. 更新系统包管理器

```bash
sudo apt update
```

### 2. 安装基础构建工具

```bash
sudo apt install -y cmake build-essential libboost-all-dev bison flex git pkg-config
```

**安装内容说明:**
- `cmake`: 构建系统
- `build-essential`: GCC 编译器和基本构建工具
- `libboost-all-dev`: Boost C++ 库
- `bison`: 语法分析生成器
- `flex`: 词法分析生成器
- `git`: 版本控制
- `pkg-config`: 包配置工具

### 3. 安装 Z3 求解器

```bash
sudo apt install -y z3 libz3-dev
```

Z3 是微软开发的 SMT 求解器，ILAng 需要它进行形式化验证。

## 环境验证

安装完成后，验证关键工具是否正确安装：

```bash
# 验证编译器
gcc --version
# 应该显示: gcc (Ubuntu 13.3.0-6ubuntu2~24.04) 13.3.0

# 验证 CMake
cmake --version
# 应该显示: cmake version 3.28.3

# 验证 Z3
z3 --version
# 应该显示: Z3 version 4.8.12

# 验证 Python
python3 --version
# 应该显示: Python 3.12.3

# 验证 Bison 和 Flex
bison --version
flex --version
```

## Docker 安装 (可选)

如果你想使用 Docker 构建环境，可以安装 Docker：

### 1. 安装 Docker

```bash
sudo apt install -y docker.io
```

### 2. 配置用户权限

```bash
sudo usermod -aG docker $USER
```

### 3. 启动 Docker 服务

```bash
sudo systemctl start docker
sudo systemctl enable docker
```

### 4. 验证 Docker 安装

```bash
sudo docker --version
```

## 可能遇到的问题

### 问题1: 网络连接问题
如果在 WSL 中遇到网络代理问题，会看到：
```
wsl: 检测到 localhost 代理配置，但未镜像到 WSL。
```

**解决方案**: 这通常不影响构建，可以忽略此警告。

### 问题2: 权限问题
如果遇到权限拒绝错误：

**解决方案**: 确保使用正确的 sudo 权限，或检查文件夹权限。

### 问题3: Python 版本问题
某些旧脚本需要 Python 2.7，但系统只有 Python 3:

**解决方案**: 项目的 C++ 部分使用 Python 3 即可，Python 脚本部分可以稍后处理。

## 下一步

环境搭建完成后，请继续查看 `ilang-build-guide.md` 来构建 ILAng 库。