#include <mathengine/calculus/limits.hpp>
#include <mathengine/mathengine_functions.hpp>
#include <cmath>

namespace mathengine
{
    namespace limits
    {
        namespace
        {
            LimitResult one_sided_limit(double (*func)(double), double a, double tolerance, double direction)
            {
                double h = 0.1 * direction;
                double x = a + h;
                LimitResult conclusion;
                conclusion.status = LimitStatus::Inconclusive;
                double val = func(x);
                conclusion.value = val;
                if (std::isnan(val))
                    return conclusion;
                h *= 0.1;
                x = a + h;

                bool AlwaysRising = true;
                bool AlwaysFalling = true;
                bool notShrinking = true;

                double change;
                double prevChange = 0;

                int step = 0;
                while (x != a && step <= 15)
                {
                    conclusion.value = func(x);

                    change = mathengine::absolute(val - conclusion.value);

                    if (change < tolerance)
                    {
                        conclusion.status = LimitStatus::Converged;
                        break;
                    }

                    if (change < prevChange)
                    {
                        notShrinking = false;
                    }

                    if (conclusion.value > val)
                    {
                        AlwaysFalling = false;
                    }

                    if (conclusion.value < val)
                    {
                        AlwaysRising = false;
                    }

                    prevChange = change;
                    val = conclusion.value;
                    if (std::isnan(val))
                        return conclusion;
                    h *= 0.1;
                    x = a + h;
                    step += 1;
                }

                if (conclusion.status != LimitStatus::Converged)
                {

                    if (AlwaysRising && AlwaysFalling)
                        conclusion.status = LimitStatus::Inconclusive;
                    else if (AlwaysRising && notShrinking && (val > 0))
                        conclusion.status = LimitStatus::PositiveInfinity;
                    else if (AlwaysFalling && notShrinking && (val < 0))
                        conclusion.status = LimitStatus::NegativeInfinity;
                }
                return conclusion;
            }
        }

        LimitResult right_limit(double (*func)(double), double a, double tolerance)
        {
            return one_sided_limit(func, a, tolerance, 1.0);
            /* double h = 0.1;
            double x = a + h;
            LimitResult conclusion;
            conclusion.status = LimitStatus::Inconclusive;
            double val = func(x);
            conclusion.value = val;
            if (std::isnan(val))
                return conclusion;
            h *= 0.1;
            x = a + h;

            bool AlwaysRising = true;
            bool AlwaysFalling = true;
            bool notShrinking = true;

            double change;
            double prevChange = 0;

            int step = 0;
            while (x > a && step <= 15)
            {
                conclusion.value = func(x);

                change = mathengine::absolute(val - conclusion.value);

                if (change < tolerance)
                {
                    conclusion.status = LimitStatus::Converged;
                    break;
                }

                if (change < prevChange)
                {
                    notShrinking = false;
                }

                if (conclusion.value > val)
                {
                    AlwaysFalling = false;
                }

                if (conclusion.value < val)
                {
                    AlwaysRising = false;
                }

                prevChange = change;
                val = conclusion.value;
                if (std::isnan(val))
                    return conclusion;
                h *= 0.1;
                x = a + h;
                step += 1;
            }

            if (conclusion.status != LimitStatus::Converged)
            {

                if (AlwaysRising && AlwaysFalling)
                    conclusion.status = LimitStatus::Inconclusive;
                else if (AlwaysRising && notShrinking && (val > 0))
                    conclusion.status = LimitStatus::PositiveInfinity;
                else if (AlwaysFalling && notShrinking && (val < 0))
                    conclusion.status = LimitStatus::NegativeInfinity;
            }
            return conclusion; */
        }

        LimitResult left_limit(double (*func)(double), double a, double tolerance)
        {

            return one_sided_limit(func, a, tolerance, -1.0);
            /* double h = 0.1;
            double x = a - h;
            LimitResult conclusion;
            conclusion.status = LimitStatus::Inconclusive;
            double val = func(x);
            conclusion.value = val;
            if (std::isnan(val))
                return conclusion;
            h *= 0.1;
            x = a - h;

            bool AlwaysRising = true;
            bool AlwaysFalling = true;
            bool notShrinking = true;

            double change;
            double prevChange = 0;

            int step = 0;
            while (x < a && step <= 15)
            {
                conclusion.value = func(x);

                change = mathengine::absolute(val - conclusion.value);

                if (change < tolerance)
                {
                    conclusion.status = LimitStatus::Converged;
                    break;
                }

                if (change < prevChange)
                {
                    notShrinking = false;
                }

                if (conclusion.value > val)
                {
                    AlwaysFalling = false;
                }

                if (conclusion.value < val)
                {
                    AlwaysRising = false;
                }

                prevChange = change;
                val = conclusion.value;
                if (std::isnan(val))
                    return conclusion;
                h *= 0.1;
                x = a - h;
                step += 1;
            }

            if (conclusion.status != LimitStatus::Converged)
            {

                if (AlwaysRising && AlwaysFalling)
                    conclusion.status = LimitStatus::Inconclusive;
                else if (AlwaysRising && notShrinking && (val > 0))
                    conclusion.status = LimitStatus::PositiveInfinity;
                else if (AlwaysFalling && notShrinking && (val < 0))
                    conclusion.status = LimitStatus::NegativeInfinity;
            }
            return conclusion; */
        }

        LimitResult two_sided_limit(double (*func)(double), double a, double tolerance)
        {
            LimitResult left = one_sided_limit(func, a, tolerance, -1);
            LimitResult right = one_sided_limit(func, a, tolerance, 1);
            LimitResult res;
            res.value = 0;
            res.status = LimitStatus::Inconclusive;

            if (left.status == LimitStatus::Converged && right.status == LimitStatus::Converged && mathengine::absolute(left.value - right.value) <= 10 * tolerance)
            {
                 res.value = (left.value + right.value) * 0.5;
                 res.status = LimitStatus::Converged;
            }
            else if (left.status == LimitStatus::PositiveInfinity && right.status == LimitStatus::PositiveInfinity){
                res.status = LimitStatus::PositiveInfinity;
            }
            else if (left.status == LimitStatus::NegativeInfinity && right.status == LimitStatus::NegativeInfinity){
                res.status = LimitStatus::NegativeInfinity;
            }
            
            return res;
        }
    }

}