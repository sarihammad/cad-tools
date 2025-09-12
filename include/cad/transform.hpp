#pragma once

#include "vec.hpp"
#include "mat.hpp"
#include "quat.hpp"
#include <span>
#include <vector>
#include <type_traits>

namespace cad {

template<typename T>
struct Transform {
    Vec3<T> translation;
    Quat<T> rotation;
    Vec3<T> scale;
    
    constexpr Transform() noexcept : translation{}, rotation{}, scale{1, 1, 1} {}
    
    constexpr Transform(const Vec3<T>& translation, const Quat<T>& rotation, const Vec3<T>& scale) noexcept
        : translation(translation), rotation(rotation), scale(scale) {}
    
    // Convert to 4x4 matrix
    Mat4<T> to_mat4() const noexcept {
        Mat4<T> scale_mat = Mat4<T>::scaling(scale);
        Mat4<T> rot_mat = rotation.to_mat4();
        Mat4<T> trans_mat = Mat4<T>::translation(translation);
        return trans_mat * rot_mat * scale_mat;
    }
    
    // Apply transform to point (includes translation)
    constexpr Vec3<T> transform_point(const Vec3<T>& point) const noexcept {
        return translation + rotation.rotate(point * scale);
    }
    
    // Apply transform to vector (excludes translation)
    constexpr Vec3<T> transform_vector(const Vec3<T>& vector) const noexcept {
        return rotation.rotate(vector * scale);
    }
    
    // Apply transform to normal (inverse transpose)
    Vec3<T> transform_normal(const Vec3<T>& normal) const noexcept {
        Mat3<T> rot_mat = rotation.to_mat3();
        Mat3<T> scale_mat = Mat3<T>::scaling(Vec3<T>{1, 1, 1} / scale);
        Mat3<T> inv_transpose = (rot_mat * scale_mat).transposed();
        return inv_transpose * normal;
    }
    
    // Compose transforms
    constexpr Transform operator*(const Transform& other) const noexcept {
        return {
            translation + rotation.rotate(other.translation * scale),
            rotation * other.rotation,
            scale * other.scale
        };
    }
    
    // Inverse transform
    Transform inversed() const noexcept {
        Quat<T> inv_rot = rotation.inversed();
        Vec3<T> inv_scale = Vec3<T>{1, 1, 1} / scale;
        Vec3<T> inv_trans = inv_rot.rotate(-translation) * inv_scale;
        return {inv_trans, inv_rot, inv_scale};
    }
    
    // Static constructors
    static constexpr Transform identity() noexcept { return {}; }
    
    static constexpr Transform translation_only(const Vec3<T>& translation) noexcept {
        return {translation, Quat<T>::identity(), Vec3<T>{1, 1, 1}};
    }
    
    static constexpr Transform rotation_only(const Quat<T>& rotation) noexcept {
        return {Vec3<T>{}, rotation, Vec3<T>{1, 1, 1}};
    }
    
    static constexpr Transform scaling_only(const Vec3<T>& scale) noexcept {
        return {Vec3<T>{}, Quat<T>::identity(), scale};
    }
};

// Transform application functions with SIMD optimizations
namespace transform {

// Apply transform to array of points (AoS - Array of Structures)
template<typename T>
void transform_points_aos(const Transform<T>& transform, std::span<Vec3<T>> points) noexcept {
    for (auto& point : points) {
        point = transform.transform_point(point);
    }
}

// Apply transform to array of vectors (AoS)
template<typename T>
void transform_vectors_aos(const Transform<T>& transform, std::span<Vec3<T>> vectors) noexcept {
    for (auto& vector : vectors) {
        vector = transform.transform_vector(vector);
    }
}

// Apply transform to array of normals (AoS)
template<typename T>
void transform_normals_aos(const Transform<T>& transform, std::span<Vec3<T>> normals) noexcept {
    for (auto& normal : normals) {
        normal = transform.transform_normal(normal);
    }
}

// Apply transform to SoA (Structure of Arrays) data
template<typename T>
void transform_points_soa(const Transform<T>& transform, 
                         std::span<T> x, std::span<T> y, std::span<T> z,
                         std::size_t count) noexcept {
    const Mat4<T> mat = transform.to_mat4();
    
    for (std::size_t i = 0; i < count; ++i) {
        Vec3<T> point{x[i], y[i], z[i]};
        Vec4<T> point4{point, 1};
        Vec4<T> transformed4 = mat * point4;
        Vec3<T> transformed = transformed4.homogeneous();
        x[i] = transformed.x;
        y[i] = transformed.y;
        z[i] = transformed.z;
    }
}

// Apply transform to SoA vectors (no translation)
template<typename T>
void transform_vectors_soa(const Transform<T>& transform,
                          std::span<T> x, std::span<T> y, std::span<T> z,
                          std::size_t count) noexcept {
    const Mat3<T> mat = transform.rotation.to_mat3();
    const Vec3<T> scale = transform.scale;
    
    for (std::size_t i = 0; i < count; ++i) {
        Vec3<T> vector{x[i] * scale.x, y[i] * scale.y, z[i] * scale.z};
        Vec3<T> transformed = mat * vector;
        x[i] = transformed.x;
        y[i] = transformed.y;
        z[i] = transformed.z;
    }
}

// SIMD-optimized versions (when available)
#ifdef CADTOOLS_SIMD_AVAILABLE
template<typename T>
void transform_points_aos_simd(const Transform<T>& transform, std::span<Vec3<T>> points) noexcept;
template<typename T>
void transform_points_soa_simd(const Transform<T>& transform,
                              std::span<T> x, std::span<T> y, std::span<T> z,
                              std::size_t count) noexcept;
#endif

} // namespace transform

// Type aliases
using Transformf = Transform<float>;
using Transformd = Transform<double>;

} // namespace cad
