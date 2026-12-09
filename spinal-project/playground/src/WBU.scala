package playground
import spinal.core._

case class WBU() extends Component{
    val io = new Bundle{
        //*******跳转逻辑处理（PC）*******//
        //alu数据输入
        val alu_result = in (SInt(32 bits))
        //跳转数据输入
        val jump_target = in (UInt(32 bits))
        val jump_flag = in Bool()               //决定输入到哪个GPR 1：写入jalr的PC_plus4 
                                                //0：写入alu_result
        //正常顺序执行PC输入
        val PC_plus4 = in (UInt(32 bits))

        //NextPC输出
        val NextPC = out(UInt(32 bits))
        
        //*******寄存器（GPR）写入处理*******//、
        val WriteData = out (SInt(32 bits))//最终要写入到GPR的数据
        val MemtoReg = in Bool() // 0:alu_result 1:mem out
        val load_data = in (SInt(32 bits)) // LSU 从MEM当中取出来的数据
    }


    //*******跳转逻辑处理（PC）*******//
    io.NextPC := Mux(io.jump_flag, io.jump_target, io.PC_plus4)
    //当执行jalr的时候 将对应的PC_plus4写入对应的R[rd]中
    
    //*******寄存器（GPR）写入处理*******//
    //当执行jalr的时候 将对应的PC_plus4写入对应的R[rd]中
    io.WriteData := Mux(io.jump_flag, io.PC_plus4.asSInt,
                Mux(io.MemtoReg, io.load_data, io.alu_result))

}