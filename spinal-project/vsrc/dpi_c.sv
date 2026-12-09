module Ebreak(
    input wire ebreak_flag,
    output wire ebreak
    
);
    import "DPI-C" function void Ebreak (input int ebreak);
 assign ebreak = ebreak_flag;
endmodule

module Memory(
    input             clock,
    input             reset,
    input             valid,
    input             MemWr,
    input      [31:0] waddr,
    input      [31:0] wdata,
    input      [3:0]  wmask,
    input      [31:0] raddr,
    output reg [31:0] rdata
);
  import "DPI-C" function int pmem_read(input int raddr);
  import "DPI-C" function void pmem_write(input int waddr, input int wdata, input byte wmask);
  always @(posedge clock) begin
    if (reset) begin
    end
    else if(valid) begin
      if(MemWr) begin   // 写
        pmem_write(waddr, wdata, {4'b0, wmask});
      end
    end
  end

  always @(posedge clock) begin
    if (reset) begin 
      rdata <= 32'h0;
    end
    else if(valid) begin
      rdata <= pmem_read(raddr);
    end
  end
endmodule


