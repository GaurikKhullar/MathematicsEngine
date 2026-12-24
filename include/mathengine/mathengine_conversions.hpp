#ifndef MATHENGINE_CONVERSIONS_HPP
#define MATHENGINE_CONVERSIONS_HPP

#include <mathengine/mathengine_constants.hpp>

namespace mathengine
{
    namespace conversions
    {
        /**
         * @brief converts an angle from radians to degrees.
         *
         * the result is not normalized to any range, so 2π gives 360 and negative input gives negative output.
         *
         * @param radians the angle in radians.
         * @return the equivalent angle in degrees.
         */
        constexpr double convert_radians_to_degrees(double radians)
        {
            return radians * constants::kRadToDeg;
        }

        /**
         * @brief converts an angle from degrees to radians.
         *
         * the result is not normalized to any range, so 360 gives 2π and negative input gives negative output.
         *
         * @param degrees the angle in degrees.
         * @return the equivalent angle in radians.
         */
        constexpr double convert_degrees_to_radians(double degrees)
        {
            return degrees * constants::kDegToRad;
        }

    }
}
#endif