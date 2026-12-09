package playground
import spinal.core._

case class IDU() extends Component{
    val io = new Bundle{//拆解指令部分
        val Inst = in (SInt(32 bits))

        val imm = out (SInt(32 bits))
        val rs1 = out (UInt(5 bits))
        val rd = out (UInt(5 bits))
        val rs2 = out (UInt(5 bits))
        val opcode = out (UInt(7 bits))
        val funct3 = out (UInt(3 bits))
        val funct7 = out (UInt(7 bits))
        val funct12 = out (UInt(12 bits))

    }
     //控制信号
    val ctrl = new Bundle {
        //alu控制信号：
        val alu_a_src = out Bool()
        val alu_b_src = out Bool()
        //data memory 读/写使能信号
        val MemOp = out UInt(3 bits)    //宽度为3bit，控制数据存储器读写格式
        //GPR写使能信号
        val RegWrite = out Bool()       //控制是否对寄存器rd进行写回，为1时写回寄存器
        //PC跳转控制信号
        val jump_flag = out Bool()
        //中断信号ebreak
        val ebreak_flag = out Bool()
        //////内存控制相关信号//////
        //内存访问有效标志
        val valid = out Bool()          //是否访问数据内存
        //写内存使能标志
        val MemWr = out Bool()          //控制是否对数据存储器进行写入，为1时写回存储器。
        //////reg写入数据选择///////
        val MemtoReg = out Bool()    // 选择寄存器rd写回数据来源，为0时选择ALU输出，为1时选择数据存储器输出。


    }

    //寄存器位提取
    val instr = io.Inst.asBits
    io.rs1 := instr(15, 5 bits).asUInt
    io.rs2 := instr(20, 5 bits).asUInt
    io.rd := instr(7, 5 bits).asUInt
    io.opcode := instr(0, 7 bits).asUInt
    io.funct3 := instr(12, 3 bits).asUInt
    io.funct7 := instr(25, 7 bits).asUInt
    io.funct12 := instr(20, 12 bits).asUInt
    //imm生成器
    switch(io.opcode) {
    // I-Type
    is(U"0010011", U"0000011", U"1100111") {
        io.imm := instr(31 downto 20).asSInt.resize(32)
    }
    // S-Type
    is(U"0100011") {
        io.imm := (instr(31 downto 25) ## instr(11 downto 7)).asSInt.resize(32)
        }
    // U-Type
    is(U"0110111", U"0010111") {
        io.imm := (instr(31 downto 12) ## B(0, 12 bits)).asSInt
        }
    default {
        io.imm := S(0, 32 bits)
        }
    }

    //********Inst译码控制信号输出********//
    //alu控制逻辑：分成Ain Bin 其中Ain mux（R[rs1]:1 0：0）Bin mux（R[rs2]:1 imm:0）
    ctrl.alu_a_src := False
    ctrl.alu_b_src := False
    ctrl.MemOp := U(0, 3 bits)
    ctrl.MemtoReg := False
    ctrl.valid := False
    ctrl.MemWr := False
    ctrl.RegWrite := False
    ctrl.jump_flag := False
    //system指令初始值赋值：
    ctrl.ebreak_flag := False
    //decoder
    when(io.opcode === U(0x13, 7 bits) && io.funct3 === U(0, 3 bits)){//addi
        ctrl.alu_a_src := True
        ctrl.alu_b_src := False
        ctrl.RegWrite := True
    }.elsewhen(io.opcode === U(0x67, 7 bits) && 
    io.funct3 === U(0, 3 bits)){//jalr
        ctrl.alu_a_src := True
        ctrl.alu_b_src := False
        ctrl.RegWrite := True
        ctrl.jump_flag := True
    }.elsewhen( //ebreak
    io.opcode === U(0x73, 7 bits) &&
    io.funct3 === U(0, 3 bits) &&
    io.funct12 === U(1, 12 bits)
    ) {
    ctrl.ebreak_flag := True
    }.elsewhen(io.opcode === U(0x33, 7 bits) && 
    io.funct3 === U(0, 3 bits) && 
    io.funct7 === U(0, 7 bits)//add
    ) {
    ctrl.alu_a_src := True
    ctrl.alu_b_src := True
    ctrl.RegWrite := True
    }.elsewhen(io.opcode === U(0x37, 7 bits) )//lui
     {
    ctrl.alu_a_src := False
    ctrl.alu_b_src := False
    ctrl.RegWrite := True
    }.elsewhen(//lw lbu
    io.opcode === U(0x03, 7 bits) &&
    (io.funct3 === U(2, 3 bits) || io.funct3 === U(4, 3 bits))
    ) {
    ctrl.alu_a_src := True        // A 选 R[rs1]
    ctrl.alu_b_src := False       // B 选 imm
    ctrl.valid := True            // 访问数据内存，MemWr 保持 False
    ctrl.RegWrite := True         // 写回 rd
    ctrl.MemtoReg := True         // 写回值来自 LSU
    ctrl.MemOp := io.funct3       // lw = 010，lbu = 100
    }.elsewhen(//sw sb
    io.opcode === U(0x23, 7 bits) &&
    (io.funct3 === U(2, 3 bits) || io.funct3 === U(0, 3 bits))
    ) {
    ctrl.alu_a_src := True        // A 选 R[rs1]
    ctrl.alu_b_src := False       // B 选 imm
    ctrl.valid := True            // 访问数据内存，MemWr 保持 True
    ctrl.MemWr := True            // 写回数据内存
    ctrl.MemOp := io.funct3       // lw = 010，lbu = 100
    }
        
}