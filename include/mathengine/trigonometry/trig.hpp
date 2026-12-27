#ifndef MATHENGINE_TRIGONOMETRY_HPP
#define MATHENGINE_TRIGONOMETRY_HPP

namespace mathengine
{
    namespace trigonometry
    {
        /* TRIANGLES */

        /**
         * @brief computes the hypotenuse of a right triangle, √(x² + y²).
         *
         * the signs of the inputs do not affect the result.
         *
         * @param x the x coordinate.
         * @param y the y coordinate.
         * @return the length of the hypotenuse, always 0 or greater.
         */
        double hypotenuse(double x, double y);

        /**
         * @brief computes the diagonal of a 3D box, √(x² + y² + z²).
         *
         * the signs of the inputs do not affect the result.
         *
         * @param x the x coordinate.
         * @param y the y coordinate.
         * @param z the z coordinate.
         * @return the length of the hypotenuse, always 0 or greater.
         */
        double hypotenuse(double x, double y, double z);

        /* TRIGONOMETRIC FUNCTIONS */

        /**
         * @brief computes the sine of an angle.
         *
         * this is: sin(θ) = opposite/hypotenuse of a right angle triangle.
         *
         * @param theta the angle in radians.
         * @return the sine of @p theta in the range [-1, 1].
         *         accuracy decreases for very large angles.
         */
        double sine(double theta);

        /**
         * @brief computes the cosine of an angle.
         *
         * this is: cos(θ) = adjascent/hypotenuse of a right angle triangle.
         *
         * @param theta the angle in radians.
         * @return the cosine of @p theta, in the range [-1, 1].
         *         accuracy decreases for very large angles.
         */
        double cosine(double theta);

        /**
         * @brief computes the tangent of an angle, sin(θ) / cos(θ).
         *
         * undefined at odd multiples of π/2. a double cannot hold these exactly,
         * so inputs close to them give very large values or infinity.
         *
         * @param theta the angle in radians.
         * @return the tangent of @p theta.
         */
        double tangent(double theta);

        /**
         * @brief computes the secant of an angle, 1 / cos(θ).
         *
         * undefined at odd multiples of π/2. a double cannot hold these exactly,
         * so inputs close to them give very large values or infinity.
         *
         * @param theta the angle in radians.
         * @return the secant of @p theta, with magnitude 1 or greater.
         */
        double secant(double theta);

        /**
         * @brief computes the cosecant of an angle, 1 / sin(θ).
         *
         * undefined at multiples of π. inputs close to them give very large
         * values or infinity.
         *
         * @param theta the angle in radians.
         * @return the cosecant of @p theta, with magnitude 1 or greater.
         *         returns infinity if @p theta is 0.
         */
        double cosecant(double theta);

        /**
         * @brief computes the cotangent of an angle, cos(θ) / sin(θ).
         *
         * undefined at multiples of π. inputs close to them give very large
         * values or infinity.
         *
         * @param theta the angle in radians.
         * @return the cotangent of @p theta.
         *         returns infinity if @p theta is 0.
         */
        double cotangent(double theta);

        /* INVERSE TRIGONOMETRIC FUNCTIONS */

        /**
         * @brief computes the angle whose sine is x.
         *
         * @param x a sine value, in the range [-1, 1].
         * @return the angle in radians, in the range [-π/2, π/2].
         * @throws std::invalid_argument if @p x is outside [-1, 1] or NaN.
         */
        double arcsine(double x);

        /**
         * @brief computes the angle whose cosine is x.
         *
         * @param x a cosine value, in the range [-1, 1].
         * @return the angle in radians, in the range [0, π].
         * @throws std::invalid_argument if @p x is outside [-1, 1] or NaN.
         */
        double arccosine(double x);

        /**
         * @brief computes the angle whose tangent is x.
         *
         * @param x a tangent value, any real number.
         * @return the angle in radians, in the range (-π/2, π/2).
         *         very large inputs may round to ±π/2.
         * @throws std::invalid_argument if @p x is NaN.
         */
        double arctangent(double x);

        /**
         * @brief computes the angle of the point (x, y) from the positive x axis.
         *
         * unlike arctan(y / x), uses the signs of both inputs to find the quadrant.
         *
         * @param y the y coordinate.
         * @param x the x coordinate.
         * @return the angle in radians, in the range [-π, π].
         *         returns 0 if both inputs are 0.
         * @throws std::invalid_argument if x is non-zero and y / x is NaN
         *         (e.g. both inputs are infinite).
         */
        double arctangent2(double y, double x);

        /**
         * @brief computes the angle whose secant is x.
         *
         * equivalent to arccos(1 / x).
         *
         * @param x a secant value, with magnitude 1 or greater.
         * @return the angle in radians, in the range [0, π], never exactly π/2 in exact math.
         * @throws std::invalid_argument if @p x is in (-1, 1) or NaN.
         */
        double arcsecant(double x);

        /**
         * @brief computes the angle whose cosecant is x.
         *
         * equivalent to arcsin(1 / x).
         *
         * @param x a cosecant value, with magnitude 1 or greater.
         * @return the angle in radians, in the range [-π/2, π/2], never 0 in exact math.
         * @throws std::invalid_argument if @p x is in (-1, 1) or NaN.
         */
        double arccosecant(double x);

        /**
         * @brief computes the angle whose cotangent is x.
         *
         * equivalent to π/2 - arctan(x), so the result is continuous at x = 0.
         *
         * @param x a cotangent value, any real number.
         * @return the angle in radians, in the range (0, π).
         *         very large inputs may round to 0 or π.
         * @throws std::invalid_argument if @p x is NaN.
         */
        double arccotangent(double x);
    }
}

#endif