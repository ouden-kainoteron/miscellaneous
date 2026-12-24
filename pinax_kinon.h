#include <stdio.h>
#include <stdint.h>
// unless specified (e.g. piwidth, etc.) height and width means the dimensions of array

#ifndef ARITHMOS_H_
typedef struct {
    float x;
    float y;
} vec2; // Point or vector starting from origin
#endif

void draw_circle_hollow(uint32_t *pixels, char *symbols, int height, int width, int x, int y, int radius, uint32_t color, const char symbol);

void draw_circle_hollow_with_lines(uint32_t *pixels, char *symbols, int height, int width, int x, int y, int radius, uint32_t color, const char symbol, int frequency);

void draw_circle_fill(uint32_t *pixels, char *symbols, int height, int width, int x, int y, int radius, uint32_t color, const char symbol);

void bresenham(uint32_t *pixels, char *symbols, int height, int width, int x1, int y1, int x2, int y2, uint32_t color, const char symbol);

void vecbres(uint32_t *pixels, char *symbols, int height, int width, vec2 fv, vec2 sv, uint32_t color, const char symbol);

void color_and_symbol_fill(uint32_t *pixels, char *symbols, int height, int width, uint32_t color, const char symbol);

void conv_to_ppm(uint32_t *pixels, size_t height, size_t width, const char *file_path);

void draw_rectangle_fill(uint32_t *pixels, char *symbols, int piheight, int piwidth, int x, int y, int height, int width, uint32_t color, const char symbol);

void draw_rectangle_hollow(uint32_t *pixels, char *symbols, int piheight, int piwidth, int x, int y, int height, int width, uint32_t color, const char symbol);

void draw_ellipse_hollow(uint32_t *pixels, char *symbols, int height, int width, int cx, int cy, int a, int b, uint32_t color, const char symbol);

void draw_ellipse_fill(uint32_t *pixels, char *symbols, int height, int width, int cx, int cy, int a, int b, uint32_t color, const char symbol);

void draw_triangle_fill(uint32_t *pixels, char *symbols, int height, int width, int x1, int y1, int x2, int y2, int x3, int y3, uint32_t color, const char symbol);

void draw_triangle_fill_vec2(uint32_t *pixels, char *symbols, int height, int width, vec2 fp, vec2 sp, vec2 tp, uint32_t color, const char symbol);

void print_on_terminal(uint32_t *pixels, char *symbols, size_t height, size_t width);
