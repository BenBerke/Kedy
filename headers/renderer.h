//
// Created by berke on 11/4/2026.
//

#ifndef KEDY_RENDERER_H
#define KEDY_RENDERER_H

#include <stdint.h>
#include <string.h>

#include "file_loader.h"
#include "../globals.h"

#define COLOR_BLACK 0xFFFFFFFF
#define COLOR_WHITE 0x00000000
#define COLOR_RED 0xFFFF0000
#define COLOR_BLUE 0x0000FF00
#define COLOR_GREEN 0x00FF0000

typedef uint32_t color;

// Color format ARGB
extern color bb[SS]; // backbuffer

static FORCE_INLINE void r_clear() { memset(bb, 0, SS * sizeof(color)); }
static FORCE_INLINE void r_set_pixel(const uint16_t x, const uint16_t y, const color c) { bbcord = c; }
static FORCE_INLINE void r_present() { memcpy(f.buf, bb, SS * sizeof(color)); }
static FORCE_INLINE void r_draw_texture(const Texture* texture, const int x, const int y) {
    if (!texture->stream) return;
    // clip to screen
    const int x0 = x < 0 ? -x : 0, y0 = y < 0 ? -y : 0;
    const int x1 = x + texture->w > FW ? FW - x : texture->w;
    const int y1 = y + texture->h > FH ? FH - y : texture->h;
    if (x0 >= x1 || y0 >= y1) return;
    for (int i = y0; i < y1; i++)
        memcpy(&bb[(x + x0) + (y + i) * FW], &texture->stream[x0 + i * texture->w], (x1 - x0) * sizeof(color));
}

#endif //KEDY_RENDERER_H