/* Settings: brightness, auto-dim, language, reset scores. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "os.h"

#define ROW_X 34
#define ROW_W 172
#define ROW_H 34
static const int row_y[4] = { 52, 90, 128, 166 };

static bool confirm_reset;
static uint32_t confirm_ms;
static bool dirty;

static void enter(void) { confirm_reset = false; dirty = false; }
static void leave(void) { if (dirty) { os_save(); dirty = false; } }

static void frame(const input_t *in, float dt)
{
    (void)dt;
    settings_t *c = os_cfg();

    /* brightness slider: drag anywhere on the first row */
    if (in->down && ui_in_rect(in->sx, in->sy, ROW_X, row_y[0], ROW_W, ROW_H)) {
        int v = 5 + (in->x - (ROW_X + 14)) * 95 / (ROW_W - 28);
        if (v < 5) v = 5;
        if (v > 100) v = 100;
        if (v != c->brightness) { c->brightness = (uint8_t)v; dirty = true; }
    }
    if (in->released && dirty) { os_save(); dirty = false; }

    if (ui_tap_rect(in, ROW_X, row_y[1], ROW_W, ROW_H)) { c->dim_idx = (uint8_t)((c->dim_idx + 1) % 5); os_save(); }
    if (ui_tap_rect(in, ROW_X, row_y[2], ROW_W, ROW_H)) { c->lang ^= 1; os_save(); }
    if (ui_tap_rect(in, ROW_X, row_y[3], ROW_W, ROW_H)) {
        if (confirm_reset) {
            memset(c->best, 0, sizeof c->best);
            os_save();
            confirm_reset = false;
        } else { confirm_reset = true; confirm_ms = hal_ms(); }
    }
    if (confirm_reset && hal_ms() - confirm_ms > 3000) confirm_reset = false;

    gfx_clear(C_BG);
    gfx_text_c(CX, 18, TT("Settings", "Настройки"), 2, C_WHITE);

    for (int i = 0; i < 4; i++) gfx_fill_rrect(ROW_X, row_y[i], ROW_W, ROW_H, 8, C_PANEL);

    /* brightness */
    gfx_text(ROW_X + 10, row_y[0] + 2, TT("Brightness", "Яркость"), 1, C_LGRAY, GFX_TRANSPARENT);
    char b[16];
    snprintf(b, sizeof b, "%d%%", c->brightness);
    gfx_text(ROW_X + ROW_W - 10 - gfx_text_w(b, 1), row_y[0] + 2, b, 1, C_WHITE, GFX_TRANSPARENT);
    int tx0 = ROW_X + 14, tw = ROW_W - 28;
    gfx_fill_rrect(tx0, row_y[0] + 24, tw, 4, 2, C_DGRAY);
    int kx = tx0 + (c->brightness - 5) * tw / 95;
    gfx_fill_rrect(tx0, row_y[0] + 24, kx - tx0, 4, 2, C_CYAN);
    gfx_fill_circle(kx, row_y[0] + 26, 6, C_WHITE);

    /* auto dim */
    gfx_text(ROW_X + 10, row_y[1] + 9, TT("Auto-dim", "Затухание"), 1, C_LGRAY, GFX_TRANSPARENT);
    const char *dl = os_dim_label(c->dim_idx);
    gfx_text(ROW_X + ROW_W - 10 - gfx_text_w(dl, 1), row_y[1] + 9, dl, 1, C_CYAN, GFX_TRANSPARENT);

    /* language */
    gfx_text(ROW_X + 10, row_y[2] + 9, TT("Language", "Язык"), 1, C_LGRAY, GFX_TRANSPARENT);
    const char *ln = c->lang ? "Русский" : "English";
    gfx_text(ROW_X + ROW_W - 10 - gfx_text_w(ln, 1), row_y[2] + 9, ln, 1, C_CYAN, GFX_TRANSPARENT);

    /* reset scores */
    if (confirm_reset) {
        gfx_fill_rrect(ROW_X, row_y[3], ROW_W, ROW_H, 8, C_RED);
        gfx_text_c(CX, row_y[3] + 9, TT("Tap again to confirm", "Нажми ещё раз"), 1, C_WHITE);
    } else {
        gfx_text_c(CX, row_y[3] + 9, TT("Reset high scores", "Сбросить рекорды"), 1, C_LGRAY);
    }

    gfx_text_c(CX, 208, "TouchOS 1.0", 1, C_GRAY);
}

static void icon(int cx, int cy)
{
    for (int i = 0; i < 8; i++) {
        float a = (float)i * 0.785398f;
        gfx_thick_line(cx, cy, cx + (int)(sinf(a) * 22), cy - (int)(cosf(a) * 22), 7, C_WHITE);
    }
    gfx_fill_circle(cx, cy, 16, C_WHITE);
    gfx_fill_circle(cx, cy, 7, RGB(120, 124, 140));
}

const app_t app_settings = { "Settings", "Настройки", RGB(120, 124, 140), 0, icon, enter, frame, leave };
