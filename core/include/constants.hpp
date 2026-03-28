#pragma once

// Constants for numeric operations
namespace stateforge::core::constants {

// Zero scalar threshold
inline constexpr double kZeroAbsTol = 1e-12;

// Zero norm threshold
inline constexpr double kZeroNormAbsTol = 1e-12;

// Angle threshold
inline constexpr double kSmallAngleAbsTol = 1e-8;

// Floating point tolerances
inline constexpr double kEpsilonAbsTol = 1e-12;
inline constexpr double kEpsilonRelTol = 1e-12;

}  // namespace stateforge::core::constants
