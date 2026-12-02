
`timescale 1ns/1ps

module tb_SIMD_adder;

    // Inputs
    reg [7:0] A, B;
    reg Cin;
    reg SIMD_MODE;

    // Outputs
    wire [7:0] Sum;
    wire Cout_Low;
    wire Cout_High;

    // Test variables
    integer i, j, k, m;
    integer errors = 0;

    reg [4:0] low_temp;
    reg [4:0] high_temp;
    reg [7:0] expected_sum;
    reg expected_low;
    reg expected_high;

    // Instantiate SIMD adder
    SIMD_adder dut (
        .A(A),
        .B(B),
        .Cin(Cin),
        .SIMD_MODE(SIMD_MODE),
        .Sum(Sum),
        .Cout_Low(Cout_Low),
        .Cout_High(Cout_High)
    );

    // Waveform generation
    initial begin
        $dumpfile("SIMD_adder.vcd");
        $dumpvars(0, tb_SIMD_adder);
    end

    // Display signals
    initial begin
        $monitor("Time=%0t | MODE=%b | A=%h | B=%h | Cin=%b | Sum=%h | C4=%b | Cout_High=%b",
                 $time, SIMD_MODE, A, B, Cin,
                 Sum, Cout_Low, Cout_High);
    end

    // Task to check a test case
    task check_result;

        input [7:0] test_A;
        input [7:0] test_B;
        input test_Cin;
        input test_MODE;

        input [7:0] exp_sum;
        input exp_low;
        input exp_high;

        begin

            A = test_A;
            B = test_B;
            Cin = test_Cin;
            SIMD_MODE = test_MODE;

            #10;

            if ((Sum === exp_sum) &&
                (Cout_Low === exp_low) &&
                (Cout_High === exp_high)) begin

                $display("PASS: MODE=%b A=%h B=%h SUM=%h",
                         SIMD_MODE, A, B, Sum);

            end
            else begin

                errors = errors + 1;

                $display("FAIL: MODE=%b A=%h B=%h",
                         SIMD_MODE, A, B);

                $display("Expected: SUM=%h C4=%b COUT=%b",
                         exp_sum, exp_low, exp_high);

                $display("Actual:   SUM=%h C4=%b COUT=%b",
                         Sum, Cout_Low, Cout_High);

            end

        end

    endtask

    // Main testing
    initial begin

        A = 0;
        B = 0;
        Cin = 0;
        SIMD_MODE = 0;

        #10;

        $display("\n==============================");
        $display(" SIMD ADDER TESTING STARTED");
        $display("==============================");

        // --------------------------------
        // MODE 0: 8-BIT ADDITION
        // --------------------------------

        $display("\n---- 8-BIT MODE ----");

        check_result(8'h0F, 8'h01, 0, 0,
                     8'h10, 1, 0);

        check_result(8'hFF, 8'h01, 0, 0,
                     8'h00, 1, 1);

        check_result(8'hAA, 8'h55, 0, 0,
                     8'hFF, 0, 0);

        check_result(8'hF0, 8'h20, 0, 0,
                     8'h10, 0, 1);

        check_result(8'h12, 8'h23, 1, 0,
                     8'h36, 0, 0);

        // --------------------------------
        // MODE 1: DUAL 4-BIT ADDITION
        // --------------------------------

        $display("\n---- DUAL 4-BIT MODE ----");

        check_result(8'h32, 8'h15, 0, 1,
                     8'h47, 0, 0);

        check_result(8'hFF, 8'h01, 0, 1,
                     8'hF0, 1, 0);

        check_result(8'h99, 8'h66, 0, 1,
                     8'hFF, 0, 0);

        check_result(8'h0F, 8'h01, 0, 1,
                     8'h00, 1, 0);

        check_result(8'h12, 8'h23, 1, 1,
                     8'h36, 0, 0);

        // Stop waveform and monitor for exhaustive testing
        $dumpoff;
        $monitoroff;

        $display("\n---- EXHAUSTIVE TESTING ----");

        // Test every possible input combination
        for (m = 0; m < 2; m = m + 1) begin

            for (i = 0; i < 256; i = i + 1) begin

                for (j = 0; j < 256; j = j + 1) begin

                    for (k = 0; k < 2; k = k + 1) begin

                        A = i;
                        B = j;
                        Cin = k;
                        SIMD_MODE = m;

                        // Calculate expected lower CLA result
                        low_temp = (i % 16) + (j % 16) + k;

                        // Calculate expected upper CLA result
                        if (m == 0)
                            high_temp = (i / 16) + (j / 16) + low_temp[4];
                        else
                            high_temp = (i / 16) + (j / 16);

                        expected_sum = {high_temp[3:0],
                                        low_temp[3:0]};

                        expected_low = low_temp[4];
                        expected_high = high_temp[4];

                        #1;

                        if ((Sum !== expected_sum) ||
                            (Cout_Low !== expected_low) ||
                            (Cout_High !== expected_high)) begin

                            errors = errors + 1;

                            if (errors <= 10)
                                $display("FAIL: MODE=%b A=%h B=%h Cin=%b",
                                         SIMD_MODE, A, B, Cin);

                        end

                    end
                end
            end
        end

        // Final result
        $display("\n==============================");

        if (errors == 0)
            $display("SIMD ADDER: ALL 262144 TESTS PASSED");
        else
            $display("SIMD ADDER: %0d ERRORS FOUND", errors);

        $display("==============================");

        $finish;

    end

endmodule
