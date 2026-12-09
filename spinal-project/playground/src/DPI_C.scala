package playground
import spinal.core._

case class Ebreak() extends BlackBox(){
    val io = new Bundle {
        //ebreak相关信号
        val ebreak_flag = in Bool()
        val ebreak = out Bool()
    }
    noIoPrefix()//去除端口默认的io_前缀
    
    addRTLPath("./vsrc/dpi_c.sv")//关联外部RTL源文件

}

case class Memory() extends BlackBox(){
    val io = new Bundle {
        // 时钟和复位
        val clock = in Bool()
        val reset = in Bool()
        // 存储器控制
        val valid = in Bool()
        val MemWr = in Bool()
        // 读内存接口
        val raddr = in UInt(32 bits)
        val rdata = out UInt(32 bits)
        // 写内存接口
        val waddr = in UInt(32 bits)
        val wdata = in UInt(32 bits)
        val wmask = in Bits(4 bits)
    }

    noIoPrefix()//去除端口默认的io_前缀
    
    addRTLPath("./vsrc/dpi_c.sv")//关联外部RTL源文件
}