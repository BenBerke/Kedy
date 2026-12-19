//
// Created by berke on 12/3/2026.
//

#ifndef KEDY_FILE_LOADER_H
#define KEDY_FILE_LOADER_H

#include <stdint.h>

typedef unsigned char* bitstream;

typedef struct Texture {
    int w, h;
    uint32_t* stream; // ARGB, w*h pixels
} Texture;

void fl_load_png(const char* path, Texture* output);

#endif //KEDY_FILE_LOADER_H