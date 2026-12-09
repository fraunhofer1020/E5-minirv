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
   return uint32_t(M[raddr])
         | (uint32_t(M[raddr + 1]) << 8)
         | (uint32_t(M[raddr + 2]) << 16)
         | (uint32_t(M[raddr + 3]) << 24);
}
