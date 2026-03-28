#pragma once
#include <array>

#include <floating_comparison.hpp>

namespace stateforge::core {

/**
 * @brief 3x3 matrix stored in row-major order.
 *
 * Layout:
 *   data_[row * 3 + col]
 *
 * Example:
 *   Mat3 mat = Mat3::Identity();
 *   double value = mat(1, 2);  // row=1, col=2
 *
 * Notes:
 * - Row-major storage.
 * - Intended for small, fixed-size linear algebra (SO(3)).
 * - No dynamic allocation.
 */

using floating_comparison::IsNear;

class Mat3 {
public:
    static inline size_t dim = 3;

    // Constructors
    Mat3() : data_(Zero().data_) {}

    // From std::array
    explicit Mat3(const std::array<double, 9>& array) : data_(array) {
    }
    constexpr Mat3(double m00, double m01, double m02, double m10, double m11, double m12,
                   double m20, double m21, double m22)
        : data_{m00, m01, m02, m10, m11, m12, m20, m21, m22} {
    }

    // Access operators
    double operator()(size_t row, size_t col) const {
        size_t index = RowCol2Linear({.row = row, .col = col});
        return data_[index];
    }

    double& operator()(size_t row, size_t col) {
        size_t index = RowCol2Linear({.row = row, .col = col});
        return data_[index];
    }

    double operator[](size_t index) const {
        return data_[index];
    }

    double& operator[](size_t index) {
        return data_[index];
    }

    // Common matrices
    static constexpr Mat3 Zero() {
        return Mat3{
            0, 0, 0,
            0, 0, 0,
            0, 0, 0
        };
    }

    static constexpr Mat3 Identity() {
        // clang-format off
        return Mat3{
            1, 0, 0,
            0, 1, 0,
            0, 0, 1
        };
        // clang-format on
    }

    // Operations
    Mat3 Multiply(const Mat3& rhs) const {
        Mat3 result;
        for (size_t index = 0; index < dim * dim; ++index) {
            auto [row, col] = Linear2RowCol(index);
            result[index] = GetDotProduct(*this, rhs, row, col);
        }
        return result;
    }

    Mat3 Transpose() const {
        Mat3 result;
        for (size_t row = 0; row < dim; ++row) {
            for (size_t col = 0; col < dim; ++col) {
                result(row, col) = this->operator()(col, row);
            }
        }
        return result;
    }

    double GetDeterminant() const {
        // clang-format off
        return this->operator()(0, 0) * this->operator()(1, 1) * this->operator()(2, 2) +
               this->operator()(0, 1) * this->operator()(1, 2) * this->operator()(2, 0) +
               this->operator()(0, 2) * this->operator()(1, 0) * this->operator()(2, 1) -
               this->operator()(2, 0) * this->operator()(1, 1) * this->operator()(0, 2) -
               this->operator()(2, 1) * this->operator()(1, 2) * this->operator()(0, 0) -
               this->operator()(2, 2) * this->operator()(1, 0) * this->operator()(0, 1);
        // clang-format on
    }

    /*
     * Checks whether matrix is a member of SO(3).
     * Rotation matrices have:
     * - Orthogonality by columns => R.T @ R = I.
     * - det(R) = 1.
     */
    friend bool IsRotationMatrix(const Mat3& mat, double abs_tol = constants::kEpsilonAbsTol, double rel_tol = constants::kEpsilonRelTol) {
        const Mat3 cov = mat.Transpose().Multiply(mat);
        return IsEqual(cov, Identity(), abs_tol, rel_tol) && IsNear(mat.GetDeterminant(), 1.0, abs_tol, rel_tol);
    }

    // Arithmetic operations
    // With scalar
    friend Mat3 operator+(const Mat3& mat, double scalar) {
        Mat3 result = mat;
        for (size_t index = 0; index < dim * dim; ++index) {
            result[index] += scalar;
        }
        return result;
    }

    friend Mat3 operator-(const Mat3& mat, double scalar) {
        Mat3 result = mat;
        for (size_t index = 0; index < dim * dim; ++index) {
            result[index] -= scalar;
        }
        return result;
    }

    friend Mat3 operator*(const Mat3& mat, double scalar) {
        Mat3 result = mat;
        for (size_t index = 0; index < dim * dim; ++index) {
            result[index] *= scalar;
        }
        return result;
    }

    friend Mat3 operator/(const Mat3& mat, double scalar) {
        Mat3 result = mat;
        for (size_t index = 0; index < dim * dim; ++index) {
            result[index] /= scalar;
        }
        return result;
    }

    // Binary operations
    friend Mat3 operator+(const Mat3& lhs, const Mat3& rhs) {
        Mat3 result = lhs;
        for (size_t index = 0; index < dim * dim; ++index) {
            result[index] += rhs[index];
        }
        return result;
    }

    friend Mat3 operator-(const Mat3& lhs, const Mat3& rhs) {
        Mat3 result = lhs;
        for (size_t index = 0; index < dim * dim; ++index) {
            result[index] -= rhs[index];
        }
        return result;
    }

    friend Mat3 operator*(const Mat3& lhs, const Mat3& rhs) {
        Mat3 result = lhs;
        for (size_t index = 0; index < dim * dim; ++index) {
            result[index] *= rhs[index];
        }
        return result;
    }

    friend Mat3 operator/(const Mat3& lhs, const Mat3& rhs) {
        Mat3 result = lhs;
        for (size_t index = 0; index < dim * dim; ++index) {
            result[index] /= rhs[index];
        }
        return result;
    }

    // Comparison
    friend bool IsEqual(const Mat3& lhs, const Mat3& rhs,
                        double abs_tol = constants::kEpsilonAbsTol,
                        double rel_tol = constants::kEpsilonRelTol) {
        for (size_t index = 0; index < dim * dim; ++index) {
            if (!IsNear(lhs[index], rhs[index], abs_tol, rel_tol)) {
                return false;
            }
        }
        return true;
    }

    bool operator==(const Mat3& rhs) const {
        return IsEqual(*this, rhs);
    }

    // IO
    friend std::ostream& operator<<(std::ostream& out, const Mat3& mat) {
        for (size_t row = 0; row < dim; ++row) {
            out << "\n";
            for (size_t col = 0; col < dim; ++col) {
                out << mat(row, col) << ", ";
            }
            out << "\n";
        }
        return out;
    }

private:
    std::array<double, 9> data_ = {0, 0, 0, 0, 0, 0, 0, 0, 0};

    struct Index2D {
        size_t row;
        size_t col;
    };

    static size_t RowCol2Linear(const Index2D& index_2d) {
        return dim * index_2d.row + index_2d.col;
    }

    static Index2D Linear2RowCol(size_t index) {
        return {index / 3, index % 3};
    }

    static double GetDotProduct(const Mat3& lhs, const Mat3& rhs, size_t row, size_t col) {
        return lhs(row, 0) * rhs(0, col) + lhs(row, 1) * rhs(1, col) + lhs(row, 2) * rhs(2, col);
    }
};

}
