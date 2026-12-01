/* Hardware abstraction layer.
 * Everything above this line (graphics, OS, apps) is hardware independent and
 * also builds on a PC (see sim/). hal_pico.c implements it for the real board. */
#pragma once
#include <stdint.h>
#include <stdbool.h>

#define SCR_W 240
#define SCR_H 240

typedef struct { bool down; int16_t x, y; } hal_touch_t;

typedef struct {
    bool  ok;
    float ax, ay, az;   /* g, already mapped to screen axes: +x right, +y down, +z out of screen */
    float gx, gy, gz;   /* deg/s */
    float temp;         /* deg C */
} hal_imu_t;

extern uint16_t hal_fb[SCR_W * SCR_H];   /* RGB565 framebuffer (native endian) */

void     hal_init(void);
uint32_t hal_ms(void);
void     hal_sleep_ms(uint32_t ms);
bool     hal_touch_read(hal_touch_t *t);   /* returns current state; coordinates in screen space */
bool     hal_imu_read(hal_imu_t *d);
int      hal_battery_mv(void);             /* battery voltage in mV (0 if unknown) */
void     hal_backlight(int pct);           /* 0..100 */
void     hal_present(void);                /* start sending hal_fb to the panel (DMA, returns quickly) */
void     hal_wait(void);                   /* wait until the previous hal_present finished */
bool     hal_store_load(void *buf, uint32_t len);       /* persistent storage, len <= 256 */
void     hal_store_save(const void *buf, uint32_t len);
