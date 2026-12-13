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
#include <math.h>
#include <stdbool.h>

#define BOARD_HEIGHT 76
#define BOARD_WIDTH 60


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
#define DEFAULT_MAX_RPM   1000.0f   // RPM at 100 %
#define LIMIT_MAX_RPM     1000.0f   // highest maxRPM accepted
#define ON_THRESHOLD        0.25f   // average volts counted as "driven"

#define BAR_W 36
#define BAR_H 12

// Gear graphic (2026-12): a grey motor body with a cyan gear that turns with
// the speed - clockwise for M1 (forward), anticlockwise for M2 (reverse).
#define GEAR_CX        30
#define GEAR_CY        25
#define BODY_R         23.0f    // grey motor body
#define TOOTH_R        19.5f    // gear tooth tips
#define ROOT_R         15.5f    // gear body
#define TEETH          12
#define HOLE_ORBIT      7.0f    // distance of the 4 holes from the centre
#define HOLE_R          3.6f
#define HUB_R           2.0f
#define MAX_DEG_PER_UPDATE 12.0f   // rotation per 20 ms window at LIMIT_MAX_RPM:
                                   // the gear turns in proportion to the RPM,
                                   // and more than this would strobe on screen
#define RPM_TEXT_Y     69          // "1000 RPM" line under the speed bar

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
  uint32_t rpm_attr;          // "maxRPM" control / attribute
  int32_t  drawn_rpm;         // RPM shown, -1 = not drawn yet
  timer_t timer_sample;

  float angle;                // gear rotation, degrees (clockwise on screen)
  float drawn_angle;          // angle last drawn, < 0 = not drawn yet
} chip_state_t;

static void draw_gear(chip_state_t *chip);
static void draw_rpm(chip_state_t *chip, int32_t rpm);
static void put_pixel(chip_state_t *chip, uint32_t x, uint32_t y, rgba_t c);
static int32_t current_rpm(chip_state_t *chip, uint8_t percent);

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
  chip->rpm_attr    = attr_init_float("maxRPM", DEFAULT_MAX_RPM);
  printf("Motor supply = %.1f V (shown as 100 %%), max %ld RPM\n",
         attr_read_float(chip->supply_attr), (long)current_rpm(chip, 100));

  chip->white  = (rgba_t){ .r = 0xff, .g = 0xff, .b = 0xff, .a = 0xff };
  chip->purple = (rgba_t){ .r = 0xff, .g = 0x00, .b = 0xff, .a = 0xff };
  chip->black  = (rgba_t){ .r = 0x00, .g = 0x00, .b = 0x00, .a = 0x00 };
  chip->red    = (rgba_t){ .r = 0xff, .g = 0x00, .b = 0x00, .a = 0xff };

  chip->framebuffer = framebuffer_init(&chip->fb_w, &chip->fb_h);
  printf("Framebuffer: fb_w=%d, fb_h=%d\n", chip->fb_w, chip->fb_h);

  // gear on top, arrows either side of the speed bar below it
  chip->motor_x             = 1;
  chip->motor_arrow_y       = 52;
  chip->motor_right_arrow_x = chip->fb_w - 1 - RIGHT_WIDTH;
  chip->motor_left_arrow_x  = chip->motor_x;
  chip->speed_bar_x         = 12;
  chip->speed_bar_y         = 53;

  chip->drawn_angle = -1.0f;
  draw_gear(chip);
  chip->drawn_rpm = -1;
  draw_rpm(chip, 0);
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
  draw_rpm(chip, current_rpm(chip, chip->percent));   // also follows the max RPM slider

  // turn the gear: speed proportional to the motor voltage
  if (state == ST_DIR_M1 || state == ST_DIR_M2) {
    float step = MAX_DEG_PER_UPDATE * current_rpm(chip, percent) / LIMIT_MAX_RPM;
    chip->angle += state == ST_DIR_M1 ? step : -step;
    if (chip->angle >= 360.0f) chip->angle -= 360.0f;
    if (chip->angle < 0.0f)    chip->angle += 360.0f;
    draw_gear(chip);
  }
}

