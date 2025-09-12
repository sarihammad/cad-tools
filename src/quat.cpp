#include "cad/quat.hpp"
#include <cmath>
#include <limits>

namespace cad {

// Explicit instantiations for common types
template struct Quat<float>;
template struct Quat<double>;

// Scalar multiplication operators
template Quatf operator*(float, const Quatf&);
template Quatd operator*(double, const Quatd&);

} // namespace cad
