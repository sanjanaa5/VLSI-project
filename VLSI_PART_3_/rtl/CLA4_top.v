`timescale 1ns/1ps
module CLA4_top (
    input        clk,        // 100 MHz board clock
    input  [8:0] sw,         // sw[3:0]=a, sw[7:4]=b, sw[8]=cin
    input        auto,       // sw[15]: 1 = counter-generated test patterns
    output [4:0] led,        // {cout, sum}
    output [7:0] pmod        // to scope: {a0, cin, trig, cout, sum[3:0]}
);
    // Pattern rate: 100 MHz / 2^17 = ~763 Hz (easy to see on a scope)
    reg [16:0] div = 0;
    reg [8:0]  cnt = 0;
    wire tick = (div == 0);
    always @(posedge clk) begin
        div <= div + 1;
        if (tick) cnt <= cnt + 1;
    end

    // Input registers
    reg [3:0] a_r, b_r;
    reg       cin_r;
    always @(posedge clk) if (tick) begin
        a_r   <= auto ? cnt[3:0] : sw[3:0];
        b_r   <= auto ? {cnt[4],cnt[6],cnt[5],cnt[7]} : sw[7:4];
        cin_r <= auto ? cnt[8]   : sw[8];
    end

    // Combinational CLA
    wire [3:0] sum_w;
    wire       cout_w;
    CLA4 u_cla (.a(a_r), .b(b_r), .cin(cin_r), .sum(sum_w), .cout(cout_w));

    // Output registers
    reg [3:0] sum_r;
    reg       cout_r;
    always @(posedge clk) if (tick) begin
        sum_r  <= sum_w;
        cout_r <= cout_w;
    end

    assign led  = {cout_r, sum_r};
    assign pmod = {a_r[0], cin_r, tick, cout_r, sum_r};
endmodule