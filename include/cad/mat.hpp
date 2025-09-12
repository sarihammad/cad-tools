#pragma once

#include "vec.hpp"
#include <array>
#include <cmath>
#include <cstddef>
#include <type_traits>

namespace cad {

template<typename T>
struct Mat3 {
    std::array<T, 9> data; // Column-major storage
    
    constexpr Mat3() noexcept : data{} {
        // Identity matrix
        data[0] = data[4] = data[8] = T(1);
    }
    
    constexpr Mat3(T m00, T m01, T m02,
                   T m10, T m11, T m12,
                   T m20, T m21, T m22) noexcept
        : data{m00, m10, m20,  // Column 0
               m01, m11, m21,  // Column 1
               m02, m12, m22} {} // Column 2
    
    // Element access (row, column)
    constexpr T& operator()(std::size_t row, std::size_t col) noexcept { return data[col * 3 + row]; }
    constexpr const T& operator()(std::size_t row, std::size_t col) const noexcept { return data[col * 3 + row]; }
    
    // Column access
    constexpr Vec3<T> column(std::size_t col) const noexcept {
        return {data[col * 3], data[col * 3 + 1], data[col * 3 + 2]};
    }
    
    constexpr void set_column(std::size_t col, const Vec3<T>& v) noexcept {
        data[col * 3] = v.x;
        data[col * 3 + 1] = v.y;
        data[col * 3 + 2] = v.z;
    }
    
    // Row access
    constexpr Vec3<T> row(std::size_t row) const noexcept {
        return {data[row], data[3 + row], data[6 + row]};
    }
    
    // Arithmetic operators
    constexpr Mat3 operator+(const Mat3& other) const noexcept {
        Mat3 result;
        for (std::size_t i = 0; i < 9; ++i) {
            result.data[i] = data[i] + other.data[i];
        }
        return result;
    }
    
    constexpr Mat3 operator-(const Mat3& other) const noexcept {
        Mat3 result;
        for (std::size_t i = 0; i < 9; ++i) {
            result.data[i] = data[i] - other.data[i];
        }
        return result;
    }
    
    constexpr Mat3 operator*(T scalar) const noexcept {
        Mat3 result;
        for (std::size_t i = 0; i < 9; ++i) {
            result.data[i] = data[i] * scalar;
        }
        return result;
    }
    
    constexpr Mat3 operator*(const Mat3& other) const noexcept {
        Mat3 result;
        for (std::size_t i = 0; i < 3; ++i) {
            for (std::size_t j = 0; j < 3; ++j) {
                result(i, j) = 0;
                for (std::size_t k = 0; k < 3; ++k) {
                    result(i, j) += (*this)(i, k) * other(k, j);
                }
            }
        }
        return result;
    }
    
    constexpr Vec3<T> operator*(const Vec3<T>& v) const noexcept {
        return {
            (*this)(0, 0) * v.x + (*this)(0, 1) * v.y + (*this)(0, 2) * v.z,
            (*this)(1, 0) * v.x + (*this)(1, 1) * v.y + (*this)(1, 2) * v.z,
            (*this)(2, 0) * v.x + (*this)(2, 1) * v.y + (*this)(2, 2) * v.z
        };
    }
    
    // Comparison
    constexpr bool operator==(const Mat3& other) const noexcept {
        for (std::size_t i = 0; i < 9; ++i) {
            if (data[i] != other.data[i]) return false;
        }
        return true;
    }
    
    constexpr bool operator!=(const Mat3& other) const noexcept { return !(*this == other); }
    
    // Matrix operations
    constexpr T determinant() const noexcept {
        return (*this)(0, 0) * ((*this)(1, 1) * (*this)(2, 2) - (*this)(2, 1) * (*this)(1, 2)) -
               (*this)(0, 1) * ((*this)(1, 0) * (*this)(2, 2) - (*this)(2, 0) * (*this)(1, 2)) +
               (*this)(0, 2) * ((*this)(1, 0) * (*this)(2, 1) - (*this)(2, 0) * (*this)(1, 1));
    }
    
    constexpr Mat3 transposed() const noexcept {
        return {
            (*this)(0, 0), (*this)(1, 0), (*this)(2, 0),
            (*this)(0, 1), (*this)(1, 1), (*this)(2, 1),
            (*this)(0, 2), (*this)(1, 2), (*this)(2, 2)
        };
    }
    
