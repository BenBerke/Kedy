//
// Created by berke on 12/3/2026.
//

#include <stdio.h>
#include "../headers/file_loader.h"
#define STB_IMAGE_IMPLEMENTATION
#include "../headers/stb_image.h"

void fl_load_png(const char* path, Texture* output) {
    Texture t = {0};
    unsigned char* rgba = stbi_load(path, &t.w, &t.h, 0, 4);
    if (!rgba) {
        fprintf(stderr, "Failed to load png %s %s\n", path, stbi_failure_reason());
        *output = t;
        return;
    }
    // Convert RGBA bytes to the renderer's ARGB uint32 format, in place
    uint32_t* px = (uint32_t*)rgba;
    for (int i = 0; i < t.w * t.h; i++) {
        const unsigned char* p = rgba + i * 4;
        px[i] = ((uint32_t)p[3] << 24) | ((uint32_t)p[0] << 16) | ((uint32_t)p[1] << 8) | p[2];
    }
    t.stream = px;
    *output = t;
}
