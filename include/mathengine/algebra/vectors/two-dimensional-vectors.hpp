#ifndef TWO_DIMENSIONAL_VECTORS_HPP
#define TWO_DIMENSIONAL_VECTORS_HPP

#include <numbers>

namespace
{
    /* constants: k */
    constexpr float kPi = std::numbers::pi_v<float>; /* Pi, represented as a float for use in vector angle calculations. */
    constexpr float kTwoPi = 2.0f * kPi;             /* One full revolution in radians: 2 * pi. */
    constexpr float kRadToDeg = 180.0f / kPi;        /* Multiplier used to convert an angle from radians to degrees. */
    constexpr float kDegToRad = kPi / 180.0f;        /* Multiplier used to convert an angle from degrees to radians. */
}

/* A structure to represent a 2-Dimensional Vector in Cartesian Coordinate format, in its 'x' and 'y' components as v<x,y>. */
struct vec2d
{
    float x = 0.0f; /* the x(horizontal) component. */
    float y = 0.0f; /* the y(vertical) component. */
};

/* DIRECTIONS, ANGLES, AND MAGNITUDE */

/**
 * @brief computes the direction of a 2D vector relative to the positive x-axis.
 *
 * the angle is measured counterclockwise from the positive x-axis.
 *
 * @param v a 2-dimensional vector.
 * @return the angle of @p v in radians, in the range [0, 2π).
 *         returns 0 if @p v is the zero vector (asserts in debug builds).
 */
float get_direction_radians(vec2d v);

/**
 * @brief converts an angle from radians to degrees.
 *
 * the result is not normalized to any range, so 2π gives 360 and negative input gives negative output.
 *
 * @param radians the angle in radians.
 * @return the equivalent angle in degrees.
 */
float convert_radians_to_degrees(float radians);

/**
 * @brief converts an angle from degrees to radians.
 *
 * the result is not normalized to any range, so 360 gives 2π and negative input gives negative output.
 *
 * @param degrees the angle in degrees.
 * @return the equivalent angle in radians.
 */
float convert_degrees_to_radians(float degrees);

/**
 * @brief computes the direction of a 2D vector relative to the positive x-axis.
 *
 * the angle is measured counterclockwise from the positive x-axis.
 *
 * @param v a 2-dimensional vector.
 * @return the angle of @p v in degrees, in the range [0, 360).
 *         returns 0 if @p v is the zero vector (asserts in debug builds).
 */
float get_direction_degrees(vec2d v);

/**
 * @brief computes the magnitude (Euclidean length) of a 2D vector.
 *
 * @param v a 2-dimensional vector.
 * @return the magnitude of @p v, always non-negative. returns 0 for the zero vector.
 */
float get_magnitude(vec2d v);

/* VECTOR OPERATIONS */

/**
 * @brief adds two vectors component-wise: <a.x + b.x, a.y + b.y>.
 *
 * @param a the first vector.
 * @param b the second vector.
 * @return the sum of @p a and @p b.
 */
vec2d vec2d_sum(vec2d a, vec2d b);

/**
 * @brief subtracts one vector from another component-wise: <a.x - b.x, a.y - b.y>.
 *
 * @param a the vector to subtract from.
 * @param b the vector to subtract.
 * @return the difference @p a - @p b, which points from @p b to @p a.
 */
vec2d vec2d_diff(vec2d a, vec2d b);

/**
 * @brief computes the dot product: a.x * b.x + a.y * b.y.
 *
 * equal to |a| * |b| * cos(θ), where θ is the angle between the vectors.
 * the result is 0 when the vectors are perpendicular.
 *
 * @param a the first vector.
 * @param b the second vector.
 * @return the dot product of @p a and @p b.
 */
float vec2d_dot_product(vec2d a, vec2d b);

/**
 * @brief computes the 2D cross-product scalar: a.x * b.y - a.y * b.x.
 *
 * this is the z-component of the 3D cross product with both vectors in the xy-plane.
 * it is positive when @p b is counterclockwise from @p a, negative when clockwise,
 * and 0 when the vectors are parallel.
 *
 * @param a the first vector.
 * @param b the second vector.
 * @return the scalar cross product of @p a and @p b.
 */
float vec2d_cross_product(vec2d a, vec2d b);

/**
 * @brief scales a vector to unit length while preserving its direction.
 *
 * @param v the vector to normalize.
 * @return a vector in the direction of @p v with a magnitude of 1.
 *         returns <0, 0> if @p v is the zero vector.
 */
vec2d vec2d_normalize(vec2d v);

#endif