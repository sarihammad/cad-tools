#pragma once

#include <type_traits>
#include <cstdint>

namespace cad {
namespace simd {

// SIMD detection and capabilities
struct SIMDCapabilities {
    bool sse2 = false;
    bool sse3 = false;
    bool sse4_1 = false;
    bool avx = false;
    bool avx2 = false;
    bool fma = false;
};

// Detect SIMD capabilities at runtime
SIMDCapabilities detect_capabilities() noexcept;

// SIMD traits for different data types
template<typename T>
struct SIMDTraits {
    static constexpr bool supported = false;
    static constexpr std::size_t vector_size = 1;
    using vector_type = T;
};

// SSE2 specializations
#ifdef __SSE2__
template<>
struct SIMDTraits<float> {
    static constexpr bool supported = true;
    static constexpr std::size_t vector_size = 4;
    using vector_type = __m128;
};

template<>
struct SIMDTraits<double> {
    static constexpr bool supported = true;
    static constexpr std::size_t vector_size = 2;
    using vector_type = __m128d;
};
#endif

// AVX specializations
#ifdef __AVX__
template<>
struct SIMDTraits<float> {
    static constexpr bool supported = true;
    static constexpr std::size_t vector_size = 8;
    using vector_type = __m256;
};

template<>
struct SIMDTraits<double> {
    static constexpr bool supported = true;
    static constexpr std::size_t vector_size = 4;
    using vector_type = __m256d;
};
#endif

// SIMD utility functions
namespace detail {
    // Check if we can use SIMD for a given size
    template<typename T>
    constexpr bool can_use_simd(std::size_t count) noexcept {
        return count >= SIMDTraits<T>::vector_size && SIMDTraits<T>::supported;
    }
    
    // Get the number of SIMD vectors needed
    template<typename T>
    constexpr std::size_t simd_vector_count(std::size_t count) noexcept {
        return count / SIMDTraits<T>::vector_size;
    }
    
    // Get the number of remaining elements
    template<typename T>
    constexpr std::size_t simd_remainder(std::size_t count) noexcept {
        return count % SIMDTraits<T>::vector_size;
    }
}

// Vectorized operations
namespace ops {
    // Load from aligned memory
    template<typename T>
    typename SIMDTraits<T>::vector_type load(const T* ptr) noexcept;
    
    // Store to aligned memory
    template<typename T>
    void store(T* ptr, typename SIMDTraits<T>::vector_type vec) noexcept;
    
    // Add two vectors
    template<typename T>
    typename SIMDTraits<T>::vector_type add(typename SIMDTraits<T>::vector_type a, 
                                           typename SIMDTraits<T>::vector_type b) noexcept;
    
    // Subtract two vectors
    template<typename T>
    typename SIMDTraits<T>::vector_type sub(typename SIMDTraits<T>::vector_type a, 
                                           typename SIMDTraits<T>::vector_type b) noexcept;
    
    // Multiply two vectors
    template<typename T>
    typename SIMDTraits<T>::vector_type mul(typename SIMDTraits<T>::vector_type a, 
                                           typename SIMDTraits<T>::vector_type b) noexcept;
    
    // Multiply vector by scalar
    template<typename T>
    typename SIMDTraits<T>::vector_type mul_scalar(typename SIMDTraits<T>::vector_type vec, T scalar) noexcept;
    
    // Fused multiply-add (when available)
    template<typename T>
    typename SIMDTraits<T>::vector_type fma(typename SIMDTraits<T>::vector_type a,
                                           typename SIMDTraits<T>::vector_type b,
                                           typename SIMDTraits<T>::vector_type c) noexcept;
}

// Memory alignment utilities
template<typename T>
constexpr std::size_t simd_alignment() noexcept {
    return alignof(typename SIMDTraits<T>::vector_type);
}

template<typename T>
bool is_aligned(const T* ptr) noexcept {
    return reinterpret_cast<std::uintptr_t>(ptr) % simd_alignment<T>() == 0;
}

// SIMD-enabled algorithms
template<typename T>
void vector_add(const T* a, const T* b, T* result, std::size_t count) noexcept {
    if (detail::can_use_simd<T>(count)) {
        vector_add_simd(a, b, result, count);
    } else {
        vector_add_scalar(a, b, result, count);
    }
}

template<typename T>
void vector_mul(const T* a, const T* b, T* result, std::size_t count) noexcept {
    if (detail::can_use_simd<T>(count)) {
        vector_mul_simd(a, b, result, count);
    } else {
        vector_mul_scalar(a, b, result, count);
    }
}

template<typename T>
void vector_mul_scalar(const T* a, T scalar, T* result, std::size_t count) noexcept {
    if (detail::can_use_simd<T>(count)) {
        vector_mul_scalar_simd(a, scalar, result, count);
    } else {
        vector_mul_scalar_scalar(a, scalar, result, count);
    }
}

// Scalar fallback implementations
template<typename T>
void vector_add_scalar(const T* a, const T* b, T* result, std::size_t count) noexcept {
    for (std::size_t i = 0; i < count; ++i) {
        result[i] = a[i] + b[i];
    }
}

template<typename T>
void vector_mul_scalar(const T* a, const T* b, T* result, std::size_t count) noexcept {
    for (std::size_t i = 0; i < count; ++i) {
        result[i] = a[i] * b[i];
    }
}

template<typename T>
void vector_mul_scalar_scalar(const T* a, T scalar, T* result, std::size_t count) noexcept {
    for (std::size_t i = 0; i < count; ++i) {
        result[i] = a[i] * scalar;
    }
}

// SIMD implementations (when available)
#ifdef CADTOOLS_SIMD_AVAILABLE
template<typename T>
void vector_add_simd(const T* a, const T* b, T* result, std::size_t count) noexcept;
template<typename T>
void vector_mul_simd(const T* a, const T* b, T* result, std::size_t count) noexcept;
template<typename T>
void vector_mul_scalar_simd(const T* a, T scalar, T* result, std::size_t count) noexcept;
#endif

} // namespace simd
} // namespace cad
