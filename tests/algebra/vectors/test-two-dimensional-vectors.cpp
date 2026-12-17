#include <mathengine/algebra/vectors/two-dimensional-vectors.hpp>

#include <cassert>
#include <cmath>
#include <iostream>

namespace
{
    constexpr float kEpsilon = 1e-5f;

    bool nearly_equal(float a, float b, float eps = kEpsilon)
    {
        return std::fabs(a - b) <= eps;
    }

    bool vec2d_nearly_equal(vec2d a, vec2d b, float eps = kEpsilon)
    {
        return nearly_equal(a.x, b.x, eps) && nearly_equal(a.y, b.y, eps);
    }

    void test_angles_and_conversions()
    {
        // Direction in radians: [0, 2*pi) counter-clockwise from +x
        assert(nearly_equal(get_direction_radians({1.0f, 0.0f}), 0.0f));
        assert(nearly_equal(get_direction_radians({0.0f, 1.0f}), kPi / 2.0f));
        assert(nearly_equal(get_direction_radians({-1.0f, 0.0f}), kPi));
        assert(nearly_equal(get_direction_radians({0.0f, -1.0f}), 3.0f * kPi / 2.0f));
        assert(nearly_equal(get_direction_radians({-3.0f, 3.0f}), 3.0f * kPi / 4.0f));

        // Radians <-> Degrees conversions
        assert(nearly_equal(convert_radians_to_degrees(0.0f), 0.0f));
        assert(nearly_equal(convert_radians_to_degrees(kPi / 2.0f), 90.0f));
        assert(nearly_equal(convert_radians_to_degrees(kPi), 180.0f));
        assert(nearly_equal(convert_radians_to_degrees(3.0f * kPi / 4.0f), 135.0f));

        assert(nearly_equal(convert_degrees_to_radians(0.0f), 0.0f));
        assert(nearly_equal(convert_degrees_to_radians(90.0f), kPi / 2.0f));
        assert(nearly_equal(convert_degrees_to_radians(180.0f), kPi));
        assert(nearly_equal(convert_degrees_to_radians(270.0f), 3.0f * kPi / 2.0f));

        // Direction in degrees
        assert(nearly_equal(get_direction_degrees({1.0f, 0.0f}), 0.0f));
        assert(nearly_equal(get_direction_degrees({0.0f, 1.0f}), 90.0f));
        assert(nearly_equal(get_direction_degrees({-3.0f, 3.0f}), 135.0f));
        assert(nearly_equal(get_direction_degrees({1.0f, -1.0f}), 315.0f));
    }

    void test_magnitude()
    {
        assert(nearly_equal(get_magnitude({0.0f, 0.0f}), 0.0f));
        assert(nearly_equal(get_magnitude({3.0f, 4.0f}), 5.0f));
        assert(nearly_equal(get_magnitude({-3.0f, -4.0f}), 5.0f));
    }

    void test_vector_operations()
    {
        const vec2d a{2.0f, 3.0f};
        const vec2d b{5.0f, -1.0f};

        // Sum & Diff
        assert(vec2d_nearly_equal(vec2d_sum(a, b), {7.0f, 2.0f}));
        assert(vec2d_nearly_equal(vec2d_diff(a, b), {-3.0f, 4.0f}));

        // Dot product: 2*5 + 3*(-1) = 7; orthogonal vectors -> 0
        assert(nearly_equal(vec2d_dot_product(a, b), 7.0f));
        assert(nearly_equal(vec2d_dot_product({1.0f, 0.0f}, {0.0f, 1.0f}), 0.0f));

        // 2D cross product (z-component): 2*(-1) - 3*5 = -17
        assert(nearly_equal(vec2d_cross_product(a, b), -17.0f));
        assert(nearly_equal(vec2d_cross_product({1.0f, 0.0f}, {0.0f, 1.0f}), 1.0f));

        // Normalize
        const vec2d norm = vec2d_normalize({3.0f, 4.0f});
        assert(vec2d_nearly_equal(norm, {0.6f, 0.8f}));
        assert(nearly_equal(get_magnitude(norm), 1.0f));
    }
} // namespace

int main()
{
    test_angles_and_conversions();
    test_magnitude();
    test_vector_operations();

    std::cout << "All vec2d tests passed.\n";
    return 0;
}