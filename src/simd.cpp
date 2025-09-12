#include "cad/simd.hpp"
#include <cstring>

#ifdef __SSE2__
#include <emmintrin.h>
#endif

#ifdef __AVX__
#include <immintrin.h>
#endif

namespace cad {
namespace simd {

SIMDCapabilities detect_capabilities() noexcept {
    SIMDCapabilities caps;
    
#ifdef __SSE2__
    caps.sse2 = true;
#endif

#ifdef __SSE3__
    caps.sse3 = true;
#endif

#ifdef __SSE4_1__
    caps.sse4_1 = true;
#endif

#ifdef __AVX__
    caps.avx = true;
#endif

#ifdef __AVX2__
    caps.avx2 = true;
#endif

#ifdef __FMA__
    caps.fma = true;
#endif

    return caps;
}

// SSE2 implementations
#ifdef __SSE2__

template<>
__m128 ops::load<float>(const float* ptr) noexcept {
    return _mm_load_ps(ptr);
}

template<>
void ops::store<float>(float* ptr, __m128 vec) noexcept {
    _mm_store_ps(ptr, vec);
}

template<>
__m128 ops::add<float>(__m128 a, __m128 b) noexcept {
    return _mm_add_ps(a, b);
}

template<>
__m128 ops::sub<float>(__m128 a, __m128 b) noexcept {
    return _mm_sub_ps(a, b);
}

template<>
__m128 ops::mul<float>(__m128 a, __m128 b) noexcept {
    return _mm_mul_ps(a, b);
}

template<>
__m128 ops::mul_scalar<float>(__m128 vec, float scalar) noexcept {
    __m128 scalar_vec = _mm_set1_ps(scalar);
    return _mm_mul_ps(vec, scalar_vec);
}

template<>
__m128d ops::load<double>(const double* ptr) noexcept {
    return _mm_load_pd(ptr);
}

template<>
void ops::store<double>(double* ptr, __m128d vec) noexcept {
    _mm_store_pd(ptr, vec);
}

template<>
__m128d ops::add<double>(__m128d a, __m128d b) noexcept {
    return _mm_add_pd(a, b);
}

template<>
__m128d ops::sub<double>(__m128d a, __m128d b) noexcept {
    return _mm_sub_pd(a, b);
}

template<>
__m128d ops::mul<double>(__m128d a, __m128d b) noexcept {
    return _mm_mul_pd(a, b);
}

template<>
__m128d ops::mul_scalar<double>(__m128d vec, double scalar) noexcept {
    __m128d scalar_vec = _mm_set1_pd(scalar);
    return _mm_mul_pd(vec, scalar_vec);
}

#endif // __SSE2__

// AVX implementations
#ifdef __AVX__

template<>
__m256 ops::load<float>(const float* ptr) noexcept {
    return _mm256_load_ps(ptr);
}

template<>
void ops::store<float>(float* ptr, __m256 vec) noexcept {
    _mm256_store_ps(ptr, vec);
}

template<>
__m256 ops::add<float>(__m256 a, __m256 b) noexcept {
    return _mm256_add_ps(a, b);
}

template<>
__m256 ops::sub<float>(__m256 a, __m256 b) noexcept {
    return _mm256_sub_ps(a, b);
}

template<>
__m256 ops::mul<float>(__m256 a, __m256 b) noexcept {
    return _mm256_mul_ps(a, b);
}

template<>
__m256 ops::mul_scalar<float>(__m256 vec, float scalar) noexcept {
    __m256 scalar_vec = _mm256_set1_ps(scalar);
    return _mm256_mul_ps(vec, scalar_vec);
}

template<>
__m256d ops::load<double>(const double* ptr) noexcept {
    return _mm256_load_pd(ptr);
}

template<>
void ops::store<double>(double* ptr, __m256d vec) noexcept {
    _mm256_store_pd(ptr, vec);
}

template<>
__m256d ops::add<double>(__m256d a, __m256d b) noexcept {
    return _mm256_add_pd(a, b);
}

template<>
__m256d ops::sub<double>(__m256d a, __m256d b) noexcept {
    return _mm256_sub_pd(a, b);
}

template<>
__m256d ops::mul<double>(__m256d a, __m256d b) noexcept {
    return _mm256_mul_pd(a, b);
}

template<>
__m256d ops::mul_scalar<double>(__m256d vec, double scalar) noexcept {
    __m256d scalar_vec = _mm256_set1_pd(scalar);
    return _mm256_mul_pd(vec, scalar_vec);
}

#endif // __AVX__

// SIMD implementations
#ifdef CADTOOLS_SIMD_AVAILABLE

template<typename T>
void vector_add_simd(const T* a, const T* b, T* result, std::size_t count) noexcept {
    constexpr std::size_t vector_size = SIMDTraits<T>::vector_size;
    std::size_t simd_count = count / vector_size;
    std::size_t remainder = count % vector_size;
    
    for (std::size_t i = 0; i < simd_count; ++i) {
        auto va = ops::load<T>(a + i * vector_size);
        auto vb = ops::load<T>(b + i * vector_size);
        auto vr = ops::add<T>(va, vb);
        ops::store<T>(result + i * vector_size, vr);
    }
    
    // Handle remainder
    for (std::size_t i = simd_count * vector_size; i < count; ++i) {
        result[i] = a[i] + b[i];
    }
}

template<typename T>
void vector_mul_simd(const T* a, const T* b, T* result, std::size_t count) noexcept {
    constexpr std::size_t vector_size = SIMDTraits<T>::vector_size;
    std::size_t simd_count = count / vector_size;
    std::size_t remainder = count % vector_size;
    
    for (std::size_t i = 0; i < simd_count; ++i) {
        auto va = ops::load<T>(a + i * vector_size);
        auto vb = ops::load<T>(b + i * vector_size);
        auto vr = ops::mul<T>(va, vb);
        ops::store<T>(result + i * vector_size, vr);
    }
    
    // Handle remainder
    for (std::size_t i = simd_count * vector_size; i < count; ++i) {
        result[i] = a[i] * b[i];
    }
}

template<typename T>
void vector_mul_scalar_simd(const T* a, T scalar, T* result, std::size_t count) noexcept {
    constexpr std::size_t vector_size = SIMDTraits<T>::vector_size;
    std::size_t simd_count = count / vector_size;
    std::size_t remainder = count % vector_size;
    
    for (std::size_t i = 0; i < simd_count; ++i) {
        auto va = ops::load<T>(a + i * vector_size);
        auto vr = ops::mul_scalar<T>(va, scalar);
        ops::store<T>(result + i * vector_size, vr);
    }
    
    // Handle remainder
    for (std::size_t i = simd_count * vector_size; i < count; ++i) {
        result[i] = a[i] * scalar;
    }
}

// Explicit instantiations
template void vector_add_simd<float>(const float*, const float*, float*, std::size_t);
template void vector_mul_simd<float>(const float*, const float*, float*, std::size_t);
template void vector_mul_scalar_simd<float>(const float*, float, float*, std::size_t);

template void vector_add_simd<double>(const double*, const double*, double*, std::size_t);
template void vector_mul_simd<double>(const double*, const double*, double*, std::size_t);
template void vector_mul_scalar_simd<double>(const double*, double, double*, std::size_t);

#endif // CADTOOLS_SIMD_AVAILABLE

} // namespace simd
} // namespace cad
