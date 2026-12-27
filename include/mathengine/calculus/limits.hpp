#ifndef MATHENGINE_LIMITS_HPP
#define MATHENGINE_LIMITS_HPP

namespace mathengine
{
    namespace limits
    {

        enum class LimitStatus
        {
            Converged,        // Consecutive samples agreed within the tolerance.
            PositiveInfinity, // Samples kept rising without the changes shrinking.
            NegativeInfinity, // Samples kept falling without the changes shrinking.
            Inconclusive      // No decision, e.g. oscillation, NaN or slow convergence.
        };

        struct LimitResult
        {
            double value;       // Last sample taken
            LimitStatus status; // How the estimate ended
        };

        /**
         * @brief estimates the limit of func(x) as x approaches a from the right.
         *
         * @param func      function to sample. It is sampled at points near a.
         * @param a         finite point being approached.
         * @param tolerance absolute change between samples that counts as converged.
         * @return the last sample and the status of the estimate.
         */
        LimitResult right_limit(double (*func)(double), double a, double tolerance);

        /**
         * @brief estimates the limit of func(x) as x approaches a from the left.
         *
         * @param func      function to sample. It is sampled at points near a.
         * @param a         finite point being approached.
         * @param tolerance absolute change between samples that counts as converged.
         * @return the last sample and the status of the estimate.
         */
        LimitResult left_limit(double (*func)(double), double a, double tolerance);

        /**
         * @brief estimates the two-sided limit of func(x) as x approaches a.
         *
         * estimates the left and right limits separately, then combines them:
         * - Converged: both sides converged and their values differ by no more
         *   than 10 * tolerance.
         * - PositiveInfinity: both sides report PositiveInfinity.
         * - NegativeInfinity: both sides report NegativeInfinity.
         * - Inconclusive: anything else, including sides that disagree.
         *
         * @param func      function to evaluate at points near a.
         * @param a         finite point being approached.
         * @param tolerance Absolute tolerance passed to each one-sided estimate.
         * @return the status and, if Converged, the average of the two sides.
         *         The value is not meaningful for any other status.
         */
        LimitResult two_sided_limit(double (*func)(double), double a, double tolerance);
    }
}

#endif