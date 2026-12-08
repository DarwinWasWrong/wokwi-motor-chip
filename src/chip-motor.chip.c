// Wokwi Custom Chip - For docs and examples see:
// https://docs.wokwi.com/chips-api/getting-started
//
// SPDX-License-Identifier: MIT
// Copyright 2023 Darwin WasWrong
// src/chip-motor.chip.c

// thanks to
// Maverick - for saving my mind with PWM
//
// https://notisrac.github.io/FileToCArray/
// for the conversion for images
//

#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>

#define BOARD_HEIGHT 50
#define BOARD_WIDTH 100


// left arrow
#define LEFT_HEIGHT 14
#define LEFT_WIDTH 10

// array size is 560
static const int32_t left_arrow[]  = {
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xfe000052, 0xff00000f,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xff00007c, 0xfe0000ea, 0xff00003f,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xff00000c, 0xff0000af, 0xfe0000f3, 0xff0000ff, 0xff00003d,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xff00002d, 0xfe0000cb, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff00003a,
  0x00000000, 0x00000000, 0x00000000, 0xff00005a, 0xfe0000e3, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xfe0000ec, 0xff000037,
  0x00000000, 0x00000000, 0xfe000096, 0xfe0000f4, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xfe0000d8, 0xff000034,
  0x00000000, 0xfe0000ce, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xfe0000d9, 0xff000032,
  0x00000000, 0xfe00008f, 0xfe0000f4, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xfe0000d9, 0xff00002f,
  0x00000000, 0x00000000, 0xfe00006a, 0xfe0000e1, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xfe0000da, 0xff00002d,
  0x00000000, 0x00000000, 0x00000000, 0xff000046, 0xfe0000d4, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xfe0000db, 0xff00002a,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xff000021, 0xfe0000ce, 0xff0000ff, 0xff0000ff, 0xfe0000db, 0xff000028,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xff000007, 0xff0000b2, 0xff0000ff, 0xfe0000dc, 0xff000025,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xfe000085, 0xfe0000dc, 0xff000022,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xfe000057, 0xff000006
};

//right arrow
#define RIGHT_HEIGHT 14
#define RIGHT_WIDTH 10

