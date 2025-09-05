`timescale 1ns / 1ps

module testAlu;
    parameter NUM_BITS = 8;
    // Inputs (use regs)
    reg [NUM_BITS-1:0] A,B;
    reg [2:0] sel;
    
    // Outputs (use wires)
    wire [NUM_BITS-1:0] C;
    
    // For counter 
    integer countOp = 0;
    
    // Instantiate ALU
    Alu #(.NUM_BITS(8)) U0 (.A(A), .B(B), .op(sel), .C(C));
    
    // Initial blocks occurs only once at time zero
    initial begin
        for (countOp = 0; countOp < 7; countOp = countOp + 1) begin
            A = countOp;
            B = countOp + 1;
            sel = countOp;
            #5;
            $display("C=%d\n",C);
        end            
        
        $stop;
        $finish;                                
    end
endmodule
