#ifndef MATHENGINE_CONSTANTS_HPP
#define MATHENGINE_CONSTANTS_HPP

namespace mathengine
{
    namespace constants
    {
        /* constants: k */
        inline constexpr double kPi = 3.14159265358979323846; /* Pi, represented as a double for use in vector angle calculations */
        inline constexpr double kTwoPi = 2.0 * kPi;           /* One full revolution in radians: 2 * pi. */
        inline constexpr double kRadToDeg = 180.0 / kPi;      /* Multiplier used to convert an angle from radians to degrees. */
        inline constexpr double kDegToRad = kPi / 180.0;      /* Multiplier used to convert an angle from degrees to radians. */ 
        inline constexpr double TOLERENCE = 1e-6;
    }
}

#endif