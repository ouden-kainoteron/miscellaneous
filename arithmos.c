#include <stdio.h>
#include "arithmos.h"

static inline void swap_int(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

float atr(float angle) // angle to radian
{
    return angle * PI / 180.0;
}

float rta(float rad) // radian to angle
{
    return rad * 180.0 / PI;
}

float sinus(float angle) // Bhaskara's Sine Approximation; Temporary implementation
{
    if (angle > 360.0) angle -= 360 * (float)((int) (angle / 360.0));

    if (angle < 0.0) angle += 360.0 * (float)((int) (-angle / 360.0) + 1);   
    _Bool minus = 0;
    if (angle > 180) {
	angle -= 180;
	minus = 1;
    } 
    float com_mult = angle * (180 - angle);
    float numerator = 4 * com_mult;
    float denominator = 40500 - com_mult;
    float result =  numerator / denominator;
    return minus ? -result : result;
}

float cosine(float angle)
{
    return sinus(angle + 90);
}

float sroot(float num) // Newton's Method
{
    if (num < 0) {
        printf("Trying take the square root of negative number: %f\n", num);
        return -1;
    }
    if (num == 0) return 0;

    float error = 0.00001;
    float root = num;

    while (1) {
        float quot = num / root;
        if (absv(quot - root) < error) return root;
        root = (quot + root) / 2;
    }
}

float dotp(vec2 fv, vec2 sv) // dot product
{
    return fv.x * sv.x + fv.y * sv.y;
}

float norm(vec2 vector) // length of vector or distance from origin
{
    return sroot(dotp(vector, vector));
}

float int_pow(float arg, int power) // Integer power
{
    if (arg == 0.0 && power == 0) {
        printf("0 ^ 0 is undefined\n");
        return 1.0;
    }

    if (power == 0) return 1.0;
    if (power == 1) return arg;

    if (power > 0) {
        float res = 1;
        while (power > 0) {
            res *= arg;
            --power;
        }
        return res;
    } else {
        float res = 1;
        while (power < 0) {
            res /= arg;
            ++power;
        }
        return res;
    }
}

int roundi(float arg) // names are changed to escape conflict with math.h
{
    return arg > 0 ? (int) (arg + 0.5) : (int) (arg - 0.5);
}

int floori(float arg)
{
    return (int) arg - 1;
}

// {x} is defined to be the distance from x to the nearest integer
float curly_dist(float arg)
{
    float dist = arg - roundi(arg);
    return dist > 0 ? dist : -dist;
}

vec2 vec2_add(vec2 fv, vec2 sv)
{
    return (vec2) {
        .x = fv.x + sv.x, .y = fv.y + sv.y
    };
}

vec2 vec2_sub(vec2 fv, vec2 sv)
{
    return (vec2) {
        .x = fv.x - sv.x, .y = fv.y - sv.y
    };
}

vec2 mult_vec2(vec2 vector, float coef) // by coef
{
    return (vec2) {
        .x = coef * vector.x, .y = coef * vector.y
    };
}

void mult_vec2_itself(vec2 *vector, float coef) // by coef
{
    vector -> x *= coef;
    vector -> y *= coef;
}

vec2 vec2_rotate(vec2 vector, float angle)
{
    float new_x = vector.x * cosine(angle) - vector.y * sinus(angle);
    float new_y = vector.x * sinus(angle) + vector.y * cosine(angle);
    return (vec2) {
        .x = new_x, .y = new_y
    };
}

void vec2_rotate_itself(vec2 *vector, float angle)
{
    float old_x = vector -> x;
    float old_y = vector -> y;
    vector -> x = old_x * cosine(angle) - old_y * sinus(angle);
    vector -> y = old_x * sinus(angle) + old_y * cosine(angle);
}

float absv(float val)
{
    return val > 0 ? val : -val;
}

int gcd(int a, int b) // greatest/highest common divisor/factor
{
    if (a == 0 && b == 0) return 0;
    if (a == b) return a;

    if (b > a) swap_int(&a, &b);

    while (a != 0 && b != 0) {
        int remainder=  a % b;
        a = b;
        b = remainder;
    }
    if (a != 0) return a;
    return b;
}
