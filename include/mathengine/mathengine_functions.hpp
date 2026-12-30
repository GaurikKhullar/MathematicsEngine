#ifndef MATHENGINE_FUNCTIONS_HPP
#define MATHENGINE_FUNCTIONS_HPP

#include <mathengine/mathengine_types.hpp>
#include <stdexcept>

namespace mathengine {
constexpr double
root(double a, int n); // declared here as root and power_of call each other

/**
 * @brief computes the absolute value of a number.
 *
 * @param value any number.
 * @return @p value without its sign.
 */
constexpr double absolute(double value) {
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
constexpr double round_value(double a) {
  double t = static_cast<double>(static_cast<long long>(a));
  if (a - t >= 0.5)
    return t + 1;
  if (a - t <= -0.5)
    return t - 1;
  return t;
}

/**
 * @brief computes base raised to a power.
 *
 * @param base the value of the base.
 * @param power the exponent, which may be negative.
 * @return @p base raised to @p power.
 * @throws std::invalid_argument if @p power is NaN or too large, if @p base is 0
 * and @p power is negative, or if @p base is negative and @p power has a
 * fractional part.
 */
constexpr double power_of(double base, double power) {
  if (base == 1 || power == 0)
    return 1;
  if (base == 0) {
    if (power < 0)
      throw std::invalid_argument(
          "power_of: 0 to a negative power divides by zero.");
    return 0;
  }
  if (power < 0)
    return 1 / power_of(base, -power);

  long long whole = static_cast<long long>(power); // the whole part of the power
  double frac = power - static_cast<double>(whole); // the decimal part od the power
  if (frac != 0 && base < 0)
    throw std::invalid_argument(
        "power_of: negative base with a fractional power is not real.");

  // calculation of the base with the whole power first
  double result = 1;
  double square = base;
  while (whole > 0) {
    if (whole % 2 == 1)
      result *= square;
    whole /= 2;
    if (whole > 0)
      square *= square;
  }
  if (frac == 0)
    return result; // if there is no decimal, end here

  // calculate the fractional part too
  double current = base;
  double partial = 1;
  for (int i = 0; i < 60 && frac != 0; i++) { // 60 steps for a finite loop
    current = root(current, 2);
    frac *= 2;
    if (frac >= 1) {
      partial *= current;
      frac -= 1;
    }
  }
  return result * partial; // a^x * a^y = a^(x+y)
}

/**
 * @brief computes the nᵀᴴ root using newton's method.
 * xₖ₊₁ = (1/n) × ((n − 1)xₖ + a / xₖⁿ⁻¹)
 *
 * @param a a number, which may be negative if @p n is odd.
 * @param n the root value, a non-zero integer.
 * @return the nᵀᴴ root of @p a.
 * @throws std::invalid_argument if @p a is NaN, if @p n is 0, if @p a is negative
 * and @p n is even, or if @p a is 0 and @p n is negative.
 */
constexpr double root(double a, int n) {
  if (n == 0)
    throw std::invalid_argument("root: the zeroth root is undefined.");
  if (a == 0) {
    if (n < 0)
      throw std::invalid_argument("root: negative root of 0 divides by zero.");
    return 0;
  }
  if (a < 0 && n % 2 == 0)
    throw std::invalid_argument(
        "root: even root of a negative number is not real.");
  if (n < 0)
    return 1 / root(a, -n);
  if (n == 1)
    return a;
  if (a < 0)
    return -root(-a, n);

  // Bernoulli's Inequality
  double x = 1 + (a - 1) / n;
  while (true) {
    // Newton's method for calculating nth root
    double next = ((n - 1) * x + a / power_of(x, n - 1)) / n;
    if (!(next < x))
      return x;
    x = next;
  }
}

/**
 * @brief computes the square root using newton's method.
 *
 * @param a a number, 0 or greater.
 * @return the square root of @p a.
 * @throws std::invalid_argument if @p a is negative or NaN.
 */
constexpr double r_sqrt(double a) { return root(a, 2); }

/**
 * @brief computes the cube root using newton's method.
 *
 * @param a a number.
 * @return the cube root of @p a.
 * @throws std::invalid_argument if @p a is NaN.
 */
constexpr double r_cbrt(double a) { return root(a, 3); }

/**
 * @brief computes n factorial.
 *
 * @param n a non-negative integer.
 * @return n! as a double (exact up to 22!).
 * @throws std::invalid_argument if @p n is negative.
 */
constexpr double factorial(int n) {
  if (n < 0)
    throw std::invalid_argument("factorial: n must be non-negative.");
  double result = 1.0;
  for (int i = 2; i <= n; i++)
    result *= i;
  return result;
}

/**
 * @brief rounds down to an integer.
 *
 * @param x the value to round. must be finite and fit in a long long.
 * @return the largest integer not greater than @p x.
 */
constexpr double floor(double x) {
  double t = static_cast<double>(static_cast<long long>(
      x)); // casting to integer types removes the decimal, for webassembly In
           // kept long long though for my mac, long would have sufficed.
  if (t > x) {
    return t - 1;
  } else
    return t;
}

/**
 * @brief rounds up to an integer.
 *
 * @param x the value to round. must be finite and fit in a long long.
 * @return the smallest integer not less than @p x.
 */
constexpr double ceiling(double x) {
  double t = static_cast<double>(static_cast<long long>(
      x)); // casting to integer types removes the decimal, for webassembly In
           // kept long long though for my mac, long would have sufficed.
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
constexpr double maximum(double a, double b) { return a > b ? a : b; }

/**
 * @brief returns the smaller of two numbers.
 *
 * @param a the first number.
 * @param b the second number.
 * @return the smaller value, or @p b if either is NaN.
 */
constexpr double minimum(double a, double b) { return a < b ? a : b; }
} // namespace mathengine

#endif