    Mat3 inversed() const noexcept {
        T det = determinant();
        if (std::abs(det) < std::numeric_limits<T>::epsilon()) {
            return {}; // Return identity if singular
        }
        
        T inv_det = T(1) / det;
        return {
            ((*this)(1, 1) * (*this)(2, 2) - (*this)(2, 1) * (*this)(1, 2)) * inv_det,
            ((*this)(2, 1) * (*this)(0, 2) - (*this)(0, 1) * (*this)(2, 2)) * inv_det,
            ((*this)(0, 1) * (*this)(1, 2) - (*this)(1, 1) * (*this)(0, 2)) * inv_det,
            ((*this)(2, 0) * (*this)(1, 2) - (*this)(1, 0) * (*this)(2, 2)) * inv_det,
            ((*this)(0, 0) * (*this)(2, 2) - (*this)(2, 0) * (*this)(0, 2)) * inv_det,
            ((*this)(1, 0) * (*this)(0, 2) - (*this)(0, 0) * (*this)(1, 2)) * inv_det,
            ((*this)(1, 0) * (*this)(2, 1) - (*this)(2, 0) * (*this)(1, 1)) * inv_det,
            ((*this)(2, 0) * (*this)(0, 1) - (*this)(0, 0) * (*this)(2, 1)) * inv_det,
            ((*this)(0, 0) * (*this)(1, 1) - (*this)(1, 0) * (*this)(0, 1)) * inv_det
        };
    }
    
    // Static constructors
    static constexpr Mat3 identity() noexcept { return {}; }
    
    static constexpr Mat3 scaling(T sx, T sy, T sz) noexcept {
        return {sx, 0, 0, 0, sy, 0, 0, 0, sz};
    }
    
    static constexpr Mat3 scaling(const Vec3<T>& scale) noexcept {
        return scaling(scale.x, scale.y, scale.z);
    }
};

template<typename T>
struct Mat4 {
    std::array<T, 16> data; // Column-major storage
    
    constexpr Mat4() noexcept : data{} {
        // Identity matrix
        data[0] = data[5] = data[10] = data[15] = T(1);
    }
    
    constexpr Mat4(T m00, T m01, T m02, T m03,
                   T m10, T m11, T m12, T m13,
                   T m20, T m21, T m22, T m23,
                   T m30, T m31, T m32, T m33) noexcept
        : data{m00, m10, m20, m30,  // Column 0
               m01, m11, m21, m31,  // Column 1
               m02, m12, m22, m32,  // Column 2
               m03, m13, m23, m33} {} // Column 3
    
    // Element access (row, column)
    constexpr T& operator()(std::size_t row, std::size_t col) noexcept { return data[col * 4 + row]; }
    constexpr const T& operator()(std::size_t row, std::size_t col) const noexcept { return data[col * 4 + row]; }
    
    // Column access
    constexpr Vec4<T> column(std::size_t col) const noexcept {
        return {data[col * 4], data[col * 4 + 1], data[col * 4 + 2], data[col * 4 + 3]};
    }
    
    constexpr void set_column(std::size_t col, const Vec4<T>& v) noexcept {
        data[col * 4] = v.x;
        data[col * 4 + 1] = v.y;
        data[col * 4 + 2] = v.z;
        data[col * 4 + 3] = v.w;
    }
    
    // Row access
    constexpr Vec4<T> row(std::size_t row) const noexcept {
        return {data[row], data[4 + row], data[8 + row], data[12 + row]};
    }
    
    // Arithmetic operators
    constexpr Mat4 operator+(const Mat4& other) const noexcept {
        Mat4 result;
        for (std::size_t i = 0; i < 16; ++i) {
            result.data[i] = data[i] + other.data[i];
        }
        return result;
    }
    
    constexpr Mat4 operator-(const Mat4& other) const noexcept {
        Mat4 result;
        for (std::size_t i = 0; i < 16; ++i) {
            result.data[i] = data[i] - other.data[i];
        }
        return result;
    }
    
    constexpr Mat4 operator*(T scalar) const noexcept {
        Mat4 result;
        for (std::size_t i = 0; i < 16; ++i) {
            result.data[i] = data[i] * scalar;
        }
        return result;
    }
    
    constexpr Mat4 operator*(const Mat4& other) const noexcept {
        Mat4 result;
        for (std::size_t i = 0; i < 4; ++i) {
            for (std::size_t j = 0; j < 4; ++j) {
                result(i, j) = 0;
                for (std::size_t k = 0; k < 4; ++k) {
                    result(i, j) += (*this)(i, k) * other(k, j);
                }
            }
        }
        return result;
    }
    
