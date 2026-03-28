#pragma once
#include <cmath>

#include "constants.hpp"

// Floating point comparison helpers
namespace stateforge::core::floating_comparison {

inline bool IsNear(double lhs, double rhs, double abs_tol = constants::kEpsilonAbsTol,
                   double rel_tol = constants::kEpsilonRelTol) {
    const double diff = std::abs(lhs - rhs);                      // kEpsilonAbsTol
    const double scale = std::max(std::abs(lhs), std::abs(rhs));  // kEpsilonAbsTol
    return diff <= std::max(abs_tol, rel_tol * scale);  // kEpsilonAbsTol <= kEpsilonAbsTol
}

inline bool IsNearZero(double scalar, double abs_tol = constants::kZeroAbsTol) {
    return std::abs(scalar) <= abs_tol;
}

inline bool IsSmallAngle(double angle_rad) {
    return std::abs(angle_rad) <= constants::kSmallAngleAbsTol;
}

inline bool IsZeroNorm(double norm) {
    return std::abs(norm) <= constants::kZeroNormAbsTol;
}

}  // namespace stateforge::core::floating_comparison
