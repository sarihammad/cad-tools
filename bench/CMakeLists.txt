# Find Google Benchmark
set(BENCHMARK_ENABLE_GTEST_TESTS OFF)
set(BENCHMARK_ENABLE_TESTING OFF)
set(BENCHMARK_USE_BUNDLED_GTEST OFF)
CPMAddPackage("gh:google/benchmark#v1.8.3")

# Create benchmark executable
add_executable(cad-bench
    bench_transform.cpp
    bench_jit.cpp
)

target_link_libraries(cad-bench
    PRIVATE
    cad-tools-core
    benchmark::benchmark
    benchmark::benchmark_main
)

# Compiler warnings
if(MSVC)
    target_compile_options(cad-bench PRIVATE /W4)
else()
    target_compile_options(cad-bench PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Set optimization flags for benchmarks
target_compile_options(cad-bench PRIVATE -O3 -DNDEBUG)
