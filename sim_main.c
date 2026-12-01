/* Scenario runner: drives the real OS + apps with scripted input and writes screenshots to out/. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/os.h"
#include "sim.h"

static const char *outdir = "out";

static void frames(int n) { while (n-- > 0) os_frame(); }
static void tap(int x, int y) { sim_touch(1, x, y); frames(2); sim_touch(0, x, y); frames(3); }
static void swipe(int x0, int y0, int x1, int y1)
{
    for (int i = 0; i <= 7; i++) { sim_touch(1, x0 + (x1 - x0) * i / 7, y0 + (y1 - y0) * i / 7); os_frame(); }
    sim_touch(0, x1, y1); frames(4);
}
static void hold(int x, int y, int n) { sim_touch(1, x, y); frames(n); sim_touch(0, x, y); frames(3); }
static void drag(int x0, int y0, int x1, int y1, int steps)
{
    for (int i = 0; i <= steps; i++) { sim_touch(1, x0 + (x1 - x0) * i / steps, y0 + (y1 - y0) * i / steps); os_frame(); }
    sim_touch(0, x1, y1); frames(3);
}
static void shot(const char *name)
{
    char p[256];
    snprintf(p, sizeof p, "%s/%s.ppm", outdir, name);
    sim_save_ppm(p);
}
static void home(void) { hold(120, 120, 34); frames(10); }

static int cur_idx;
static void open_app(int i)
{
    while (cur_idx < i) { swipe(180, 120, 60, 120); cur_idx++; }
    while (cur_idx > i) { swipe(60, 120, 180, 120); cur_idx--; }
    frames(12);
    tap(120, 120);
    frames(3);
}

static void calc_key(int r, int c) { tap(48 + c * 36 + 18, 60 + r * 30 + 15); }

static void fuzz(unsigned seed, int nframes)
{
    srand(seed);
    int mode = 0, left = 0, x = 120, y = 120, dx = 0, dy = 0;
    for (int f = 0; f < nframes; f++) {
        if (left <= 0) {
            mode = rand() % 6;
            left = 2 + rand() % 40;
            x = rand() % 240; y = rand() % 240; dx = rand() % 21 - 10; dy = rand() % 21 - 10;
            if (rand() % 50 == 0) left = 60;
        }
        left--;
        if (mode == 0) sim_touch(0, x, y);
        else if (mode == 5) { x += dx; y += dy; if (x < 0 || x > 239) dx = -dx; if (y < 0 || y > 239) dy = -dy; sim_touch(1, x < 0 ? 0 : x > 239 ? 239 : x, y < 0 ? 0 : y > 239 ? 239 : y); }
        else if (mode == 1) sim_touch(left > 1, x, y);
        else sim_touch(1, x, y);
        sim_imu((float)(rand() % 200 - 100) / 60.0f, (float)(rand() % 200 - 100) / 60.0f, (float)(rand() % 200 - 100) / 60.0f);
        if (rand() % 700 == 0) sim_imu_ok(false); else if (rand() % 50 == 0) sim_imu_ok(true);
        if (rand() % 5000 == 0) sim_clock_advance(3000);
        os_frame();
    }
}

int main(int argc, char **argv)
{
    if (argc > 2 && strcmp(argv[1], "fuzz") == 0) {
        os_init();
        for (unsigned s = 1; s <= (unsigned)atoi(argv[2]); s++) fuzz(s, 30000);
        printf("fuzz ok\n");
        return 0;
    }
    if (argc > 1) outdir = argv[1];
    os_init();
    os_cfg()->lang = 0;          /* English screenshots first */
    frames(20);
    shot("00_launcher");

    /* 0 Clock */
    open_app(0); frames(10); shot("01_clock_analog");
    tap(120, 120); frames(5); shot("01_clock_digital");
    swipe(120, 180, 120, 60); frames(3);
    tap(72, 62); tap(72, 62); tap(168, 62); frames(2); shot("01_clock_set");
    tap(120, 210); frames(3); tap(120, 120); frames(3);
    home();

    /* 1 Stopwatch */
    open_app(1); tap(158, 194); frames(45); tap(82, 194); frames(30); tap(82, 194); frames(40); shot("02_stopwatch_run");
    tap(158, 194); frames(3); shot("02_stopwatch_stop");
    home();

    /* 2 Timer */
    open_app(2); frames(3); shot("03_timer_set");
    for (int i = 0; i < 5; i++) tap(60, 150);
    tap(180, 150); tap(180, 150);
    tap(120, 200); frames(100); shot("03_timer_run");
    tap(156, 188); frames(5); shot("03_timer_pause");
    tap(156, 188); frames(700); shot("03_timer_done");
    tap(120, 120); frames(3);
    home();

    /* 3 Level */
    open_app(3); sim_imu(0.12f, -0.08f, 0.99f); frames(30); shot("04_level_tilted");
    tap(120, 120); frames(10); sim_imu(0.0f, 0.0f, 1.0f); frames(30); shot("04_level_flat");
    home();

    /* 4 Calculator */
    open_app(4); frames(3);
    calc_key(1, 0); calc_key(1, 1); calc_key(1, 3); calc_key(2, 2); calc_key(4, 3); frames(2); shot("05_calc_78x6");
    calc_key(0, 0); calc_key(1, 0); calc_key(0, 3); calc_key(4, 0); calc_key(4, 3); frames(2); shot("05_calc_div0");
    home();

    /* 5 Sensors */
    open_app(5); sim_imu(0.3f, -0.2f, 0.9f); frames(10); shot("06_sensors_imu");
    swipe(180, 120, 60, 120); sim_touch(1, 150, 90); frames(3); shot("06_sensors_touch"); sim_touch(0, 0, 0); frames(2);
    swipe(180, 120, 60, 120); frames(3); shot("06_sensors_system");
    home();

    /* 6 Flashlight */
    open_app(6); frames(5); shot("07_flashlight_hint"); frames(90); swipe(180, 120, 60, 120); swipe(120, 180, 120, 60); frames(3); shot("07_flashlight_warm");
    home();

    /* 7 Paint */
    open_app(7); frames(3);
    drag(60, 90, 180, 150, 12);
    tap(76, 209); drag(70, 160, 170, 80, 12);
    tap(156, 34); tap(164, 209 - 40 + 40);
    drag(60, 130, 190, 130, 12);
    tap(120, 34 + 0 * 1); /* X = exit (should go home) */
    frames(5); shot("08_paint_exit_to_home");
    cur_idx = 7;
    open_app(7); frames(2); drag(50, 100, 190, 100, 10); tap(76, 209); drag(50, 130, 190, 130, 10); tap(104, 213); drag(50, 160, 190, 160, 10); shot("08_paint");
    tap(84, 34); frames(2); shot("08_paint_cleared");
    tap(120, 34); frames(5);
    cur_idx = 7;

    /* 8 Snake */
    open_app(8); frames(3); shot("09_snake_ready");
    tap(120, 120); frames(2);
    for (int i = 0; i < 40; i++) {
        switch (i % 4) { case 0: swipe(120, 150, 120, 90); break; case 1: swipe(90, 120, 150, 120); break; case 2: swipe(120, 90, 120, 150); break; default: swipe(150, 120, 90, 120); break; }
        frames(6);
    }
    shot("09_snake_play");
    frames(400); shot("09_snake_over");
    tap(120, 120); frames(2);
    home();

    /* 9 2048 */
    open_app(9); frames(3);
    for (int i = 0; i < 160; i++) {
        switch ((int)(os_rand() % 4)) { case 0: swipe(150, 120, 80, 120); break; case 1: swipe(80, 120, 150, 120); break; case 2: swipe(120, 150, 120, 80); break; default: swipe(120, 80, 120, 150); break; }
        if (i == 60) shot("10_2048_mid");
    }
    shot("10_2048_late");
    home();

    /* 10 Flap */
    open_app(10); frames(3); shot("11_flap_ready");
    tap(120, 120);
    for (int i = 0; i < 60; i++) { frames(10); tap(120, 120); }
    shot("11_flap_play");
    frames(200); shot("11_flap_dead");
    home();

    /* 11 Tilt */
    open_app(11); frames(3); shot("12_tilt_ready");
    tap(120, 120);
    for (int i = 0; i < 90; i++) { sim_imu(0.35f * ((i / 15) % 2 ? 1 : -1), 0.25f * ((i / 20) % 2 ? -1 : 1), 0.9f); frames(4); }
    shot("12_tilt_play");
    sim_imu(0, 0, 1); frames(600); shot("12_tilt_done");
    home();

    /* 12 Settings */
    open_app(12); frames(3); shot("13_settings");
    drag(60, 60, 190, 60, 10); frames(2);
    tap(120, 100); tap(120, 140); frames(2);
    shot("13_settings_changed");
    tap(120, 180); frames(2); shot("13_settings_confirm");
    home();

    /* Russian UI */
    os_cfg()->lang = 1;
    frames(5); shot("20_ru_launcher");
    open_app(0); frames(5); shot("20_ru_clock"); home();
    open_app(1); frames(5); shot("20_ru_stopwatch"); home();
    open_app(2); frames(5); shot("20_ru_timer"); home();
    open_app(4); frames(5); shot("20_ru_calc"); home();
    open_app(8); frames(5); shot("20_ru_snake"); home();
    open_app(12); frames(5); shot("20_ru_settings"); home();
    printf("scenario done: %lu frames presented\n", sim_presents);
    return 0;
}
