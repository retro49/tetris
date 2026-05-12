#ifndef __TETRIS_SUPPORT_COLOR_H
#define __TETRIS_SUPPORT_COLOR_H

#include <stdint.h>
typedef struct SupportColor {
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t a;
} SupportColor;

#define SUPPORT_RED (SupportColor){.r = 0xff, .g = 0x00, .b = 0x00, .a = 0xff}
#define SUPPORT_GREEN (SupportColor){.r = 0x00, .g = 0xff, .b = 0x00, .a = 0xff}
#define SUPPORT_YELLOW                                                         \
  (SupportColor){.r = 0xff, .g = 0xff, .b = 0x00, .a = 0xff}
#define SUPPORT_BLUE (SupportColor){.r = 0x00, .g = 0x00, .b = 0xff, .a = 0xff}
#define SUPPORT_PINK (SupportColor){.r = 0xf4, .g = 0x00, .b = 0xa1, .a = 0xff}
#define SUPPORT_RED (SupportColor){.r = 0xff, .g = 0x00, .b = 0x00, .a = 0xff}
#define SUPPORT_MAGENTA                                                        \
  (SupportColor){.r = 0xff, .g = 0x00, .b = 0xff, .a = 0xff}
#define SUPPORT_MAROON                                                         \
  (SupportColor){.r = 0x80, .g = 0x00, .b = 0x00, .a = 0xff}

#endif
