// Fast Verilator simulation that plays Snake with a simple autopilot and saves
// frames as PPM images. Build/run: see test/preview/run.sh
#include "Vtt_um_chickenkatsudon_snake.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

static Vtt_um_chickenkatsudon_snake *top;
static unsigned char img[480][640][3];

static void tick() { top->clk = 0; top->eval(); top->clk = 1; top->eval(); }

static int lvl(int hi, int lo) { return ((hi << 1) | lo) * 85; }

// Run one full frame (800x525 clocks) and capture the picture
static void frame() {
  for (int v = 0; v < 525; v++)
    for (int h = 0; h < 800; h++) {
      tick();
      // outputs are registered: value now belongs to pixel (h, v)
      int o = top->uo_out;
      if (h < 640 && v < 480) {
        img[v][h][0] = lvl((o >> 0) & 1, (o >> 4) & 1);
        img[v][h][1] = lvl((o >> 1) & 1, (o >> 5) & 1);
        img[v][h][2] = lvl((o >> 2) & 1, (o >> 6) & 1);
      }
    }
}

static void save(const char *name) {
  FILE *f = fopen(name, "wb");
  fprintf(f, "P6\n640 480\n255\n");
  fwrite(img, 1, sizeof(img), f);
  fclose(f);
}

// Read a cell: 0 empty, 1 body, 2 head, 3 food
static int cell(int cx, int cy) {
  int px = 64 + cx * 32 + 16, py = 64 + cy * 32 + 16;
  unsigned char *p = img[py][px];
  if (p[0] == 170 && p[1] == 255) return 2;
  if (p[0] == 255 && p[1] == 0 && p[2] == 85) return 3;
  if (p[1] == 170 && p[0] == 0) return 1;
  if (p[0] == 255 && p[1] == 0 && p[2] == 0) return 2;  // dead head
  return 0;
}

int main(int argc, char **argv) {
  Verilated::commandArgs(argc, argv);
  top = new Vtt_um_chickenkatsudon_snake;
  const char *outdir = argc > 1 ? argv[1] : ".";
  int nframes = argc > 2 ? atoi(argv[2]) : 600;
  top->ena = 1; top->ui_in = 0; top->uio_in = 0;
  top->rst_n = 0;
  for (int i = 0; i < 10; i++) tick();
  top->rst_n = 1;
  int saved = 0;
  for (int fr = 0; fr < nframes; fr++) {
    frame();
    // autopilot: find head and food, step towards food, avoid body/walls
    int hx = -1, hy = -1, fx = -1, fy = -1, grid[12][16];
    for (int y = 0; y < 12; y++)
      for (int x = 0; x < 16; x++) {
        grid[y][x] = cell(x, y);
        if (grid[y][x] == 2) { hx = x; hy = y; }
        if (grid[y][x] == 3) { fx = x; fy = y; }
      }
    int btn = 0;
    if (hx >= 0 && fr > 20) {
      // candidate moves: up(1) down(2) left(4) right(8)
      int dx[4] = {0, 0, -1, 1}, dy[4] = {-1, 1, 0, 0};
      int best = -1, bestd = 1 << 30;
      for (int d = 0; d < 4; d++) {
        int nx = hx + dx[d], ny = hy + dy[d];
        if (nx < 0 || nx > 15 || ny < 0 || ny > 11 || grid[ny][nx] == 1) continue;
        int dist = fx >= 0 ? abs(nx - fx) + abs(ny - fy) : 0;
        if (dist < bestd) { bestd = dist; best = d; }
      }
      if (best >= 0) btn = 1 << best;
    }
    top->ui_in = btn | (fr < 2 ? 0x10 : 0);
    int score = top->uio_out & 63;
    if ((fr % 4) == 0 && saved < 2000) {
      char name[256];
      snprintf(name, sizeof name, "%s/f%04d.ppm", outdir, fr);
      save(name);
      saved++;
    }
    if (fr % 50 == 0) fprintf(stderr, "frame %d head %d,%d food %d,%d score %d over %d\n", fr, hx, hy, fx, fy, score, top->uio_out >> 7);
  }
  delete top;
  return 0;
}
