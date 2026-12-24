/*
Implementations of circle, line, ellipse ... are done by the algorithms
provided in "Computer Graphics: Principles and practice" 2nd edition, 1990.
Authors: Foley, van Dam, Feiner, Hughes
Relevant page numbers: Starting from page 73, section 3.2.1 The Basic Incremental Algorithm, and
so on.
*/

#include <stdio.h>
#include <stdint.h>
#include "pinax.h"

static inline void swap_int(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

static inline void swap_float(float *a, float *b)
{
    float temp = *a;
    *a = *b;
    *b = temp;
}

static inline void swap_uint8_t(uint8_t *a, uint8_t *b)
{
    uint8_t temp = *a;
    *a = *b;
    *b = temp;
}

/*
dv - dvariable[axis]; this and x are added because without them the width * dy will not account the
x +/- dv and will simply draw the lacking part of circle to other side, because it is higher
than the latter. Therefore the transfer of part happens only horizontally without them.
*/

#define set_color_in_bound(octant, x, dv) \
if (octant >= 0 && octant < size && x + (dv) >= 0 && x + (dv) < width) {pixels[octant] = color;}

void draw_circle_hollow(uint32_t *pixels, int height, int width, int x, int y, int radius, uint32_t color)
{
    int dx = 0;
    int dy = radius;
    int incr_s = 3; // south, incr = increment [generally 2x + 3, we took x = 0]
    int incr_se = -2 * radius + 5; // south-east [generally 2x - 2y + 5 ^^^^]
    int decision = 1 - radius;

    int size = width * height;

    while (dy >= dx) {
        /*
        if we know the coordinates of one point on the circle,
        we can find other 7 points by symmetry, so only one octant [half of quadrant] suffices,
        in our case 7th octant is taken for finding points. Numerals are given in greek,
        and they are ordered [1,2..8]. They identify the index of point in the corresponding octant.
        */
        int hen = width * (y - dx) + x + dy;
        int duo = width * (y - dy) + x + dx;
        int trito = width * (y - dy) + x - dx;
        int tetart = width * (y - dx) + x - dy;
        int pente = width * (y + dx) + x - dy;
        int hex = width * (y + dy) + x - dx;
        int hepta  = width * (y + dy) + x + dx;
        int okto = width * (y + dx) + x + dy;

        set_color_in_bound(hen, x, dy)
        set_color_in_bound(duo, x, dx)
        set_color_in_bound(trito, x, -dx)
        set_color_in_bound(tetart, x, -dy)
        set_color_in_bound(pente, x, -dy)
        set_color_in_bound(hex, x, -dx)
        set_color_in_bound(hepta, x, dx)
        set_color_in_bound(okto, x, dy)

        if (decision < 0) { // outside positive
            decision += incr_s;
            incr_s += 2;
            incr_se += 2;
        } else {
            decision += incr_se;
            incr_s += 2;
            incr_se += 4;
            --dy;
        }
        ++dx;
    }
}


// bresenham[_line_algorithm]
void bresenham(uint32_t *pixels, int height, int width, int x1, int y1, int x2, int y2, uint32_t color)
{
    if ((x1 >= width && x2 >= width) || (x1 < 0 && x2 < 0) ||
            (y1 >= height && y2 >= height) || (y1 < 0 && y2 < 0)) return;

    if (x1 == x2 && y1 == y2) {
        pixels[width * y1 + x1] = color;
        return;
    }

    if (x1 == x2) {
        if (y1 > y2) {
            swap_int(&y1, &y2);
        }

        if (y2 > height) y2 = height;
        if (y1 < 0) y1 = 0;

        while (y2 > y1) {
            pixels[width * y1 + x1] = color;
            ++y1;
        }
        return;
    }
    if (y1 == y2) {
        if (x1 > x2) {
            swap_int(&x1, &x2);
        }

        if (x2 > width) x2 = width;
        if (x1 < 0) x1 = 0;

        int row = width * y1;
        while (x2 > x1) {
            pixels[row + x1] = color;
            ++x1;
        }
        return;
    }
    if (x1 > x2) {
        swap_int(&x1, &x2);
        swap_int(&y1, &y2);
    }

    int dx = x2 - x1;
    int dy = y2 - y1;

    // decision variable which is important by virtue of its sign, not value
    int odecision = 2 * dy - dx; // initial decision for first octant, [f]o - [first] octant
    int sodecision = dy - 2 * dx; // initial decision second octant
    int eodecision = 2 * dy + dx; // initial decision eighth octant
    int hodecision = dy + 2 * dx; // 7th octant [hepta] (s is not free)

    int incr_e = dy; // East point
    int incr_se = dy - dx; // South east point, as origin at left-top
    int incr_s = -dx; // south
    int incr_ne = dy + dx; // North east point
    int incr_n = dx; // north

    int size = width * height;

    // float slope = (float) (y2 - y1) / (float) (x2 - x1);
    float slope = (float) dy / dx;

    if (slope < 0 && slope >= -1) {
        while (x2 >= x1) {
            int point = width * y1 + x1;
            if (point < size && point >= 0) {
                pixels[point] = color;
            }

            if (eodecision > 0) { // up of line
                eodecision += incr_e;
            } else {
                eodecision += incr_ne;
                --y1;
            }
            ++x1;
        }
    }

    else if (slope < -1) {
        while (y1 > y2) {
            int point = width * y1 + x1;
            if (point < size && point >= 0) {
                pixels[point] = color;
            }

            if (hodecision > 0) { // up of line
                hodecision += incr_ne;
                ++x1;
            } else {
                hodecision += incr_n;
            }
            --y1;
        }
    }

    else if (slope >= 0 && slope <= 1) {
        while (x2 >= x1) {
            int point = width * y1 + x1;
            if (point < size && point >= 0) {
                pixels[point] = color;
            }

            if (odecision > 0) { // up of line
                odecision += incr_se;
                ++y1;
            } else {
                odecision += incr_e;
            }
            ++x1;
        }
    }

    else if (slope > 1) {
        while (y2 > y1) {
            int point = width * y1 + x1;
            if (point < size && point >= 0) {
                pixels[point] = color;
            }

            if (sodecision >= 0) { // x doesn't change
                sodecision += incr_s;
            } else {
                sodecision += incr_se;
                ++x1;
            }
            ++y1;
        }
    }
}

void color_fill(uint32_t *pixels, int height, int width, uint32_t color)
{
    for (int i = 0; i < height * width; ++i) {
        pixels[i] = color;
    }
}

void conv_to_ppm(uint32_t *pixels, size_t height, size_t width, const char *file_path)
{
    FILE *file;
    file = fopen(file_path, "wb");

    if (file == NULL) {
        printf("Error occured when processing\n");
    }

    fprintf(file, "P6 %zu %zu 255\n", width, height);

    if (ferror(file) != 0) {
        printf("Error occured when processing\n");
    }

    for (int i = 0; i < (int) (width * height); ++i) {
        // ABGR, i.e. 0xAABBGGRR
        /*uint8_t red = (pixel>>(8*3))&0xFF;
        uint8_t green = (pixel>>(8*2))&0xFF;
        uint8_t blue = (pixel>>(8*1))&0xFF;
        uint8_t alpha = (pixel>>(8*0))&0xFF;
        (void)alpha;
        fprintf(file, "%x%x%x", red, green, blue); */
        uint32_t pixel = pixels[i];
        uint8_t bytes[3] = {
            pixel&0xFF,
            (pixel>>8)&0xFF,
            (pixel>>16)&0xFF,
        };
        fwrite(bytes, sizeof(bytes), 1, file);
    }

    if (ferror(file) != 0) {
        printf("Error occured when processing\n");
    }

    fclose(file);
}

void print_on_terminal(uint32_t *pixels, size_t height, size_t width)
{
    // \033[38;2;<r>;<g>;<b>m RGB foreground
    // \033[48;2;<r>;<g>;<b>m RGB background
    // print("\\033[2J                          - Clear the screen, move to (0,0)")

    for (int i = 0; i < (int) height; ++i) {
        for (int j = 0; j < (int) width; ++j) {
            uint32_t pixel = pixels[i * width + j];
            uint8_t bytes[3] = {
                pixel&0xFF,
                (pixel>>8)&0xFF,
                (pixel>>16)&0xFF,
            };
            printf("\033[38;2;%d;%d;%dm█", bytes[0], bytes[1], bytes[2]);
        }
        printf("\n");
    }
    printf("\033[%dA", (int) height);
    printf("\033[%dD", (int) width);
    printf("\033[0m");
}

void draw_rectangle_fill(uint32_t *pixels, int piheight, int piwidth, int x, int y, int height, int width, uint32_t color)
{
    for (int i = 0; i < height; ++i) {
        bresenham(pixels, piheight, piwidth, x, y + i, x + width, y + i, color);
    }
}

void draw_rectangle_hollow(uint32_t *pixels, int piheight, int piwidth, int x, int y, int height, int width, uint32_t color)
{
    bresenham(pixels, piheight, piwidth, x, y, x + width, y, color);
    bresenham(pixels, piheight, piwidth, x + width, y, x + width, y + height, color);
    bresenham(pixels, piheight, piwidth, x, y + height, x + width, y + height, color);
    bresenham(pixels, piheight, piwidth, x, y, x, y + height, color);
}

void draw_circle_fill(uint32_t *pixels, int height, int width, int x, int y, int radius, uint32_t color)
{
    int dx = 0;
    int dy = radius;
    int incr_s = 3;
    int incr_se = -2 * radius + 5;
    int decision = 1 - radius;

    while (dy >= dx) {
        // 1 - 4; 2 - 3; 5 - 8; 6 - 7;
        bresenham(pixels, height, width, x + dy, y - dx, x - dy, y - dx, color);
        bresenham(pixels, height, width, x + dx, y - dy, x - dx, y - dy, color);
        bresenham(pixels, height, width, x - dy, y + dx, x + dy, y + dx, color);
        bresenham(pixels, height, width, x - dx, y + dy, x + dx, y + dy, color);

        if (decision < 0) { // outside positive
            decision += incr_s;
            incr_s += 2;
            incr_se += 2;
        } else {
            decision += incr_se;
            incr_s += 2;
            incr_se += 4;
            --dy;
        }
        ++dx;
    }
}


#define line_within_circle(x1, y1, x2, y2) bresenham(pixels, height, width, x1, y1, x2, y2, color);

void draw_circle_hollow_with_lines(uint32_t *pixels, int height, int width, int x, int y, int radius, uint32_t color, int frequency)
{
    // take reverse symmetrical octants' points and draw lines with given frequency
    int dx = 0;
    int dy = radius;
    int incr_s = 3;
    int incr_se = -2 * radius + 5;
    int decision = 1 - radius;

    int size = width * height;

    int counter = 0;

    // The 45, .. angles are not covered with lines due to smth.
    // That is the reason why this is added, P.S. unclear behaviour

    /*    float diag_incr = radius / 1.41;
        line_within_circle(x + diag_incr, y - diag_incr, x - diag_incr, y + diag_incr)
        line_within_circle(x - diag_incr, y - diag_incr, x + diag_incr, y + diag_incr) */

    while (dy >= dx) {
        int hen = width * (y - dx) + x + dy;
        int duo = width * (y - dy) + x + dx;
        int trito = width * (y - dy) + x - dx;
        int tetart = width * (y - dx) + x - dy;
        int pente = width * (y + dx) + x - dy;
        int hex = width * (y + dy) + x - dx;
        int hepta  = width * (y + dy) + x + dx;
        int okto = width * (y + dx) + x + dy;

        set_color_in_bound(hen, x, dy)
        set_color_in_bound(duo, x, dx)
        set_color_in_bound(trito, x, -dx)
        set_color_in_bound(tetart, x, -dy)
        set_color_in_bound(pente, x, -dy)
        set_color_in_bound(hex, x, -dx)
        set_color_in_bound(hepta, x, dx)
        set_color_in_bound(okto, x, dy)

        if (counter % frequency == 0) {
            line_within_circle(x + dy, y - dx, x - dy, y + dx)
            line_within_circle(x + dx, y - dy, x - dx, y + dy)
            line_within_circle(x - dx, y - dy, x + dx, y + dy)
            line_within_circle(x - dy, y - dx, x + dy, y + dx)
        }
        ++counter;

        if (decision < 0) { // outside positive
            decision += incr_s;
            incr_s += 2;
            incr_se += 2;
        } else {
            decision += incr_se;
            incr_s += 2;
            incr_se += 4;
            --dy;
        }
        ++dx;
    }
}


/*
[Page 88. 3.4. Scan converting ellipses] As circle is a special case of ellipse, the point at
which curve has a slope -1 (P) is simply when dy = dx; In ellipse, however, finding that point is
more complex. The vector that is perpendicular to the tangent to the curve at point P is called
the gradient. Eq. of ellipse is y^2 / b^2 + x^2 / a^2 = 1; Transforming it, we obtain:
F(x, y) = (xb)^2 + (ya)^2 - (ab)^2 = 0; Implicit differentiation gives us:
F'(x, y) = 2xb^2 + 2ya^2; Gradient is defined as:
grad F(x, y) = 2xb^2 * i + 2ya^2 * j [i and j are unit vectors (with hat)]
when the i [x] and j [y] components' magnitudes are equal, we obtain P.
Which is the point when we change regions, hence change the way how we draw (simply change
the roles of x and y). Change happens when a^2 * (y - 1/2) <= b^2 * (x + 1/2), provided that
a > b;

In our case we calculate points from 4th quadrant.
Implementation of Da Silva's algorithm.
*/

void draw_ellipse_hollow(uint32_t *pixels, int height, int width, int cx, int cy, int a, int b, uint32_t color)
{
    int size = width * height;
    if (a == b) {
        draw_circle_hollow(pixels, height, width, cx, cy, a, color);
        return;
    } else {
        int dx = 0;
        int dy = b;
        int da = a * a; // double a, a is bigger than b
        int db = b * b; // double b
        int ddab = 2 * da + 2 * db; // I don't understand yet why it can be used in checking.
        // We first inspect 1st Region where slope is higher than -1 [remember sign]
        int decision = 4 * db - 4 * b * da + da; // generally (2x + 1)*b^2 + (-y + 1/4)*a^2

        int incr_e = 3 * db; // generally (2x + 3) * b^2 ; east
        int incr_se = 3 * db - 2 * b * da + 2 * da; // generally (2x + 3) * b^2 + (-2y + 2) * a^2 ; south-east

        while (incr_se < ddab) {
            int hen = width * (cy - dy) + cx + dx;
            int duo = width * (cy - dy) + cx - dx;
            int trito = width * (cy + dy) + cx - dx;
            int tetart = width * (cy + dy) + cx + dx;

            set_color_in_bound(hen, cx, dx)
            set_color_in_bound(duo, cx, -dx)
            set_color_in_bound(trito, cx, -dx)
            set_color_in_bound(tetart, cx, dx)

            if (decision <= 0) { // outside positive
                decision += incr_e;
                incr_e += 2 * db;
                incr_se += 2 * db;
            } else {
                decision += incr_se;
                incr_e += 2 * db;
                incr_se += 2 * db + 2 * da;
                --dy;
            }
            ++dx;
        }

        decision = 4 * dx * db + db - 8 * dy * da + 4 * da;
        int incr_s = (-2 * dy + 3) * da; // south; generally (-2*y + 3) * a^2
        incr_se = (2 * dx + 2) * db + incr_s; // re-def: generally (2x + 2) * b^2 + south
        // Second region
        while (dy >= 0) {
            int hen = width * (cy - dy) + cx + dx;
            int duo = width * (cy - dy) + cx - dx;
            int trito = width * (cy + dy) + cx - dx;
            int tetart = width * (cy + dy) + cx + dx;

            set_color_in_bound(hen, cx, dx)
            set_color_in_bound(duo, cx, -dx)
            set_color_in_bound(trito, cx, -dx)
            set_color_in_bound(tetart, cx, dx)

            if (decision <= 0) {
                decision += incr_se;
                incr_se += 2 * da + 2 * db;
                incr_s += 2 * da;
                ++dx;
            } else {
                decision += incr_s;
                incr_se += 2 * da;
                incr_s += 2 * da;
            }
            --dy;
        }
    }
}

void draw_ellipse_fill(uint32_t *pixels, int height, int width, int cx, int cy, int a, int b, uint32_t color)
{
    if (a == b) {
        draw_circle_fill(pixels, height, width, cx, cy, a, color);
        return;
    } else  {
        int dx = 0;
        int dy = b; // da, db are not double of course, but square of a and b
        int da = a * a; // double a, ^^^^^ but I don't want to change them
        int db = b * b; // double b
        int ddab = 2 * da + 2 * db; // I don't understand yet why it can be used to check.
        // We first inspect 1st Region where slope is higher than -1 [remember sign]
        int decision = 4 * db - 4 * b * da + da; // generally (2x + 1)*b^2 + (-y + 1/4)*a^2

        int incr_e = 3 * db; // generally (2x + 3) * b^2 ; east
        int incr_se = 3 * db - 2 * b * da + 2 * da; // generally (2x + 3) * b^2 + (-2y + 2) * a^2 ; south-east
//         while (db * (2 * dx + 2) < da * (2 * dy - 1)) {
        while (incr_se < ddab) {
            bresenham(pixels, height, width, cx + dx, cy - dy, cx - dx, cy - dy, color);
            bresenham(pixels, height, width, cx + dx, cy + dy, cx - dx, cy + dy, color);

            if (decision <= 0) { // outside positive
                decision += incr_e;
                incr_e += 2 * db;
                incr_se += 2 * db;
            } else {
                decision += incr_se;
                incr_e += 2 * db;
                incr_se += 2 * db + 2 * da;
                --dy;
            }
            ++dx;
        }

        decision = 4 * dx * db + db - 8 * dy * da + 4 * da;
        int incr_s = (-2 * dy + 3) * da; // south; generally (-2*y + 3) * a^2
        incr_se = (2 * dx + 2) * db + incr_s; // re-def: generally (2x + 2) * b^2 + south
        // Second region
        while (dy >= 0) {
            bresenham(pixels, height, width, cx + dx, cy - dy, cx - dx, cy - dy, color);
            bresenham(pixels, height, width, cx + dx, cy + dy, cx - dx, cy + dy, color);
            if (decision <= 0) {
                decision += incr_se;
                incr_se += 2 * da + 2 * db;
                incr_s += 2 * da;
                ++dx;
            } else {
                decision += incr_s;
                incr_se += 2 * da;
                incr_s += 2 * da;
            }
            --dy;
        }
    }
}

void draw_triangle_fill(uint32_t *pixels, int height, int width, int x1, int y1, int x2, int y2, int x3, int y3, uint32_t color)
{
    /*
    Basically the algorithm is we take 3 points and draw lines vertically
    calculating each point on line by bresenham, but we can't use it directly here
    so I just copy it.
    */
    if ((x1 >= width && x2 >= width && x3 >= width) || (x1 < 0 && x2 < 0 && x3 < 0) ||
            (y1 >= height && y2 >= height && y3 >= height) || (y1 < 0 && y2 < 0 && y3 < 0)) return;

    if ((x1 == x2 && x2 == x3) || (y1 == y2 && y2 == y3)) return;


    if (x1 > x2) {
        swap_int(&y1, &y2);
        swap_int(&x1, &x2);
    }
    if (x1 > x3) {
        swap_int(&y1, &y3);
        swap_int(&x1, &x3);
    }
    if (x2 > x3) {
        swap_int(&y2, &y3);
        swap_int(&x2, &x3);
    }


    if (x1 == x2) {
        bresenham(pixels, height, width, x1, y1, x2, y2, color);
        ++x2;
        if (x2 == x3) ++x3;
    } else if (x2 == x3) {
        bresenham(pixels, height, width, x2, y2, x3, y3, color);
        --x2;
        if (x1 == x2) --x1;
    }
    // x1 <= x2 <= x3
    int dx = x2 - x1;
    int dy = y2 - y1;
    int dx2 = x3 - x1;
    int dy2 = y3 - y1;
    int dx3 = x3 - x2;
    int dy3 = y3 - y2;

    float slope = (float) dy / dx;
    float slope2 = (float) dy2 / dx2;
    float slope3 = (float) dy3 / dx3;

    if (slope == slope2 && slope2 == slope3) {
        bresenham(pixels, height, width, x1, y1, x3, y3, color);
        return;
    }
    // decision variable which is important by virtue of its sign, not value
    int odecision = 2 * dy - dx; // initial decision for first octant, [f]o - [first] octant
    int sodecision = dy - 2 * dx; // initial decision second octant
    int eodecision = 2 * dy + dx; // initial decision eighth octant
    int hodecision = dy + 2 * dx; // 7th octant [hepta] (s is not free)

    int incr_e = dy; // East point
    int incr_se = dy - dx; // South east point, as origin at left-top
    int incr_s = -dx; // south
    int incr_ne = dy + dx; // North east point
    int incr_n = dx; // north

    int odecision2 = 2 * dy2 - dx2; // initial decision for first octant, [f]o - [first] octant
    int sodecision2 = dy2 - 2 * dx2; // initial decision second octant
    int eodecision2 = 2 * dy2 + dx2; // initial decision eighth octant
    int hodecision2 = dy2 + 2 * dx2; // 7th octant [hepta] (s is not free)

    int incr_e2 = dy2; // East point
    int incr_se2 = dy2 - dx2; // South east point, as origin at left-top
    int incr_s2 = -dx2; // south
    int incr_ne2 = dy2 + dx2; // North east point
    int incr_n2 = dx2; // north

    int odecision3 = 2 * dy3 - dx3; // initial decision for first octant, [f]o - [first] octant
    int sodecision3 = dy3 - 2 * dx3; // initial decision second octant
    int eodecision3 = 2 * dy3 + dx3; // initial decision eighth octant
    int hodecision3 = dy3 + 2 * dx3; // 7th octant [hepta] (s is not free)

    int incr_e3 = dy3; // East point
    int incr_se3 = dy3 - dx3; // South east point, as origin at left-top
    int incr_s3 = -dx3; // south
    int incr_ne3 = dy3 + dx3; // North east point
    int incr_n3 = dx3; // north

    int sx1 = x1;
    int sy1 = y1;
    int sx2 = x2;
    int sy2 = y2;

    _Bool stage2 = 0;

    while (x1 < x3) {
        if (!stage2 && x1 == sx1) {
            if (sy1 > y2) sy1 = y2;
            bresenham(pixels, height, width, x1, y1, sx1, sy1, color);
        } else if (stage2 && x1 == sx2) {
            bresenham(pixels, height, width, x1, y1, sx2, sy2, color);
        }

        if (x1 <= sx1 || (stage2 && x1 <= sx2)) {
            if (slope2 < 0 && slope2 >= -1) { // x3 - x1 line
                if (eodecision2 > 0) { // up of line
                    eodecision2 += incr_e2;
                } else {
                    eodecision2 += incr_ne2;
                    --y1;
                }
                ++x1;
            }

            else if (slope2 < -1) {
                if (hodecision2 > 0) { // up of line
                    hodecision2 += incr_ne2;
                    ++x1;
                } else {
                    hodecision2 += incr_n2;
                }
                --y1;
            }

            else if (slope2 >= 0 && slope2 <= 1) {
                if (odecision2 > 0) { // up of line
                    odecision2 += incr_se2;
                    ++y1;
                } else {
                    odecision2 += incr_e2;
                }
                ++x1;
            }

            else if (slope2 > 1) {
                if (sodecision2 >= 0) { // x doesn't change
                    sodecision2 += incr_s2;
                } else {
                    sodecision2 += incr_se2;
                    ++x1;
                }
                ++y1;
            }
        }

        if (sx1 <= x2 && sx1 <= x1) {
            if (slope < 0 && slope >= -1) { // x1 - x2 line
                if (eodecision > 0) { // up of line
                    eodecision += incr_e;
                } else {
                    eodecision += incr_ne;
                    --sy1;
                }
                ++sx1;
            }

            else if (slope < -1) {
                if (hodecision > 0) { // up of line
                    hodecision += incr_ne;
                    ++sx1;
                } else {
                    hodecision += incr_n;
                }
                --sy1;
            }

            else if (slope >= 0 && slope <= 1) {
                if (odecision > 0) { // up of line
                    odecision += incr_se;
                    ++sy1;
                } else {
                    odecision += incr_e;
                }
                ++sx1;
            }

            else if (slope > 1) {
                if (sodecision >= 0) { // x doesn't change
                    sodecision += incr_s;
                } else {
                    sodecision += incr_se;
                    ++sx1;
                }
                ++sy1;
            }
            continue;
        }

        if (x2 > x1 || x2 > sx1) continue;

        stage2 = 1;
        if (sx2 <= x1) {
            if (slope3 < 0 && slope3 >= -1) { // y3 - y2 line
                if (eodecision3 > 0) { // up of line
                    eodecision3 += incr_e3;
                } else {
                    eodecision3 += incr_ne3;
                    --sy2;
                }
                ++sx2;
            }

            else if (slope3 < -1) {
                if (hodecision3 > 0) { // up of line
                    hodecision3 += incr_ne3;
                    ++sx2;
                } else {
                    hodecision3 += incr_n3;
                }
                --sy2;
            }

            else if (slope3 >= 0 && slope3 <= 1) {
                if (odecision3 > 0) { // up of line
                    odecision3 += incr_se3;
                    ++sy2;
                } else {
                    odecision3 += incr_e3;
                }
                ++sx2;
            }

            else if (slope3 > 1) {
                if (sodecision3 >= 0) { // x doesn't change
                    sodecision3 += incr_s3;
                } else {
                    sodecision3 += incr_se3;
                    ++sx2;
                }
                ++sy2;
            }
        }
    }
}

void draw_triangle_fill_vec2(uint32_t *pixels, int height, int width, vec2 fp, vec2 sp, vec2 tp, uint32_t color)
{
    draw_triangle_fill(pixels, height, width, fp.x, fp.y, sp.x, sp.y, tp.x, tp.y, color);
}

void vecbres(uint32_t *pixels, int height, int width, vec2 fv, vec2 sv, uint32_t color)
{
    bresenham(pixels, height, width, (int)fv.x + width / 2, height / 2 - (int) fv.y, (int)sv.x + width / 2, height / 2 - (int)sv.y, color);
}

static inline float lerp(float a, float b, float t)
{
    if (a == b) return a;
    if (a > b) swap_float(&a, &b);
    return t * (b - a) + a;
}

static inline uint8_t mixing_color_comp(uint8_t fcomp, uint8_t scomp, uint8_t a1, uint8_t a2, uint8_t lerped_a)
{
    if (fcomp == scomp) return fcomp;
    if (fcomp > scomp) swap_uint8_t(&fcomp, &scomp);
    return (fcomp * a1 + scomp * a2 * (255 - a1)) / lerped_a;
}

uint32_t mix_colors(uint32_t c1, uint32_t c2)
{
    // 0xAAGGBBRR
    uint8_t r1 = c1&0xFF;
    uint8_t g1 = (c1>>8)&0xFF;
    uint8_t b1 = (c1>>16)&0xFF;
    uint8_t a1 = (c1>>24)&0xFF;

    uint8_t r2 = c2&0xFF;
    uint8_t g2 = (c2>>8)&0xFF;
    uint8_t b2 = (c2>>16)&0xFF;
    uint8_t a2 = (c2>>24)&0xFF;
    // n - new
    uint8_t an = a1 + a2 * (255 - a1) / 255;

    uint8_t rn = mixing_color_comp(r1, r2, a1, a2, an);
    uint8_t gn = mixing_color_comp(g1, g2, a1, a2, an);
    uint8_t bn = mixing_color_comp(b1, b2, a1, a2, an);
    // 0xAAGGBBRR
    uint32_t new_color = (((((an<<8)|bn)<<8)|gn)<<8)|rn;
    
    return new_color;
}

