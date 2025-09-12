#include "cad/aabb.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

namespace cad {

// Explicit instantiations for common types
template struct AABB<float>;
template struct AABB<double>;

// Utility function instantiations
template AABB<float> aabb_from_points<float>(std::span<const Vec3<float>>);
template AABB<double> aabb_from_points<double>(std::span<const Vec3<double>>);
template AABB<float> aabb_from_points<float>(const Vec3<float>*, std::size_t);
template AABB<double> aabb_from_points<double>(const Vec3<double>*, std::size_t);

} // namespace cad
