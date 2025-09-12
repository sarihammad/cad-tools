#pragma once

#include <array>
#include <cmath>
#include <cstddef>
#include <type_traits>

namespace cad {

template<typename T>
struct Vec2 {
    T x, y;
    
    constexpr Vec2() noexcept : x(0), y(0) {}
    constexpr Vec2(T x, T y) noexcept : x(x), y(y) {}
    constexpr explicit Vec2(T s) noexcept : x(s), y(s) {}
    
    // Element access
    constexpr T& operator[](std::size_t i) noexcept { return (&x)[i]; }
    constexpr const T& operator[](std::size_t i) const noexcept { return (&x)[i]; }
    
    // Arithmetic operators
    constexpr Vec2 operator+(const Vec2& other) const noexcept { return {x + other.x, y + other.y}; }
    constexpr Vec2 operator-(const Vec2& other) const noexcept { return {x - other.x, y - other.y}; }
    constexpr Vec2 operator*(T scalar) const noexcept { return {x * scalar, y * scalar}; }
    constexpr Vec2 operator/(T scalar) const noexcept { return {x / scalar, y / scalar}; }
    constexpr Vec2 operator-() const noexcept { return {-x, -y}; }
    
    constexpr Vec2& operator+=(const Vec2& other) noexcept { x += other.x; y += other.y; return *this; }
    constexpr Vec2& operator-=(const Vec2& other) noexcept { x -= other.x; y -= other.y; return *this; }
    constexpr Vec2& operator*=(T scalar) noexcept { x *= scalar; y *= scalar; return *this; }
    constexpr Vec2& operator/=(T scalar) noexcept { x /= scalar; y /= scalar; return *this; }
    
    // Comparison
    constexpr bool operator==(const Vec2& other) const noexcept { return x == other.x && y == other.y; }
    constexpr bool operator!=(const Vec2& other) const noexcept { return !(*this == other); }
    
    // Vector operations
    constexpr T dot(const Vec2& other) const noexcept { return x * other.x + y * other.y; }
    constexpr T length_squared() const noexcept { return x * x + y * y; }
    
    T length() const noexcept {
        return std::sqrt(length_squared());
    }
    
    Vec2 normalized() const noexcept {
        T len = length();
        return (len > 0) ? (*this / len) : Vec2{};
    }
    
    void normalize() noexcept {
        T len = length();
        if (len > 0) {
            *this /= len;
        }
    }
    
    // Cross product (returns scalar for 2D)
    constexpr T cross(const Vec2& other) const noexcept { return x * other.y - y * other.x; }
};

template<typename T>
struct Vec3 {
    T x, y, z;
    
    constexpr Vec3() noexcept : x(0), y(0), z(0) {}
    constexpr Vec3(T x, T y, T z) noexcept : x(x), y(y), z(z) {}
    constexpr explicit Vec3(T s) noexcept : x(s), y(s), z(s) {}
    
    // Element access
    constexpr T& operator[](std::size_t i) noexcept { return (&x)[i]; }
    constexpr const T& operator[](std::size_t i) const noexcept { return (&x)[i]; }
    
    // Arithmetic operators
    constexpr Vec3 operator+(const Vec3& other) const noexcept { return {x + other.x, y + other.y, z + other.z}; }
    constexpr Vec3 operator-(const Vec3& other) const noexcept { return {x - other.x, y - other.y, z - other.z}; }
    constexpr Vec3 operator*(T scalar) const noexcept { return {x * scalar, y * scalar, z * scalar}; }
    constexpr Vec3 operator/(T scalar) const noexcept { return {x / scalar, y / scalar, z / scalar}; }
    constexpr Vec3 operator*(const Vec3& other) const noexcept { return {x * other.x, y * other.y, z * other.z}; }
    constexpr Vec3 operator/(const Vec3& other) const noexcept { return {x / other.x, y / other.y, z / other.z}; }
    constexpr Vec3 operator-() const noexcept { return {-x, -y, -z}; }
    
    constexpr Vec3& operator+=(const Vec3& other) noexcept { x += other.x; y += other.y; z += other.z; return *this; }
    constexpr Vec3& operator-=(const Vec3& other) noexcept { x -= other.x; y -= other.y; z -= other.z; return *this; }
    constexpr Vec3& operator*=(T scalar) noexcept { x *= scalar; y *= scalar; z *= scalar; return *this; }
    constexpr Vec3& operator/=(T scalar) noexcept { x /= scalar; y /= scalar; z /= scalar; return *this; }
    constexpr Vec3& operator*=(const Vec3& other) noexcept { x *= other.x; y *= other.y; z *= other.z; return *this; }
    constexpr Vec3& operator/=(const Vec3& other) noexcept { x /= other.x; y /= other.y; z /= other.z; return *this; }
    
