#include "pinax.h"
#define PINAX_H_
#include "arithmos.h"
#include <stdlib.h>

#define BACKGROUND 0xFF202020
#define RED 0xFF0000FF

void single_rect(void)
{
    size_t height = 1000;
    size_t width = 1500;

    const char *path_file = "rect.ppm";

    uint32_t pixels[height * width];
    color_fill(pixels, height, width, BACKGROUND);

    int x = -100;
    int y = -100;

    int rewidth = 200;
    int reheight = 200;
    
    draw_rectangle_fill(pixels, height, width, x, y, reheight, rewidth, RED);
    
    conv_to_ppm(pixels, height, width, path_file);
}

void grid(void)
{
    size_t height = 1000;
    size_t width = 1500;

    const char *path_file = "grid.ppm";

    uint32_t pixels[height * width];
    color_fill(pixels, height, width, BACKGROUND);

    int trig_side = 50;

    int counter = 0;
    for (int i = 0; i < (int) height; i += trig_side, ++counter) {
        int j;
        if (counter % 2 != 0) j = trig_side;
        else j = 0;
        for (; j < (int) width; j += 2 * trig_side) {
            draw_rectangle_fill(pixels, height, width, j, i, trig_side, trig_side, RED);
        }
    }

    conv_to_ppm(pixels, height, width, path_file);
}

void smallest_grid(void)
{
    size_t height = 1000;
    size_t width = 920;

    const char *path_file = "smallest_grid.ppm";

    uint32_t *pixels = (uint32_t *) calloc(height * width, sizeof(uint32_t));
    color_fill(pixels, height, width, BACKGROUND);

    int sq_side = gcd(height, width);
    int color = 0xFF58AE23;
    int counter = 0;
    for (int i = 0; i < (int) height; i += sq_side, ++counter) {
        int j;
        if (counter % 2 != 0) j = sq_side;
        else j = 0;
        for (; j < (int) width; j += 2 * sq_side) {
            draw_rectangle_fill(pixels, height, width, j, i, sq_side, sq_side, color);
	    color -= 0x00020202;
        }
    }

    conv_to_ppm(pixels, height, width, path_file);
    free(pixels);
}

void circle_grid(void)
{
    size_t height = 1000;
    size_t width = 1500;

    const char *path_file = "circle_grid.ppm";

    uint32_t pixels[height * width];
    color_fill(pixels, height, width, BACKGROUND);

    int radius = 25;

    int counter = 0;
    for (int i = radius; i < (int) height; i += radius * 2, ++counter) {
        int j;
        if (counter % 2 != 0) j = radius * 3;
        else j = radius;
        for (; j < (int) width; j += radius * 4) {
            draw_circle_fill(pixels, height, width, j, i, radius, RED);
        }
    }

    conv_to_ppm(pixels, height, width, path_file);
}

void ellipse(void)
{
    size_t height = 1000;
    size_t width = 1500;

    const char *path_file = "ellipse.ppm";

    uint32_t pixels[height * width];
    color_fill(pixels, height, width, BACKGROUND);

    int cx = width / 2;
    int cy = height / 2;
    int a = 400;
    int b = 200;

    uint32_t color = 0xFFDBFEAC;

    draw_ellipse_hollow(pixels, height, width, cx, cy, a, b, color);

    conv_to_ppm(pixels, height, width, path_file);
}

void circus(void)
{
    size_t height = 1000;
    size_t width = 1500;

    const char *path_file = "circus.ppm";

    uint32_t pixels[height * width];
    color_fill(pixels, height, width, BACKGROUND);
    int color = 0xFF58AE23;
    int max = 600;
    for (int i = max; i >= 0; i -= 20) {
        draw_circle_fill(pixels, height, width, i, i, i, color);
        color -= 0x00043322;
    }

    conv_to_ppm(pixels, height, width, path_file);
}

void brese(void)
{
    size_t height = 1000;
    size_t width = 1500;

    const char *path_file = "bres.ppm";

    uint32_t pixels[height * width];
    color_fill(pixels, height, width, BACKGROUND);

    int x1 = 200;
    int y1 = 1100;
    int x2 = 300;
    int y2 = 200;

    bresenham(pixels, height, width, x1, y1, x2, y2, RED);
    conv_to_ppm(pixels, height, width, path_file);
}

void triangle(void)
{
    size_t height = 1000;
    size_t width = 1400;

    const char *path_file = "triangle.ppm";

    uint32_t pixels[height * width];
    color_fill(pixels, height, width, BACKGROUND);

    int trig_side = gcd(height, width);
    int color = 0xFF58AE23;
    int counter = 0;
    for (int i = 0; i < (int) width; i += trig_side, ++counter) {
        int j;
        if (counter % 2 != 0) j = trig_side;
        else j = 0;
        for (; j < (int) height; j += 2 * trig_side) {
            if (counter % 2 != 1) {
                draw_triangle_fill(pixels, height, width, i, j, i, j + trig_side, i + trig_side, j + trig_side, color);
            } else {
		draw_triangle_fill(pixels, height, width, i, j, i + trig_side, j, i + trig_side, j + trig_side, color);
	    }
            color -= 0x00043322;
        }
    }

    conv_to_ppm(pixels, height, width, path_file);
}

int main()
{
    grid();
    smallest_grid();
    circle_grid();   
    ellipse();
    circus();
    brese();
    triangle();
    single_rect();
    return 0;
}
