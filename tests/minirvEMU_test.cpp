#define main minirv_demo_main
#include "../csrc/minirvEMU.cpp"
#undef main

#include <cassert>
#include <cstring>

static void reset_state() {
    std::memset(R, 0, sizeof R);
    std::memset(M, 0, sizeof M);
    PC = next_PC = 0;
}

static uint32_t i_inst(uint32_t opcode, unsigned rd, unsigned rs1, int32_t imm) {
    return ((static_cast<uint32_t>(imm) & 0xfff) << 20) |
           (rs1 << 15) | (rd << 7) | opcode;
}

static uint32_t r_inst(unsigned rd, unsigned rs1, unsigned rs2) {
    return (rs2 << 20) | (rs1 << 15) | (rd << 7) | 0x33;
}

static void put_inst(uint32_t address, uint32_t inst) {
    for (unsigned i = 0; i < 4; ++i)
        M[address + i] = (inst >> (8 * i)) & 0xff;
}

int main(int argc, char **argv) {
    if (sizeof M[0] != 1) {
        std::fprintf(stderr, "Memory entries must be bytes.\n");
        return 1;
    }
    if (argc > 1) {
        reset_state();
        if (std::strcmp(argv[1], "bad-pc") == 0) PC = 65533;
        else if (std::strcmp(argv[1], "wrap-pc") == 0) PC = UINT32_MAX;
        else if (std::strcmp(argv[1], "bad-rd") == 0) put_inst(0, i_inst(0x13, 16, 0, 0));
        else if (std::strcmp(argv[1], "bad-rs1") == 0) put_inst(0, i_inst(0x13, 5, 16, 0));
        else if (std::strcmp(argv[1], "bad-rs2") == 0) put_inst(0, r_inst(5, 1, 16));
        else if (std::strcmp(argv[1], "bad-opcode") == 0) put_inst(0, 0);
        else if (std::strcmp(argv[1], "bad-addi-funct3") == 0) put_inst(0, i_inst(0x13, 5, 0, 0) | 0x1000);
        else if (std::strcmp(argv[1], "bad-jalr-funct3") == 0) put_inst(0, i_inst(0x67, 5, 0, 0) | 0x1000);
        else if (std::strcmp(argv[1], "bad-add-funct3") == 0) put_inst(0, r_inst(5, 1, 2) | 0x1000);
        else if (std::strcmp(argv[1], "bad-add-funct7") == 0) put_inst(0, r_inst(5, 1, 2) | 0x40000000);
        else if (std::strcmp(argv[1], "bad-x0-rs1") == 0) put_inst(0, i_inst(0x13, 0, 16, 0));
        else if (std::strcmp(argv[1], "bad-jalr-rd") == 0) put_inst(0, i_inst(0x67, 16, 0, 0));
        else if (std::strcmp(argv[1], "bad-jalr-rs1") == 0) put_inst(0, i_inst(0x67, 0, 16, 0));
        else {
            std::fprintf(stderr, "Unknown test case: %s\n", argv[1]);
            return 2;
        }
        inst_cycle();
        return 0;
    }

    for (int i = 0; i < 5; ++i) inst_cycle();
    assert(PC == 20 && R[1] == 0x12345678 && R[10] == 0x100);
    for (int i = 5; i < 14; ++i) inst_cycle();
    assert(PC == 56 && R[0] == 0 && R[1] == 0xEFCDAB90);
    assert(M[0x100] == 0x90 && M[0x101] == 0xAB && M[0x102] == 0xCD && M[0x103] == 0xEF);

    reset_state();
    put_inst(0x100, 0x12345688);
    put_inst(0, i_inst(0x13, 1, 0, 0x100));
    put_inst(4, i_inst(0x03, 2, 1, 0) | (2u << 12));
    put_inst(8, i_inst(0x03, 3, 1, 0) | (4u << 12));
    for (int i = 0; i < 3; ++i) inst_cycle();
    assert(PC == 12 && R[0] == 0 && R[1] == 0x100);
    assert(R[2] == 0x12345688 && R[3] == 0x00000088);

    const uint32_t inputs[] = {0, 1, 0x7fffffff, 0xffffffff};
    for (uint32_t input : inputs) {
        for (int32_t imm12 = 0; imm12 < 4096; ++imm12) {
            reset_state();
            R[1] = input;
            put_inst(0, i_inst(0x13, 5, 1, imm12));
            const int32_t immediate = imm12 < 2048 ? imm12 : imm12 - 4096;
            const uint32_t expected = input + static_cast<uint32_t>(immediate);
            inst_cycle();
            assert(R[5] == expected && R[0] == 0 && PC == 4);
        }
    }
    reset_state();
    R[5] = 10;
    put_inst(0, i_inst(0x13, 5, 5, -1));
    put_inst(4, i_inst(0x13, 0, 5, 1));
    inst_cycle();
    assert(R[5] == 9 && PC == 4);
    inst_cycle();
    assert(R[0] == 0 && R[5] == 9 && PC == 8);

    const uint32_t operands[][2] = {
        {0, 0}, {7, 9}, {0xffffffff, 1}, {0x7fffffff, 1}, {0xffffffff, 0xffffffff}
    };
    const unsigned destinations[] = {3, 1, 2, 0};
    for (const auto &pair : operands) {
        for (unsigned rd : destinations) {
            reset_state();
            R[1] = pair[0]; R[2] = pair[1];
            put_inst(0, r_inst(rd, 1, 2));
            inst_cycle();
            assert(R[rd] == (rd == 0 ? 0 : pair[0] + pair[1]));
            assert(R[0] == 0 && PC == 4);
            assert(rd == 1 || R[1] == pair[0]);
            assert(rd == 2 || R[2] == pair[1]);
        }
    }
    reset_state();
    R[1] = 5;
    put_inst(0, r_inst(3, 0, 1)); put_inst(4, r_inst(4, 1, 0));
    put_inst(8, r_inst(1, 1, 1));
    inst_cycle(); assert(R[3] == 5 && PC == 4);
    inst_cycle(); assert(R[4] == 5 && PC == 8);
    inst_cycle(); assert(R[1] == 10 && PC == 12);

    struct JumpCase { uint32_t pc, base; int32_t imm; unsigned rd, rs1; uint32_t target; };
    const JumpCase jumps[] = {
        {0, 16, 3, 5, 1, 18}, {4, 24, -5, 5, 1, 18},
        {8, 0xfffffffe, 5, 5, 1, 2}, {12, 20, 0, 1, 1, 20},
        {16, 20, -2, 0, 1, 18}, {20, 0, 7, 5, 0, 6}
    };
    for (const JumpCase &jump : jumps) {
        reset_state();
        PC = jump.pc; R[jump.rs1] = jump.base;
        put_inst(PC, i_inst(0x67, jump.rd, jump.rs1, jump.imm));
        inst_cycle();
        assert(PC == jump.target && R[0] == 0);
        assert(R[jump.rd] == (jump.rd == 0 ? 0 : jump.pc + 4));
        assert(jump.rd == jump.rs1 || R[jump.rs1] == jump.base);
    }
    reset_state();
    PC = 65532;
    put_inst(PC, i_inst(0x13, 0, 0, 0));
    inst_cycle();
    assert(PC == 65536 && R[0] == 0);
    std::puts("Passed SW/SB readback, LW/LBU, 16384 ADDI cases, ADD aliases, JALR targets/links and fetch boundary.");
    return 0;
}