    // Comparison
    constexpr bool operator==(const Vec3& other) const noexcept { return x == other.x && y == other.y && z == other.z; }
    constexpr bool operator!=(const Vec3& other) const noexcept { return !(*this == other); }
    
    // Vector operations
    constexpr T dot(const Vec3& other) const noexcept { return x * other.x + y * other.y + z * other.z; }
    constexpr T length_squared() const noexcept { return x * x + y * y + z * z; }
    
    T length() const noexcept {
        return std::sqrt(length_squared());
    }
    
    Vec3 normalized() const noexcept {
        T len = length();
        return (len > 0) ? (*this / len) : Vec3{};
    }
    
    void normalize() noexcept {
        T len = length();
        if (len > 0) {
            *this /= len;
        }
    }
    
    constexpr Vec3 cross(const Vec3& other) const noexcept {
        return {
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        };
    }
};

template<typename T>
struct Vec4 {
    T x, y, z, w;
    
    constexpr Vec4() noexcept : x(0), y(0), z(0), w(0) {}
    constexpr Vec4(T x, T y, T z, T w) noexcept : x(x), y(y), z(z), w(w) {}
    constexpr Vec4(const Vec3<T>& v, T w) noexcept : x(v.x), y(v.y), z(v.z), w(w) {}
    constexpr explicit Vec4(T s) noexcept : x(s), y(s), z(s), w(s) {}
    
    // Element access
    constexpr T& operator[](std::size_t i) noexcept { return (&x)[i]; }
    constexpr const T& operator[](std::size_t i) const noexcept { return (&x)[i]; }
    
    // Arithmetic operators
    constexpr Vec4 operator+(const Vec4& other) const noexcept { return {x + other.x, y + other.y, z + other.z, w + other.w}; }
    constexpr Vec4 operator-(const Vec4& other) const noexcept { return {x - other.x, y - other.y, z - other.z, w - other.w}; }
    constexpr Vec4 operator*(T scalar) const noexcept { return {x * scalar, y * scalar, z * scalar, w * scalar}; }
    constexpr Vec4 operator/(T scalar) const noexcept { return {x / scalar, y / scalar, z / scalar, w / scalar}; }
    constexpr Vec4 operator-() const noexcept { return {-x, -y, -z, -w}; }
    
    constexpr Vec4& operator+=(const Vec4& other) noexcept { x += other.x; y += other.y; z += other.z; w += other.w; return *this; }
    constexpr Vec4& operator-=(const Vec4& other) noexcept { x -= other.x; y -= other.y; z -= other.z; w -= other.w; return *this; }
    constexpr Vec4& operator*=(T scalar) noexcept { x *= scalar; y *= scalar; z *= scalar; w *= scalar; return *this; }
    constexpr Vec4& operator/=(T scalar) noexcept { x /= scalar; y /= scalar; z /= scalar; w /= scalar; return *this; }
    
    // Comparison
    constexpr bool operator==(const Vec4& other) const noexcept { return x == other.x && y == other.y && z == other.z && w == other.w; }
    constexpr bool operator!=(const Vec4& other) const noexcept { return !(*this == other); }
    
    // Vector operations
    constexpr T dot(const Vec4& other) const noexcept { return x * other.x + y * other.y + z * other.z + w * other.w; }
    constexpr T length_squared() const noexcept { return x * x + y * y + z * z + w * w; }
    
    T length() const noexcept {
        return std::sqrt(length_squared());
    }
    
    Vec4 normalized() const noexcept {
        T len = length();
        return (len > 0) ? (*this / len) : Vec4{};
    }
    
    void normalize() noexcept {
        T len = length();
        if (len > 0) {
            *this /= len;
        }
    }
    
    // Convert to Vec3 (homogeneous division)
    constexpr Vec3<T> xyz() const noexcept { return {x, y, z}; }
    Vec3<T> homogeneous() const noexcept {
        return (w != 0) ? Vec3<T>{x / w, y / w, z / w} : Vec3<T>{x, y, z};
    }
};

// Type aliases
using Vec2f = Vec2<float>;
using Vec2d = Vec2<double>;
using Vec3f = Vec3<float>;
using Vec3d = Vec3<double>;
using Vec4f = Vec4<float>;
using Vec4d = Vec4<double>;

// Scalar multiplication (left side)
template<typename T>
constexpr Vec2<T> operator*(T scalar, const Vec2<T>& v) noexcept { return v * scalar; }

template<typename T>
constexpr Vec3<T> operator*(T scalar, const Vec3<T>& v) noexcept { return v * scalar; }

template<typename T>
constexpr Vec4<T> operator*(T scalar, const Vec4<T>& v) noexcept { return v * scalar; }

} // namespace cad
