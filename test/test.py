# SPDX-FileCopyrightText: © 2026 Rithika
# SPDX-License-Identifier: Apache-2.0
#
# Tests for the Snake chip. They only look at the chip's pins (like a real
# monitor would), so the same tests also run on the gate-level netlist.

import os

import cocotb
from cocotb.clock import Clock
from cocotb.triggers import ClockCycles, FallingEdge, RisingEdge, Timer
from cocotb.utils import get_sim_time

PERIOD_NS = 40  # 25 MHz pixel clock

UP, DOWN, LEFT, RIGHT, START, FAST = 1, 2, 4, 8, 16, 32

EMPTY, BODY, HEAD, FOOD = ".", "o", "@", "*"


def rgb(uo):
    """Decode the Tiny VGA PMOD pins to (r, g, b), each 0..3."""
    r = ((uo >> 0) & 1) << 1 | ((uo >> 4) & 1)
    g = ((uo >> 1) & 1) << 1 | ((uo >> 5) & 1)
    b = ((uo >> 2) & 1) << 1 | ((uo >> 6) & 1)
    return (r, g, b)


async def wait_frame_start(dut):
    """Wait for the vsync pulse. Returns the sim time (ns) of pixel (0, 490)."""
    await FallingEdge(dut.vsync)
    return get_sim_time("ns")


async def sample_pixels(dut, points):
    """Sample the colour of each (x, y) in the next frame. Points must be in screen order."""
    t0 = await wait_frame_start(dut)
    out = []
    for x, y in points:
        clocks = (525 - 490 + y) * 800 + x
        target = t0 + clocks * PERIOD_NS + PERIOD_NS // 2
        await Timer(target - get_sim_time("ns"), unit="ns")
        out.append(rgb(int(dut.uo_out.value)))
    return out


def cell_center(cx, cy):
    return (64 + cx * 32 + 16, 64 + cy * 32 + 16)


def classify(c):
    if c == (2, 3, 0) or c == (3, 0, 0):
        return HEAD
    if c == (0, 2, 0):
        return BODY
    if c == (3, 0, 1):
        return FOOD
    return EMPTY


async def read_grid(dut):
    """Read the whole 16x12 playfield from one frame, plus border and score bar."""
    pts = [(64 + i * 16 + 4, 28) for i in range(31)]  # score bar blocks
    pts += [(60, 60)]  # top-left corner of the border
    pts += [cell_center(x, y) for y in range(12) for x in range(16)]
    cols = await sample_pixels(dut, pts)
    score_bar = sum(1 for c in cols[:31] if c == (3, 3, 3))
    border = cols[31]
    grid = [[classify(cols[32 + y * 16 + x]) for x in range(16)] for y in range(12)]
    return grid, border, score_bar


def find(grid, what):
    return [(x, y) for y in range(12) for x in range(16) if grid[y][x] == what]


def show(dut, grid):
    for row in grid:
        dut._log.info("".join(row))


BORDER_READY = (0, 1, 3)
BORDER_PLAY = (2, 2, 2)
BORDER_OVER = (3, 0, 0)


async def setup(dut):
    clock = Clock(dut.clk, PERIOD_NS, unit="ns")
    cocotb.start_soon(clock.start())
    dut.ena.value = 1
    dut.ui_in.value = 0
    dut.uio_in.value = 0
    dut.rst_n.value = 0
    await ClockCycles(dut.clk, 10)
    dut.rst_n.value = 1
    await ClockCycles(dut.clk, 2)


async def wait_head_moves(dut, frames=40):
    """Read frames until the head is in a different cell. Returns (grid, border, score)."""
    grid, border, score = await read_grid(dut)
    start = find(grid, HEAD)
    for _ in range(frames):
        g, b, s = await read_grid(dut)
        if find(g, HEAD) != start or b == BORDER_OVER:
            return g, b, s
    assert False, "snake did not move"


@cocotb.test()
async def test_vga_timing(dut):
    """HSync every 800 clocks, VSync every 525 lines, 2 lines long."""
    await setup(dut)
    assert dut.uio_oe.value == 0xFF

    # hsync period
    await FallingEdge(dut.hsync)
    t1 = get_sim_time("ns")
    await RisingEdge(dut.hsync)
    t_low = get_sim_time("ns") - t1
    await FallingEdge(dut.hsync)
    t2 = get_sim_time("ns")
    assert t2 - t1 == 800 * PERIOD_NS, f"line is {(t2 - t1) / PERIOD_NS} clocks"
    assert t_low == 96 * PERIOD_NS, f"hsync pulse is {t_low / PERIOD_NS} clocks"

    # vsync period
    f1 = await wait_frame_start(dut)
    f2 = await wait_frame_start(dut)
    assert f2 - f1 == 525 * 800 * PERIOD_NS, f"frame is {(f2 - f1) / PERIOD_NS} clocks"


