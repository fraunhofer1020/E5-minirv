package playground

import spinal.core._
case class Top() extends Component{
val io = new Bundle {
    val Inst = in UInt(32 bits)
    val PC = out UInt(32 bits)
    val ebreak = out Bool()
}
//例化所有的模块 在top当中去连接所有的模块 
val ifu = new IFU()
val idu = new IDU()
val exu = new EXU()
val lsu = new LSU()
val wbu = new WBU()
val gpr = new GPR()
val dpi_c_Ebreak = new Ebreak()
val memory = new Memory()

//********IFU连线********//
//从WBU当中获取PC_reg的输入
ifu.io.PC_reg := wbu.io.NextPC
ifu.io.reset := ClockDomain.current.isResetActive
ifu.io.InstIn := io.Inst
io.PC := ifu.io.PC_out

//********IDU连线********//
//IDU从IFU当中取指令：
idu.io.Inst := ifu.io.Inst.asSInt

//********EXU连线********//
//EXU从GPR当中读取数据
exu.io.Readdata1 := gpr.io.Readdata1
exu.io.Readdata2 := gpr.io.Readdata2
//EXU从IDU当中取ALU输入控制信号
exu.io.alu_a_src := idu.ctrl.alu_a_src
exu.io.alu_b_src := idu.ctrl.alu_b_src
//EXU从IDU当中获取imm
exu.io.imm := idu.io.imm

//********LSU连线********//
//使能信号
lsu.io.valid := idu.ctrl.valid
//读信号
lsu.io.raddr := exu.io.alu_result.asUInt
lsu.io.rdata := memory.io.rdata.asSInt
//写信号
lsu.io.MemWr := idu.ctrl.MemWr
lsu.io.waddr := exu.io.alu_result.asUInt
lsu.io.wdata := gpr.io.Readdata2
//访存控制信号
lsu.io.MemOp := idu.ctrl.MemOp


//********WBU连线********//
//处理PC跳转逻辑:从IDU获取跳转flag 从EXU获取跳转目标
wbu.io.jump_flag := idu.ctrl.jump_flag
wbu.io.jump_target := exu.io.jump_target
//从IFU获取顺序执行的PC_Plus4
wbu.io.PC_plus4 := ifu.io.PC_plus4
wbu.io.alu_result := exu.io.alu_result
//////寄存器写入相关//////
//从LSU获取GPR写入数据
wbu.io.load_data := lsu.io.load_data
wbu.io.MemtoReg := idu.ctrl.MemtoReg



//********GPR连线********//
//从IDU当中获取操作地址
gpr.io.rd := idu.io.rd
gpr.io.rs1 := idu.io.rs1
gpr.io.rs2 := idu.io.rs2
//从IDU当中获取写入使能信号
gpr.io.RegWrite := idu.ctrl.RegWrite
gpr.io.Writedata := wbu.io.WriteData
//从IFU当中获取reset信号
gpr.io.reset := ifu.io.reset_out

//********DPI_C连线********//
///ebreak部分///
dpi_c_Ebreak.io.ebreak_flag := idu.ctrl.ebreak_flag
io.ebreak := dpi_c_Ebreak.io.ebreak
///memory部分///
//使能信号
memory.io.valid := idu.ctrl.valid
//读信号
memory.io.raddr := exu.io.alu_result.asUInt

//******时钟信号驱动******//
//ClockDomain.current是取出现在使用的时钟域 否则sv里面的时钟没有归属 
//sv里面的时钟要和其余的Reg类型的变量一起来处理
memory.io.clock := ClockDomain.current.readClockWire//取出当前时钟域的时钟信号
memory.io.reset := ClockDomain.current.isResetActive//取出当前时钟域的复位信号

memory.io.wmask :=lsu.io.wmask  //lsu当中决定写入memory的第几位
//写信号
memory.io.MemWr := idu.ctrl.MemWr
memory.io.waddr := exu.io.alu_result.asUInt
memory.io.wdata := gpr.io.Readdata2.asUInt

}