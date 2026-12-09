#ifndef __simulation_h__
#define __simulation_h__

#define STR_HELPER(x) #x
#define STR(x) STR_HELPER(x)
#include STR(TOP_NAME.h)    // 自动生成


extern uint8_t Data_memory[];

void single_cycle();
void n_cycle(int n);
void reset(int n);
void sim_init(int argc, char *argv[]);
void sim_exit();
uint32_t fetch_inst();
bool inst_cycle();
uint32_t pInstmem_read(uint32_t PC);
extern "C" void Ebreak(int ebreak_flag);
extern "C" int pmem_read(int raddr);    
#endif