    constexpr Vec4<T> operator*(const Vec4<T>& v) const noexcept {
        return {
            (*this)(0, 0) * v.x + (*this)(0, 1) * v.y + (*this)(0, 2) * v.z + (*this)(0, 3) * v.w,
            (*this)(1, 0) * v.x + (*this)(1, 1) * v.y + (*this)(1, 2) * v.z + (*this)(1, 3) * v.w,
            (*this)(2, 0) * v.x + (*this)(2, 1) * v.y + (*this)(2, 2) * v.z + (*this)(2, 3) * v.w,
            (*this)(3, 0) * v.x + (*this)(3, 1) * v.y + (*this)(3, 2) * v.z + (*this)(3, 3) * v.w
        };
    }
    
    // Comparison
    constexpr bool operator==(const Mat4& other) const noexcept {
        for (std::size_t i = 0; i < 16; ++i) {
            if (data[i] != other.data[i]) return false;
        }
        return true;
    }
    
    constexpr bool operator!=(const Mat4& other) const noexcept { return !(*this == other); }
    
    // Matrix operations
    T determinant() const noexcept {
        T a = (*this)(0, 0), b = (*this)(0, 1), c = (*this)(0, 2), d = (*this)(0, 3);
        T e = (*this)(1, 0), f = (*this)(1, 1), g = (*this)(1, 2), h = (*this)(1, 3);
        T i = (*this)(2, 0), j = (*this)(2, 1), k = (*this)(2, 2), l = (*this)(2, 3);
        T m = (*this)(3, 0), n = (*this)(3, 1), o = (*this)(3, 2), p = (*this)(3, 3);
        
        return a * (f * (k * p - l * o) - g * (j * p - l * n) + h * (j * o - k * n)) -
               b * (e * (k * p - l * o) - g * (i * p - l * m) + h * (i * o - k * m)) +
               c * (e * (j * p - l * n) - f * (i * p - l * m) + h * (i * n - j * m)) -
               d * (e * (j * o - k * n) - f * (i * o - k * m) + g * (i * n - j * m));
    }
    
    constexpr Mat4 transposed() const noexcept {
        return {
            (*this)(0, 0), (*this)(1, 0), (*this)(2, 0), (*this)(3, 0),
            (*this)(0, 1), (*this)(1, 1), (*this)(2, 1), (*this)(3, 1),
            (*this)(0, 2), (*this)(1, 2), (*this)(2, 2), (*this)(3, 2),
            (*this)(0, 3), (*this)(1, 3), (*this)(2, 3), (*this)(3, 3)
        };
    }
    
    Mat4 inversed() const noexcept {
        T det = determinant();
        if (std::abs(det) < std::numeric_limits<T>::epsilon()) {
            return {}; // Return identity if singular
        }
        
        // Simplified inverse - for production use a more robust method
        Mat4 result = *this;
        // This is a placeholder - implement full 4x4 matrix inverse
        return result;
    }
    
    // Static constructors
    static constexpr Mat4 identity() noexcept { return {}; }
    
    static constexpr Mat4 scaling(T sx, T sy, T sz) noexcept {
        return {sx, 0, 0, 0, 0, sy, 0, 0, 0, 0, sz, 0, 0, 0, 0, 1};
    }
    
    static constexpr Mat4 scaling(const Vec3<T>& scale) noexcept {
        return scaling(scale.x, scale.y, scale.z);
    }
    
    static constexpr Mat4 translation(T tx, T ty, T tz) noexcept {
        return {1, 0, 0, tx, 0, 1, 0, ty, 0, 0, 1, tz, 0, 0, 0, 1};
    }
    
    static constexpr Mat4 translation(const Vec3<T>& translation) noexcept {
        return Mat4::translation(translation.x, translation.y, translation.z);
    }
    
    // Convert to Mat3 (upper-left 3x3)
    constexpr Mat3<T> upper_left() const noexcept {
        return {
            (*this)(0, 0), (*this)(0, 1), (*this)(0, 2),
            (*this)(1, 0), (*this)(1, 1), (*this)(1, 2),
            (*this)(2, 0), (*this)(2, 1), (*this)(2, 2)
        };
    }
};

// Type aliases
using Mat3f = Mat3<float>;
using Mat3d = Mat3<double>;
using Mat4f = Mat4<float>;
using Mat4d = Mat4<double>;

// Scalar multiplication (left side)
template<typename T>
constexpr Mat3<T> operator*(T scalar, const Mat3<T>& m) noexcept { return m * scalar; }

template<typename T>
constexpr Mat4<T> operator*(T scalar, const Mat4<T>& m) noexcept { return m * scalar; }

} // namespace cad
