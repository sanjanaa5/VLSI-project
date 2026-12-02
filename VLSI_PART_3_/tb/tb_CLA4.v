
`timescale 1ns/1ps

module tb_CLA4;

    reg [3:0] a, b;
    reg cin;

    wire [3:0] sum;
    wire cout;

    integer i, j, k;
    integer errors = 0;

    reg [4:0] expected;

    // Instantiate CLA4
    CLA4 dut (
        .a(a),
        .b(b),
        .cin(cin),
        .sum(sum),
        .cout(cout)
    );

    initial begin

        // Generate waveform
        $dumpfile("CLA4.vcd");
        $dumpvars(0, tb_CLA4);

        // Display output
        $monitor("Time=%0t | A=%h | B=%h | Cin=%b | Sum=%h | Cout=%b",
                 $time, a, b, cin, sum, cout);

        // Directed test cases

        a=4'h0; b=4'h0; cin=0; #10;
        a=4'hF; b=4'h0; cin=1; #10;
        a=4'hF; b=4'hF; cin=1; #10;
        a=4'hA; b=4'h5; cin=0; #10;
        a=4'hA; b=4'h5; cin=1; #10;
        a=4'h8; b=4'h8; cin=0; #10;

        // Exhaustive testing
        for (i=0; i<16; i=i+1) begin
            for (j=0; j<16; j=j+1) begin
                for (k=0; k<2; k=k+1) begin

                    a = i;
                    b = j;
                    cin = k;

                    #5;

                    expected = i + j + k;

                    if ({cout, sum} !== expected) begin

                        errors = errors + 1;

                        $display("FAIL: A=%h B=%h Cin=%b",
                                 a, b, cin);

                        $display("Expected=%h Actual=%b%h",
                                 expected, cout, sum);

                    end

                end
            end
        end

        // Final result
        if (errors == 0)
            $display("CLA4: ALL 512 TESTS PASSED");
        else
            $display("CLA4: %0d ERRORS FOUND", errors);

        $finish;

    end

endmodule
