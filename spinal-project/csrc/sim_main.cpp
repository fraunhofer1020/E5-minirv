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
    dut->io_Inst = pmem_read(dut->io_PC);
    if (dut->io_ebreak) {
        assert(dut->rootp->Top__DOT__gpr_1__DOT__GPR_10 == 30);
        sim_exit();
        printf("===== NPC SIM SUCCESS =====\n");
        return 0;
    }
    single_cycle();
  }
  return 0;
} 



