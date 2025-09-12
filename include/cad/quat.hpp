#pragma once

#include "vec.hpp"
#include "mat.hpp"
#include <cmath>
#include <type_traits>

namespace cad {

template<typename T>
struct Quat {
    T x, y, z, w;
    
    constexpr Quat() noexcept : x(0), y(0), z(0), w(1) {}
    constexpr Quat(T x, T y, T z, T w) noexcept : x(x), y(y), z(z), w(w) {}
    Quat(const Vec3<T>& axis, T angle) noexcept {
        T half_angle = angle * T(0.5);
        T s = std::sin(half_angle);
        T c = std::cos(half_angle);
        Vec3<T> normalized_axis = axis.normalized();
        x = normalized_axis.x * s;
        y = normalized_axis.y * s;
        z = normalized_axis.z * s;
        w = c;
    }
    
    // Arithmetic operators
    constexpr Quat operator+(const Quat& other) const noexcept { return {x + other.x, y + other.y, z + other.z, w + other.w}; }
    constexpr Quat operator-(const Quat& other) const noexcept { return {x - other.x, y - other.y, z - other.z, w - other.w}; }
    constexpr Quat operator*(T scalar) const noexcept { return {x * scalar, y * scalar, z * scalar, w * scalar}; }
    constexpr Quat operator-() const noexcept { return {-x, -y, -z, -w}; }
    
    constexpr Quat& operator+=(const Quat& other) noexcept { x += other.x; y += other.y; z += other.z; w += other.w; return *this; }
    constexpr Quat& operator-=(const Quat& other) noexcept { x -= other.x; y -= other.y; z -= other.z; w -= other.w; return *this; }
    constexpr Quat& operator*=(T scalar) noexcept { x *= scalar; y *= scalar; z *= scalar; w *= scalar; return *this; }
    
    // Comparison
    constexpr bool operator==(const Quat& other) const noexcept { return x == other.x && y == other.y && z == other.z && w == other.w; }
    constexpr bool operator!=(const Quat& other) const noexcept { return !(*this == other); }
    
    // Quaternion operations
    constexpr T dot(const Quat& other) const noexcept { return x * other.x + y * other.y + z * other.z + w * other.w; }
    constexpr T length_squared() const noexcept { return x * x + y * y + z * z + w * w; }
    
    T length() const noexcept {
        return std::sqrt(length_squared());
    }
    
    Quat normalized() const noexcept {
        T len = length();
        return (len > 0) ? (*this * (T(1) / len)) : Quat{};
    }
    
    void normalize() noexcept {
        T len = length();
        if (len > 0) {
            *this *= (T(1) / len);
        }
    }
    
    constexpr Quat conjugated() const noexcept { return {-x, -y, -z, w}; }
    Quat inversed() const noexcept { return conjugated() * (T(1) / length_squared()); }
    
    // Quaternion multiplication (composition of rotations)
    constexpr Quat operator*(const Quat& other) const noexcept {
        return {
            w * other.x + x * other.w + y * other.z - z * other.y,
            w * other.y - x * other.z + y * other.w + z * other.x,
            w * other.z + x * other.y - y * other.x + z * other.w,
            w * other.w - x * other.x - y * other.y - z * other.z
        };
    }
    
    // Rotate vector
    constexpr Vec3<T> rotate(const Vec3<T>& v) const noexcept {
        Quat qv{v.x, v.y, v.z, 0};
        Quat result = (*this) * qv * conjugated();
        return {result.x, result.y, result.z};
    }
    
    // Convert to axis-angle
    std::pair<Vec3<T>, T> to_axis_angle() const noexcept {
        T len = std::sqrt(x * x + y * y + z * z);
        if (len < std::numeric_limits<T>::epsilon()) {
            return {Vec3<T>{1, 0, 0}, 0}; // Default axis for zero rotation
        }
        
        Vec3<T> axis{x / len, y / len, z / len};
        T angle = 2 * std::acos(w);
        return {axis, angle};
    }
    
