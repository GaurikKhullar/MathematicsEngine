#include <mathengine/mathengine_constants.hpp>
#include <mathengine/mathengine_conversions.hpp>
#include <mathengine/mathengine_functions.hpp>
#include <mathengine/trigonometry/trig.hpp>
#include <cassert>
#include <mathengine/algebra/vectors/vec3d.hpp>

namespace mathengine
{
    namespace vectors
    {
        double get_azimuth_radians(vec3d v)
        {
            assert((v.x != 0.0 || v.y != 0.0 || v.z != 0.0) && "direction of zero vector is undefined");
            if (v.x == 0.0 && v.y == 0.0)
                return 0.0; // if the vector is 0 or x and y are 0 (vertical)

            double angle = mathengine::trigonometry::arctangent2(v.y, v.x);
            if (angle < 0.0)
            {
                angle += constants::kTwoPi;
                if (angle >= constants::kTwoPi)
                {
                    angle = 0.0;
                }
            }
            return angle;
        }

        double get_azimuth_degrees(vec3d v)
        {
            double degrees = conversions::convert_radians_to_degrees(get_azimuth_radians(v));
            if (degrees >= 360.0)
            {
                degrees = 0.0;
            }
            return degrees;
        }

        double get_polar_radians(vec3d v)
        {
            assert((v.x != 0.0 || v.y != 0.0 || v.z != 0.0) && "direction of zero vector is undefined");
            if (v.x == 0.0 && v.y == 0.0 && v.z == 0.0)
                return 0.0;

            return mathengine::trigonometry::arctangent2(mathengine::trigonometry::hypotenuse(v.x, v.y), v.z);
        }

        double get_polar_degrees(vec3d v)
        {
            return conversions::convert_radians_to_degrees(get_polar_radians(v));
        }

        double get_magnitude(vec3d v)
        {
            return mathengine::trigonometry::hypotenuse(v.x, v.y, v.z);
        }

        double get_magnitude_squared(vec3d v)
        {
            return (v.x * v.x + v.y * v.y + v.z * v.z);
        }

        vec3d mul_vec_scal(vec3d v, double s)
        {
            return {v.x * s, v.y * s, v.z * s};
        }

        vec3d vec3d_sum(vec3d a, vec3d b)
        {
            return {a.x + b.x, a.y + b.y, a.z + b.z};
        }

        vec3d vec3d_diff(vec3d a, vec3d b)
        {
            return {a.x - b.x, a.y - b.y, a.z - b.z};
        }

        double vec3d_dot_product(vec3d a, vec3d b)
        {
            return (a.x * b.x + a.y * b.y + a.z * b.z);
        }

        vec3d vec3d_cross_product(vec3d a, vec3d b)
        {
            return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
        }

        vec3d vec3d_normalize(vec3d v)
        {
            double mag = get_magnitude(v);
            if (mag == 0.0)
            {
                return {0.0, 0.0, 0.0};
            }
            return {v.x / mag, v.y / mag, v.z / mag};
        }
    }
}