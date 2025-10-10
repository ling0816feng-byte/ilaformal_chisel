# 故障排除指南

本文档收集了在构建和使用 IMDb-Archive 项目过程中可能遇到的各种问题及其解决方案。

## 环境设置问题

### 问题1: WSL2 安装失败或无法启动

**症状:**
- WSL 命令无法识别
- Ubuntu 无法启动
- 网络连接问题

**解决方案:**
1. 确保启用 Windows 功能:
   - 适用于 Linux 的 Windows 子系统
   - 虚拟机平台
   - Hyper-V（如果支持）

2. 在 PowerShell (管理员) 中执行:
```powershell
wsl --update
wsl --shutdown
wsl --set-default-version 2
```

3. 重新安装 Ubuntu:
```powershell
wsl --install -d Ubuntu-24.04
```

### 问题2: 包管理器错误

**症状:**
```bash
E: Unable to locate package cmake
E: Package 'gcc' has no installation candidate
```

**解决方案:**
更新包列表并修复损坏的依赖:
```bash
sudo apt update
sudo apt upgrade
sudo apt autoremove
sudo apt autoclean
sudo dpkg --configure -a
```

### 问题3: GCC 版本兼容性

**症状:**
- 编译时出现 C++17 标准错误
- 模板实例化错误

**解决方案:**
确保使用 GCC 9 或更高版本:
```bash
gcc --version  # 应该是 13.x
sudo apt install gcc-13 g++-13
sudo update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-13 100
sudo update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-13 100
```

## ILAng 编译问题

### 问题4: str_util.h 编译错误

**症状:**
```
error: 'uint64_t' does not name a type
/home/panlingfeng/ILAng/include/ilang/util/str_util.h:59:16: error: 'uint64_t' was not declared in this scope
```

**解决方案:**
在 `str_util.h` 文件中添加头文件:
```bash
nano ~/ILAng/include/ilang/util/str_util.h
```
在文件开头添加:
```cpp
#include <cstdint>
```

### 问题5: GoogleTest 编译错误

**症状:**
```
CMake Error at /usr/lib/x86_64-linux-gnu/cmake/GTest/GTestTargets.cmake:64
Target "GTest::gtest" INTERFACE_INCLUDE_DIRECTORIES property contains path
```

**解决方案:**
禁用测试构建:
```bash
cmake .. -DCMAKE_PREFIX_PATH=/usr/local -DILANG_BUILD_TEST=OFF -DCMAKE_CXX_FLAGS="-Wno-error"
```

### 问题6: Z3 链接错误

**症状:**
```
undefined reference to `Z3_mk_context'
CMakeFiles/ilang.dir/src/target-sc/sc_target.cc.o: undefined reference to Z3 functions
```

**解决方案:**
检查 Z3 安装和路径:
```bash
z3 --version  # 确认安装成功
ls -la /usr/lib/x86_64-linux-gnu/libz3*
sudo ldconfig  # 更新链接缓存
```

如果仍有问题，重新安装 Z3:
```bash
sudo apt remove libz3-dev z3
sudo apt autoremove
sudo apt install libz3-dev z3
```

### 问题7: Boost 库版本不兼容

**症状:**
```
error: #error "Compiler not supported or configuration invalid"
Boost.Config - see http://www.boost.org/config for supported compilers
```

**解决方案:**
安装完整的 Boost 开发包:
```bash
sudo apt install libboost-all-dev
# 或最小化安装
sudo apt install libboost-system-dev libboost-filesystem-dev libboost-program-options-dev
```

## CMake 配置问题

### 问题8: CMake 找不到 ILAng

**症状:**
```
CMake Error at CMakeLists.txt:23 (find_package):
  By not providing "Findilang.cmake" this project has asked CMake to find a package configuration file provided by "ilang"
