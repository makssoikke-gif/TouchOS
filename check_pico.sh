#!/bin/sh
# Syntax/type check of src/hal_pico.c against API stubs (catches typos; the real build needs the Pico SDK).
set -e
cd "$(dirname "$0")/.."
gcc -std=c11 -Wall -Wextra -fsyntax-only -Isim/pico_stubs -Isrc src/hal_pico.c
echo "hal_pico.c: syntax ok against stubs"
