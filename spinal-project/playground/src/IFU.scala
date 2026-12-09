package playground
import spinal.core._

case class IFU() extends Component{
    val io = new Bundle{
        val reset =in Bool()
        val PC_reg = in UInt(32 bits)
        
        val PC_plus4 = out UInt(32 bits)
        val PC_out = out UInt(32 bits)
        val Inst = out (UInt(32 bits))
        val InstIn = in UInt(32 bits)

        val reset_out = out Bool()
    }
    val pc = Reg(UInt(32 bits)) init(0)
    io.reset_out := io.reset
    io.PC_out := pc

    when(io.reset){
        pc := 0
        io.PC_plus4:=0
        io.Inst:=0
    }.otherwise{
        pc := io.PC_reg
        io.PC_plus4:= pc + 4
        io.Inst := io.InstIn
    }
    
}
