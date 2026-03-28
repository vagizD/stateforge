#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "vec3.hpp"

using Catch::Approx;

using stateforge::core::Vec3;

// Global vectors
Vec3 zeros;
Vec3 ones(1, 1, 1);
Vec3 x_axis(1, 0, 0);
Vec3 y_axis(0, 1, 0);
Vec3 z_axis(0, 0, 1);

TEST_CASE("Vec3 operations.", "[core][Vec3]") {
    Vec3 vec(1, -2, 3);

    SECTION("Equality.") {
        REQUIRE(vec == vec);
        REQUIRE(vec + 1 == Vec3(2, -1, 4));
        REQUIRE(vec + 0 == vec);
        REQUIRE(vec - 0 == vec);
    }

    SECTION("Arithmetic operations.") {
        // Unary minus
        REQUIRE(-vec == Vec3(-1, 2, -3));

        // Binary
        REQUIRE(Vec3(1.5, 2, 3.5) + (-2) == Vec3(-0.5, 0, 1.5));
        REQUIRE(Vec3(1, 2, 3) - 2 == Vec3(-1, 0, 1));
    }
}

TEST_CASE("Vec3 norm.", "[core][Vec3]") {
    Vec3 vec1(1, 2, 3);   // some random vector
    Vec3 vec2 = -x_axis;  // negative x-axis

    SECTION("Vector norm is calculated correctly.") {
        REQUIRE(zeros.GetVectorNorm() == Approx(0.0));
        REQUIRE(vec1.GetVectorNorm() == Approx(std::sqrt(14.0)));
        REQUIRE(vec2.GetVectorNorm() == Approx(1.0));
    }

    SECTION("GetVectorNorm does not change the vector.") {
        Vec3 copy = vec1;
        double vec1_norm = vec1.GetVectorNorm();
        REQUIRE(vec1.GetVectorNorm() == vec1_norm);
        REQUIRE(vec1 == copy);
    }
}

TEST_CASE("Vec normalization.", "[core][Vec3]") {
    Vec3 vec1(1, 2, 3);
    Vec3 vec2 = -x_axis;

    SECTION("Vector of zeros is normalized without error.") {
        REQUIRE_NOTHROW(zeros.Normalize());
    }

    SECTION("Vector is normalized correctly.") {
        REQUIRE(vec1.GetVectorNorm() != Approx(1.0));
        REQUIRE(vec2.GetVectorNorm() == Approx(1.0));

        vec1.Normalize();
        vec2.Normalize();

        REQUIRE(vec1.GetVectorNorm() == Approx(1.0));
        REQUIRE(vec2.GetVectorNorm() == Approx(1.0));
    }
}

TEST_CASE("Vec3 dot product.", "[core][Vec3]") {
    using stateforge::core::DotProduct;

    Vec3 vec(0.5, -0.5, 10000.5);

    SECTION("Orthogonal vectors produce zero dot product.") {
        REQUIRE(DotProduct(x_axis, y_axis) == Approx(0.0));
        REQUIRE(DotProduct(x_axis, z_axis) == Approx(0.0));
        REQUIRE(DotProduct(y_axis, z_axis) == Approx(0.0));
    }

    SECTION("Dot products with axes.") {
        REQUIRE(DotProduct(x_axis, vec) == Approx(vec[0]));
        REQUIRE(DotProduct(y_axis, vec) == Approx(vec[1]));
        REQUIRE(DotProduct(z_axis, vec) == Approx(vec[2]));
    }

    SECTION("Root of self dot-product and norm are identical.") {
        REQUIRE(DotProduct(x_axis, x_axis) == Approx(1.0));
        REQUIRE(std::sqrt(DotProduct(vec, vec)) == Approx(vec.GetVectorNorm()));
    }
}

TEST_CASE("Vec3 cross product.", "[core][vec3]") {
    using stateforge::core::CrossProduct;

    SECTION("Cross products of two axes produce third axis.") {
        // Right handedness
        REQUIRE(CrossProduct(x_axis, y_axis) == z_axis);
        REQUIRE(CrossProduct(y_axis, z_axis) == x_axis);
        REQUIRE(CrossProduct(z_axis, x_axis) == y_axis);

        // Reverse order
        REQUIRE(CrossProduct(y_axis, x_axis) == -z_axis);
        REQUIRE(CrossProduct(z_axis, y_axis) == -x_axis);
        REQUIRE(CrossProduct(x_axis, z_axis) == -y_axis);
    }

    SECTION("Cross product of collinear vectors is zero.") {
        REQUIRE(CrossProduct(ones * 2, ones * 0.5) == zeros);
    }

    SECTION("Cross product of non-collinear vectors.") {
        REQUIRE(CrossProduct(ones, x_axis) != zeros);
        REQUIRE(CrossProduct(ones, x_axis) == Vec3(0, 1, -1));
    }

    SECTION("IO.") {
        Vec3 vec(1.0 / 3.0, -0.5, 10000.5);

        CAPTURE(zeros);
        CAPTURE(vec);
        REQUIRE(true);
    }
}
