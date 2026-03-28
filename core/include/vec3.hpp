#pragma once
#include <stdexcept>
#include <cmath>

#include "floating_comparison.hpp"

namespace stateforge::core {

/**
 * @brief vector in 3-dimensional space and corresponding operations.
 */

using floating_comparison::IsNear;

class Vec3 {
public:
    // Constructors
    Vec3() : x_(0), y_(0), z_(0) {
    }
    Vec3(double x_value, double y_value, double z_value) : x_(x_value), y_(y_value), z_(z_value) {
    }
    Vec3(const Vec3& vec) : x_(vec.x_), y_(vec.y_), z_(vec.z_) {
    }

    // Data
    double x_, y_, z_;

    // Class methods
    // Copy & Move
    void operator=(const Vec3& vec) {
        x_ = vec.x_;
        y_ = vec.y_;
        z_ = vec.z_;
    }

    void operator=(Vec3&& vec) noexcept {
        x_ = vec.x_;
        y_ = vec.y_;
        z_ = vec.z_;
    }

    // Indexation
    double& operator[](size_t index) {
        switch (index) {
            case 0:
                return x_;
            case 1:
                return y_;
            case 2:
                return z_;
            default:
                throw std::out_of_range("Indexation out of bounds.");
        }
    }

    const double& operator[](size_t index) const {
        switch (index) {
            case 0:
                return x_;
            case 1:
                return y_;
            case 2:
                return z_;
            default:
                throw std::out_of_range("Indexation out of bounds.");
        }
    }

    // Comparison
    bool operator==(const Vec3& vec) const {
        return IsEqual(*this, vec);
    }

    friend bool IsEqual(const Vec3& lhs, const Vec3& rhs,
                        double abs_tol = constants::kEpsilonAbsTol,
                        double rel_tol = constants::kEpsilonRelTol) {
        return IsNear(rhs.x_, lhs.x_, abs_tol, rel_tol) &&
               IsNear(rhs.y_, lhs.y_, abs_tol, rel_tol) && IsNear(rhs.z_, lhs.z_, abs_tol, rel_tol);
    }

    // Arithmetic operations
    // With scalar
    friend Vec3 operator+(const Vec3& vec, double scalar) {
        return {vec.x_ + scalar, vec.y_ + scalar, vec.z_ + scalar};
    }

    friend Vec3 operator-(const Vec3& vec, double scalar) {
        return {vec.x_ - scalar, vec.y_ - scalar, vec.z_ - scalar};
    }

    friend Vec3 operator*(const Vec3& vec, double scalar) {
        return {vec.x_ * scalar, vec.y_ * scalar, vec.z_ * scalar};
    }

    friend Vec3 operator/(const Vec3& vec, double scalar) {
        return {vec.x_ / scalar, vec.y_ / scalar, vec.z_ / scalar};
    }

    // Compound assignment
    void operator+=(double scalar) {
        x_ += scalar;
        y_ += scalar;
        z_ += scalar;
    }

    void operator-=(double scalar) {
        x_ -= scalar;
        y_ -= scalar;
        z_ -= scalar;
    }

    void operator*=(double scalar) {
        x_ *= scalar;
        y_ *= scalar;
        z_ *= scalar;
    }

    void operator/=(double scalar) {
        x_ /= scalar;
        y_ /= scalar;
        z_ /= scalar;
    }

    // Unary
    Vec3 operator-() const {
        return {-x_, -y_, -z_};
    }

    // Vector operations
    double GetVectorNorm() const {
        return std::sqrt(x_ * x_ + y_ * y_ + z_ * z_);
    }

    // Mat3 GetCrossMatrix() const {
    //
    // }

    void Normalize() {
        double vec_norm = GetVectorNorm();
        if (!floating_comparison::IsZeroNorm(vec_norm)) {
            *this /= vec_norm;
        }
    }

    // IO
    friend std::ostream& operator<<(std::ostream& out, const Vec3& vec) {
        out << "(" << vec.x_ << ", " << vec.y_ << ", " << vec.z_ << ")";
        return out;
    }
};

double DotProduct(const Vec3& vec_a, const Vec3& vec_b);
Vec3 CrossProduct(const Vec3& vec_a, const Vec3& vec_b);

double DotProduct(const Vec3& vec_a, const Vec3& vec_b) {
    double dot_product = 0.0;
    dot_product += vec_a.x_ * vec_b.x_;
    dot_product += vec_a.y_ * vec_b.y_;
    dot_product += vec_a.z_ * vec_b.z_;
    return dot_product;
}

// Cross product is calculated as a determinant of the following matrix:
//
//  i  j  k
// x1 y1 z1
// x2 y2 z2
//
// x <- y1 * z2 - z1 * y2
// y <- z1 * x2 - x1 * z2
// z <- x1 * y2 - y1 * x2
Vec3 CrossProduct(const Vec3& vec_a, const Vec3& vec_b) {
    return {vec_a.y_ * vec_b.z_ - vec_a.z_ * vec_b.y_, vec_a.z_ * vec_b.x_ - vec_a.x_ * vec_b.z_,
            vec_a.x_ * vec_b.y_ - vec_a.y_ * vec_b.x_};
}

}  // namespace stateforge::core
