#include "cad/vec.hpp"
#include <cmath>
#include <limits>

namespace cad {

// Explicit instantiations for common types
template struct Vec2<float>;
template struct Vec2<double>;
template struct Vec3<float>;
template struct Vec3<double>;
template struct Vec4<float>;
template struct Vec4<double>;

// Scalar multiplication operators
template Vec2f operator*(float, const Vec2f&);
template Vec2d operator*(double, const Vec2d&);
template Vec3f operator*(float, const Vec3f&);
template Vec3d operator*(double, const Vec3d&);
template Vec4f operator*(float, const Vec4f&);
template Vec4d operator*(double, const Vec4d&);

} // namespace cad
