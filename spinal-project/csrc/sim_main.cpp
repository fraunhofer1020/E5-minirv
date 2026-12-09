#include "simulation.h"
#include <time.h>
#include "VTop.h"
#include "VTop___024root.h"
#include "VTop__Dpi.h"
extern TOP_NAME* dut;


int main(int argc, char** argv) 
{
  time_t t;
  
  srand((unsigned) time(&t));
  
  sim_init(argc, argv);
  reset(10);
  printf("===== NPC SIM START =====\n");
  while(1){
    dut->io_Inst = pInstmem_read(dut->io_PC);//读ROM里的汇编代码
    if (dut->io_ebreak) {
        assert(dut->rootp->Top__DOT__gpr_1__DOT__GPR_2 == 0xefcdab90);
        assert(dut->rootp->Top__DOT__gpr_1__DOT__GPR_1 == 0x12345678);
        sim_exit();
        printf("===== NPC SIM SUCCESS =====\n");
        return 0;
    }
    single_cycle();
    //注意 我的dut只能访问Top里的信号
    //如果想访问别的信号 要去Top__DOT__gpr_1__DOT__GPR_1 这种形式访问 去对应的VTop___024root.h里找
    printf("PC=%x x1=%x x2=%x x5=%x x10=%x\n", dut->io_PC, dut->rootp->Top__DOT__gpr_1__DOT__GPR_1, dut->rootp->Top__DOT__gpr_1__DOT__GPR_2, dut->rootp->Top__DOT__gpr_1__DOT__GPR_5, dut->rootp->Top__DOT__gpr_1__DOT__GPR_10);
  }
  return 0;
} 



