package playground
import spinal.core._

case class GPR() extends Component{
    val io = new Bundle{
        val reset = in Bool()
    //读数据
        val rs1 = in (UInt(5 bits))//rs1 rs2 都是读取地址的index
        val rs2 = in (UInt(5 bits))
        val RegWrite = in Bool()
        val Readdata1 = out(SInt(32 bits))//readdata1  2 才是真正读取的数据 
        val Readdata2 = out(SInt(32 bits)) 
         
    //写数据
        val rd = in (UInt(5 bits))//rd是写入数据地址的index
        val Writedata = in(SInt(32 bits))

    }


    //GPR相关定义与读写操作
    val GPR = Vec.fill(32)(Reg(SInt(32 bits)) init(0)) //这里是reg类型 初始化为0 创建32个GPR 每个32位
    //读数据且x0恒为0
    io.Readdata1 := Mux((io.rs1 === 0),(S(0, 32 bits)),GPR(io.rs1))
    io.Readdata2 := Mux((io.rs2 === 0),(S(0, 32 bits)),GPR(io.rs2))
    //写数据 只能在时钟上升沿的时候写入 归于时序逻辑
    when(io.rd =/= 0 && io.RegWrite && !io.reset){
        GPR(io.rd) := io.Writedata
    }
}