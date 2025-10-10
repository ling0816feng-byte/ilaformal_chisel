# IMDb 完整构建指南

本指南详细记录了从零开始构建 IMDb (ILA Model Database) 项目的完整过程，包括所有遇到的问题和解决方案。

## 目录结构

- `build-environment-setup.md` - 环境搭建详细步骤
- `ilang-build-guide.md` - ILAng 库完整构建指南
- `imdb-examples-build.md` - IMDb 示例项目构建
- `troubleshooting.md` - 问题排查和解决方案
- `scripts/` - 自动化构建脚本
- `patches/` - 代码修复补丁

## 快速开始

如果你想快速开始，可以按照以下步骤：

1. 查看 `build-environment-setup.md` 设置基础环境
2. 跟随 `ilang-build-guide.md` 构建 ILAng 库
3. 使用 `imdb-examples-build.md` 构建和运行示例

## 支持的环境

- **操作系统**: Ubuntu 24.04 LTS (WSL2)
- **编译器**: GCC 13.3.0
- **Python**: 3.12.3
- **CMake**: 3.28.3+
- **依赖**: Z3, Boost, Bison, Flex

## 构建成果

成功构建后你将获得：
- 完整的 ILAng 库 (v1.1.4)
- AES 教程可执行程序
- FIFO-BMC 边界模型检查器
- 完整的 ILA 开发环境

## 自动化工具

本指南提供了以下自动化脚本：

- `check-environment.sh` - 环境检查工具，验证所有依赖是否正确安装
- `build-all-examples.sh` - 自动构建脚本，一键构建所有主要示例项目

使用方法：
```bash
# 检查环境
./guide/check-environment.sh

# 自动构建所有示例
./guide/build-all-examples.sh

# 仅进行环境检查
./guide/build-all-examples.sh --check

# 仅运行测试
./guide/build-all-examples.sh --test
```

## 贡献

如果你在构建过程中遇到新的问题或找到更好的解决方案，请更新相应的文档。