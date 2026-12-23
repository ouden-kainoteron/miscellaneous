#include <unistd.h>
#include "arithmos.h"
#define ARITHMOS_H_

#include "pinax.h"
#define PINAX_H_

#define WIDTH (50 * 3)
#define HEIGHT 50
#define BACKGROUND 0x00202020

static uint32_t pixels[WIDTH * HEIGHT];

void rotate_trigo()
{
    color_fill(pixels, HEIGHT, WIDTH, BACKGROUND);
    int div = 6;
    int cx = WIDTH / 2;
    int cy = HEIGHT / 2;

    int x1 = WIDTH / div;
    int y1 = HEIGHT / div;
    int x2 = -WIDTH / div;
    int y2 = HEIGHT / div;
    int x3 = -WIDTH / div;
    int y3 = -HEIGHT / div;

    vec2 fp = { .x = x1, .y = y1 };
    vec2 sp = { .x = x2, .y = y2 };
    vec2 tp = { .x = x3, .y = y3 };

    float angle = 0.0;
    uint32_t color = 0x000000FF;

    for (;;) {
        color_fill(pixels, HEIGHT, WIDTH, BACKGROUND);
        draw_triangle_fill(pixels, HEIGHT, WIDTH, cx + fp.x, cy - fp.y, cx + sp.x, cy - sp.y, cx + tp.x, cy - tp.y, color);
	vec2_rotate_itself(&fp, rta(angle));
	vec2_rotate_itself(&sp, rta(angle));
	vec2_rotate_itself(&tp, rta(angle));
        usleep(16 * 1000);
        angle += 0.0001;
	print_on_terminal(pixels, HEIGHT, WIDTH);
    }
}

int main()
{
    rotate_trigo();
    return 0;
}