@cocotb.test()
async def test_start_screen(dut):
    """After reset: head at (5,6), body (4,6),(3,6), food at (11,6), blue border, score 0."""
    await setup(dut)
    grid, border, score = await read_grid(dut)
    show(dut, grid)
    assert find(grid, HEAD) == [(5, 6)]
    assert find(grid, BODY) == [(3, 6), (4, 6)]
    assert find(grid, FOOD) == [(11, 6)]
    assert border == BORDER_READY
    assert score == 0
    assert int(dut.uio_out.value) == 0

    # Pressing LEFT (into its own body) must not start the game
    dut.ui_in.value = LEFT
    for _ in range(10):
        grid, border, _ = await read_grid(dut)
    assert find(grid, HEAD) == [(5, 6)]
    assert border == BORDER_READY


@cocotb.test()
async def test_eat_and_grow(dut):
    """Move right to the first food: score goes to 1 and the snake grows."""
    await setup(dut)
    dut.ui_in.value = RIGHT | FAST
    await ClockCycles(dut.clk, 5)
    dut.ui_in.value = FAST

    heads = []
    for _ in range(6):
        grid, border, score = await wait_head_moves(dut)
        heads.append(find(grid, HEAD)[0])
        assert border == BORDER_PLAY
    show(dut, grid)
    assert heads == [(6, 6), (7, 6), (8, 6), (9, 6), (10, 6), (11, 6)]
    # head is now on the old food cell; one more move and the body is 3 long
    grid, border, score = await wait_head_moves(dut)
    show(dut, grid)
    assert find(grid, HEAD) == [(12, 6)]
    assert len(find(grid, BODY)) == 3
    assert score == 1
    assert int(dut.uio_out.value) & 0x1F == 1
    food = find(grid, FOOD)
    assert len(food) <= 1 and (11, 6) not in food

    # Pressing LEFT (reverse) is ignored, the snake keeps going right
    dut.ui_in.value = LEFT | FAST
    grid, _, _ = await wait_head_moves(dut)
    assert find(grid, HEAD) == [(13, 6)]


@cocotb.test()
async def test_wall_game_over_and_restart(dut):
    """Turn down, hit the bottom wall: game over (red border, uio[7]); START restarts."""
    await setup(dut)
    dut.ui_in.value = DOWN | FAST
    for y in range(7, 12):
        grid, border, _ = await wait_head_moves(dut)
        assert find(grid, HEAD) == [(5, y)]
        assert find(grid, BODY) == [(5, y - 2), (5, y - 1)] if y >= 8 else True
    grid, border, _ = await wait_head_moves(dut)
    show(dut, grid)
    assert border == BORDER_OVER
    assert find(grid, HEAD) == [(5, 11)]  # did not go through the wall
    assert int(dut.uio_out.value) >> 7 == 1

    # still game over a few frames later
    for _ in range(10):
        grid, border, _ = await read_grid(dut)
    assert border == BORDER_OVER

    # START: back to the start screen
    dut.ui_in.value = START
    await ClockCycles(dut.clk, 2000)
    dut.ui_in.value = 0
    grid, border, score = await read_grid(dut)
    assert border == BORDER_READY
    assert find(grid, HEAD) == [(5, 6)]
    assert score == 0
    assert int(dut.uio_out.value) == 0


@cocotb.test(skip=os.environ.get("GATES") == "yes")
async def test_self_collision(dut):
    """Grow the snake, then curl it into itself: game over. (RTL only: it is slow.)"""
    await setup(dut)
    # Eat the first food (straight right), then chase random food until 5 body cells.
    dut.ui_in.value = RIGHT | FAST
    grid, border, score = await read_grid(dut)
    for _ in range(400):
        heads = find(grid, HEAD)
        body = find(grid, BODY)
        if len(body) >= 5:
            break
        food = find(grid, FOOD)
        if heads and food:
            hx, hy = heads[0]
            fx, fy = food[0]
            best = None
            for btn, dx, dy in ((UP, 0, -1), (DOWN, 0, 1), (LEFT, -1, 0), (RIGHT, 1, 0)):
                nx, ny = hx + dx, hy + dy
                if not (0 <= nx < 16 and 0 <= ny < 12) or grid[ny][nx] == BODY:
                    continue
                d = abs(nx - fx) + abs(ny - fy)
                if best is None or d < best[0]:
                    best = (d, btn)
            if best:
                dut.ui_in.value = best[1] | FAST
        grid, border, score = await read_grid(dut)
        assert border != BORDER_OVER
    assert len(find(grid, BODY)) >= 5
    show(dut, grid)

    # Curl: turn so that the head runs into the body (tight 2x2 loop needs 4+ body cells)
    hx, hy = find(grid, HEAD)[0]
    # pick a turn order that stays inside the field
    vert = DOWN if hy < 6 else UP
    horiz = RIGHT if hx < 8 else LEFT
    back = {UP: DOWN, DOWN: UP, LEFT: RIGHT, RIGHT: LEFT}
    # make sure we are moving horizontally first
    dut.ui_in.value = horiz | FAST
    grid, border, _ = await wait_head_moves(dut)
    for btn in (vert, back[horiz], back[vert]):
        dut.ui_in.value = btn | FAST
        grid, border, _ = await wait_head_moves(dut)
        if border == BORDER_OVER:
            break
    show(dut, grid)
    assert border == BORDER_OVER
    assert int(dut.uio_out.value) >> 7 == 1