    // Convert to rotation matrix (3x3)
    Mat3<T> to_mat3() const noexcept {
        T xx = x * x, yy = y * y, zz = z * z;
        T xy = x * y, xz = x * z, yz = y * z;
        T wx = w * x, wy = w * y, wz = w * z;
        
        return {
            1 - 2 * (yy + zz), 2 * (xy - wz), 2 * (xz + wy),
            2 * (xy + wz), 1 - 2 * (xx + zz), 2 * (yz - wx),
            2 * (xz - wy), 2 * (yz + wx), 1 - 2 * (xx + yy)
        };
    }
    
    // Convert to rotation matrix (4x4)
    Mat4<T> to_mat4() const noexcept {
        Mat3<T> m3 = to_mat3();
        return {
            m3(0, 0), m3(0, 1), m3(0, 2), 0,
            m3(1, 0), m3(1, 1), m3(1, 2), 0,
            m3(2, 0), m3(2, 1), m3(2, 2), 0,
            0, 0, 0, 1
        };
    }
    
    // Static constructors
    static constexpr Quat identity() noexcept { return {0, 0, 0, 1}; }
    
    static Quat from_axis_angle(const Vec3<T>& axis, T angle) noexcept {
        return Quat{axis, angle};
    }
    
    static Quat from_mat3(const Mat3<T>& m) noexcept {
        T trace = m(0, 0) + m(1, 1) + m(2, 2);
        if (trace > 0) {
            T s = std::sqrt(trace + 1) * 2;
            return {
                (m(2, 1) - m(1, 2)) / s,
                (m(0, 2) - m(2, 0)) / s,
                (m(1, 0) - m(0, 1)) / s,
                s / 4
            };
        } else if (m(0, 0) > m(1, 1) && m(0, 0) > m(2, 2)) {
            T s = std::sqrt(1 + m(0, 0) - m(1, 1) - m(2, 2)) * 2;
            return {
                s / 4,
                (m(0, 1) + m(1, 0)) / s,
                (m(0, 2) + m(2, 0)) / s,
                (m(2, 1) - m(1, 2)) / s
            };
        } else if (m(1, 1) > m(2, 2)) {
            T s = std::sqrt(1 + m(1, 1) - m(0, 0) - m(2, 2)) * 2;
            return {
                (m(0, 1) + m(1, 0)) / s,
                s / 4,
                (m(1, 2) + m(2, 1)) / s,
                (m(0, 2) - m(2, 0)) / s
            };
        } else {
            T s = std::sqrt(1 + m(2, 2) - m(0, 0) - m(1, 1)) * 2;
            return {
                (m(0, 2) + m(2, 0)) / s,
                (m(1, 2) + m(2, 1)) / s,
                s / 4,
                (m(1, 0) - m(0, 1)) / s
            };
        }
    }
    
    static Quat from_mat4(const Mat4<T>& m) noexcept {
        return from_mat3(m.upper_left());
    }
    
    // Spherical linear interpolation
    static Quat slerp(const Quat& a, const Quat& b, T t) noexcept {
        T dot_product = a.dot(b);
        
        // If the dot product is negative, slerp won't take the shorter path
        Quat b_quat = (dot_product < 0) ? -b : b;
        dot_product = std::abs(dot_product);
        
        if (dot_product > 0.9995) {
            // Linear interpolation for very close quaternions
            return (a + (b_quat - a) * t).normalized();
        }
        
        T theta_0 = std::acos(dot_product);
        T sin_theta_0 = std::sin(theta_0);
        T theta = theta_0 * t;
        T sin_theta = std::sin(theta);
        
        T s0 = std::cos(theta) - dot_product * sin_theta / sin_theta_0;
        T s1 = sin_theta / sin_theta_0;
        
        return a * s0 + b_quat * s1;
    }
};

// Type aliases
using Quatf = Quat<float>;
using Quatd = Quat<double>;

// Scalar multiplication (left side)
template<typename T>
constexpr Quat<T> operator*(T scalar, const Quat<T>& q) noexcept { return q * scalar; }

} // namespace cad
