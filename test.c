#include <stdio.h>

#include "pinax.h"
#define PINAX_H_

#include "arithmos.h"
#define ARITHMOS_H_

#include "poikilma.h"
#define POIKILMA_H_

#define BACKGROUND 0xFF202020

void cust(uint32_t *pixels, int height, int width, float scale, uint32_t color)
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
        float y = curly_dist(i) + curly_dist(2 * i) / 2 + curly_dist(4 * i) / 4;

        int py = height / 2 - roundi(y / scale);
        int px = width / 2 + roundi(i / scale);
        if (py >= 0 && py < height && px >= 0 && px < width) pixels[width * py + px] = color;
    }
}

void sine(uint32_t *pixels, int height, int width, float scale, uint32_t color)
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
	float y = sinus(i) * 100; 

        int py = height / 2 - roundi(y / scale);
        int px = width / 2 + roundi(i / scale);
        if (py >= 0 && py < height && px >= 0 && px < width) pixels[width * py + px] = color;
    }
}

void graph(void)
{
    size_t height = 1000;
    size_t width = 1500;

    const char *path_file = "sinus.ppm";

    uint32_t pixels[height * width];
    uint32_t color = 0x00ffff00;

    color_fill(pixels, height, width, BACKGROUND);

    // float coefs[] = { 2, 0, 0 };
    float scale = 0.01;
    // int deg_two = 3;
    // int size = sizeof(coefs) / sizeof(coefs[0]);

    cust(pixels, height, width, scale, color);

    conv_to_ppm(pixels, height, width, path_file);
}


void vect(void)
{
    int height = 1000;
    int width = 1500;

    int hmid = width / 2;
    int hy = 0;
    int vmid = height / 2;
    int vx = 0;

    uint32_t pixels[height * width];
    uint32_t color = 0x00ffff00;

    color_fill(pixels, height, width, BACKGROUND);

    while (hy < height) {
        pixels[width * hy + hmid] = color;
        ++hy;
    }

    while (vx < width) {
        pixels[width * vmid + vx] = color;
        ++vx;
    }

    const char *path_file = "veci.ppm";

    vec2 testi = {
        .x = 100.0,
        .y = 200.0,
    };

    vec2 testi2 = {
        .x = 200.0,
        .y = 100.0,
    };

    vec2 some = vec2_add(testi, testi2);

    int cx = 0;
    int cy = 0;
    vec2 center = { cx, cy };
    vecbres(pixels, height, width, center, testi, color);
    vecbres(pixels, height, width, center, testi2, color);
    // vecbres(pixels, height, width, center, some, color);
    vecbres(pixels, height, width, center, some, color);

    float angle = 90.0;
    vec2_rotate_itself(&testi, angle);
    vec2_rotate_itself(&testi2, angle);
    vec2_rotate_itself(&some, angle);

    vecbres(pixels, height, width, center, testi, color);
    vecbres(pixels, height, width, center, testi2, color);
    // vecbres(pixels, height, width, center, some, color);
    vecbres(pixels, height, width, center, some, color);
    conv_to_ppm(pixels, height, width, path_file);
}

void circli(void)
{
    int height = 1000;
    int width = 1500;

    int hmid = width / 2;
    int hy = 0;
    int vmid = height / 2;
    int vx = 0;

    uint32_t pixels[height * width];
    uint32_t color = 0xffffffff;

    color_fill(pixels, height, width, BACKGROUND);

    while (hy < height) {
        pixels[width * hy + hmid] = color;
        ++hy;
    }

    while (vx < width) {
        pixels[width * vmid + vx] = color;
        ++vx;
    }

    const char *path_file = "circli.ppm";

    int cx = width / 2;
    int cy = height / 2;
    //vec2 center = { cx, cy };
    vec2 testi = {
	.x = 100,
	.y = 0
    };

    for (int i = 0; i <= 1000; ++i) {
	set_pixel(pixels, height, width, cx + testi.x, cy - testi.y, color);
	vec2_rotate_itself(&testi, 1);
	mult_vec2_itself(&testi, 1.002); 
        color -= 0x000001;	
    }

    conv_to_ppm(pixels, height, width, path_file);
}

int main()
{
    graph();
    circli();

    return 0;
}