```

**解决方案:**
1. 确保正确设置 CMAKE_PREFIX_PATH:
```bash
cmake .. -DCMAKE_PREFIX_PATH=/usr/local
```

2. 检查 ILAng 安装:
```bash
ls -la /usr/local/lib/cmake/ilang/
ls -la /usr/local/include/ilang/
```

3. 如果文件缺失，重新安装 ILAng:
```bash
cd ~/ILAng/build
sudo make install
```

### 问题9: 头文件路径错误

**症状:**
```
fatal error: ilang/ila/ast/expr.h: No such file or directory
#include <ilang/ila/ast/expr.h>
```

**解决方案:**
手动复制头文件结构:
```bash
sudo mkdir -p /usr/local/include/ilang
sudo cp -r ~/ILAng/include/ilang/* /usr/local/include/ilang/
```

验证安装:
```bash
find /usr/local/include/ilang -name "*.h" | head -10
```

## 运行时问题

### 问题10: 动态库加载错误

**症状:**
```
./AESExe: error while loading shared libraries: libilang.so.1: cannot open shared object file
```

**解决方案:**
1. 更新链接器缓存:
```bash
sudo ldconfig
```

2. 检查库路径:
```bash
ldd ./AESExe | grep ilang
ls -la /usr/local/lib/lib*ilang*
```

3. 如果需要，添加到 LD_LIBRARY_PATH:
```bash
export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH
```

### 问题11: Z3 求解器错误

**症状:**
```
Z3 failed to solve
Solver error: unknown
```

**解决方案:**
1. 验证 Z3 安装:
```bash
z3 --version
which z3
```

2. 测试简单的 SMT 查询:
```bash
echo "(assert (> x 0))" | z3 -in
```

3. 如果 Z3 无法工作，尝试重新安装:
```bash
sudo apt reinstall z3
```

### 问题12: Python 脚本兼容性

**症状:**
```python
SyntaxError: Missing parentheses in call to 'print'
ImportError: No module named 'StringIO'
```

**解决方案:**
这些脚本是为 Python 2.7 编写的。选项包括:

1. 安装 Python 2.7:
```bash
sudo apt install python2.7 python2.7-dev
# 使用 python2 命令运行脚本
python2 uc8051syn.py
```

2. 使用 2to3 工具转换:
```bash
sudo apt install 2to3
2to3 -w uc8051syn.py  # 转换为 Python 3
```

## 内存和性能问题

### 问题13: 编译内存不足

**症状:**
```
c++: internal compiler error: Killed (program cc1plus)
make: *** [CMakeFiles/ilang.dir/src/target-sc/sc_target.cc.o] Error 4
```

**解决方案:**
1. 减少并行编译线程:
```bash
make -j1  # 使用单线程编译
```

2. 增加 WSL2 内存限制，在 Windows 用户目录下创建 `.wslconfig`:
```ini
[wsl2]
memory=4GB
swap=2GB
```

3. 重启 WSL:
```powershell
wsl --shutdown
```

### 问题14: Z3 求解超时

**症状:**
程序运行很长时间没有输出，或者显示超时错误。

**解决方案:**
1. 增加求解器超时时间:
```cpp
// 在 C++ 代码中
solver.set("timeout", 60000);  // 60秒
```

2. 简化验证问题或使用更小的边界:
```bash
./fifo_bmc 5  # 使用较小的 BMC 边界
```

## 网络相关问题

### 问题15: Docker 网络超时

**症状:**
```
ERROR: Could not find a version that satisfies the requirement
Unable to connect to archive.ubuntu.com
```

**解决方案:**
这就是我们选择手动构建而不是使用 Docker 的原因。如果必须使用 Docker:

1. 配置代理:
```dockerfile
ENV http_proxy=http://your-proxy:port
ENV https_proxy=http://your-proxy:port
```

2. 使用本地镜像:
```dockerfile
RUN sed -i 's/archive.ubuntu.com/mirrors.tuna.tsinghua.edu.cn/g' /etc/apt/sources.list
```

### 问题16: Git 克隆速度慢

**解决方案:**
使用国内镜像或浅克隆:
```bash
# 浅克隆
git clone --depth=1 https://github.com/PrincetonUniversity/ILAng.git

# 或使用国内镜像
git clone https://gitee.com/mirrors/ILAng.git
```

## 调试技巧

### 详细错误信息

启用详细的编译输出:
```bash
make VERBOSE=1
```

启用 CMake 调试:
```bash
cmake .. -DCMAKE_VERBOSE_MAKEFILE=ON
```

### 检查依赖关系

```bash
# 检查可执行文件的依赖
ldd ./AESExe

# 检查库文件
nm -D /usr/local/lib/libilang.so.1 | grep Z3

# 检查头文件是否存在
find /usr/local/include -name "*ilang*" -type f
```

### 环境检查脚本

创建一个脚本来检查环境是否正确配置:

```bash
#!/bin/bash
# 文件: check-environment.sh

echo "=== 环境检查 ==="

echo "1. 检查基本工具..."
which cmake || echo "❌ CMake 未安装"
which gcc || echo "❌ GCC 未安装"
which g++ || echo "❌ G++ 未安装"

echo "2. 检查版本..."
cmake --version | head -1
gcc --version | head -1
g++ --version | head -1

echo "3. 检查依赖库..."
pkg-config --exists z3 && echo "✅ Z3 已安装" || echo "❌ Z3 未安装"
ldconfig -p | grep boost && echo "✅ Boost 已安装" || echo "❌ Boost 可能未安装"

echo "4. 检查 ILAng 安装..."
[ -f /usr/local/lib/libilang.so.1 ] && echo "✅ ILAng 库已安装" || echo "❌ ILAng 库未安装"
[ -d /usr/local/include/ilang ] && echo "✅ ILAng 头文件已安装" || echo "❌ ILAng 头文件未安装"

echo "5. 检查链接器缓存..."
ldconfig -p | grep ilang && echo "✅ ILAng 在链接器缓存中" || echo "❌ 需要运行 sudo ldconfig"

echo "检查完成!"
```

## 获得帮助

如果遇到其他问题:

1. 查看 ILAng 官方文档: https://github.com/PrincetonUniversity/ILAng
2. 检查 GitHub Issues: https://github.com/PrincetonUniversity/ILAng/issues
3. 确保使用最新版本的依赖库
4. 在 Stack Overflow 上搜索相关错误信息

## 已知限制

1. **Python 脚本兼容性**: 许多脚本为 Python 2.7 编写，需要转换或使用 Python 2.7
2. **内存需求**: 编译 ILAng 需要至少 2GB 内存
3. **网络环境**: 某些网络环境可能影响依赖包下载
4. **Windows 路径**: 在 WSL 中操作 Windows 文件系统可能导致权限问题

记住：大多数问题都有解决方案，关键是仔细阅读错误信息并逐步排查。