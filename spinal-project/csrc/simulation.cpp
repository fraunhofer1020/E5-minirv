#include <cstdio>
#include <verilated.h>
#include <verilated_fst_c.h>
#include "simulation.h"


VerilatedContext* contextp = new VerilatedContext;  // 环境
TOP_NAME* dut = new TOP_NAME{contextp};             // 设计
VerilatedFstC* tfp = new VerilatedFstC;             // 波形

static void step_and_dump_wave(void)
{  
  dut->eval();
#ifdef __GET_WAVE__
  tfp->dump(contextp->time());
  contextp->timeInc(1);
#endif
}

void single_cycle(void) 
{
  dut->clk = 0; step_and_dump_wave();
  dut->clk = 1; step_and_dump_wave();
}

void reset(int n) {
  dut->reset = 1; dut->eval();
  while (n -- > 0) single_cycle();
  dut->reset = 0;
}

void n_cycle(int n)
{
  while (n -- > 0) single_cycle();
}

void sim_init(int argc, char *argv[])
{
  contextp ->commandArgs(argc, argv);

#ifdef __GET_WAVE__
  contextp->traceEverOn(true);      // 环境里打开波形开关
  dut->trace(tfp, 99);              // 深度为99
  tfp->open("build/waveform.fst");  // 打开要存数据的vcd文件
#else
  tfp->close();
#endif
}

void sim_exit()
{
  step_and_dump_wave();
  // Final model cleanup
  dut->final();
  delete dut;
  tfp->close();
}

extern "C" void Ebreak(int ebreak_flag){
  dut->io_ebreak = ebreak_flag;
}

extern "C" int pmem_read(int raddr){
   // 总是读取地址为`raddr & ~0x3u`的4字节返回
   return uint32_t(Data_memory[raddr])//可以看到 这里每次移位都是8位 也就是一个字节 
   //这样就可以把4个字节拼接成一个32位的数，所以我们需要对应修改我们的Data_memory数组的类型为uint8_t
         | (uint32_t(Data_memory[raddr + 1]) << 8)
         | (uint32_t(Data_memory[raddr + 2]) << 16)
         | (uint32_t(Data_memory[raddr + 3]) << 24);
}
extern "C" void pmem_write(int waddr, int wdata, char wmask) {
  std::fprintf(stderr, "[STORE] addr=0x%08x data=0x%08x mask=0x%x\n",
               static_cast<unsigned>(waddr), static_cast<unsigned>(wdata),
               static_cast<unsigned>(wmask) & 0x0fu);
  // 总是往地址为`waddr & ~0x3u`的4字节按写掩码`wmask`写入`wdata` 
  //`waddr & ~0x3u` 就是把地址的低两位清零 这样保证了waddr是可以被4整除的（因为riscv当中一条指令对应4个byte 这样确保索引的时候不会出现访问错误）
  // `wmask`中每比特表示`wdata`中1个字节的掩码,
  // 如`wmask = 0x3`代表只写入最低2个字节(2*8), 内存中的其它字节保持不变


  if((wmask & 0x01))  Data_memory[waddr] = wdata & 0xff;
  if((wmask & 0x02))  Data_memory[waddr + 1] = (wdata >> 8) & 0xff;
  if((wmask & 0x04))  Data_memory[waddr + 2] = (wdata >> 16) & 0xff;
  if((wmask & 0x08))  Data_memory[waddr + 3] = (wdata >> 24) & 0xff;
  }