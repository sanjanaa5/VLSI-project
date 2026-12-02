`timescale 1ns/1ps
module SIMD_top (
    input         clk,
    input  [15:0] sw,        // sw[15:8]=A, sw[7:0]=B
    input  [2:0]  btn,       // btn0=toggle Cin, btn1=toggle MODE, btn2=toggle auto
    output [15:0] led,       // see mapping below
    output [7:0]  pmodA,     // Sum[7:0]
    output [4:0]  pmodB      // {tick, mode, cin, Cout_High, Cout_Low}
);
    // ~763 Hz update tick (100 MHz / 2^17)
    reg [16:0] div = 0;
    reg [15:0] cnt = 0;
    wire tick = (div == 0);
    always @(posedge clk) begin
        div <= div + 1;
        if (tick) cnt <= cnt + 1;
    end

    // Button sync + toggle (sampled at tick = debounce)
    reg [2:0] b1 = 0, b2 = 0, bprev = 0;
    reg cin_t = 0, mode_t = 0, auto_t = 0;
    always @(posedge clk) begin
        b1 <= btn; b2 <= b1;
        if (tick) begin
            bprev <= b2;
            if (b2[0] & ~bprev[0]) cin_t  <= ~cin_t;
            if (b2[1] & ~bprev[1]) mode_t <= ~mode_t;
            if (b2[2] & ~bprev[2]) auto_t <= ~auto_t;
        end
    end

    // Input registers (Fig. 1(i) style)
    reg [7:0] A_r = 0, B_r = 0;
    reg       cin_r = 0, mode_r = 0;
    always @(posedge clk) if (tick) begin
        A_r    <= auto_t ? cnt[7:0]  : sw[15:8];
        B_r    <= auto_t ? cnt[15:8] : sw[7:0];
        cin_r  <= cin_t;
        mode_r <= mode_t;
    end

    // DUT
    wire [7:0] sum_w;
    wire       cl_w, ch_w;
    SIMD_adder u_simd (.A(A_r), .B(B_r), .Cin(cin_r), .SIMD_MODE(mode_r),
                       .Sum(sum_w), .Cout_Low(cl_w), .Cout_High(ch_w));

    // Output registers
    reg [7:0] sum_r = 0;
    reg       cl_r = 0, ch_r = 0;
    always @(posedge clk) if (tick) begin
        sum_r <= sum_w; cl_r <= cl_w; ch_r <= ch_w;
    end

    // LED0-7 = Sum, LED8 = Cout_Low, LED9 = Cout_High,
    // LED13 = Cin, LED14 = MODE, LED15 = auto
    assign led   = {auto_t, mode_t, cin_t, 3'b000, ch_r, cl_r, sum_r};
    assign pmodA = sum_r;
    assign pmodB = {tick, mode_r, cin_r, ch_r, cl_r};
endmodule