# 2D Vectors

Header: `mathengine/algebra/vectors/two-dimensional-vectors.hpp`

Type: `vec2d`, a 2D vector with components `x` and `y`.

## Operations

| Function | Returns | Description |
|----------|---------|-------------|
| `vec2d_sum(a, b)` | `vec2d` | Component-wise sum `a + b` |
| `vec2d_diff(a, b)` | `vec2d` | Component-wise difference `a - b` |
| `vec2d_dot_product(a, b)` | `float` | Dot product |
| `vec2d_cross_product(a, b)` | `float` | 2D cross product (scalar) |
| `vec2d_normalize(v)` | `vec2d` | Unit vector in the direction of `v` |
| `get_magnitude(v)` | `float` | Length of `v` |
| `get_direction_radians(v)` | `float` | Angle of `v` in radians, in `[0, 2π)` |
| `get_direction_degrees(v)` | `float` | Angle of `v` in degrees |
| `convert_radians_to_degrees(r)` | `float` | Radians to degrees |
| `convert_degrees_to_radians(d)` | `float` | Degrees to radians |

## Example

```cpp
#include <mathengine/algebra/vectors/two-dimensional-vectors.hpp>

vec2d a = {3.0f, 4.0f};
vec2d b = {1.0f, 0.0f};

float length = get_magnitude(a);          // 5.0
vec2d unit   = vec2d_normalize(a);        // {0.6, 0.8}
float dot    = vec2d_dot_product(a, b);   // 3.0
float cross  = vec2d_cross_product(b, a); // 4.0 (a is counter-clockwise from b)
float angle  = get_direction_degrees(a);  // about 53.13
```

## The math

**Magnitude.** The length of `v = (x, y)` is `√(x² + y²)`, from the Pythagorean theorem. It's computed with `std::hypot`, which avoids overflow and underflow that can happen when squaring very large or very small components manually.

**Direction.** The angle is found with `atan2(y, x)`, which uses the signs of both components to pick the correct quadrant (plain `atan(y/x)` can't). `atan2` returns values in `(-π, π]`, so negative angles are shifted up by `2π` to give a range of `[0, 2π)`. The extra check after the shift handles a floating-point edge case: a tiny negative angle plus `2π` can round to exactly `2π`, which would fall outside the range, so it is set to `0`.

**Dot product.** `a·b = aₓbₓ + aᵧbᵧ = |a||b|cos θ`, where `θ` is the angle between the vectors. It is positive when they point in a similar direction, zero when perpendicular, and negative when they point in opposite directions.

**Cross product.** In 2D the cross product is a scalar: `aₓbᵧ − aᵧbₓ = |a||b|sin θ`. It is the z-component of the 3D cross product with both vectors lying in the xy-plane. Its magnitude is the area of the parallelogram spanned by `a` and `b`, and its sign tells the turn direction: positive if `b` is counter-clockwise from `a`, negative if clockwise, zero if they are parallel.

**Normalize.** Dividing a vector by its magnitude gives a vector of length 1 pointing the same way. The zero vector has no direction, so `vec2d_normalize` returns `{0, 0}` instead of dividing by zero.

## Notes

- The direction of a zero vector is `0` as `atan2(0,0)`returns `0`.