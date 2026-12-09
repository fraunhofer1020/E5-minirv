package playground
import spinal.core._

case class LSU() extends Component{
    val io = new Bundle{
        val valid = in Bool()
        //读内存相关信号
        val raddr = in UInt(32 bits)
        val rdata = in SInt(32 bits)//这个信号从DPI-C来
        //写内存相关信号    
        val MemWr = in Bool()   
        val waddr = in UInt(32 bits)
        val wdata= in SInt(32 bits)
    }
//内存的访问和读取由pmem实现：

}
