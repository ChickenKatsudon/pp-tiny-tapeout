// Audio preview: simulates the chip with Verilator, presses keys from a score
// file and writes a WAV file of what the audio pin plays.
// Build: verilator --cc -O3 --exe --build --top-module tt_um_chickenkatsudon_epiano \
//          --prefix Vtt_um_chickenkatsudon_epiano ../src/project.v audio_preview.cpp -o preview
// Run:   python3 make_score.py > score.txt
//        ./obj_dir/preview score.txt epiano.wav
// Score lines: <time in seconds> <ui_in> <uio_in>   (inputs change at that time)
#include "Vtt_um_chickenkatsudon_epiano.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
struct Ev { double t; int ui, uio; };
int main(int argc, char** argv) {
  const double CLK = 10e6, SR = 44100;
  std::vector<Ev> evs;
  FILE* s = fopen(argv[1], "r");
  Ev e;
  while (fscanf(s, "%lf %d %d", &e.t, &e.ui, &e.uio) == 3) evs.push_back(e);
  fclose(s);
  double seconds = evs.back().t;
  auto* t = new Vtt_um_chickenkatsudon_epiano;
  t->ena = 1; t->ui_in = 0; t->uio_in = 0; t->rst_n = 0;
  for (int i = 0; i < 20; i++) { t->clk = 0; t->eval(); t->clk = 1; t->eval(); }
  t->rst_n = 1;
  std::vector<double> out;
  size_t ei = 0;
  uint64_t total = (uint64_t)(seconds * CLK);
  // Average the 1-bit output over each chip sample (192 clocks = 3 voices x 64),
  // like the board's low-pass filter, then resample to 44.1 kHz.
  const int WIN = 192;
  std::vector<double> chip;
  double acc = 0; int n = 0;
  for (uint64_t cyc = 0; cyc < total; cyc++) {
    while (ei < evs.size() && evs[ei].t * CLK <= cyc) { t->ui_in = evs[ei].ui; t->uio_in = evs[ei].uio; ei++; }
    t->clk = 0; t->eval(); t->clk = 1; t->eval();
    acc += (t->uio_out >> 7) & 1; n++;
    if (n == WIN) { chip.push_back(acc / n - 0.5); acc = 0; n = 0; }
  }
  const double CHIP_SR = CLK / WIN;
  for (double tt = 0; tt < (chip.size() - 1) / CHIP_SR; tt += 1 / SR) {
    double pos = tt * CHIP_SR; size_t k = (size_t)pos; double f = pos - k;
    out.push_back(chip[k] * (1 - f) + chip[k + 1] * f);
  }
  // gentle low-pass (like an RC filter) and DC removal, then 16-bit WAV
  std::vector<int16_t> pcm;
  double lp = 0, prev_in = 0, prev_out = 0;
  for (double x : out) {
    lp += 0.5 * (x - lp);
    double y = 0.9995 * (prev_out + lp - prev_in); prev_in = lp; prev_out = y;
    double v = y * 2.0 * 32767; if (v > 32767) v = 32767; if (v < -32767) v = -32767;
    pcm.push_back((int16_t)v);
  }
  FILE* f = fopen(argv[2], "wb");
  uint32_t dsz = pcm.size() * 2, rsz = 36 + dsz, fmt = 16, sr = SR, br = SR * 2; uint16_t fmtpcm = 1, ch = 1, ba = 2, bits = 16;
  fwrite("RIFF", 1, 4, f); fwrite(&rsz, 4, 1, f); fwrite("WAVEfmt ", 1, 8, f); fwrite(&fmt, 4, 1, f);
  fwrite(&fmtpcm, 2, 1, f); fwrite(&ch, 2, 1, f); fwrite(&sr, 4, 1, f); fwrite(&br, 4, 1, f); fwrite(&ba, 2, 1, f); fwrite(&bits, 2, 1, f);
  fwrite("data", 1, 4, f); fwrite(&dsz, 4, 1, f); fwrite(pcm.data(), 2, pcm.size(), f); fclose(f);
  printf("%zu samples, %.1f s\n", pcm.size(), pcm.size() / SR);
}
