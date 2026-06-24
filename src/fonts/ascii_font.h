#ifndef FONT8X8_H
#define FONT8X8_H

#define FONT_WIDTH 8
#define FONT_HEIGHT 8
#define FONT_CHAR_SIZE (FONT_WIDTH * FONT_HEIGHT)

#include <stdint.h>

extern const uint32_t font[256 * FONT_CHAR_SIZE];

#endif
