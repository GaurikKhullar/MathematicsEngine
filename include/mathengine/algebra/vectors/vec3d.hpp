#ifndef MATHENGINE_VEC3D_HPP
#define MATHENGINE_VEC3D_HPP

namespace mathengine
{
    namespace vectors
    {
        /**
         * @brief a 3-dimensional vector in cartesian coordinates, v = <x, y, z>.
         *
         * the coordinate system is right-handed with z pointing up.
         */
        class vec3d
        {
        public:
            double x = 0.0; /* the x component. */
            double y = 0.0; /* the y component. */
            double z = 0.0; /* the z (vertical) component. */

            vec3d() = default;
            vec3d(double x_coord, double y_coord, double z_coord)
                : x(x_coord), y(y_coord), z(z_coord) {}
        };

        /* DIRECTIONS, ANGLES, AND MAGNITUDE */

        /**
         * @brief computes the azimuth of a 3D vector.
         *
         * the angle is measured in the xy-plane from the positive x-axis toward the
         * positive y-axis (counterclockwise when viewed from +z).
         *
         * @param v a 3-dimensional vector.
         * @return the azimuth of @p v in radians, in the range [0, 2π).
         *         returns 0 if @p v is vertical (x and y both 0), where azimuth is undefined.
         *         returns 0 if @p v is the zero vector (asserts in debug builds).
         */
        double get_azimuth_radians(vec3d v);

        /**
         * @brief computes the azimuth of a 3D vector.
         *
         * the angle is measured in the xy-plane from the positive x-axis toward the
         * positive y-axis (counterclockwise when viewed from +z).
         *
         * @param v a 3-dimensional vector.
         * @return the azimuth of @p v in degrees, in the range [0, 360).
         *         returns 0 if @p v is vertical (x and y both 0), where azimuth is undefined.
         *         returns 0 if @p v is the zero vector (asserts in debug builds).
         */
        double get_azimuth_degrees(vec3d v);

        /**
         * @brief computes the polar angle of a 3D vector.
         *
         * the angle is the tilt away from the positive z-axis: 0 is straight up,
         * π/2 lies in the xy-plane, and π is straight down.
         *
         * @param v a 3-dimensional vector.
         * @return the polar angle of @p v in radians, in the range [0, π].
         *         returns 0 if @p v is the zero vector (asserts in debug builds).
         */
        double get_polar_radians(vec3d v);

        /**
         * @brief computes the polar angle of a 3D vector.
         *
         * the angle is the tilt away from the positive z-axis: 0 is straight up,
         * 90 lies in the xy-plane, and 180 is straight down.
         *
         * @param v a 3-dimensional vector.
         * @return the polar angle of @p v in degrees, in the range [0, 180].
         *         returns 0 if @p v is the zero vector (asserts in debug builds).
         */
        double get_polar_degrees(vec3d v);

        /**
         * @brief computes the magnitude (euclidean length) of a 3D vector.
         *
         * @param v a 3-dimensional vector.
         * @return the magnitude of @p v, always non-negative. returns 0 for the zero vector.
         */
        double get_magnitude(vec3d v);

        /**
         * @brief computes the squared magnitude of a 3D vector.
         *
         * cheaper than get_magnitude, and enough for comparing lengths.
         *
         * @param v a 3-dimensional vector.
         * @return the squared magnitude of @p v, always non-negative. returns 0 for the zero vector.
         */
        double get_magnitude_squared(vec3d v);

        /* VECTOR OPERATIONS */

        /**
         * @brief multiplies a vector by a scalar component-wise: <v.x * s, v.y * s, v.z * s>.
         *
         * the magnitude is scaled by |s|. the direction is preserved when s is positive
         * and reversed when s is negative.
         *
         * @param v the vector to scale.
         * @param s the scalar multiplier.
         * @return the scaled vector. returns a zero vector if @p s is 0 or @p v is the zero vector.
         */
        vec3d mul_vec_scal(vec3d v, double s);

        /**
         * @brief adds two vectors component-wise: <a.x + b.x, a.y + b.y, a.z + b.z>.
         *
         * @param a the first vector.
         * @param b the second vector.
         * @return the sum of @p a and @p b.
         */
        vec3d vec3d_sum(vec3d a, vec3d b);

        /**
         * @brief subtracts one vector from another component-wise: <a.x - b.x, a.y - b.y, a.z - b.z>.
         *
         * @param a the vector to subtract from.
         * @param b the vector to subtract.
         * @return the difference @p a - @p b, which points from @p b to @p a.
         */
        vec3d vec3d_diff(vec3d a, vec3d b);

        /**
         * @brief computes the dot product: a.x * b.x + a.y * b.y + a.z * b.z.
         *
         * equal to |a| * |b| * cos(θ), where θ is the angle between the vectors.
         * the result is 0 when the vectors are perpendicular.
         *
         * @param a the first vector.
         * @param b the second vector.
         * @return the dot product of @p a and @p b.
         */
        double vec3d_dot_product(vec3d a, vec3d b);

        /**
         * @brief computes the cross product:
         *        <a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x>.
         *
         * the result is perpendicular to both inputs, with its direction given by the
         * right-hand rule. its magnitude is |a| * |b| * sin(θ).
         * swapping the inputs reverses the result.
         *
         * @param a the first vector.
         * @param b the second vector.
         * @return the cross product of @p a and @p b. returns the zero vector
         *         if the inputs are parallel or either is the zero vector.
         */
        vec3d vec3d_cross_product(vec3d a, vec3d b);

        /**
         * @brief scales a vector to unit length while preserving its direction.
         *
         * @param v the vector to normalize.
         * @return a vector in the direction of @p v with a magnitude of 1.
         *         returns <0, 0, 0> if @p v is the zero vector.
         */
        vec3d vec3d_normalize(vec3d v);

    }
}
#endif