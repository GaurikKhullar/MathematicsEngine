#include <mathengine/trigonometry/trig.hpp>
#include <mathengine/mathengine_constants.hpp>
#include <mathengine/mathengine_conversions.hpp>
#include <mathengine/mathengine_functions.hpp>
#include <stdexcept>

constexpr double PI = mathengine::constants::kPi;
constexpr double TWO_PI = mathengine::constants::kTwoPi;

/* shrinks angle to the range [-π/2, π/2] */
double constrain_angle(double angle)
{
    double turns = mathengine::round_value(angle / (TWO_PI));
    double r = angle - turns * TWO_PI; /* retricts to [-π, π] */

    // restricts to [-π/2, π/2]
    if (r > PI / 2)
        r = PI - r;
    else if (r < -PI / 2)
        r = -PI - r;

    return r;
}

namespace mathengine
{
    /* shrinks angle to the range [-π/2, π/2] */
    double constrain_angle(double angle)
    {
        double turns = mathengine::round_value(angle / (TWO_PI));
        double r = angle - turns * TWO_PI; /* retricts to [-π, π] */

        // restricts to [-π/2, π/2]
        if (r > PI / 2)
            r = PI - r;
        else if (r < -PI / 2)
            r = -PI - r;

        return r;
    }
    namespace trigonometry
    {

        double hypotenuse(double x, double y)
        {
            return r_sqrt(x * x + y * y);
        }

        double hypotenuse(double x, double y, double z)
        {
            return r_sqrt(x * x + y * y + z * z);
        }

        double sine(double theta)
        {
            theta = constrain_angle(theta);
            const double x2 = theta * theta;
            double term = theta;
            double sum = theta;
            for (int k = 0; k < 9; k++)
            {
                term *= -x2 / ((2.0 * k + 2) * (2.0 * k + 3)); // using taylor expansion to approximate sin upto x^19
                sum += term;
            }
            return sum;
        }

        double cosine(double theta)
        {
            return sine((PI / 2) - theta);
        }

        double tangent(double theta)
        {
            return (sine(theta) / cosine(theta));
        }

        double secant(double theta)
        {
            return (1 / cosine(theta));
        }

        double cosecant(double theta)
        {
            return (1 / sine(theta));
        }

        double cotangent(double theta)
        {
            return (cosine(theta) / sine(theta));
        }

        double arcsine(double x)
        {
            if (!(x >= -1 && x <= 1))
                throw std::invalid_argument("arcsine: x must be in [-1, 1]");
            if (x < -0.5)
                return -arcsine(-x); // arcsin(-x) = -arcsin(x)

            if (x > 0.5)
            {
                return PI / 2 - 2 * arcsine(r_sqrt((1 - x) / 2)); // from double angle formula and arcsin + arccos = pi/2
            }

            double term = x;
            double sum = x;
            for (int k = 1; k <= 22; ++k) // using taylor series for high pricision approximation with 22 terms
            {
                term *= (2 * k - 1) * (2 * k - 1) * x * x / (2 * k * (2 * k + 1));
                sum += term;
            }

            return sum;
        }

        double arccosine(double x)
        {
            return PI / 2 - arcsine(x);
        }

        double arctangent(double x)
        {
            // reduce the value for an easier arctan calcuation
            if (x > 1)
                return (PI / 2) - arctangent(1 / x); /* if x > 1, arctan x = π/2 − arctan(1/x) */
            if (x < -1)
                return (-PI / 2) - arctangent(1 / x); /* if x < −1, arctan x = −π/2 − arctan(1/x) */

            return arcsine(x / r_sqrt(x * x + 1)); // arctan x = arcsin(x / √(x² + 1))
        }

        // mimics the behaviour of std::atan2
        double arctangent2(double y, double x)
        {
            if (x > 0)                    // quadrant 1 or 4
                return arctangent(y / x); /* ± π/2 */
            if (x < 0)                    // quadrant 2 or 3
            {
                if (y >= 0) // qaudrant 2
                {
                    return arctangent(y / x) + PI;
                }
                else // quadrant 3
                {
                    return arctangent(y / x) - PI;
                }
            }

            // if x == 0
            if (y > 0)
                return PI / 2; // the +ve y axis
            if (y < 0)
                return -PI / 2; // the negative y-axis
            return 0;           // x and y are both zero
        }
        double arcsecant(double x)
        {
            return arccosine(1 / x);
        }

        double arccosecant(double x)
        {
            return arcsine(1 / x);
        }

        double arccotangent(double x)
        {
            return PI / 2 - arctangent(x);
        }
    }
}