// BMC原理：通过展开有限步数的状态转换，检查是否存在违反性质的执行路径
// Z3求解器：用于检查约束的可满足性
// 溢出检查：寻找"FIFO已满但仍然写入"的情况
// 下溢检查：寻找"FIFO已空但仍然读取"的情况
// 反例生成：当发现违反性质的情况时，生成具体的执行轨迹

// 函数名：CheckOverUnderFlow，用于检查FIFO的溢出和下溢
// 参数：
// Ila fifo: 要检查的FIFO的ILA模型
// int step: BMC检查的步数上界
// 返回值：bool，如果没有发现溢出/下溢则返回true，否则返回false

bool CheckOverUnderFlow(Ila fifo, int step) {

  // underflowOroverflow: 标志变量，记录是否发现了溢出或下溢
  // z3::context ctx: 创建Z3求解器的上下文环境
  // z3::solver s(ctx): 创建Z3 SAT求解器实例
  // IlaZ3Unroller un: 创建ILA的Z3展开器，用于将ILA模型转换为Z3约束

  bool underflowOroverflow = false;
  z3::context ctx;
  z3::solver s(ctx);
  IlaZ3Unroller un = (ctx);

  // 遍历FIFO的所有初始化条件
  // fifo.init_num(): 获取初始化条件的数量
  // fifo.init(i): 获取第i个初始化条件
  // un.AddInitPred(): 将初始化条件添加到展开器中
  // add ILA initial condition to the unroller
  for (size_t i = 0; i != fifo.init_num(); i++) {
    un.AddInitPred(fifo.init(i));
  }

  // unrolling
  // 将FIFO模型展开到指定的步数
  // UnrollMonoConn: 单调连接展开，生成从步骤0到step的所有状态转换约束
  // trans_rel: 包含所有时间步的转换关系约束
  auto trans_rel = un.UnrollMonoConn(fifo, step);

  // 从FIFO模型中获取写指针和读指针状态变量
  auto wptr = fifo.state("wptr");
  auto rptr = fifo.state("rptr");
  
  // FIFO满的条件：
  // wptr(FIFO_IDX_WIDTH-1,0) == rptr(FIFO_IDX_WIDTH-1,0): 写指针和读指针的低4位相等
  // wptr(FIFO_IDX_WIDTH) != rptr(FIFO_IDX_WIDTH): 写指针和读指针的最高位（第5位）不相等
  // 原理：当FIFO满时，写指针已经"绕了一圈"，低4位回到了读指针的位置，但最高位不同
  // derive full/empty conditions
  auto fifo_full = 
    ( wptr(FIFO_IDX_WIDTH-1,0) == rptr(FIFO_IDX_WIDTH-1,0) ) &
    ( wptr(FIFO_IDX_WIDTH    ) != rptr(FIFO_IDX_WIDTH)     );

  // FIFO空的条件：
  // wptr == rptr: 写指针和读指针完全相等（所有5位都相等）
  auto fifo_empty = wptr == rptr;

  // full -> full and wptr increase
  // prev_full/this_full: 获取前一步和当前步的"FIFO满"条件的Z3表达式
  // prev_wptr/this_wptr: 获取前一步和当前步的写指针的Z3表达式
  auto prev_full = un.GetZ3Expr(fifo_full,0);
  auto prev_wptr = un.GetZ3Expr(wptr, 0);

  s.add(trans_rel);
  for (int idx = 1; idx < step; idx ++ ) {

    // prev_full/this_full: 获取前一步和当前步的"FIFO满"条件的Z3表达式
    // prev_wptr/this_wptr: 获取前一步和当前步的写指针的Z3表达式
    auto this_full = un.GetZ3Expr(fifo_full, idx);
    auto this_wptr = un.GetZ3Expr(wptr, idx);

    // constr: 约束条件，表示前一步FIFO满且写指针增加1
    auto constr = prev_full && ( prev_wptr + 1 ==  this_wptr );

    // s.push()/s.pop(): Z3求解器的状态栈操作，用于回溯
    s.push();

    // s.add(constr): 添加溢出条件约束
    s.add(constr);

    prev_full = this_full;
    prev_wptr = this_wptr;

    // s.check() == z3::sat: 检查约束是否可满足
    // 如果可满足，说明存在溢出情况
    // 输出错误信息和步数
    // 将反例轨迹保存到 overflow.trace 文件
    if ( s.check() == z3::sat ) {
      std::cout << "Check failed: ";
      std::cout << fifo.name() << " can overflow at step " << idx << std::endl;
      
      std::ofstream ftrace("overflow.trace");
      ftrace << s.get_model();
      std::cout << "Trace saved at overflow.trace." << std::endl;
      underflowOroverflow = true;
      break;
    }
    s.pop();
  }

  // 清空求解器状态，准备进行下溢检查
  s.reset();

  // prev_empty/this_empty: 前一步和当前步的"FIFO空"条件
  // prev_rptr/this_rptr: 前一步和当前步的读指针
  auto prev_empty = un.GetZ3Expr(fifo_empty,0);
  auto prev_rptr = un.GetZ3Expr(rptr, 0);

  s.add(trans_rel);
  for (int idx = 1; idx < step; idx ++ ) {

    // prev_empty/this_empty: 前一步和当前步的"FIFO空"条件
    // prev_rptr/this_rptr: 前一步和当前步的读指针
    auto this_empty = un.GetZ3Expr(fifo_empty, idx);
    auto this_rptr = un.GetZ3Expr(rptr, idx);

    // constr: 下溢条件 = 前一步FIFO已空 且 读指针增加了1
    auto constr = prev_empty && ( prev_rptr + 1 ==  this_rptr );
    s.push();
    s.add(constr);

    prev_empty = this_empty;
    prev_rptr  = this_rptr;

    if ( s.check() == z3::sat ) {
      std::cout << "Check failed: ";
      std::cout << fifo.name() << " can underflow at step " << idx << std::endl;


      std::ofstream ftrace("underflow.trace");
      ftrace << s.get_model();
      std::cout << "Trace saved at underflow.trace." << std::endl;

      underflowOroverflow = true;
      break;
    }
    s.pop();
  }

  return !underflowOroverflow;

}

