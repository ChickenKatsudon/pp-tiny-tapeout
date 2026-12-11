/*
 * Copyright (c) 2026 Rithika
 * SPDX-License-Identifier: Apache-2.0
 *
 * Electric piano: a 3-voice polyphonic synthesizer.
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
 *   - Each voice gets a slot of 64 clocks; 3 slots (192 clocks) make one audio
 *     sample (52 kHz sample rate). The voices sit in a ring of registers that
 *     rotates by one every slot, so a single shared circuit (one sine table,
 *     one small multiplier) computes all the voices one after another.
 *   - Each voice is a tiny FM synth (like the classic 80s digital electric
 *     pianos): a sine wave whose phase is bent by another sine wave. The
 *     bending is strong right after the key is hit (bright "tine" attack) and
 *     fades faster than the volume, so the note mellows as it rings.
 *   - The volume envelope jumps to full when a key is hit, decays slowly while
 *     the key (or the sustain pedal) is held, and quickly when it is let go.
 *   - Each voice's result is played during the next slot through a 1-bit
 *     sigma-delta modulator running at the full 10 MHz, so the voices mix
 *     together once the output is low-pass filtered.
 */

`default_nettype none

module tt_um_chickenkatsudon_epiano #(
    parameter NV = 3,               // number of voices (2, 3 or 4)
    parameter ENV_TICK_LOG2 = 14,   // envelope step every 2^14 clocks (1.6 ms)
    parameter KEY_TICK_LOG2 = 16    // key scan every 2^16 clocks (6.6 ms, debounces)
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
  // Timing. Each voice gets a slot of 64 clocks; NV slots make one sample.
  // ---------------------------------------------------------------------------
  reg  [15:0] tcnt;     // free-running clock counter
  localparam [1:0] LAST_SLOT = NV[1:0] - 2'd1;
  reg  [1:0]  slot;
  wire [5:0]  step = tcnt[5:0];
  wire slot_end   = (step == 6'd63);
  wire sample_end = slot_end && (slot == LAST_SLOT);

  reg env_arm, env_tick;  // env_tick is high for one whole sample period
  wire key_tick = (tcnt[KEY_TICK_LOG2-1:0] == 0);

  always @(posedge clk) begin
    if (!rst_n) begin
      tcnt     <= 0;
      slot     <= 0;
      env_arm  <= 0;
      env_tick <= 0;
    end else begin
      tcnt <= tcnt + 16'd1;
      if (slot_end) slot <= (slot == LAST_SLOT) ? 2'd0 : slot + 2'd1;
      if (tcnt[ENV_TICK_LOG2-1:0] == 0) env_arm <= 1;
      if (sample_end) begin
        env_tick <= env_arm;
        env_arm  <= 0;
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
  // vr[0] is the voice being worked on (the "head"). At the end of its slot
  // the ring turns by one and the head goes to the back, updated.
  // ---------------------------------------------------------------------------
  localparam VW = 38;
  reg [VW-1:0] vr [0:NV-1];

  wire [3:0]  h_note  = vr[0][37:34];
  wire [2:0]  h_oct   = vr[0][33:31];
  wire        h_gate  = vr[0][30];
  wire [11:0] h_env   = vr[0][29:18];
  wire [17:0] h_phase = vr[0][17:0];

  // ---------------------------------------------------------------------------
  // Note-on: a new key press waits while the voices pass by the head.
  //   1st round: take a voice already ringing the same note (re-strike it),
  //   2nd round: take a silent voice,
  //   then: take whatever voice comes next (steal it).
  // ---------------------------------------------------------------------------
  reg       ev_busy;
  reg [3:0] ev_note;
  reg [2:0] ev_oct;
  reg [3:0] ev_cnt;     // slots waited

  wire same_note = (h_note == ev_note) && (h_oct == ev_oct) && (h_env != 0);
  wire is_free   = (h_env == 0);
  wire round2    = (ev_cnt >= NV);
  wire steal     = (ev_cnt >= 2 * NV);
  wire do_assign = ev_busy && slot_end && (same_note || (round2 && is_free) || steal);

  // (ev_note, ev_oct and ev_cnt need no reset: they are loaded before use)
  always @(posedge clk) begin
    if (!ev_busy && step == 6'd0) begin
      ev_note <= new_note;
      ev_oct  <= octave;
      ev_cnt  <= 0;
    end else if (ev_busy && slot_end) begin
      ev_cnt <= ev_cnt + 4'd1;
    end
  end

  always @(posedge clk) begin
    if (!rst_n) begin
      ev_busy  <= 0;
      key_done <= 0;
    end else begin
      key_done <= (key_done & key_s) | (do_assign ? (12'd1 << ev_note) : 12'd0);
      if (!ev_busy) begin
        if (step == 6'd0 && pending != 0) ev_busy <= 1;
      end else if (do_assign) begin
        ev_busy <= 0;
      end
    end
  end

  // ---------------------------------------------------------------------------
  // Head voice update
  // ---------------------------------------------------------------------------
  // Phase increments for octave 7 (C7..B7) with an 18-bit phase at the sample
  // rate 10 MHz / (64 * NV). Lower octaves shift right.
  reg [14:0] base_inc;
  always @(*) begin
    if (NV == 4) begin
      case (h_note)
        4'd0:  base_inc = 15'd14046;  4'd1:  base_inc = 15'd14881;  // C  C#
        4'd2:  base_inc = 15'd15766;  4'd3:  base_inc = 15'd16704;  // D  D#
        4'd4:  base_inc = 15'd17697;  4'd5:  base_inc = 15'd18749;  // E  F
        4'd6:  base_inc = 15'd19864;  4'd7:  base_inc = 15'd21045;  // F# G
        4'd8:  base_inc = 15'd22297;  4'd9:  base_inc = 15'd23622;  // G# A
        4'd10: base_inc = 15'd25027;  default: base_inc = 15'd26515;  // A# B
      endcase
    end else if (NV == 3) begin
      case (h_note)
        4'd0:  base_inc = 15'd10534;  4'd1:  base_inc = 15'd11161;
        4'd2:  base_inc = 15'd11825;  4'd3:  base_inc = 15'd12528;
        4'd4:  base_inc = 15'd13273;  4'd5:  base_inc = 15'd14062;
        4'd6:  base_inc = 15'd14898;  4'd7:  base_inc = 15'd15784;
        4'd8:  base_inc = 15'd16722;  4'd9:  base_inc = 15'd17717;
        4'd10: base_inc = 15'd18770;  default: base_inc = 15'd19886;
      endcase
    end else begin
      case (h_note)
        4'd0:  base_inc = 15'd7023;   4'd1:  base_inc = 15'd7441;
        4'd2:  base_inc = 15'd7883;   4'd3:  base_inc = 15'd8352;
        4'd4:  base_inc = 15'd8848;   4'd5:  base_inc = 15'd9375;
        4'd6:  base_inc = 15'd9932;   4'd7:  base_inc = 15'd10523;
        4'd8:  base_inc = 15'd11148;  4'd9:  base_inc = 15'd11811;
        4'd10: base_inc = 15'd12513;  default: base_inc = 15'd13258;
      endcase
    end
  end
  wire [14:0] inc = base_inc >> (~h_oct);  // shift by 7 - octave

  // Envelope: exponential decay, slow while held, fast after release
  wire        hold      = h_gate | sus_s;
  wire [11:0] decay_amt = (hold ? {10'd0, h_env[11:10]} : {5'd0, h_env[11:5]}) + {11'd0, h_env != 0};
  wire [11:0] env_next  = env_tick ? h_env - decay_amt : h_env;
  wire        gate_next = h_gate & key_s[h_note];
  wire [17:0] phase_next = h_phase + {3'd0, inc};

  // During reset the ring turns every clock and fills up with zeros, so the
  // ring registers need no reset logic of their own.
  integer v;
  always @(posedge clk) begin
    if (!rst_n || slot_end) begin
      for (v = 0; v < NV - 1; v = v + 1) vr[v] <= vr[v+1];
      if (!rst_n)
        vr[NV-1] <= 0;
      else if (do_assign)
        vr[NV-1] <= {ev_note, ev_oct, 1'b1, 12'hFFF, phase_next};
      else
        vr[NV-1] <= {h_note, h_oct, gate_next, env_next, phase_next};
    end
  end

  // ---------------------------------------------------------------------------
  // Shared math: one sine table and a small shift-and-add multiplier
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
  reg  [6:0]  mul_a;
  reg  [15:0] P;
  reg         sgn;
  wire [8:0]  mul_sum  = {1'b0, P[15:8]} + {2'b0, mul_a};
  wire [15:0] mul_step = P[0] ? {mul_sum, P[7:1]} : {1'b0, P[15:1]};

  // FM: bend = sine(phase) * depth / 256, with depth = env * env / 512
  wire [7:0] ang   = h_phase[17:10];
  wire [7:0] bend  = sgn ? -P[15:8] : P[15:8];
  wire [7:0] sin_in = (step < 6'd15) ? ang : ang + bend;
  wire [7:0] sin_out = sine(sin_in);
  wire [7:0] e8    = h_env[11:4];

  // Each voice's output is held during the following slot; the sigma-delta
  // stage plays the voices one after another (time-interleaved mixing).
  reg       y_sgn;
  reg [7:0] y_mag;

  always @(posedge clk) begin
    if (!rst_n) begin
      y_sgn <= 0;
      y_mag <= 0;
    end else if (step == 6'd29) begin
      y_sgn <= sgn;
      y_mag <= P[15:8];
    end
  end

  // (the multiplier registers need no reset: they are loaded before use)
  always @(posedge clk) begin
    begin
      case (step)
        6'd1: begin                       // depth = env * env
          P     <= {8'd0, e8};
        end
        6'd2: begin
          mul_a <= e8[7:1];               // (a 7-bit multiplier input: env / 2)
          P     <= mul_step;
        end
        6'd11: begin                      // bend = sine(phase) * depth
          mul_a <= sin_out[6:0];
          sgn   <= sin_out[7];
          P     <= {8'd0, P[15:8]};
        end
        6'd20: begin                      // out = sine(phase + bend) * env
          mul_a <= sin_out[6:0];
          sgn   <= sin_out[7];
          P     <= {8'd0, e8};
        end
        default: P <= mul_step;
      endcase
    end
  end

  // ---------------------------------------------------------------------------
  // Sigma-delta modulator: 1-bit output whose average follows the sound
  // ---------------------------------------------------------------------------
  wire [9:0]  y4    = {y_mag, 2'b00};
  wire [9:0]  level = y_sgn ? 10'd512 - y4 : 10'd512 + y4;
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
  wire _unused = &{ena, uio_in[7], tcnt[15:6], 1'b0};

endmodule
