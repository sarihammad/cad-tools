#include "cad/mat.hpp"
#include <cmath>
#include <limits>

namespace cad {

// Explicit instantiations for common types
template struct Mat3<float>;
template struct Mat3<double>;
template struct Mat4<float>;
template struct Mat4<double>;

// Scalar multiplication operators
template Mat3f operator*(float, const Mat3f&);
template Mat3d operator*(double, const Mat3d&);
template Mat4f operator*(float, const Mat4f&);
template Mat4d operator*(double, const Mat4d&);

} // namespace cad
