#include <stdio.h>
#include <stdint.h>

#ifndef ARITHMOS_H_
#define ARITHMOS_H_
#include "arithmos.h"
#endif

void polynomial(uint32_t *pixels, int height, int width, float *coefs, int size, float scale, uint32_t color)
{
    int hmid = width / 2;
    int hy = 0;
    int vmid = height / 2;
    int vx = 0;

    while (hy < height) {
        pixels[width * hy + hmid] = color;
        ++hy;
    }

    while (vx < width) {
        pixels[width * vmid + vx] = color;
        ++vx;
    }

    for (float i = (-width / 2) * scale; i < width * scale / 2; i += 0.001) {
        float y = 0;
        for (int j = 0; j < size; ++j) {
            y += coefs[j] * int_pow((float)i, (size - j - 1));
        }

        int py = height / 2 - roundi(y / scale);
        int px = width / 2 + roundi(i / scale);
        if (py >= 0 && py < height && px >= 0 && px < width) pixels[width * py + px] = color;
    }
}

void curly(uint32_t *pixels, int height, int width, int factor_of_two, float scale, uint32_t color)
{
    int hmid = width / 2;
    int hy = 0;
    int vmid = height / 2;
    int vx = 0;

    while (hy < height) {
        pixels[width * hy + hmid] = color;
        ++hy;
    }

    while (vx < width) {
        pixels[width * vmid + vx] = color;
        ++vx;
    }

    for (float i = (-width / 2) * scale; i < width * scale / 2; i += 0.0001) {
        float y = 0;
        for (int j = 1; j < factor_of_two + 1; ++j) {
            y += curly_dist(j * i) / j;
        }
        int py = height / 2 - roundi(y / scale);
        int px = width / 2 + roundi(i / scale);
        if (py >= 0 && py < height && px >= 0 && px < width) pixels[width * py + px] = color;
    }
}

// for custom user functions, but if you handle the boundaries then it is not needed
void set_pixel(uint32_t *pixels, int height, int width, int x, int y, uint32_t color)
{
    if (x < width && x >= 0 && y < height && y >= 0) pixels[width * y + x] = color;	  
}
