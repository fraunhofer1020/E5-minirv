package playground
import spinal.core._

case class EXU() extends Component{
    val io = new Bundle{
    //alu输入选择信号
    val alu_a_src = in Bool()
    val alu_b_src = in Bool()
    //alu用于计算的数据
    val imm = in (SInt(32 bits))
    val Readdata1 = in (SInt(32 bits))
    val Readdata2 = in (SInt(32 bits))

    //alu计算结果输出
    val alu_result = out (SInt(32 bits))

    //alu跳转信号输出
    val jump_target = out (UInt(32 bits))

    }
    //*********中间信号定义***********//
    //ALU输入：分成Ain Bin 其中Ain mux（R[rs1]:1 0：0）Bin mux（R[rs2]:1 imm:0）
    val alu_op = new Bundle{//alu操作数
    val alu_ain = SInt(32 bits)
    val alu_bin = SInt(32 bits)
    }
     alu_op.alu_ain := Mux(io.alu_a_src, io.Readdata1, S(0, 32 bits))
     alu_op.alu_bin := Mux(io.alu_b_src, io.Readdata2, io.imm)
    //*********execute***********//
    //addi  //add  //lw
        io.alu_result := alu_op.alu_ain + alu_op.alu_bin

    //jalr
        io.jump_target := (alu_op.alu_ain + alu_op.alu_bin).asUInt & ~U(1, 32 bits)//这里这个1要这么写 无法1位和32位去计算 不会自动扩展

    //lui
        io.alu_result := alu_op.alu_bin

    //lbu
        

}