// The motor body and gear, drawn one row at a time.
static void draw_gear(chip_state_t *chip) {
  if (chip->angle == chip->drawn_angle) return;

  static const rgba_t body    = { 0xC8, 0xC8, 0xC8, 0xFF };
  static const rgba_t outline = { 0x60, 0x60, 0x60, 0xFF };
  static const rgba_t gear    = { 0x09, 0xC5, 0xF4, 0xFF };
  static const rgba_t tab     = { 0x50, 0x50, 0x50, 0xFF };
  static const rgba_t none    = { 0, 0, 0, 0 };

  const float pi  = 3.14159265f;
  const float rot = chip->angle * pi / 180.0f;
  const float tooth_pitch = 2.0f * pi / TEETH;

  // hole centres, turning with the gear
  float hx[4], hy[4];
  for (int i = 0; i < 4; i++) {
    float a = rot + i * pi / 2.0f + pi / 4.0f;
    hx[i] = HOLE_ORBIT * cosf(a);
    hy[i] = HOLE_ORBIT * sinf(a);
  }

  int r0 = GEAR_CY - (int)BODY_R - 2;
  int r1 = GEAR_CY + (int)BODY_R + 1;
  int c0 = GEAR_CX - (int)BODY_R - 1;
  int w  = 2 * (int)BODY_R + 3;
  rgba_t row[64];

  for (int y = r0; y <= r1; y++) {
    if (y < 0 || (uint32_t)y >= chip->fb_h) continue;
    for (int i = 0; i < w; i++) {
      int x = c0 + i;
      float dx = x - GEAR_CX + 0.5f, dy = y - GEAR_CY + 0.5f;
      float d2 = dx * dx + dy * dy;
      rgba_t c = none;

      if (dy < -BODY_R + 1.5f && dx > -6 && dx < 6) c = tab;  // connector tab on top
      if (d2 <= (BODY_R + 1) * (BODY_R + 1)) c = outline;
      if (d2 <= BODY_R * BODY_R) {
        c = body;
        float d = sqrtf(d2);
        bool in_gear = d <= ROOT_R;
        if (!in_gear && d <= TOOTH_R) {
          // tooth when the angle (relative to the gear) is in the first half of
          // a pitch; the tip is narrower than the root
          float a = atan2f(dy, dx) - rot;
          float f = fmodf(a / tooth_pitch, 1.0f);
          if (f < 0) f += 1.0f;
          float half = 0.25f - 0.08f * (d - ROOT_R) / (TOOTH_R - ROOT_R);
          in_gear = f > 0.5f - half && f < 0.5f + half;
        }
        if (in_gear) {
          c = gear;
          if (d2 <= HUB_R * HUB_R) c = body;
          for (int h = 0; h < 4; h++) {
            float ex = dx - hx[h], ey = dy - hy[h];
            if (ex * ex + ey * ey <= HOLE_R * HOLE_R) c = body;
          }
        }
      }
      row[i] = c;
    }
    int start = c0 < 0 ? -c0 : 0;
    int n = w - start;
    if (c0 + start + n > (int)chip->fb_w) n = (int)chip->fb_w - (c0 + start);
    if (n > 0)
      buffer_write(chip->framebuffer, ((uint32_t)y * chip->fb_w + (uint32_t)(c0 + start)) * 4,
                   (uint8_t *)&row[start], (uint32_t)n * sizeof(rgba_t));
  }
  chip->drawn_angle = chip->angle;
}

// RPM = percentage of the supply voltage reaching the motor x max RPM
static int32_t current_rpm(chip_state_t *chip, uint8_t percent) {
  float max_rpm = attr_read_float(chip->rpm_attr);
  if (max_rpm < 0) max_rpm = 0;
  if (max_rpm > LIMIT_MAX_RPM) max_rpm = LIMIT_MAX_RPM;   // keeps the gear readable
  return (int32_t)(max_rpm * percent / 100.0f + 0.5f);
}

// 3x5 font: digits, then R P M
static const uint8_t FONT[13][5] = {
  {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7}, {7,1,7,1,7}, {5,5,7,1,1},
  {7,4,7,1,7}, {7,4,7,5,7}, {7,1,1,1,1}, {7,5,7,5,7}, {7,5,7,1,7},
  {6,5,6,5,5}, {6,5,6,4,4}, {5,7,7,5,5},
};

// "<rpm> RPM", centred under the speed bar
static void draw_rpm(chip_state_t *chip, int32_t rpm) {
  if (rpm == chip->drawn_rpm) return;
  static const rgba_t text = { 0xFF, 0xFF, 0xFF, 0xFF };
  static const rgba_t none = { 0, 0, 0, 0 };

  int glyphs[12], n = 0;
  char digits[12];
  int nd = snprintf(digits, sizeof digits, "%ld", (long)(rpm < 0 ? 0 : rpm));
  for (int i = 0; i < nd && n < 8; i++) glyphs[n++] = digits[i] - '0';
  glyphs[n++] = -1;                           // space
  glyphs[n++] = 10; glyphs[n++] = 11; glyphs[n++] = 12;

  int width = n * 4 - 1;
  int x0 = ((int)chip->fb_w - width) / 2;
  for (uint32_t y = RPM_TEXT_Y; y < RPM_TEXT_Y + 5; y++)        // clear the line
    for (uint32_t x = 0; x < chip->fb_w; x++) put_pixel(chip, x, y, none);
  for (int g = 0; g < n; g++) {
    if (glyphs[g] < 0) continue;
    for (int r = 0; r < 5; r++)
      for (int b = 0; b < 3; b++)
        if (FONT[glyphs[g]][r] & (4 >> b))
          put_pixel(chip, x0 + g * 4 + b, RPM_TEXT_Y + r, text);
  }
  chip->drawn_rpm = rpm;
}

static void update_display(chip_state_t *chip, uint8_t state, uint8_t percent) {
  // ignore 1% jitter from PWM sampling
  int dp = (int)percent - (int)chip->percent;
  if (state == chip->motor_state && dp >= -1 && dp <= 1) return;

  if (state != chip->motor_state) {
    static const char *names[] = { "STOPPED", "FORWARD (M1, right arrow)", "REVERSE (M2, left arrow)", "BRAKE" };
    printf("Motor: %s %d%% (%ld RPM)\n", names[state], percent, (long)current_rpm(chip, percent));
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
