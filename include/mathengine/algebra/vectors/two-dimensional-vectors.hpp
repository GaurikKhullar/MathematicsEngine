#ifndef TWO_DIMENSIONAL_VECTORS_HPP
#define TWO_DIMENSIONAL_VECTORS_HPP

#include <cmath>
#include <numbers>

namespace
{
    /* constants: k */
    constexpr float kPi = std::numbers::pi_v<float>; /* Pi, represented as a float for use in vector angle calculations. */
    constexpr float kTwoPi = 2.0f * kPi;             /* One full revolution in radians: 2 * pi. */
    constexpr float kRadToDeg = 180.0f / kPi;        /* Multiplier used to convert an angle from radians to degrees. */
    constexpr float kDegToRad = kPi / 180.0f;        /* Multiplier used to convert an angle from degrees to radians. */
}

/* A structure to represent a 2-Dimensional Vector in Euclidian format, in its 'x' and 'y' components as v<x,y>. */
struct vec2d
{
    float x = 0.0f; /* the x(horizontal) component. */
    float y = 0.0f; /* the y(vertical) component. */
};

/* DIRECTIONS, ANGLES, AND MAGNITUDE */
/* A function that takes in a single argument, a 2D vector 'v' and returns its angle in radians with respect to the x-axis counterclockwise. */
float get_direction_radians(vec2d v);
/* A function that takes in a single argument, an angle value in radians and converts it to degrees. */
float convert_radians_to_degrees(float radians);
/* A function that takes in a single argument, an angle value in degrees and converts it to radians. */
float convert_degrees_to_radians(float degrees);
/* A function that takes in a single argument, a 2D vector 'v' and returns its angle in degrees with respect to the x-axis counterclockwise. */
float get_direction_degrees(vec2d v);
/* A function that takes in a single argument, a 2D vector 'v' and returns its magnitude. */
float get_magnitude(vec2d v);

/* VECTOR OPERATIONS */
/* Adds two vectors component-wise: <a.x + b.x, a.y + b.y>. */
vec2d vec2d_sum(vec2d a, vec2d b);
/* Subtracts one vector from another component-wise: <a.x - b.x, a.y - b.y>. */
vec2d vec2d_diff(vec2d a, vec2d b);
/* Computes the dot product: a.x * b.x + a.y * b.y. */
float vec2d_dot_product(vec2d a, vec2d b);
/* Computes the 2D cross-product scalar: a.x * b.y - a.y * b.x. */
float vec2d_cross_product(vec2d a, vec2d b);
/* Returns a vector with the same direction as v and a magnitude of 1. */
vec2d vec2d_normalize(vec2d v);

#endif