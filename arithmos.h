// some names are changed to escape conflict with math.h
#define PI 3.14159265358979

#if !defined(PINAX_H_) && !defined(PINAX_KINON_H_)
typedef struct {
    float x;
    float y;
} vec2; // Point or vector starting from origin
#endif

// Vector algebra
vec2 vec2_add(vec2 fv, vec2 sv);
vec2 vec2_sub(vec2 fv, vec2 sv);
vec2 mult_vec2(vec2 vector, float coef); // by coef
void mult_vec2_itself(vec2 *vector, float coef); // by coef
vec2 vec2_rotate(vec2 vector, float angle);
void vec2_rotate_itself(vec2 *vector, float angle);
float dotp(vec2 fv, vec2 sv); // dot product
float norm(vec2 vector); // length of vector or distance from origin 

// General Math
float int_pow(float arg, int power); // integer power
float sroot(float num); // Newton's Method
int roundi(float arg); // round value 
int floori(float arg); // take floor i.e. the greatest num <= arg
float absv(float val); // take absolute value
float curly_dist(float arg); // {x} is defined to be the distance from x to the nearest integer
float sinus(float angle); // Bhaskara's Sine Approximation; Tempo
float cosine(float angle); // sin(90 + angle)
float rta(float rad); // radian to angle
float atr(float angle); // angle to radian
int gcd(int a, int b);  // greatest/highest common divisor/factor
