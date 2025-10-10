// DATA_WIDTH 8: 定义FIFO中每个数据元素的位宽为8位
// FIFO_SIZE 16: 定义FIFO的容量为16个元素
// FIFO_IDX_WIDTH 4: 定义索引指针的位宽为4位（2^4 = 16，足够索引16个位置）
#define DATA_WIDTH 8
#define FIFO_SIZE 16
#define FIFO_IDX_WIDTH 4

// 创建一个名为 fifo_no_protect 的函数，返回ILA对象
// 参数是FIFO的名称字符串
// Ila m(fifo_name): 创建一个ILA模型实例
Ila fifo_no_protect(const std::string& fifo_name) {
  Ila m(fifo_name);

  // w_en_in: 写使能输入信号，布尔类型（1位）
  // r_en_in: 读使能输入信号，布尔类型（1位）
  // w_data_in: 写数据输入，位向量类型，宽度为DATA_WIDTH（8位）
  // r_data_out: 读数据输出，定义为状态变量（State），宽度为DATA_WIDTH（8位）
  auto w_en_in    = m.NewBoolInput("w_en_in");
  auto r_en_in    = m.NewBoolInput("r_en_in");
  auto w_data_in  = m.NewBvInput  ("w_data_in" , DATA_WIDTH);
  auto r_data_out = m.NewBvState  ("r_data_out", DATA_WIDTH);

  // rptr: 读指针，位宽为FIFO_IDX_WIDTH + 1 = 5位（额外1位用于检测溢出/下溢）
  // wptr: 写指针，位宽为FIFO_IDX_WIDTH + 1 = 5位
  // storage: 存储器，地址宽度为FIFO_IDX_WIDTH（4位），数据宽度为DATA_WIDTH（8位）
  auto rptr    = m.NewBvState("rptr", FIFO_IDX_WIDTH + 1);
  auto wptr    = m.NewBvState("wptr", FIFO_IDX_WIDTH + 1);
  auto storage = m.NewMemState("storage", FIFO_IDX_WIDTH , DATA_WIDTH);

  // 初始化读写指针为0
  // 初始化写指针为0
  m.AddInit(rptr == 0);
  m.AddInit(wptr == 0);

  // 创建名为"Enqueue"的指令
  // SetDecode(w_en_in): 指令的触发条件是写使能信号为真
  // SetUpdate(storage, Store(...)): 将输入数据存储到存储器中，地址为写指针的低4位（wptr(FIFO_IDX_WIDTH-1,0)）
  // SetUpdate(wptr, wptr + 1): 写指针加1
  {
    auto instr = m.NewInstr("Enqueue");

    instr.SetDecode( w_en_in );
    instr.SetUpdate( storage, Store(storage, wptr(FIFO_IDX_WIDTH-1,0), w_data_in) );
    instr.SetUpdate( wptr, wptr + 1 );
  }

  // 创建名为"Dequeue"的指令
  // SetDecode(r_en_in): 指令的触发条件是读使能信号为真
  // SetUpdate(r_data_out, Load(...)): 从存储器读取数据到输出，地址为读指针的低4位
  // SetUpdate(rptr, rptr + 1): 读指针加1
  {
    auto instr = m.NewInstr("Dequeue");

    instr.SetDecode( r_en_in );
    instr.SetUpdate( r_data_out, Load(storage, rptr(FIFO_IDX_WIDTH-1,0) ) );
    instr.SetUpdate( rptr, rptr + 1 );
  }

  return m;

}



Ila fifo_w_protect(const std::string& fifo_name) {
  Ila m(fifo_name);

  auto w_en_in    = m.NewBoolInput("w_en_in");
  auto r_en_in    = m.NewBoolInput("r_en_in");
  auto w_data_in  = m.NewBvInput  ("w_data_in" , DATA_WIDTH);
  auto r_data_out = m.NewBvState  ("r_data_out", DATA_WIDTH);

  auto rptr    = m.NewBvState("rptr", FIFO_IDX_WIDTH + 1 );
  auto wptr    = m.NewBvState("wptr", FIFO_IDX_WIDTH + 1);
  auto storage = m.NewMemState("storage", FIFO_IDX_WIDTH , DATA_WIDTH);
  // 增加了count变量：计数器，跟踪FIFO中当前的元素数量
  auto count   = m.NewBvState("count", FIFO_IDX_WIDTH + 1);

  m.AddInit(rptr == 0);
  m.AddInit(wptr == 0);
  // 额外初始化计数器为0
  m.AddInit(count == 0);

  {
    auto instr = m.NewInstr("Enqueue");

    // 修改了SetDecode条件：写入操作只有在写使能信号为真且计数器小于FIFO_SIZE时才允许
    instr.SetDecode( w_en_in & (count < FIFO_SIZE) );
    instr.SetUpdate( storage, Store(storage, wptr(FIFO_IDX_WIDTH-1,0), w_data_in) );
    instr.SetUpdate( wptr, wptr + 1 );
    // 除了原有的存储和指针更新外，还要更新计数器加1
    instr.SetUpdate( count, count + 1);
  }
  {
    auto instr = m.NewInstr("Dequeue");

    // SetDecode( r_en_in & (count != 0) ): 关键保护！只有在读使能为真且FIFO非空时才执行
    instr.SetDecode( r_en_in & (count != 0) );
    instr.SetUpdate( r_data_out, Load(storage, rptr(FIFO_IDX_WIDTH-1,0) ) );
    instr.SetUpdate( rptr, rptr + 1 );
    // 除了原有的读取和指针更新外，还要更新计数器减1
    instr.SetUpdate( count, count - 1);
  }
  return m;
}


