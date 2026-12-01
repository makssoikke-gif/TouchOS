/* Mini "operating system": app framework, input, launcher, settings, clock. */
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "gfx.h"
#include "hal.h"

typedef enum { SW_NONE = 0, SW_LEFT, SW_RIGHT, SW_UP, SW_DOWN } swipe_t;

typedef struct {
    bool down;          /* finger currently on the screen */
    bool pressed;       /* finger went down this frame */
    bool released;      /* finger lifted this frame */
    bool tap;           /* released quickly without moving (event, 1 frame); x,y = position */
    swipe_t swipe;      /* released after a fast, long move (event, 1 frame) */
    int x, y;           /* current / last position */
    int sx, sy;         /* where this touch started */
    int dx, dy;         /* movement since start */
    uint32_t held_ms;   /* how long the current touch has lasted */
} input_t;

#define APP_NO_LONGPRESS 0x01   /* app handles long presses itself (no "hold to go home") */

typedef struct {
    const char *name_en, *name_ru;
    uint16_t color;
    uint8_t flags;
    void (*icon)(int cx, int cy);                    /* ~56 px icon, drawn on a coloured disc */
    void (*enter)(void);
    void (*frame)(const input_t *in, float dt);      /* update + draw one frame */
    void (*leave)(void);
} app_t;

typedef struct {
    uint32_t magic;
    uint8_t  brightness;     /* 5..100 */
    uint8_t  dim_idx;        /* index in dim timeout table, 0 = never */
    uint8_t  lang;           /* 0 = English, 1 = Russian */
    uint8_t  reserved;
    uint32_t best[4];        /* snake, 2048, flap, tilt */
    uint32_t sum;
} settings_t;

typedef struct { int y, mo, d, h, mi, s, wd; } datetime_t;

void        os_init(void);
void        os_frame(void);                 /* one complete frame: input, update, draw, present, pace */
void        os_home(void);
settings_t *os_cfg(void);
void        os_save(void);
void        os_keep_awake(bool on);         /* reset automatically when an app starts */
void        os_force_brightness(int pct);   /* -1 = follow settings */
uint32_t    os_rand(void);
const char *os_tr(const char *en, const char *ru);
#define TT(en, ru) os_tr((en), (ru))
datetime_t  os_now(void);
void        os_set_time(int h, int mi);
float       os_fps(void);
const char *os_dim_label(int idx);
int         os_battery_pct(void);
void        os_fmtf(char *buf, int n, float v, int decimals);   /* float -> text without libc float printf */

/* ---- tiny UI helpers shared by apps ---- */
bool ui_in_rect(int px, int py, int x, int y, int w, int h);
bool ui_in_circle(int px, int py, int cx, int cy, int r);
bool ui_tap_rect(const input_t *in, int x, int y, int w, int h);
bool ui_tap_circle(const input_t *in, int cx, int cy, int r);
bool ui_repeat_circle(const input_t *in, int cx, int cy, int r);   /* fires on press, then auto-repeats while held */
bool ui_down_circle(const input_t *in, int cx, int cy, int r);
void ui_button_circle(int cx, int cy, int r, const char *label, uint16_t col, bool pressed);
void ui_button_rect(int x, int y, int w, int h, const char *label, uint16_t col, bool pressed);

/* apps */
extern const app_t app_clock, app_stopwatch, app_timer, app_level, app_calc, app_sensors,
                   app_flashlight, app_paint, app_snake, app_2048, app_flap, app_tilt, app_settings;
