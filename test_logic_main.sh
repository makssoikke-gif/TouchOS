#!/bin/sh
# Calculator logic tests (host).
set -e
cd "$(dirname "$0")/.."
mkdir -p build
gcc -std=c11 -Wall -Wextra -Wno-unused-parameter -Wno-unused-function -g -fsanitize=address,undefined \
  -DBUILD_Y=2026 -DBUILD_MO=1 -DBUILD_D=1 -DBUILD_H=0 -DBUILD_MI=0 -DBUILD_S=0 \
  sim/test_logic.c src/os.c src/gfx.c src/font_data.c src/app_time.c src/app_snake.c src/app_2048.c \
  src/app_flap.c src/app_tilt.c src/app_settings.c sim/hal_sim.c -o build/test_logic -lm
./build/test_logic
