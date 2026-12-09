#include <stdint.h>
#include <cstdio>
#include <cstdlib>

#define MEM_SIZE 65536

//指令集的枚举变量
enum class ISA{
    addi,
    jalr,
    add,
    lui,
    lw,
    lbu,
    sw,
    sb,
    ebreak,
    invalid,
};
//指令集解码器的结构体
struct isa_RV32I{
    static ISA decode(uint32_t inst){
        uint32_t opcode = inst & 0x7f;
        uint32_t funct3 = (inst >> 12) & 0x07;
        uint32_t funct7 = (inst >> 25) & 0x7f;
        uint32_t funct12 = (inst >> 20) & 0xfff;
        switch (opcode) {

            // ADDI
            case 0x13:
                if (funct3 == 0x0)
                    return ISA::addi;
                break;

            // JALR
            case 0x67:
                if (funct3 == 0x0)
                    return ISA::jalr;
                break;

            // ADD
            case 0x33:
                if (funct3 == 0x0 && funct7 == 0x00)
                    return ISA::add;
                break;
            
            // LUI
            case 0x37:
                return ISA::lui;
                break;
            
            //LW
            case 0x03:
                if(funct3 == 0x02){
                    return ISA::lw;
                }
            //LBU
                if(funct3 == 0x04){
                    return ISA::lbu;
                }
                break;
            
            //  SW
            case 0x23:
                if(funct3 == 0x02){
                    return ISA::sw;
                }
            //  SB
                if(funct3 == 0x00){
                    return ISA::sb;
                }
                break;
            //  EBREAK
            case 0x73:
                if(funct12 == 0x01 && funct3 == 0x00){
                    return ISA::ebreak;
                }
                break;

            default:
                break;
        }
        return ISA::invalid;
    }
 };
//********ROM 里面写代码 *********//
const uint32_t Inst_memory[MEM_SIZE]={
    0x01400513,  // 0x00 addi a0,zero,20
    0x010000e7,  // 0x04 jalr ra,16(zero)
    0x00c000e7,  // 0x08 jalr ra,12(zero)
    0x00100073,  // 0x0C ebreak
    0x00a50513,  // 0x10 addi a0,a0,10
    0x00008067   // 0x14 jalr zero,0(ra)
    };
/*00000000 <_start>:
   0:	01400513          	addi	a0,zero,20
   4:	010000e7          	jalr	ra,16(zero) # 10 <fun>
   8:	00c000e7          	jalr	ra,12(zero) # c <halt>

0000000c <halt>:
   c: 00100073 ebreak

00000010 <fun>:
  10:	00a50513          	addi	a0,a0,10
  14:	00008067          	jalr	zero,0(ra)
*/
const uint32_t Data_memory[MEM_SIZE]={
    0x00000000,  // 0x00
    0x00000000,  // 0x04
    0x00000000,  // 0x08
    0x00000000,  // 0x0C
    0x00000000,  // 0x10
    0x00000000,  // 0x14
    0x00000000,  // 0x18
    0x00000000   // 0x1C
};
uint32_t next_PC=0;
uint32_t PC=0;
uint32_t R[32];
uint8_t M[MEM_SIZE] ;//以一个字节为单位的存储单元 可以用于访问ROM和RAM


uint32_t fetch_inst();
bool inst_cycle();
uint32_t pInstmem_read(uint32_t PC);

uint32_t fetch_inst(void) {
    if (PC > MEM_SIZE - 4) {
        std::fprintf(stderr, "Instruction fetch out of bounds: PC=0x%08x\n", PC);
        std::exit(EXIT_FAILURE);
    }

    uint32_t inst =
        (uint32_t)M[PC] |                //|按位或是用于拼接的 把后面的1的部分置1
        ((uint32_t)M[PC + 1] << 8) |
        ((uint32_t)M[PC + 2] << 16) |
        ((uint32_t)M[PC + 3] << 24);

    return inst;
}

uint32_t pInstmem_read(uint32_t PC){
    return Inst_memory[PC/4];//返回当前PC值对应的rom 一定要/4 因为每次都是PC+4
};

bool inst_cycle(void){
    //1.取指
    uint32_t inst=fetch_inst();
    //2.解码
    uint32_t rd=(inst>>7&0x1f);
    uint32_t rs1=(inst>>15&0x1f);
    uint32_t rs2=(inst>>20&0x1f);

    //3.获取指令类型
    ISA isa=isa_RV32I::decode(inst);

    //这里注意 因为立即数是有符号的 所以我们要进行符号扩展
    //GPR是32位的 我的imm取出来是要存放在一个32位的寄存器当中 所以要把12位扩展成32位
    int32_t imm_I=(inst>>20&0xfff);//针对I型指令的imm扩展
    if(imm_I & 0x800){
        imm_I-=0x1000;
    }

    int32_t imm_U=(inst>>12&0xfffff)<<12;//针对U型指令的imm扩展  右移12位 来置0

    int32_t imm_S=((inst>>25 & 0x7f)<<5) | (inst>>7 & 0x1f);
    if(imm_S & 0x800){
        imm_S-=0x1000;
    }

    //4.执行
    next_PC=PC+4;
    switch (isa){
        case ISA::addi:
            if(rd!=0){
                R[rd]=imm_I+R[rs1];
            }
            break;
            
        case ISA::jalr:
            //先用旧 rs1 计算目标，再写 rd；目标地址最低位清零。
            next_PC=(R[rs1]+imm_I)&~1u;
            if(rd!=0){
                R[rd]=PC+4;
            }
            break;
        
        case ISA::add:
            if(rd!=0){
                R[rd]=R[rs1]+R[rs2];
            }
            break;

        case ISA::lui:
            if(rd!=0){ //只有写入指令才会关注rd是不是为0
                R[rd]=imm_U;
            }
            std::printf("inn_U %u\n",imm_U);
            break;
        
        case ISA::lw: {
            const uint32_t addr_I = R[rs1] + imm_I;
            const uint32_t value = uint32_t(M[addr_I]) |
                                   (uint32_t(M[addr_I + 1]) << 8) |
                                   (uint32_t(M[addr_I + 2]) << 16) |
                                   (uint32_t(M[addr_I + 3]) << 24);
            if (rd != 0) R[rd] = value;
            break;
        }
        case ISA::lbu: {
            const uint32_t addr_I = R[rs1] + imm_I;
            const uint32_t value = M[addr_I];
            if (rd != 0) R[rd] = value;
            break;
        }
        case ISA::sw: {
            const uint32_t addr_S = R[rs1] + imm_S;
            const uint32_t data = R[rs2];
            M[addr_S]     = uint8_t(data);
            M[addr_S + 1] = uint8_t(data >> 8);
            M[addr_S + 2] = uint8_t(data >> 16);
            M[addr_S + 3] = uint8_t(data >> 24);
            break;
        }
        case ISA::sb: {
            const uint32_t addr_S = R[rs1] + imm_S;
            M[addr_S] = uint8_t(R[rs2]);
            break;
        }
        case ISA::ebreak: {
            return false;//然后检查主函数的返回值就可以知道是否需要跳转了
            break;
        }
        case ISA::invalid:
            break;

    }
    PC=next_PC;
return true;
}
