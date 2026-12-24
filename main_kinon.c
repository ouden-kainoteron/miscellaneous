#include <unistd.h>
#include "arithmos.h"
#define ARITHMOS_H_

#include "pinax_kinon.h"
#define PINAX_KINON_H_

#define WIDTH (15 * 3)
#define HEIGHT 15
#define BACKGROUND 0x00573237
#define BACKGROUND_CHAR 'W'

static uint32_t pixels[WIDTH * HEIGHT];
static char symbols[WIDTH * HEIGHT];

void rotate_trigo()
{
    // color_and_symbol_fill(pixels, symbols, HEIGHT, WIDTH, BACKGROUND, BACKGROUND_CHAR);
    int div = 3;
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

    float angle = 0.1;
    uint32_t color = 0x000000FF;
    const char symbol = 'L';

    for (;;) {
        color_and_symbol_fill(pixels, symbols, HEIGHT, WIDTH, BACKGROUND, BACKGROUND_CHAR);
        draw_triangle_fill(pixels, symbols, HEIGHT, WIDTH, cx + fp.x, cy - fp.y, cx + sp.x, cy - sp.y, cx + tp.x, cy - tp.y, BACKGROUND, symbol);
        vec2_rotate_itself(&fp, rta(angle));
        vec2_rotate_itself(&sp, rta(angle));
        vec2_rotate_itself(&tp, rta(angle));
        usleep(16 * 1000);

        print_on_terminal(pixels, symbols, HEIGHT, WIDTH);
    }
}

int main()
{
    rotate_trigo();
    return 0;
}
