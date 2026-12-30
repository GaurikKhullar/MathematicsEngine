#ifndef MATHENGINE_DERIVATIVES_HPP
#define MATHENGINE_DERIVATIVES_HPP

namespace mathengine {
    namespace derivatives {

        double central_difference(double (*func)(double), double x, double h = 1e-5);
    }
}

#endif
