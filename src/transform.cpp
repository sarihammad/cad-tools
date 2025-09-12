#include "cad/transform.hpp"
#include "cad/simd.hpp"

namespace cad {

// Explicit instantiations for common types
template struct Transform<float>;
template struct Transform<double>;

namespace transform {

// Explicit instantiations for transform functions
template void transform_points_aos<float>(const Transform<float>&, std::span<Vec3<float>>);
template void transform_vectors_aos<float>(const Transform<float>&, std::span<Vec3<float>>);
template void transform_normals_aos<float>(const Transform<float>&, std::span<Vec3<float>>);
template void transform_points_soa<float>(const Transform<float>&, std::span<float>, std::span<float>, std::span<float>, std::size_t);
template void transform_vectors_soa<float>(const Transform<float>&, std::span<float>, std::span<float>, std::span<float>, std::size_t);

template void transform_points_aos<double>(const Transform<double>&, std::span<Vec3<double>>);
template void transform_vectors_aos<double>(const Transform<double>&, std::span<Vec3<double>>);
template void transform_normals_aos<double>(const Transform<double>&, std::span<Vec3<double>>);
template void transform_points_soa<double>(const Transform<double>&, std::span<double>, std::span<double>, std::span<double>, std::size_t);
template void transform_vectors_soa<double>(const Transform<double>&, std::span<double>, std::span<double>, std::span<double>, std::size_t);

} // namespace transform

} // namespace cad
