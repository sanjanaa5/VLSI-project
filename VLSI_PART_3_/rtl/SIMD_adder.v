`timescale 1ns/1ps
module SIMD_adder (
    input  [7:0] A,
    input  [7:0] B,
    input        Cin,
    input        SIMD_MODE,

    output [7:0] Sum,
    output       Cout_Low,
    output       Cout_High
);

    wire C4;
    wire Cin_Upper;

    // Carry selection
    // Mode 0: Propagate carry to upper CLA
    // Mode 1: Force upper CLA carry input to zero

    assign Cin_Upper = (SIMD_MODE == 1'b0) ? C4 : 1'b0;

    // Lower 4-bit CLA
    CLA4 CLA0 (
        .a(A[3:0]),
        .b(B[3:0]),
        .cin(Cin),
        .sum(Sum[3:0]),
        .cout(C4)
    );

    // Upper 4-bit CLA
    CLA4 CLA1 (
        .a(A[7:4]),
        .b(B[7:4]),
        .cin(Cin_Upper),
        .sum(Sum[7:4]),
        .cout(Cout_High)
    );

    // Lower CLA carry output
    assign Cout_Low = C4;

endmodule
