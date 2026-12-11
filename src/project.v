/*
 * Copyright (c) 2026 Rithika
 * SPDX-License-Identifier: Apache-2.0
 *
 * Snake game on a VGA monitor (640x480 @ 60 Hz, Tiny VGA PMOD on uo[7:0]).
 *
 * The playfield is 16 x 12 cells, each cell 32 x 32 pixels.
 * The snake body is kept as a list of cell positions (a shift register):
 * every time the snake moves, the old head position is pushed into the list.
 * "len" says how many entries of the list are part of the body.
 *
 * Drawing: during the horizontal blanking time of every line, the chip walks
 * through the list (one entry per clock) and builds a 16-bit "row mask" of the
 * body cells in the next line's cell row. While the line is drawn, a pixel
 * just looks up its cell in that mask.
 *
 * Game logic runs in the vertical blanking time, where the same list walk is
 * used to check whether the new head would hit the body, and whether the food
 * landed on the snake.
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

  localparam MAXLEN = 32;  // body entries (not counting the head)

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
  always @(posedge clk) begin
    btn_s1 <= ui_in[5:0];
    btn    <= btn_s1;
  end
  wire b_up = btn[0], b_down = btn[1], b_left = btn[2], b_right = btn[3];
  wire b_start = btn[4], b_fast = btn[5];

  // Directions: 0 = right, 1 = left, 2 = down, 3 = up. (d ^ 1) is the opposite.
  localparam D_RIGHT = 2'd0, D_LEFT = 2'd1, D_DOWN = 2'd2, D_UP = 2'd3;

  // ---------------------------------------------------------------------------
  // Game state
  // ---------------------------------------------------------------------------
  localparam S_READY = 2'd0, S_PLAY = 2'd1, S_OVER = 2'd2;

  reg [1:0] state;
  reg [1:0] dir;        // direction used for the last move
  reg [1:0] next_dir;   // direction chosen by the player for the next move
  reg [3:0] hx, hy;     // head position
  reg [3:0] fx, fy;     // food position
  reg [5:0] len;        // number of valid body entries (2..MAXLEN)
  reg [4:0] score;      // food eaten (0..30)
  reg [2:0] frame_cnt;  // counts frames between moves
  reg       hit;        // the new head would hit the body
  reg       food_bad;   // food is lying on the snake, pick a new spot
  reg [15:0] lfsr;      // pseudo random numbers for the food position

  reg [7:0] seg[0:MAXLEN-1];  // body list, {y, x}; seg[0] is right behind the head

  // Random number generator (runs every clock, so the player's timing adds randomness)
  always @(posedge clk) begin
    if (!rst_n) lfsr <= 16'hACE1;
    else lfsr <= {lfsr[14:0], lfsr[15] ^ lfsr[13] ^ lfsr[12] ^ lfsr[10]};
  end
  wire [3:0] rnd_x = lfsr[3:0];
  wire [3:0] rnd_y = (lfsr[7:4] >= 4'd12) ? (lfsr[7:4] - 4'd4) : lfsr[7:4];

  // Where the head goes next
  reg [3:0] nhx, nhy;
  reg       wall;
  always @(*) begin
    nhx  = hx;
    nhy  = hy;
    wall = 1'b0;
    case (dir)
      D_RIGHT: begin nhx = hx + 4'd1; wall = (hx == 4'd15); end
      D_LEFT:  begin nhx = hx - 4'd1; wall = (hx == 4'd0);  end
      D_DOWN:  begin nhy = hy + 4'd1; wall = (hy == 4'd11); end
      default: begin nhy = hy - 4'd1; wall = (hy == 4'd0);  end
    endcase
  end
  wire eat = (nhx == fx) && (nhy == fy);

  // ---------------------------------------------------------------------------
  // Walking the body list: one entry per clock while hc[9:5] is 0 (vblank game
  // logic) or 20 (hblank, right after the visible part of the line)
  // ---------------------------------------------------------------------------
  // The list is a ring: while walking, it rotates by one entry per clock, so
  // after 32 clocks every entry has passed seg[MAXLEN-1] once and the list is
  // back where it started. This avoids a big 32-to-1 multiplexer.
  wire [4:0] idx = ~hc[4:0];  // which entry is in seg[MAXLEN-1] right now
  wire [7:0] cur = seg[MAXLEN-1];
  wire       idx_valid = ({1'b0, idx} < len);

  // Target compared against the list: the new head (line 481) or the food (others)
  wire       chk_head = (vc == 10'd481);
  wire [7:0] target = chk_head ? {nhy, nhx} : {fy, fx};
  wire       cur_match = (cur == target);
  // The last body entry moves away this step unless the snake grows, so it is safe
  wire       head_limit_ok = eat ? idx_valid : ({1'b0, idx} < (len - 6'd1));

  wire       walk_v = (vc >= 10'd480) && (vc < 10'd485) && (hc[9:5] == 5'd0);  // vblank walk
  wire       walk_h = (hc[9:5] == 5'd20);  // hblank walk (hc 640..671)
  wire       rotate = rst_n && (walk_v || walk_h);

  // Row mask for the line after this one
  wire [9:0] vnext = vc + 10'd1;
  wire [3:0] row_next = vnext[8:5] - 4'd2;
  reg [15:0] rowmask;
  always @(posedge clk) begin
    if (hc == 10'd639) rowmask <= 16'd0;
    else if (walk_h && idx_valid && (cur[7:4] == row_next)) rowmask[cur[3:0]] <= 1'b1;
  end

  // ---------------------------------------------------------------------------
  // Game state machine
  // ---------------------------------------------------------------------------
  wire safe_time = (hc == 10'd100);  // nobody is walking the list now
  wire game_init = !rst_n || (state == S_OVER && b_start && safe_time);
  wire frame_tick = (vc == 10'd480) && (hc == 10'd0);
  wire [2:0] step_last = b_fast ? 3'(STEP_FRAMES_FAST - 1) : 3'(STEP_FRAMES_SLOW - 1);
  wire step_frame = (frame_cnt >= step_last);
  reg  do_step;  // this frame the snake moves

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

  // The body list. On a move the old head is pushed in at seg[0]; while
  // walking, the entry falling out at the end comes back in at seg[0].
  wire move = (vc == 10'd482) && safe_time && do_step && !wall && !hit && !game_init;
  integer k;
  always @(posedge clk) begin
    if (game_init) begin
      seg[0] <= {4'd6, 4'd4};
      seg[1] <= {4'd6, 4'd3};
    end else if (rotate || move) begin
      for (k = MAXLEN - 1; k > 0; k = k - 1) seg[k] <= seg[k-1];
      seg[0] <= move ? {hy, hx} : seg[MAXLEN-1];
    end
  end

  always @(posedge clk) begin
    if (game_init) begin
      state     <= S_READY;
      dir       <= D_RIGHT;
      next_dir  <= D_RIGHT;
      hx        <= 4'd5;
      hy        <= 4'd6;
      fx        <= 4'd11;
      fy        <= 4'd6;
      len       <= 6'd2;
      score     <= 5'd0;
      frame_cnt <= 3'd0;
      do_step   <= 1'b0;
      hit       <= 1'b0;
      food_bad  <= 1'b0;
    end else begin
      if (want_v && want != (dir ^ 2'd1)) next_dir <= want;

      if (state == S_READY && (b_start || (want_v && want != D_LEFT))) state <= S_PLAY;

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

      // Lines 480 (and later): walk the list
      if (walk_v) begin
        if (hc[4:0] == 5'd0) begin
          hit      <= cur_match && head_limit_ok;
          food_bad <= (cur_match && idx_valid) || ({fy, fx} == {hy, hx});
        end else begin
          hit      <= hit | (cur_match && head_limit_ok);
          food_bad <= food_bad | (cur_match && idx_valid);
        end
      end

      // Line 482: move the snake
      if (vc == 10'd482 && safe_time && do_step) begin
        if (wall || hit) begin
          state <= S_OVER;
        end else begin
          hx <= nhx;
          hy <= nhy;
          if (eat) begin
            if (len != MAXLEN) len <= len + 6'd1;
            if (score != 5'd30) score <= score + 5'd1;
            fx <= rnd_x;
            fy <= rnd_y;
          end
        end
      end

      // Line 485: food walk (line 483/484) found the food on the snake, move it
      if (vc == 10'd485 && safe_time && food_bad) begin
        fx <= rnd_x;
        fy <= rnd_y;
      end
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

  wire is_head = in_field && inset && (cx == hx) && (cy == hy);
  wire is_body = in_field && inset && rowmask[cx];
  wire is_food = in_field && (cx == fx) && (cy == fy) &&
                 (hc[4:0] >= 5'd8) && (hc[4:0] < 5'd24) && (vc[4:0] >= 5'd8) && (vc[4:0] < 5'd24);

  // Score bar: one 12-pixel block per point, in the band y 16..39
  wire [9:0] sx = hc - 10'd64;
  wire is_score = (vc >= 10'd16) && (vc < 10'd40) && (hc >= 10'd64) && (hc < 10'd576) &&
                  (sx[3:0] < 4'd12) && (sx[8:4] < score);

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
  assign uio_out = {state == S_OVER, 2'b00, score};
  assign uio_oe  = 8'hFF;

  wire _unused = &{ena, uio_in, ui_in[7:6], vnext[9], vnext[4:0], sx[9], 1'b0};

endmodule
