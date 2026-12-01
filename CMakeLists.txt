cmake_minimum_required(VERSION 3.13)

set(PICO_BOARD pico CACHE STRING "Board type")   # generic RP2040 board definition; pins come from src/board.h
include(pico_sdk_import.cmake)

project(touchos C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

pico_sdk_init()

# The board has no RTC: the clock starts at the time of the CMake configure step (local time).
# (re-run cmake before building if you want a fresh start time)
string(TIMESTAMP _y  "%Y")
string(TIMESTAMP _mo "%m")
string(TIMESTAMP _d  "%d")
string(TIMESTAMP _h  "%H")
string(TIMESTAMP _mi "%M")
string(TIMESTAMP _s  "%S")
foreach(v _mo _d _h _mi _s)
    string(REGEX REPLACE "^0+([0-9])" "\\1" ${v} "${${v}}")   # no leading zeros: C would read 08 as octal
endforeach()

add_executable(touchos
    src/main.c
    src/hal_pico.c
    src/os.c
    src/gfx.c
    src/font_data.c
    src/app_time.c
    src/app_tools.c
    src/app_snake.c
    src/app_2048.c
    src/app_flap.c
    src/app_tilt.c
    src/app_settings.c
)

target_compile_definitions(touchos PRIVATE
    BUILD_Y=${_y} BUILD_MO=${_mo} BUILD_D=${_d} BUILD_H=${_h} BUILD_MI=${_mi} BUILD_S=${_s}
)
target_compile_options(touchos PRIVATE -Wall -Wextra -Wno-unused-parameter)

target_link_libraries(touchos
    pico_stdlib
    hardware_spi
    hardware_i2c
    hardware_dma
    hardware_pwm
    hardware_adc
    hardware_flash
    hardware_sync
    m
)

pico_enable_stdio_usb(touchos 0)    # USB irqs would collide with flash writes; keep it off
pico_enable_stdio_uart(touchos 0)
pico_add_extra_outputs(touchos)     # touchos.uf2
