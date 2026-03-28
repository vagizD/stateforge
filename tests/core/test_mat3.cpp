#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <cmath>

#include "mat3.hpp"

using Catch::Approx;

using std::sin;
using std::cos;

using stateforge::core::Mat3;

TEST_CASE("Mat3 layout.", "[core][mat3]") {
    static constexpr Mat3 kZero = Mat3::Zero();
    static constexpr Mat3 kIdentity = Mat3::Identity();

    // clang-format off
    constexpr Mat3 kMat{
        1, 2, 3,
        4, 5, 6,
        7, 8, 9
    };
    constexpr Mat3 kSwap12{
        0, 1, 0,
        1, 0, 0,
        0, 0, 1
    };
    constexpr Mat3 kDiverseMat{
        -0.5, -1.0 / 3.0, 1000,
        std::sqrt(2.0), -999, 0,
        3.12, 25, 42
    };
    constexpr Mat3 kDiverseSquaredMat{
         3119.7785954792,  25333.1666666667,  41500,
        -1413.5064555919,  998000.5285954792, 1414.2135623731,
         164.8353390593,  -23926.04,          4884
    };

    constexpr double kTheta = 30;
    constexpr Mat3 kRotationMatrix{
        1,           0,            0,
        0, cos(kTheta), -sin(kTheta),
        0, sin(kTheta),  cos(kTheta)
    };
    // clang-format on

    SECTION("Initialization, access, and row-major convention.") {
        for (size_t index = 0; index < Mat3::dim * Mat3::dim; ++index) {
            REQUIRE(kMat[index] == index + 1);
        }

        REQUIRE(kMat(0, 0) == 1);
        REQUIRE(kMat(0, 1) == 2);
        REQUIRE(kMat(0, 2) == 3);
        REQUIRE(kMat(1, 0) == 4);
        REQUIRE(kMat(1, 1) == 5);
        REQUIRE(kMat(1, 2) == 6);
        REQUIRE(kMat(2, 0) == 7);
        REQUIRE(kMat(2, 1) == 8);
        REQUIRE(kMat(2, 2) == 9);
    }

    SECTION("Special matrices.") {
        for (size_t index = 0; index < Mat3::dim * Mat3::dim; ++index) {
            REQUIRE(kZero[index] == Approx(0.0));
            REQUIRE(kIdentity[index] == Approx(double((index % 3) == (index / 3))));
        }
    }

    SECTION("Multiplication.") {
        REQUIRE(kZero.Multiply(kZero) == kZero);
        REQUIRE(kIdentity.Multiply(kIdentity) == kIdentity);
        REQUIRE(kMat.Multiply(kIdentity) == kMat);
        REQUIRE(kIdentity.Multiply(kMat) == kMat);

        // clang-format off
        // Left multiplication => columns swap
        REQUIRE(kMat.Multiply(kSwap12) == Mat3{
            2, 1, 3,
            5, 4, 6,
            8, 7, 9
        });
        // Right multiplication => rows swap
        REQUIRE(kSwap12.Multiply(kMat) == Mat3{
            4, 5, 6,
            1, 2, 3,
            7, 8, 9
        });
        // clang-format on

        Mat3 result = kDiverseMat.Multiply(kDiverseMat);
        REQUIRE(result == kDiverseSquaredMat);
        REQUIRE(IsEqual(result, kDiverseSquaredMat));
    }

    SECTION("Transpose.") {
        REQUIRE(kZero == kZero.Transpose());
        REQUIRE(kIdentity == kIdentity.Transpose());
        REQUIRE(kSwap12 == kSwap12.Transpose());
        REQUIRE(kDiverseMat != kDiverseMat.Transpose());
    }

    SECTION("Determinant.") {
        REQUIRE(kZero.GetDeterminant() == Approx(0.0));
        REQUIRE(kIdentity.GetDeterminant() == Approx(1.0));
        REQUIRE(kSwap12.GetDeterminant() == Approx(-1.0));
        REQUIRE(kRotationMatrix.GetDeterminant() == Approx(1.0));

        constexpr double kMult = std::sqrt(10);
        REQUIRE((kIdentity * kMult).GetDeterminant() == Approx(kMult * kMult * kMult));
        REQUIRE(kDiverseMat.GetDeterminant() * kDiverseMat.GetDeterminant() == Approx(kDiverseSquaredMat.GetDeterminant()));
    }

    SECTION("Rotation checks.") {
        REQUIRE(!IsRotationMatrix(kZero));
        REQUIRE(IsRotationMatrix(kIdentity));
        REQUIRE(!IsRotationMatrix(kSwap12));
        REQUIRE(!IsRotationMatrix(kSwap12.Transpose()));
        REQUIRE(IsRotationMatrix(kRotationMatrix));
        REQUIRE(!IsRotationMatrix(kRotationMatrix + kIdentity * 1e-10));
    }

    SECTION("IO.") {
        CAPTURE(kDiverseMat);
        REQUIRE(true);
    }
}
