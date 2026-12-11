#!/bin/sh
# Builds the fast Verilator model and saves frames to $1 (default: frames/)
set -e
cd "$(dirname "$0")"
OUT=${1:-frames}
mkdir -p "$OUT"
verilator -Wno-fatal --cc --exe --build -O3 ../../src/project.v preview.cpp -o snake_preview --Mdir obj_dir --top-module tt_um_chickenkatsudon_snake --prefix Vtt_um_chickenkatsudon_snake >/dev/null
./obj_dir/snake_preview "$OUT" ${2:-600}
