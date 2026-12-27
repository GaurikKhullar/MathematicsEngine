#include <mathengine/mathengine_constants.hpp>
#include <mathengine/mathengine_conversions.hpp>
#include <mathengine/mathengine_functions.hpp>
#include <mathengine/trigonometry/trig.hpp>
#include <cassert>
#include <mathengine/algebra/vectors/vec2d.hpp>

namespace mathengine
{
    namespace vectors
    {
        double get_direction_radians(vec2d v)
        {
            double angle = mathengine::trigonometry::arctangent2(v.y, v.x);
            if (angle < 0.0)
            {
                angle += constants::kTwoPi;
                if (angle >= constants::kTwoPi)
                {
                    angle = 0.0;
                }
            }

            assert((v.x != 0.0 || v.y != 0.0) && "direction of zero vector is undefined");
            return angle;
        }

        double get_direction_degrees(vec2d v)
        {
            double degrees = conversions::convert_radians_to_degrees(get_direction_radians(v));
            if (degrees >= 360.0)
            {
                degrees = 0.0;
            }
            return degrees;
        }

        double get_magnitude(vec2d v)
        {
            return mathengine::trigonometry::hypotenuse(v.x, v.y);
        }

        double get_magnitude_squared(vec2d v)
        {
            return (v.x * v.x + v.y * v.y);
        }

        vec2d mul_vec_scal(vec2d v, double s)
        {
            return {v.x * s, v.y * s};
        }

        vec2d vec2d_sum(vec2d a, vec2d b)
        {
            return {a.x + b.x, a.y + b.y};
        }

        vec2d vec2d_diff(vec2d a, vec2d b)
        {
            return {a.x - b.x, a.y - b.y};
        }

        double vec2d_dot_product(vec2d a, vec2d b)
        {
            return a.x * b.x + a.y * b.y;
        }

        double vec2d_cross_product(vec2d a, vec2d b)
        {
            return a.x * b.y - a.y * b.x;
        }

        vec2d vec2d_normalize(vec2d v)
        {
            double magnitude = get_magnitude(v);
            if (magnitude == 0.0)
            {
                return {0.0f, 0.0};
            }

            return {v.x / magnitude, v.y / magnitude};
        }

    }
}