// array size is 560
static const int32_t right_arrow[]  = {
  0xff000008, 0xff00005b, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0xff000025, 0xfe0000dc, 0xfe000086, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0xff000027, 0xfe0000dc, 0xff0000ff, 0xff0000b2, 0xff000008, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0xff00002a, 0xfe0000db, 0xff0000ff, 0xff0000ff, 0xfe0000cd, 0xff000021, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0xff00002c, 0xfe0000da, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xfe0000d3, 0xff000047, 0x00000000, 0x00000000, 0x00000000,
  0xff00002f, 0xfe0000d9, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000e0, 0xfe00006a, 0x00000000, 0x00000000,
  0xff000032, 0xfe0000d9, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xfe0000f3, 0xff000090, 0x00000000,
  0xff000034, 0xfe0000d8, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000cc, 0x00000000,
  0xff000037, 0xfe0000d8, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xfe0000f5, 0xff000093, 0x00000000, 0x00000000,
  0xff00003a, 0xfe0000f6, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xfe0000e4, 0xff000056, 0x00000000, 0x00000000, 0x00000000,
  0xff00003c, 0xff0000ff, 0xff0000ff, 0xff0000ff, 0xfe0000cd, 0xff000029, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0xff00003f, 0xff0000ff, 0xfe0000f4, 0xfe0000a5, 0xff000008, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0xff000041, 0xfe0000eb, 0xff000078, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0xff00000f, 0xff00004e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

// block out for covering arrows
#define BLACK_HEIGHT 14
#define BLACK_WIDTH 10

// array size is 560
static const int32_t black[]  = {
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
  0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

// basic RGBA color
typedef struct {
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t a;
} rgba_t;

// ---------------------------------------------------------------------------
// Revised logic (2026-11):
//  - samples M1/M2 every SAMPLE_US and averages over a window, so a PWM-driven
//    output shows a steady speed instead of flickering between 0 and 5 V
//  - the sampling timer never stops (the old code stopped it on "stopped" and
//    never restarted it, so the display froze after the first stop)
//  - BRAKE (both inputs high, as the L298N chip outputs on brake):
//    no arrows and a full red bar
//  - 100 % = control / attribute "supplyVoltage" (default 12 V): the bar shows
//    the average motor voltage as a percentage of the supply. With the L298N
//    chip (12 V supply, 2 V drop) full speed therefore shows 83 % (10 / 12).
//    The slider can be changed while the simulation runs.
//  - speed bar is clamped to the box and cleared when stopped
// ---------------------------------------------------------------------------

#define SAMPLE_US           200     // sample period (µs)
#define SAMPLES_PER_UPDATE  100     // 100 x 200 µs = 20 ms averaging window
#define DEFAULT_SUPPLY_V    12.0f   // supply voltage shown as 100 %
#define ON_THRESHOLD        0.25f   // average volts counted as "driven"

#define BAR_W 50
#define BAR_H 15

typedef enum {
  ST_STOPPED = 0,
  ST_DIR_M1,      // M1 high (forward) -> right arrow
  ST_DIR_M2,      // M2 high (reverse) -> left arrow
  ST_BRAKE,       // both high
  ST_UNKNOWN = 0xFF
} motor_state_t;

typedef struct {
  pin_t pin_M1;
  pin_t pin_M2;

  // averaging
  float    sum1;
  float    sum2;
  uint32_t count;

  // what is currently drawn
  uint8_t motor_state;
  uint8_t percent;

  // layout
  uint8_t motor_x;
  uint8_t motor_arrow_y;
  uint8_t motor_right_arrow_x;
  uint8_t motor_left_arrow_x;
  uint8_t speed_bar_x;
  uint8_t speed_bar_y;

  // frame buffer
  uint32_t fb_w;
  uint32_t fb_h;
  buffer_t framebuffer;

  // colours
  rgba_t white;
  rgba_t purple;
  rgba_t black;
  rgba_t red;

  uint32_t supply_attr;       // "supplyVoltage" control / attribute
  timer_t timer_sample;
} chip_state_t;

static void draw_right_arrow(chip_state_t *chip, uint32_t row_start, uint32_t col_start, uint8_t wipe);
static void draw_left_arrow(chip_state_t *chip, uint32_t row_start, uint32_t col_start, uint8_t wipe);
static void draw_speed(chip_state_t *chip, uint32_t x_start, uint32_t y_start,
                       uint32_t x_len, uint32_t y_len, rgba_t border, rgba_t fill_color,
                       uint8_t percent);
static void update_display(chip_state_t *chip, uint8_t state, uint8_t percent);
static void chip_timer_sample(void *user_data);

static float absf(float v) { return v < 0 ? -v : v; }

void chip_init(void) {
  printf("*** Motorchip initialising...\n");
  chip_state_t *chip = calloc(1, sizeof(chip_state_t));   // zeroed, no garbage "prev" values

  chip->pin_M1 = pin_init("M1", ANALOG);
  chip->pin_M2 = pin_init("M2", ANALOG);
  chip->supply_attr = attr_init_float("supplyVoltage", DEFAULT_SUPPLY_V);
  printf("Motor supply = %.1f V (shown as 100 %%)\n", attr_read_float(chip->supply_attr));

  chip->white  = (rgba_t){ .r = 0xff, .g = 0xff, .b = 0xff, .a = 0xff };
  chip->purple = (rgba_t){ .r = 0xff, .g = 0x00, .b = 0xff, .a = 0xff };
  chip->black  = (rgba_t){ .r = 0x00, .g = 0x00, .b = 0x00, .a = 0x00 };
  chip->red    = (rgba_t){ .r = 0xff, .g = 0x00, .b = 0x00, .a = 0xff };

  chip->framebuffer = framebuffer_init(&chip->fb_w, &chip->fb_h);
  printf("Framebuffer: fb_w=%d, fb_h=%d\n", chip->fb_w, chip->fb_h);

  chip->motor_x             = 5;
  chip->motor_arrow_y       = 5;
  chip->motor_right_arrow_x = chip->motor_x + 40;
  chip->motor_left_arrow_x  = chip->motor_x;
  chip->speed_bar_x         = chip->motor_x;
  chip->speed_bar_y         = chip->motor_arrow_y + 20;

  chip->motor_state = ST_UNKNOWN;           // force the first draw
  update_display(chip, ST_STOPPED, 0);

  const timer_config_t cfg = {
    .callback  = chip_timer_sample,
    .user_data = chip,
  };
  chip->timer_sample = timer_init(&cfg);
  timer_start(chip->timer_sample, SAMPLE_US, true);   // runs forever
}

static void chip_timer_sample(void *user_data) {
  chip_state_t *chip = (chip_state_t *)user_data;

  chip->sum1 += pin_adc_read(chip->pin_M1);
  chip->sum2 += pin_adc_read(chip->pin_M2);
  if (++chip->count < SAMPLES_PER_UPDATE) return;

  float m1 = chip->sum1 / chip->count;      // average volts = duty x VREF
  float m2 = chip->sum2 / chip->count;
  chip->sum1 = chip->sum2 = 0;
  chip->count = 0;

  uint8_t state;
  if (m1 > ON_THRESHOLD && m2 > ON_THRESHOLD) state = ST_BRAKE;
  else if (m1 > ON_THRESHOLD)                 state = ST_DIR_M1;
  else if (m2 > ON_THRESHOLD)                 state = ST_DIR_M2;
  else                                        state = ST_STOPPED;

  uint8_t percent = 0;
  if (state == ST_DIR_M1 || state == ST_DIR_M2) {
    float vref = attr_read_float(chip->supply_attr);   // read every window: live slider
    if (vref < 0.1f) vref = 0.1f;
    float p = absf(m1 - m2) / vref * 100.0f + 0.5f;
    percent = p > 100.0f ? 100 : (uint8_t)p;
  }

  update_display(chip, state, percent);
}

static void update_display(chip_state_t *chip, uint8_t state, uint8_t percent) {
  // ignore 1% jitter from PWM sampling
  int dp = (int)percent - (int)chip->percent;
  if (state == chip->motor_state && dp >= -1 && dp <= 1) return;

  if (state != chip->motor_state) {
    static const char *names[] = { "STOPPED", "FORWARD (M1, right arrow)", "REVERSE (M2, left arrow)", "BRAKE" };
    printf("Motor: %s %d%%\n", names[state], percent);
  }

  draw_left_arrow (chip, chip->motor_arrow_y, chip->motor_left_arrow_x,  state == ST_DIR_M2 ? 0 : 1);
  draw_right_arrow(chip, chip->motor_arrow_y, chip->motor_right_arrow_x, state == ST_DIR_M1 ? 0 : 1);
  if (state == ST_BRAKE)   // full red bar
    draw_speed(chip, chip->speed_bar_x, chip->speed_bar_y, BAR_W, BAR_H,
               chip->red, chip->red, 100);
  else
    draw_speed(chip, chip->speed_bar_x, chip->speed_bar_y, BAR_W, BAR_H,
               chip->purple, chip->white, percent);

  chip->motor_state = state;
  chip->percent     = percent;
}

static void put_pixel(chip_state_t *chip, uint32_t x, uint32_t y, rgba_t c) {
  if (x >= chip->fb_w || y >= chip->fb_h) return;     // never write off-screen
  buffer_write(chip->framebuffer, (y * chip->fb_w + x) * 4, (uint8_t *)&c, sizeof(c));
}

// Outline box, fill_color proportional to percent, black for the rest
static void draw_speed(chip_state_t *chip, uint32_t x_start, uint32_t y_start,
                       uint32_t x_len, uint32_t y_len, rgba_t border, rgba_t fill_color,
                       uint8_t percent) {
  for (uint32_t x = x_start; x < x_start + x_len; x++) {
    put_pixel(chip, x, y_start, border);
    put_pixel(chip, x, y_start + y_len, border);
  }
  for (uint32_t y = y_start; y <= y_start + y_len; y++) {
    put_pixel(chip, x_start, y, border);
    put_pixel(chip, x_start + x_len - 1, y, border);
  }

  uint32_t inner = x_len - 2;
  uint32_t fill  = (uint32_t)percent * inner / 100;
  for (uint32_t y = y_start + 1; y < y_start + y_len; y++)
    for (uint32_t i = 0; i < inner; i++)
      put_pixel(chip, x_start + 1 + i, y, i < fill ? fill_color : chip->black);
}

static void draw_image(chip_state_t *chip, const int32_t *img, uint32_t row_start,
                       uint32_t col_start, uint32_t h, uint32_t w, uint8_t wipe) {
  uint32_t idx = 0;
  for (uint32_t r = 0; r < h; r++) {
    for (uint32_t c = 0; c < w; c++, idx++) {
      uint32_t p = (uint32_t)img[idx];
      rgba_t color = { .r = (p >> 24) & 0xFF, .g = (p >> 16) & 0xFF,
                       .b = (p >> 8) & 0xFF,  .a = p & 0xFF };
      if (wipe) color = chip->black;
      put_pixel(chip, col_start + c, row_start + r, color);
    }
  }
}

static void draw_right_arrow(chip_state_t *chip, uint32_t row_start, uint32_t col_start, uint8_t wipe) {
  draw_image(chip, right_arrow, row_start, col_start, RIGHT_HEIGHT, RIGHT_WIDTH, wipe);
}

static void draw_left_arrow(chip_state_t *chip, uint32_t row_start, uint32_t col_start, uint8_t wipe) {
  draw_image(chip, left_arrow, row_start, col_start, LEFT_HEIGHT, LEFT_WIDTH, wipe);
}
