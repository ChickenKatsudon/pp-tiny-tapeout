/*
 * Copyright (c) 2026 Rithika
 * SPDX-License-Identifier: Apache-2.0
 *
 * Electric piano: a 4-voice polyphonic synthesizer.
 *
 *   12 keys (one octave, C to B): ui[7:0] = C C# D D# E F F# G,
 *                                 uio[3:0] = G# A A# B.
 *   uio[4] = octave up, uio[5] = octave down (one step per press, octaves 1-7).
 *   uio[6] = sustain pedal (held notes and released notes ring on).
 *
 *   Sound: 1-bit sigma-delta (PDM) on uo[7] and uio[7] (the Tiny Tapeout audio
 *   Pmod pin). A simple RC low-pass filter (e.g. 1 kOhm + 10 nF) turns it into
 *   an analog signal for an amplifier or headphones.
 *   uo[6:0] show the current octave number on the 7-segment display.
 *
 * How the sound is made (10 MHz clock):
 *   - Every 256 clocks the chip makes one audio sample (39 kHz sample rate).
 *   - The 256 clocks are split into 4 slots of 64, one per voice. The four
 *     voices sit in a ring of registers that rotates by one every slot, so a
 *     single shared circuit computes all four voices one after another.
 *   - Each voice is a tiny FM synth (like the classic 80s digital electric
 *     pianos): a sine wave whose phase is bent by another sine wave. The
 *     bending is strong right after the key is hit (bright "tine" attack) and
 *     fades faster than the volume, so the note mellows as it rings.
 *   - The volume envelope jumps to full when a key is hit, decays slowly while
 *     the key (or the sustain pedal) is held, and quickly when it is let go.
 *   - The 4 voices are added and turned into a 1-bit stream by a sigma-delta
 *     modulator running at the full 10 MHz.
 */

