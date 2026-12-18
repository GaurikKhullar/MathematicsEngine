#include <mathengine/algebra/vectors/two-dimensional-vectors.hpp>
#include <cmath>
#include <cassert>

float get_direction_radians(vec2d v)
{
    float angle = std::atan2(v.y, v.x);
    if (angle < 0.0f)
    {
        angle += kTwoPi;
        if (angle >= kTwoPi)
        {
            angle = 0.0f;
        }
    }

    assert((v.x != 0.0f || v.y != 0.0f) && "direction of zero vector is undefined");
    return angle;
}

float convert_radians_to_degrees(float radians)
{
    return radians * kRadToDeg;
}

float convert_degrees_to_radians(float degrees)
{
    return degrees * kDegToRad;
}

float get_direction_degrees(vec2d v)
{
    float degrees = convert_radians_to_degrees(get_direction_radians(v));
    if (degrees >= 360.0f)
    {
        degrees = 0.0f;
    }
    return degrees;
}

float get_magnitude(vec2d v)
{
    return std::hypot(v.x, v.y);
}

vec2d vec2d_sum(vec2d a, vec2d b)
{
    return {a.x + b.x, a.y + b.y};
}

vec2d vec2d_diff(vec2d a, vec2d b)
{
    return {a.x - b.x, a.y - b.y};
}

float vec2d_dot_product(vec2d a, vec2d b)
{
    return a.x * b.x + a.y * b.y;
}

float vec2d_cross_product(vec2d a, vec2d b)
{
    return a.x * b.y - a.y * b.x;
}

vec2d vec2d_normalize(vec2d v)
{
    float magnitude = get_magnitude(v);
    if (magnitude == 0.0f)
    {
        return {0.0f, 0.0f};
    }

    return {v.x / magnitude, v.y / magnitude};
}