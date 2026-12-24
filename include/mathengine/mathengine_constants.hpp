#ifndef MATHENGINE_CONSTANTS_HPP
#define MATHENGINE_CONSTANTS_HPP

#include <numbers>

namespace mathengine {
    namespace constants {
    /* constants: k */
        inline constexpr double kPi = std::numbers::pi_v<double>; /* Pi, represented as a double for use in vector angle calculations. */
        inline constexpr double kTwoPi = 2.0 * kPi;             /* One full revolution in radians: 2 * pi. */
        inline constexpr double kRadToDeg = 180.0 / kPi;        /* Multiplier used to convert an angle from radians to degrees. */
        inline constexpr double kDegToRad = kPi / 180.0;        /* Multiplier used to convert an angle from degrees to radians. */
    }
}

#endif