#!/bin/bash

# Run CI pipeline locally

set -e

echo "Running local CI pipeline..."

# Create build directory
mkdir -p build
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release \
         -DCADTOOLS_BUILD_VIEWER=ON \
         -DCADTOOLS_BUILD_CODEGEN=ON \
         -DCADTOOLS_BUILD_TESTS=ON \
         -DCADTOOLS_BUILD_BENCH=ON

# Build
echo "Building..."
make -j$(nproc)

# Run tests
echo "Running tests..."
ctest --output-on-failure

# Run benchmarks (short)
echo "Running benchmarks..."
if [ -f ./bench/cad-bench ]; then
    ./bench/cad-bench --benchmark_min_time=0.1s --benchmark_repetitions=1
fi

# Run clang-tidy
echo "Running clang-tidy..."
cd ..
if command -v clang-tidy &> /dev/null; then
    find include src -name "*.cpp" -o -name "*.hpp" | \
        xargs clang-tidy -p build --config-file=.clang-tidy
fi

echo "CI pipeline completed successfully!"
