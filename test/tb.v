`default_nettype none
`timescale 1ns / 1ps

/* This testbench just instantiates the module and makes some convenient wires
   that can be driven / tested by the cocotb test.py.
*/
module tb ();

  // Dump the signals to a FST file. You can view it with gtkwave or surfer.
  initial begin
    $dumpfile("tb.fst");
    $dumpvars(0, tb);
    #1;
  end

  // Wire up the inputs and outputs:
  reg clk;
  reg rst_n;
  reg ena;
  reg [7:0] ui_in;
  reg [7:0] uio_in;
  wire [7:0] uo_out;
  wire [7:0] uio_out;
  wire [7:0] uio_oe;
`ifdef GL_TEST
  wire VPWR = 1'b1;
  wire VGND = 1'b0;
`endif

`ifdef GL_TEST
  tt_um_chickenkatsudon_epiano user_project (
`else
  // Make RTL tests run faster: read the keys every 2048 clocks instead of
  // 65536, and run the envelopes (note fade) 4x faster.
  tt_um_chickenkatsudon_epiano #(.KEY_TICK_LOG2(11), .ENV_TICK_LOG2(12)) user_project (
`endif

      // Include power ports for the Gate Level test:
`ifdef GL_TEST
      .VPWR(VPWR),
      .VGND(VGND),
`endif

      .ui_in  (ui_in),    // Dedicated inputs
      .uo_out (uo_out),   // Dedicated outputs
      .uio_in (uio_in),   // IOs: Input path
      .uio_out(uio_out),  // IOs: Output path
      .uio_oe (uio_oe),   // IOs: Enable path (active high: 0=input, 1=output)
      .ena    (ena),      // enable - goes high when design is selected
      .clk    (clk),      // clock
      .rst_n  (rst_n)     // not reset
  );

  // A stand-in for the low-pass filter on the board: count the 1s on the
  // audio pin over each 192 clocks (one audio sample of the chip: 3 voices x
  // 64 clocks). level goes 0..192, 96 = silence.
  wire       audio = uio_out[7];
  reg  [8:0] count;
  reg  [7:0] phase;
  reg  [8:0] level;
  reg        level_valid;
  always @(posedge clk) begin
    if (!rst_n) begin
      count <= 0;
      phase <= 0;
      level <= 0;
      level_valid <= 0;
    end else begin
      phase <= (phase == 8'd191) ? 8'd0 : phase + 8'd1;
      if (phase == 8'd191) begin
        level <= count + {8'd0, audio};
        level_valid <= 1;
        count <= 0;
      end else begin
        count <= count + {8'd0, audio};
      end
    end
  end

endmodule
