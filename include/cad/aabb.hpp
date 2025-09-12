#pragma once

#include "vec.hpp"
#include "mat.hpp"
#include <algorithm>
#include <limits>
#include <span>
#include <array>

// Forward declaration
namespace cad {
    template<typename T>
    struct Transform;
}

namespace cad {

template<typename T>
struct AABB {
    Vec3<T> min, max;
    
    constexpr AABB() noexcept 
        : min{std::numeric_limits<T>::max()}, 
          max{std::numeric_limits<T>::lowest()} {}
    
    constexpr AABB(const Vec3<T>& min, const Vec3<T>& max) noexcept : min(min), max(max) {}
    
    constexpr AABB(const Vec3<T>& point) noexcept : min(point), max(point) {}
    
    // Check if AABB is valid (not empty)
    constexpr bool is_valid() const noexcept {
        return min.x <= max.x && min.y <= max.y && min.z <= max.z;
    }
    
    // Get center point
    constexpr Vec3<T> center() const noexcept {
        return (min + max) * T(0.5);
    }
    
    // Get size (extents)
    constexpr Vec3<T> size() const noexcept {
        return max - min;
    }
    
    // Get half extents
    constexpr Vec3<T> half_extents() const noexcept {
        return size() * T(0.5);
    }
    
    // Get volume
    constexpr T volume() const noexcept {
        if (!is_valid()) return T(0);
        Vec3<T> s = size();
        return s.x * s.y * s.z;
    }
    
    // Expand AABB to include a point
    constexpr void expand(const Vec3<T>& point) noexcept {
        min.x = std::min(min.x, point.x);
        min.y = std::min(min.y, point.y);
        min.z = std::min(min.z, point.z);
        max.x = std::max(max.x, point.x);
        max.y = std::max(max.y, point.y);
        max.z = std::max(max.z, point.z);
    }
    
    // Expand AABB to include another AABB
    constexpr void expand(const AABB& other) noexcept {
        if (other.is_valid()) {
            expand(other.min);
            expand(other.max);
        }
    }
    
    // Check if point is inside AABB
    constexpr bool contains(const Vec3<T>& point) const noexcept {
        return point.x >= min.x && point.x <= max.x &&
               point.y >= min.y && point.y <= max.y &&
               point.z >= min.z && point.z <= max.z;
    }
    
    // Check if AABB contains another AABB
    constexpr bool contains(const AABB& other) const noexcept {
        return other.min.x >= min.x && other.max.x <= max.x &&
               other.min.y >= min.y && other.max.y <= max.y &&
               other.min.z >= min.z && other.max.z <= max.z;
    }
    
    // Check if AABB intersects with another AABB
    constexpr bool intersects(const AABB& other) const noexcept {
        return min.x <= other.max.x && max.x >= other.min.x &&
               min.y <= other.max.y && max.y >= other.min.y &&
               min.z <= other.max.z && max.z >= other.min.z;
    }
    
    // Get intersection AABB
    constexpr AABB intersection(const AABB& other) const noexcept {
        if (!intersects(other)) {
            return {}; // Return empty AABB
        }
        
        return {
            {std::max(min.x, other.min.x), std::max(min.y, other.min.y), std::max(min.z, other.min.z)},
            {std::min(max.x, other.max.x), std::min(max.y, other.max.y), std::min(max.z, other.max.z)}
        };
    }
    
    // Get union AABB
    constexpr AABB union_with(const AABB& other) const noexcept {
        if (!is_valid()) return other;
        if (!other.is_valid()) return *this;
        
        AABB result = *this;
        result.expand(other);
        return result;
    }
    
    // Transform AABB by matrix
    AABB transformed(const Mat4<T>& matrix) const noexcept {
        if (!is_valid()) return {};
        
        // Transform all 8 corners of the AABB
        Vec3<T> corners[8] = {
            {min.x, min.y, min.z},
            {max.x, min.y, min.z},
            {min.x, max.y, min.z},
            {max.x, max.y, min.z},
            {min.x, min.y, max.z},
            {max.x, min.y, max.z},
            {min.x, max.y, max.z},
            {max.x, max.y, max.z}
        };
        
        AABB result;
        for (const auto& corner : corners) {
            Vec4<T> transformed = matrix * Vec4<T>{corner, 1};
            Vec3<T> point = transformed.homogeneous();
            result.expand(point);
        }
        
        return result;
    }
    
    // Transform AABB by transform - implemented in aabb.cpp
    template<typename U>
    AABB transformed(const Transform<U>& transform) const noexcept {
        return transformed(transform.to_mat4());
    }
    
    // Get corner points
    constexpr std::array<Vec3<T>, 8> corners() const noexcept {
        return {
            Vec3<T>{min.x, min.y, min.z},
            Vec3<T>{max.x, min.y, min.z},
            Vec3<T>{min.x, max.y, min.z},
            Vec3<T>{max.x, max.y, min.z},
            Vec3<T>{min.x, min.y, max.z},
            Vec3<T>{max.x, min.y, max.z},
            Vec3<T>{min.x, max.y, max.z},
            Vec3<T>{max.x, max.y, max.z}
        };
    }
    
    // Get face centers
    constexpr std::array<Vec3<T>, 6> face_centers() const noexcept {
        Vec3<T> c = center();
        Vec3<T> h = half_extents();
        return {
            Vec3<T>{c.x - h.x, c.y, c.z}, // Left
            Vec3<T>{c.x + h.x, c.y, c.z}, // Right
            Vec3<T>{c.x, c.y - h.y, c.z}, // Bottom
            Vec3<T>{c.x, c.y + h.y, c.z}, // Top
            Vec3<T>{c.x, c.y, c.z - h.z}, // Back
            Vec3<T>{c.x, c.y, c.z + h.z}  // Front
        };
    }
    
    // Distance to point
    T distance_to_point(const Vec3<T>& point) const noexcept {
        if (!is_valid()) return std::numeric_limits<T>::max();
        
        Vec3<T> closest = {
            std::clamp(point.x, min.x, max.x),
            std::clamp(point.y, min.y, max.y),
            std::clamp(point.z, min.z, max.z)
        };
        
        return (point - closest).length();
    }
    
    // Distance to AABB
    T distance_to_aabb(const AABB& other) const noexcept {
        if (!is_valid() || !other.is_valid()) return std::numeric_limits<T>::max();
        if (intersects(other)) return T(0);
        
        T dx = std::max({T(0), min.x - other.max.x, other.min.x - max.x});
        T dy = std::max({T(0), min.y - other.max.y, other.min.y - max.y});
        T dz = std::max({T(0), min.z - other.max.z, other.min.z - max.z});
        
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }
    
    // Comparison
    constexpr bool operator==(const AABB& other) const noexcept {
        return min == other.min && max == other.max;
    }
    
    constexpr bool operator!=(const AABB& other) const noexcept {
        return !(*this == other);
    }
};

// Type aliases
using AABBf = AABB<float>;
using AABBd = AABB<double>;

// Utility functions
template<typename T>
AABB<T> aabb_from_points(std::span<const Vec3<T>> points) noexcept {
    AABB<T> result;
    for (const auto& point : points) {
        result.expand(point);
    }
    return result;
}

template<typename T>
AABB<T> aabb_from_points(const Vec3<T>* points, std::size_t count) noexcept {
    AABB<T> result;
    for (std::size_t i = 0; i < count; ++i) {
        result.expand(points[i]);
    }
    return result;
}

} // namespace cad
