#ifndef MATHENGINE_FUNCTIONS_HPP
#define MATHENGINE_FUNCTIONS_HPP

#include <mathengine/mathengine_types.hpp>
#include <stdexcept>

namespace mathengine
{
    /**
     * @brief computes the absolute value of a number.
     *
     * @param value any number.
     * @return @p value without its sign.
     */
    constexpr double absolute(double value)
    {
        if (value >= 0)
            return value;
        return -value;
    }

    /**
     * @brief rounds to the nearest integer, with halves going away from zero.
     *
     * @param a the value to round. must be finite and fit in a long long.
     * @return the rounded value of @p a.
     */
    constexpr double round_value(double a)
    {
        if (a > 0)
            a += 0.5;
        else if (a < 0)
            a -= 0.5;
        return static_cast<double>(static_cast<long long>(a));
    }

    /**
     * @brief computes base raised to an integer power.
     *
     * @param base the value of the base.
     * @param power the exponent, which may be negative.
     * @return @p base raised to @p power.
     */
    constexpr double power_of(double base, double power)
    {
        long long n = static_cast<long long>(absolute(power));
        double result = 1.0;

        for (long long p = 0; p < n; p++)
        {
            result *= base;
        }

        if (power < 0)
            return 1.0 / result;
        return result;
    }

    /**
     * @brief computes n factorial.
     *
     * @param n a non-negative integer.
     * @return n! as a double (exact up to 22!).
     */
    constexpr double factorial(int n)
    {
        double result = 1.0;
        for (int i = 2; i <= n; i++)
            result *= i;
        return result;
    }

    /**
     * @brief computes the square root using newton's method.
     *
     * @param a a number, 0 or greater.
     * @return the square root of @p a.
     * @throws std::invalid_argument if @p a is negative or NaN.
     */
    constexpr double r_sqrt(double a)
    {
        if (!(a >= 0))
            throw std::invalid_argument("r_sqrt: a must be >= 0");
        if (a == 0)
            return 0;

        double x;
        if (a > 1)
            x = a;
        else
            x = 1;

        double next = 0.5 * (x + a / x);
        while (next < x)
        {
            x = next;
            next = 0.5 * (x + a / x);
        }
        return x;
    }

    /**
     * @brief rounds down to an integer.
     *
     * @param x the value to round. must be finite and fit in a long long.
     * @return the largest integer not greater than @p x.
     */
    constexpr double floor(double x)
    {
        double t = static_cast<double>(static_cast<long long>(x)); // casting to integer types removes the decimal, for webassembly In kept long long though for my mac, long would have sufficed.
        if (t > x)
        {
            return t - 1;
        }
        else
            return t;
    }

    /**
     * @brief rounds up to an integer.
     *
     * @param x the value to round. must be finite and fit in a long long.
     * @return the smallest integer not less than @p x.
     */
    constexpr double ceiling(double x)
    {
        double t = static_cast<double>(static_cast<long long>(x)); // casting to integer types removes the decimal, for webassembly In kept long long though for my mac, long would have sufficed.
        if (t < x)
            return t + 1;
        else
            return t;
    }

    /**
     * @brief returns the larger of two numbers.
     *
     * @param a the first number.
     * @param b the second number.
     * @return the larger value, or @p b if either is NaN.
     */
    constexpr double maximum(double a, double b)
    {
        return a > b ? a : b;
    }

    /**
     * @brief returns the smaller of two numbers.
     *
     * @param a the first number.
     * @param b the second number.
     * @return the smaller value, or @p b if either is NaN.
     */
    constexpr double minimum(double a, double b)
    {
        return a < b ? a : b;
    }
}

#endif