/*
 * Copyright (c) 2026 Rithika
 * SPDX-License-Identifier: Apache-2.0
 *
 * Snake game on a VGA monitor (640x480 @ 60 Hz, Tiny VGA PMOD on uo[7:0]).
 *
 * The playfield is 16 x 12 cells, each cell 32 x 32 pixels.
 *
 * How the snake is stored (this is what makes it fit in one tile):
 * we remember the head position, the tail position, and for every body
 * segment just the direction (2 bits) towards the next segment. These
 * directions live in a ring of 64 flip-flop pairs that rotates by one step
 * every clock. Following the directions from the tail, one per clock, gives
 * the position of every body segment once every 64 clocks.
 *
 * - While a line is in its horizontal blanking time, the chip collects the
 *   body segments of the next line's row into a 16-bit "row mask". Drawing a
 *   pixel then just looks up its column in that mask.
 * - In the vertical blanking time the same walk checks whether the new head
 *   would bite the body, and whether new food landed on the snake.
 */

`default_nettype none

module tt_um_chickenkatsudon_snake #(
    parameter STEP_FRAMES_SLOW = 8,  // frames per snake move (60/8 = 7.5 moves per second)
    parameter STEP_FRAMES_FAST = 4   // frames per move when ui[5] (fast) is high
) (
    input  wire [7:0] ui_in,    // Dedicated inputs
    output wire [7:0] uo_out,   // Dedicated outputs
    input  wire [7:0] uio_in,   // IOs: Input path
    output wire [7:0] uio_out,  // IOs: Output path
    output wire [7:0] uio_oe,   // IOs: Enable path (active high: 0=input, 1=output)
    input  wire       ena,      // always 1 when the design is powered, so you can ignore it
    input  wire       clk,      // clock (25 MHz pixel clock)
    input  wire       rst_n     // reset_n - low to reset
);

  localparam MAXLEN = 64;  // body segments (not counting the head)

  // ---------------------------------------------------------------------------
  // VGA timing: 640x480, 800x525 total, 25 MHz
  // ---------------------------------------------------------------------------
  reg [9:0] hc, vc;
  wire h_end = (hc == 10'd799);
  wire v_end = (vc == 10'd524);

  always @(posedge clk) begin
    if (!rst_n) begin
      hc <= 0;
      vc <= 0;
    end else begin
      hc <= h_end ? 10'd0 : hc + 10'd1;
      if (h_end) vc <= v_end ? 10'd0 : vc + 10'd1;
    end
  end

  wire visible = (hc < 10'd640) && (vc < 10'd480);
  wire hsync_n = ~((hc >= 10'd656) && (hc < 10'd752));
  wire vsync_n = ~((vc >= 10'd490) && (vc < 10'd492));

  // ---------------------------------------------------------------------------
  // Buttons (synchronised to the clock)
  // ---------------------------------------------------------------------------
  reg [5:0] btn_s1, btn;
  reg       start_prev;
  always @(posedge clk) begin
    btn_s1     <= ui_in[5:0];
    btn        <= btn_s1;
    start_prev <= btn[4];
  end
  wire b_up = btn[0], b_down = btn[1], b_left = btn[2], b_right = btn[3];
  wire b_fast = btn[5];
  wire start_press = btn[4] && !start_prev;

  // Directions: 0 = right, 1 = left, 2 = down, 3 = up. (d ^ 1) is the opposite.
  localparam D_RIGHT = 2'd0, D_LEFT = 2'd1, D_DOWN = 2'd2, D_UP = 2'd3;

  function [7:0] step;  // move a {y, x} position one cell in direction d
    input [7:0] p;
    input [1:0] d;
    case (d)
      D_RIGHT: step = {p[7:4], p[3:0] + 4'd1};
      D_LEFT:  step = {p[7:4], p[3:0] - 4'd1};
      D_DOWN:  step = {p[7:4] + 4'd1, p[3:0]};
      default: step = {p[7:4] - 4'd1, p[3:0]};
    endcase
  endfunction

  // ---------------------------------------------------------------------------
  // Game state
  // ---------------------------------------------------------------------------
  localparam S_READY = 2'd0, S_PLAY = 2'd1, S_OVER = 2'd2;

  reg [1:0] state;
  reg [1:0] dir;        // direction used for the last move
  reg [1:0] next_dir;   // direction chosen by the player for the next move
  reg [7:0] head;       // head position {y, x}
  reg [7:0] tail;       // tail position {y, x}
  reg [7:0] food;       // food position {y, x}
  reg [6:0] len;        // number of body segments (2..MAXLEN)
  reg [5:0] score;      // food eaten (0..62)
  reg [2:0] frame_cnt;  // counts frames between moves
  reg       do_step;    // the snake moves in this frame
  reg       hit;        // the new head would bite the body
  reg       food_bad;   // food is lying on the snake, pick a new spot
  reg [1:0] tail_dir;   // direction stored for the tail segment
  reg [15:0] lfsr;      // pseudo random numbers for the food position

  // Random number generator (runs every clock, so the player's timing adds randomness)
  always @(posedge clk) begin
    if (!rst_n) lfsr <= 16'hACE1;
    else lfsr <= {lfsr[14:0], lfsr[15] ^ lfsr[13] ^ lfsr[12] ^ lfsr[10]};
  end
  wire [3:0] rnd_y = (lfsr[7:4] >= 4'd12) ? (lfsr[7:4] - 4'd4) : lfsr[7:4];
  wire [7:0] rnd_pos = {rnd_y, lfsr[3:0]};

  // Where the head goes next, and does it hit a wall?
  wire [7:0] new_head = step(head, dir);
  reg        wall;
  always @(*) begin
    case (dir)
      D_RIGHT: wall = (head[3:0] == 4'd15);
      D_LEFT:  wall = (head[3:0] == 4'd0);
      D_DOWN:  wall = (head[7:4] == 4'd11);
      default: wall = (head[7:4] == 4'd0);
    endcase
  end
  wire eat  = (new_head == food);
  wire grow = eat && (len != MAXLEN);

  // ---------------------------------------------------------------------------
  // The direction ring
  // ---------------------------------------------------------------------------
  // ring[MAXLEN-1] holds segment number "ptr". Each clock the ring rotates and
  // ptr counts down (towards the head). Segment k's direction points from
  // segment k towards segment k-1 (segment -1 is the head).
  reg [1:0] ring[0:MAXLEN-1];
  reg [5:0] ptr;
  reg [7:0] walk_pos;  // position of the segment after the current one

  wire [1:0] cur_dir = ring[MAXLEN-1];
  wire       cur_valid = ({1'b0, ptr} < len);
  wire       cur_is_tail = ({1'b0, ptr} == len - 7'd1);
  wire [7:0] cur_pos = cur_is_tail ? tail : walk_pos;  // position of segment "ptr"

  // Insert a new segment when the snake moves. This must happen when the
  // oldest slot (segment MAXLEN-1, never needed) is the one falling out.
  wire game_init = !rst_n || (state == S_OVER && start_press);
  wire move_slot = (vc == 10'd482) && (hc < 10'd64) && (ptr == 6'(MAXLEN - 1));
  wire move = move_slot && do_step && !wall && !hit && !game_init;

  integer k;
  always @(posedge clk) begin
    for (k = MAXLEN - 1; k > 0; k = k - 1) ring[k] <= ring[k-1];
    ring[0] <= move ? dir : cur_dir;
    if (game_init) begin
      ring[0] <= D_RIGHT;
      ring[1] <= D_RIGHT;
    end
  end

  always @(posedge clk) begin
    if (game_init) ptr <= 6'(MAXLEN - 1);
    else if (!move) ptr <= ptr - 6'd1;
    walk_pos <= step(cur_pos, cur_dir);
    if (cur_is_tail) tail_dir <= cur_dir;
  end

  // Compare the walked segment with the new head (line 481) or the food (483)
  wire [7:0] target = (vc == 10'd481) ? new_head : food;
  wire       cur_match = cur_valid && (cur_pos == target);
  // The tail moves away during this step unless the snake grows, so it is safe
  wire       bite = cur_match && (grow || !cur_is_tail);
  wire       walk_v = (hc < 10'd64);  // 64 clocks = every segment once

  // Row mask for the line after this one (built in hc 640..703)
  wire [9:0] vnext = vc + 10'd1;
  wire [3:0] row_next = vnext[8:5] - 4'd2;
  reg [15:0] rowmask;
  always @(posedge clk) begin
    if (hc == 10'd639) rowmask <= 16'd0;
    else if (hc < 10'd704 && cur_valid && (cur_pos[7:4] == row_next)) rowmask[cur_pos[3:0]] <= 1'b1;
  end

  // ---------------------------------------------------------------------------
  // Game state machine
  // ---------------------------------------------------------------------------
  wire frame_tick = (vc == 10'd480) && (hc == 10'd0);
  wire [2:0] step_last = b_fast ? 3'(STEP_FRAMES_FAST - 1) : 3'(STEP_FRAMES_SLOW - 1);
  wire step_frame = (frame_cnt >= step_last);

  // Player input: choose next direction, but never reverse into yourself
  reg [1:0] want;
  reg       want_v;
  always @(*) begin
    want_v = 1'b1;
    if (b_up) want = D_UP;
    else if (b_down) want = D_DOWN;
    else if (b_left) want = D_LEFT;
    else if (b_right) want = D_RIGHT;
    else begin
      want   = next_dir;
      want_v = 1'b0;
    end
  end

  always @(posedge clk) begin
    if (game_init) begin
      state     <= S_READY;
      dir       <= D_RIGHT;
      next_dir  <= D_RIGHT;
      head      <= {4'd6, 4'd5};
      tail      <= {4'd6, 4'd3};
      food      <= {4'd6, 4'd11};
      len       <= 7'd2;
      score     <= 6'd0;
      frame_cnt <= 3'd0;
      do_step   <= 1'b0;
      hit       <= 1'b0;
      food_bad  <= 1'b0;
    end else begin
      if (want_v && want != (dir ^ 2'd1)) next_dir <= want;

      if (state == S_READY && (start_press || (want_v && want != D_LEFT))) state <= S_PLAY;

      // Line 480, start of vertical blank: decide whether to move this frame
      if (frame_tick) begin
        if (state == S_PLAY && step_frame) begin
          frame_cnt <= 3'd0;
          do_step   <= 1'b1;
          dir       <= next_dir;
        end else begin
          frame_cnt <= frame_cnt + 3'd1;
          do_step   <= 1'b0;
        end
      end

      // Lines 481 and 483: walk all segments
      if (walk_v && vc == 10'd481) hit <= (hc == 10'd0) ? bite : (hit | bite);
      if (walk_v && vc == 10'd483)
        food_bad <= (hc == 10'd0) ? (cur_match || (food == head)) : (food_bad | cur_match);

      // Line 482: move the snake (or crash)
      if (move_slot && do_step) begin
        do_step <= 1'b0;
        if (wall || hit) begin
          state <= S_OVER;
        end else begin
          head <= new_head;
          if (grow) len <= len + 7'd1;
          else tail <= step(tail, tail_dir);
          if (eat) begin
            if (score != 6'd62) score <= score + 6'd1;
            food <= rnd_pos;
          end
        end
      end

      // Line 485: the food walk (line 483) found the food on the snake, move it
      if (vc == 10'd485 && hc == 10'd100 && food_bad) food <= rnd_pos;
    end
  end

  // ---------------------------------------------------------------------------
  // Drawing
  // ---------------------------------------------------------------------------
  // Playfield: x 64..575, y 64..447. Border 8 pixels around it.
  wire in_field = (hc >= 10'd64) && (hc < 10'd576) && (vc >= 10'd64) && (vc < 10'd448);
  wire in_frame = (hc >= 10'd56) && (hc < 10'd584) && (vc >= 10'd56) && (vc < 10'd456);
  wire [3:0] cx = hc[8:5] - 4'd2;
  wire [3:0] cy = vc[8:5] - 4'd2;
  wire inset = (hc[4:0] >= 5'd2) && (hc[4:0] < 5'd30) && (vc[4:0] >= 5'd2) && (vc[4:0] < 5'd30);

  wire is_head = in_field && inset && ({cy, cx} == head);
  wire is_body = in_field && inset && rowmask[cx];
  wire is_food = in_field && ({cy, cx} == food) &&
                 (hc[4:0] >= 5'd8) && (hc[4:0] < 5'd24) && (vc[4:0] >= 5'd8) && (vc[4:0] < 5'd24);

  // Score bar: one 6-pixel block (8-pixel steps) per point, in the band y 16..39
  wire [9:0] sx = hc - 10'd64;
  wire is_score = (vc >= 10'd16) && (vc < 10'd40) && (hc >= 10'd64) && (hc < 10'd576) &&
                  (sx[2:0] < 3'd6) && (sx[8:3] < score);

  reg [5:0] rgb;  // {R1,R0,G1,G0,B1,B0}
  always @(*) begin
    if (!visible) rgb = 6'b00_00_00;
    else if (is_head) rgb = (state == S_OVER) ? 6'b11_00_00 : 6'b10_11_00;  // yellow-green / red
    else if (is_body) rgb = 6'b00_10_00;  // green
    else if (is_food) rgb = 6'b11_00_01;  // red
    else if (in_field) rgb = 6'b00_00_01;  // dark blue
    else if (in_frame)
      rgb = (state == S_OVER) ? 6'b11_00_00 : (state == S_READY) ? 6'b00_01_11 : 6'b10_10_10;
    else if (is_score) rgb = 6'b11_11_11;
    else rgb = 6'b00_00_00;
  end

  // Register the outputs so the VGA signals are clean
  reg [7:0] vga;
  always @(posedge clk) begin
    if (!rst_n) vga <= 8'b1000_1000;
    // Tiny VGA PMOD: {HS, B0, G0, R0, VS, B1, G1, R1}
    else vga <= {hsync_n, rgb[0], rgb[2], rgb[4], vsync_n, rgb[1], rgb[3], rgb[5]};
  end

  assign uo_out  = vga;
  assign uio_out = {state == S_OVER, 1'b0, score};
  assign uio_oe  = 8'hFF;

  wire _unused = &{ena, uio_in, ui_in[7:6], vnext[9], vnext[4:0], sx[9], 1'b0};

endmodule
