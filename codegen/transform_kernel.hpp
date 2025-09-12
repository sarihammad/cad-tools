#pragma once

#include <cstddef>
#include <functional>

namespace cad {
namespace codegen {

// Function signature for transform kernel
using TransformKernelFunc = void(*)(const float* in_xyz, float* out_xyz, size_t n, const float* mat4_col_major);

// Generate JIT transform kernel
TransformKernelFunc generate_transform_kernel();

// Fallback scalar implementation
void fallback_transform_positions(const float* in_xyz, float* out_xyz, size_t n, const float* mat4_col_major);

// Check if JIT is available
bool is_jit_available();

// Get error message from last JIT operation
std::string get_jit_error();

} // namespace codegen
} // namespace cad