`default_nettype none

module tt_um_chickenkatsudon_epiano #(
    // Samples between envelope steps (64 samples = 1.6 ms)
    parameter ENV_TICK_SAMPLES = 64,
    // Samples between key scans (256 samples = 6.6 ms, also debounces the keys)
    parameter KEY_TICK_SAMPLES = 256
) (
    input  wire [7:0] ui_in,    // Dedicated inputs
    output wire [7:0] uo_out,   // Dedicated outputs
    input  wire [7:0] uio_in,   // IOs: Input path
    output wire [7:0] uio_out,  // IOs: Output path
    output wire [7:0] uio_oe,   // IOs: Enable path (active high: 0=input, 1=output)
    input  wire       ena,      // always 1 when the design is powered, so you can ignore it
    input  wire       clk,      // clock (10 MHz)
    input  wire       rst_n     // reset_n - low to reset
);

  // ---------------------------------------------------------------------------
  // Timing: cyc counts the 256 clocks of one sample. slot = which voice,
  // step = position inside the voice's 64 clocks.
  // ---------------------------------------------------------------------------
  reg  [7:0] cyc;
  wire [1:0] slot = cyc[7:6];
  wire [5:0] step = cyc[5:0];
  wire sample_end = (cyc == 8'd255);

  reg [7:0] env_div;
  reg [8:0] key_div;
  reg       env_tick;   // high for one whole sample period
  reg       key_tick;   // one clock pulse

  always @(posedge clk) begin
    if (!rst_n) begin
      cyc      <= 0;
      env_div  <= 0;
      key_div  <= 0;
      env_tick <= 0;
      key_tick <= 0;
    end else begin
      cyc      <= cyc + 8'd1;
      key_tick <= 0;
      if (sample_end) begin
        env_tick <= (env_div == ENV_TICK_SAMPLES - 1);
        env_div  <= (env_div == ENV_TICK_SAMPLES - 1) ? 8'd0 : env_div + 8'd1;
        key_tick <= (key_div == KEY_TICK_SAMPLES - 1);
        key_div  <= (key_div == KEY_TICK_SAMPLES - 1) ? 9'd0 : key_div + 9'd1;
      end
    end
  end

  // ---------------------------------------------------------------------------
  // Keys, octave buttons and sustain pedal (sampled slowly = debounced)
  // ---------------------------------------------------------------------------
  wire [11:0] keys_raw = {uio_in[3:0], ui_in[7:0]};

  reg [11:0] key_s;      // debounced key state
  reg [11:0] key_done;   // keys whose press has already started a note
  reg        up_s, down_s, sus_s;
  reg [2:0]  octave;     // 1..7

  always @(posedge clk) begin
    if (!rst_n) begin
      key_s  <= 0;
      up_s   <= 0;
      down_s <= 0;
      sus_s  <= 0;
      octave <= 3'd4;
    end else if (key_tick) begin
      key_s  <= keys_raw;
      up_s   <= uio_in[4];
      down_s <= uio_in[5];
      sus_s  <= uio_in[6];
      if (uio_in[4] && !up_s && !uio_in[5] && octave != 3'd7) octave <= octave + 3'd1;
      if (uio_in[5] && !down_s && !uio_in[4] && octave != 3'd1) octave <= octave - 3'd1;
    end
  end

  // Lowest newly pressed key
  wire [11:0] pending = key_s & ~key_done;
  reg  [3:0]  new_note;
  integer i;
  always @(*) begin
    new_note = 4'd0;
    for (i = 11; i >= 0; i = i - 1)
      if (pending[i]) new_note = i[3:0];
  end

  // ---------------------------------------------------------------------------
  // Voice ring: {note[3:0], octave[2:0], gate, env[11:0], phase[17:0]}
  // vring0 is the voice being worked on (the "head").
  // ---------------------------------------------------------------------------
  localparam VW = 38;
  reg [VW-1:0] vring0, vring1, vring2, vring3;

  wire [3:0]  h_note  = vring0[37:34];
  wire [2:0]  h_oct   = vring0[33:31];
  wire        h_gate  = vring0[30];
  wire [11:0] h_env   = vring0[29:18];
  wire [17:0] h_phase = vring0[17:0];

  // ---------------------------------------------------------------------------
  // Note-on handling. A new key press takes two sample periods:
  //   1. "scan": look at all 4 voices as they pass, pick one (same note >
  //      silent voice > round robin);
  //   2. "assign": when that voice comes round again, start the note on it.
  // ---------------------------------------------------------------------------
  reg       ev_busy, ev_assign;
  reg [3:0] ev_note;
  reg [2:0] ev_oct;
  reg [1:0] cand;
  reg [1:0] cand_prio;
  reg [1:0] rr;

  wire same_note = (h_note == ev_note) && (h_oct == ev_oct) && (h_env != 0);
  wire is_free   = (h_env == 0);
  wire do_assign = ev_busy && ev_assign && (slot == cand) && (step == 6'd0);

  always @(posedge clk) begin
    if (!rst_n) begin
      ev_busy   <= 0;
      ev_assign <= 0;
      ev_note   <= 0;
      ev_oct    <= 0;
      cand      <= 0;
      cand_prio <= 0;
      rr        <= 0;
      key_done  <= 0;
    end else begin
      key_done <= (key_done & key_s) | (do_assign ? (12'd1 << ev_note) : 12'd0);
      if (!ev_busy) begin
        if (cyc == 8'd0 && pending != 0) begin
          ev_busy   <= 1;
          ev_assign <= 0;
          ev_note   <= new_note;
          ev_oct    <= octave;
          cand_prio <= 0;
        end
      end else if (!ev_assign) begin
        if (step == 6'd0) begin
          if (same_note) begin
            cand <= slot;  cand_prio <= 2'd3;
          end else if (is_free && cand_prio < 2'd2) begin
            cand <= slot;  cand_prio <= 2'd2;
          end
        end
        if (sample_end) begin
          ev_assign <= 1;
          if (cand_prio == 0) begin
            cand <= rr;
            rr   <= rr + 2'd1;
          end
        end
      end else if (sample_end) begin
        ev_busy <= 0;
      end
    end
  end

  // ---------------------------------------------------------------------------
  // Head voice update (computed at step 0, written back when the ring rotates)
  // ---------------------------------------------------------------------------
  // Phase increments for octave 7 (C7..B7) at a 39062.5 Hz sample rate with an
  // 18-bit phase. Lower octaves shift right.
  reg [14:0] base_inc;
  always @(*) begin
    case (h_note)
      4'd0:  base_inc = 15'd14046;  // C
      4'd1:  base_inc = 15'd14881;  // C#
      4'd2:  base_inc = 15'd15766;  // D
      4'd3:  base_inc = 15'd16704;  // D#
      4'd4:  base_inc = 15'd17697;  // E
      4'd5:  base_inc = 15'd18749;  // F
      4'd6:  base_inc = 15'd19864;  // F#
      4'd7:  base_inc = 15'd21045;  // G
      4'd8:  base_inc = 15'd22297;  // G#
      4'd9:  base_inc = 15'd23622;  // A
      4'd10: base_inc = 15'd25027;  // A#
      default: base_inc = 15'd26515;  // B
    endcase
  end
  wire [14:0] inc = base_inc >> (~h_oct);  // shift by 7 - octave

  // Envelope: exponential decay, slow while held, fast after release
  wire        hold      = h_gate | sus_s;
  wire [11:0] decay_amt = (hold ? {10'd0, h_env[11:10]} : {5'd0, h_env[11:5]}) + {11'd0, h_env != 0};
  wire [11:0] env_next  = env_tick ? h_env - decay_amt : h_env;

  wire        gate_next = h_gate & key_s[h_note];

  // The head voice is updated in place at step 0 and the ring rotates at
  // step 63, so the math in between always sees the updated head.
  always @(posedge clk) begin
    if (!rst_n) begin
      vring0 <= 0;
      vring1 <= 0;
      vring2 <= 0;
      vring3 <= 0;
    end else if (step == 6'd0) begin
      if (do_assign)
        vring0 <= {ev_note, ev_oct, 1'b1, 12'hFFF, h_phase + {3'd0, inc}};
      else
        vring0 <= {h_note, h_oct, gate_next, env_next, h_phase + {3'd0, inc}};
    end else if (step == 6'd63) begin
      vring0 <= vring1;
      vring1 <= vring2;
      vring2 <= vring3;
      vring3 <= vring0;
    end
  end

  // ---------------------------------------------------------------------------
  // Shared math: sine table and a small shift-and-add multiplier
  // ---------------------------------------------------------------------------
  // Sine of an 8-bit angle as sign + 7-bit size (quarter wave stored).
  function [7:0] sine;  // {sign, magnitude[6:0]}
    input [7:0] a;
    reg [5:0] k;
    reg [6:0] m;
    begin
      k = a[6] ? ~a[5:0] : a[5:0];
      case (k)
        6'd0: m = 7'd2;    6'd1: m = 7'd5;    6'd2: m = 7'd8;    6'd3: m = 7'd11;
        6'd4: m = 7'd14;   6'd5: m = 7'd17;   6'd6: m = 7'd20;   6'd7: m = 7'd23;
        6'd8: m = 7'd26;   6'd9: m = 7'd29;   6'd10: m = 7'd32;  6'd11: m = 7'd35;
        6'd12: m = 7'd38;  6'd13: m = 7'd41;  6'd14: m = 7'd44;  6'd15: m = 7'd47;
        6'd16: m = 7'd50;  6'd17: m = 7'd53;  6'd18: m = 7'd56;  6'd19: m = 7'd58;
        6'd20: m = 7'd61;  6'd21: m = 7'd64;  6'd22: m = 7'd67;  6'd23: m = 7'd69;
        6'd24: m = 7'd72;  6'd25: m = 7'd74;  6'd26: m = 7'd77;  6'd27: m = 7'd79;
        6'd28: m = 7'd82;  6'd29: m = 7'd84;  6'd30: m = 7'd86;  6'd31: m = 7'd89;
        6'd32: m = 7'd91;  6'd33: m = 7'd93;  6'd34: m = 7'd95;  6'd35: m = 7'd97;
        6'd36: m = 7'd99;  6'd37: m = 7'd101; 6'd38: m = 7'd103; 6'd39: m = 7'd105;
        6'd40: m = 7'd106; 6'd41: m = 7'd108; 6'd42: m = 7'd110; 6'd43: m = 7'd111;
        6'd44: m = 7'd113; 6'd45: m = 7'd114; 6'd46: m = 7'd115; 6'd47: m = 7'd117;
        6'd48: m = 7'd118; 6'd49: m = 7'd119; 6'd50: m = 7'd120; 6'd51: m = 7'd121;
        6'd52: m = 7'd122; 6'd53: m = 7'd123; 6'd54: m = 7'd124; 6'd55: m = 7'd124;
        6'd56: m = 7'd125; 6'd57: m = 7'd125; 6'd58: m = 7'd126; 6'd59: m = 7'd126;
        default: m = 7'd127;
      endcase
      sine = {a[7], m};
    end
  endfunction

  // Multiplier: P starts as {0, b}; each clock, if P[0] add a to the top half,
  // then shift right. After 8 clocks P = a * b.
  reg [7:0]  mul_a;
  reg [15:0] P;
  reg        sgn;
  wire [8:0] mul_sum = {1'b0, P[15:8]} + {1'b0, mul_a};
  wire [15:0] mul_step = P[0] ? {mul_sum, P[7:1]} : {1'b0, P[15:1]};

  // FM: phase bend = sine(phase) * depth >> 8, depth = (env * env) >> 8
  wire [7:0]  ang      = h_phase[17:10];   // top 8 bits of the phase
  wire [7:0]  mod_s    = sine(ang);
  wire [7:0]  bend     = sgn ? -{1'b0, P[15:9]} : {1'b0, P[15:9]};
  wire [7:0]  car_s    = sine(ang + bend);
  wire [7:0]  e8       = h_env[11:4];      // top 8 bits of the envelope

  reg  signed [9:0] mix_acc;
  reg  signed [9:0] mix;

  always @(posedge clk) begin
    if (!rst_n) begin
      mul_a   <= 0;
      P       <= 0;
      sgn     <= 0;
      mix_acc <= 0;
      mix     <= 0;
    end else begin
      case (step)
        6'd1: begin                       // depth = env * env
          mul_a <= e8;
          P     <= {8'd0, e8};
        end
        6'd10: begin                      // bend = sine(phase) * depth
          mul_a <= {1'b0, mod_s[6:0]};
          sgn   <= mod_s[7];
          P     <= {8'd0, P[15:8]};
        end
        6'd19: begin                      // out = sine(phase + bend) * env
          mul_a <= {1'b0, car_s[6:0]};
          sgn   <= car_s[7];
          P     <= {8'd0, e8};
        end
        6'd28: begin
          mix_acc <= sgn ? mix_acc - {2'b00, P[15:8]} : mix_acc + {2'b00, P[15:8]};
        end
        default: P <= mul_step;
      endcase
      if (sample_end) begin
        mix     <= mix_acc;
        mix_acc <= 0;
      end
    end
  end

  // ---------------------------------------------------------------------------
  // Sigma-delta modulator: 1-bit output whose average follows the mix
  // ---------------------------------------------------------------------------
  wire [9:0]  level = {~mix[9], mix[8:0]};  // signed -> offset binary
  reg  [9:0]  sd_acc;
  reg         pdm;
  wire [10:0] sd_sum = {1'b0, sd_acc} + {1'b0, level};
  always @(posedge clk) begin
    if (!rst_n) begin
      sd_acc <= 0;
      pdm    <= 0;
    end else begin
      sd_acc <= sd_sum[9:0];
      pdm    <= sd_sum[10];
    end
  end

  // ---------------------------------------------------------------------------
  // 7-segment display: octave number (segments g f e d c b a)
  // ---------------------------------------------------------------------------
  reg [6:0] seg;
  always @(*) begin
    case (octave)
      3'd1: seg = 7'b0000110;
      3'd2: seg = 7'b1011011;
      3'd3: seg = 7'b1001111;
      3'd4: seg = 7'b1100110;
      3'd5: seg = 7'b1101101;
      3'd6: seg = 7'b1111101;
      default: seg = 7'b0000111;  // 7
    endcase
  end

  assign uo_out  = {pdm, seg};
  assign uio_out = {pdm, 7'b0000000};
  assign uio_oe  = 8'b1000_0000;

  // List all unused inputs to prevent warnings
  wire _unused = &{ena, uio_in[7], 1'b0};

endmodule
