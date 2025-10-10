// 参数解析：检查命令行参数，解析边界值
// 模型构造：创建两个FIFO的ILA模型（有保护和无保护）
// BMC验证：对两个FIFO分别进行有界模型检查
// 结果输出：显示检查结果和轨迹文件
// 异常处理：捕获和处理可能的错误

// main function for c++ api tutorial
// ILAng是指令级抽象语言库，用于建模和验证
#include "ilang/ilang++.h"
// Z3是Microsoft开发的SAT/SMT求解器
#include "z3++.h"
// 用于文件输入输出操作
#include <fstream>

// 使用ILAng库的命名空间
// 这样就可以直接使用ILAng库中的类和函数，不需要前缀ilang::
using namespace ilang;

#include "ila_fifo.h"
#include "util.h"

// int argc：命令行参数个数
// char **argv：命令行参数数组指针
// int &bnd：边界值的引用，用于返回解析结果
void parseArg(int argc, char **argv, int &bnd) {
  // 检查命令行参数个数是否等于2
  // argc包含程序名本身，所以2表示程序名+1个参数
  if (argc != 2) {
    std::cout << "   BMC for two FIFO designs (w./w.o. overflow & underflow "
                 "protection)."
              << std::endl;
    std::cout << "   Checking if overflow/underflow is possible.               "
                 "         "
              << std::endl;
    std::cout << "   Usage:  " << argv[0] << " bound (a positive integer)"
              << std::endl;
    // 以错误状态退出程序
    exit(1);
  }
  try {
    // 字符串转整数函数
    bnd = std::stoi(argv[1]);
  // 捕获所有类型的异常
  } catch (...) {
    std::cerr << "The bound has to be a positive number. " << std::endl;
    exit(1);
  }
  if (bnd <= 0) {
    std::cerr << "The bound has to be a positive number. " << std::endl;
    exit(1);
  }
}

// int argc：命令行参数个数
// char **argv：命令行参数数组
int main(int argc, char **argv) {

  // 声明整数变量bnd，用于存储边界值
  int bnd;

  // 调用参数解析函数
  // 传入命令行参数和bnd的引用
  parseArg(argc, argv, bnd);

  try {

    auto fifo1 = fifo_no_protect("FIFO (w.o protection)");
    std::cout << "ILA Constructed for " << fifo1.name() << std::endl;
    auto fifo2 = fifo_w_protect("FIFO (w. protection)");
    std::cout << "ILA Constructed for " << fifo2.name() << std::endl;

    std::cout << "BMC bound:" << bnd << std::endl;

    std::cout << "Checking:" << fifo1.name() << std::endl;
    if (CheckOverUnderFlow(fifo1, bnd + 1))
      std::cout << fifo1.name() << " will not under/overflow" << std::endl;

    std::cout << "Checking:" << fifo2.name() << std::endl;
    if (CheckOverUnderFlow(fifo2, bnd + 1))
      std::cout << fifo2.name() << " will not under/overflow" << std::endl;

  } catch (...) {
    std::cout << "unexpected error.\n";
  }
  std::cout << "Check completed!\n";
  return 0;
}

