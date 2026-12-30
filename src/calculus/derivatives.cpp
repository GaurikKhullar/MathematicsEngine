#include <mathengine/calculus/derivatives.hpp>
#include <mathengine/mathengine_functions.hpp>

namespace mathengine {
    namespace derivatives {
        double central_difference(double (*func)(double), double x, double h) {
            double step = h * mathengine::maximum(1, mathengine::absolute(x));
            return (func(x + step) - func(x - step)) / (2 * step);
        }
    }
}
