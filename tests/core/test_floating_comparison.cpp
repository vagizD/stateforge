#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "floating_comparison.hpp"

using Catch::Approx;

TEST_CASE("Floating-point comparisons & helpers.", "[core][floating_comparison]") {
    using stateforge::core::constants::kEpsilonAbsTol;
    using stateforge::core::constants::kEpsilonRelTol;
    using stateforge::core::constants::kSmallAngleAbsTol;

    SECTION("IsNear.") {
        using stateforge::core::floating_comparison::IsNear;

        REQUIRE(IsNear(0.0, 0.0));
        REQUIRE(IsNear(1.0, 1.0 + 1e-20));
        REQUIRE(!IsNear(0.0, kEpsilonAbsTol, kEpsilonAbsTol / 10, kEpsilonAbsTol / 10));
        REQUIRE(!IsNear(0.0, kEpsilonRelTol, kEpsilonRelTol / 10, kEpsilonRelTol / 10));
    }

    SECTION("IsNearZero.") {
        using stateforge::core::floating_comparison::IsNearZero;

        REQUIRE(IsNearZero(0.0));
        REQUIRE(IsNearZero(1e-20));
        REQUIRE(!IsNearZero(kEpsilonAbsTol * 10));
        REQUIRE(!IsNearZero(kEpsilonRelTol * 10));
    }

    SECTION("IsSmallAngle.") {
        using stateforge::core::floating_comparison::IsSmallAngle;

        REQUIRE(IsSmallAngle(0.0));
        REQUIRE(IsSmallAngle(-kSmallAngleAbsTol));
        REQUIRE(IsSmallAngle(kSmallAngleAbsTol));
        REQUIRE(!IsSmallAngle(-2.0 * kSmallAngleAbsTol));
    }
}
