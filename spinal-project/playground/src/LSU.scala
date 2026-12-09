package playground
import spinal.core._

case class LSU() extends Component{
    val io = new Bundle{
        val valid = in Bool()       //是否访存
        //读内存相关信号
        val raddr = in UInt(32 bits)//读地址    
        val rdata = in SInt(32 bits)//这个信号从DPI-C来  原始数据 要在LSU当中处理
        val load_data = out SInt(32 bits) // LSU 处理后的结果，后续送给 WBU 实际写入GPR的数据
        //写内存相关信号    
        val MemWr = in Bool()   
        val waddr = in UInt(32 bits)
        val wdata = in SInt(32 bits) //原始数据 要在LSU当中处理 这个数据是从GPR当中读取出来的
                                     // 最后写入DPI-C 进入c++当中的Data_memory中
        val wmask = out Bits(4 bits) // 写掩码，决定写入哪些字节
        val store_data = out SInt(32 bits) // LSU 处理后的结果，后续送给 Memory 实际写入内存的数据
        //具体访存类型 区分指令的
        val MemOp = in UInt(3 bits)
        //访存结果输出
        
    }
    //默认值处理：
    io.wmask := B"0000"
    io.store_data := 0
    io.load_data := 0
    //*********访存处理***********//

    //lw：
    when(io.MemOp === U(2, 3 bits)) { 
        io.load_data := io.rdata          // lw 直接使用完整的 32 位
    }
    //lbu：
    when(io.MemOp === U(4, 3 bits)) { 
        val lowByte = io.rdata(7 downto 0).asUInt//取低8位
        io.load_data := lowByte.resize(32).asSInt//把低8位零扩展到32位
    }

    //sw:
    when(io.MemOp === U(2, 3 bits)){
        io.wmask := B"1111"//写入全部32位
        io.store_data := io.wdata
    }
    //sb:
    when(io.MemOp === U(0, 3 bits)){
        val lowByte = io.wdata(7 downto 0).asUInt//取低8位
        io.wmask := B"0001"
        io.store_data := lowByte.resize(32).asSInt//把低8位零扩展到32位
    }

}
