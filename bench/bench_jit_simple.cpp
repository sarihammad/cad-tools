#include <benchmark/benchmark.h>
#include "cad/mat.hpp"
#include "cad/vec.hpp"
#include <vector>
#include <random>
#include <memory>

using namespace cad;

// Simple fallback transform implementation for benchmarking
void fallback_transform_positions(const float* input, float* output, size_t num_points, const float* matrix) {
    for (size_t i = 0; i < num_points; ++i) {
        float x = input[i * 3];
        float y = input[i * 3 + 1];
        float z = input[i * 3 + 2];
        
        // Matrix is stored in row-major order: [0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15]
        // For translation matrix: [1,0,0,tx, 0,1,0,ty, 0,0,1,tz, 0,0,0,1]
        output[i * 3] = matrix[0] * x + matrix[1] * y + matrix[2] * z + matrix[3];
        output[i * 3 + 1] = matrix[4] * x + matrix[5] * y + matrix[6] * z + matrix[7];
        output[i * 3 + 2] = matrix[8] * x + matrix[9] * y + matrix[10] * z + matrix[11];
    }
}

class JITBenchmark : public benchmark::Fixture {
public:
    void SetUp(const benchmark::State& state) override {
        num_points = static_cast<size_t>(state.range(0));
        
        // Generate random input data
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<float> dis(-10.0f, 10.0f);
        
        input_data.resize(num_points * 3);
        output_data.resize(num_points * 3);
        
        for (size_t i = 0; i < num_points * 3; ++i) {
            input_data[i] = dis(gen);
        }
        
        // Create test matrix
        test_matrix = Mat4f::identity();
        test_matrix(0, 0) = 2.0f;  // scale x
        test_matrix(1, 1) = 3.0f;  // scale y
        test_matrix(2, 2) = 0.5f;  // scale z
        test_matrix(0, 3) = 1.0f;  // translate x
        test_matrix(1, 3) = 2.0f;  // translate y
        test_matrix(2, 3) = 3.0f;  // translate z
    }
    
    void TearDown(const benchmark::State&) override {
        // Cleanup if needed
    }
    
protected:
    size_t num_points;
    std::vector<float> input_data;
    std::vector<float> output_data;
    Mat4f test_matrix;
};

BENCHMARK_DEFINE_F(JITBenchmark, Fallback_Scalar)(benchmark::State& state) {
    for (auto _ : state) {
        fallback_transform_positions(
            input_data.data(),
            output_data.data(),
            num_points,
            test_matrix.data.data()
        );
        benchmark::DoNotOptimize(output_data);
    }
    state.SetItemsProcessed(state.iterations() * num_points);
}

BENCHMARK_DEFINE_F(JITBenchmark, JIT_NotAvailable)(benchmark::State& state) {
    state.SkipWithError("JIT not compiled in - using fallback only");
}

// Register benchmarks
BENCHMARK_REGISTER_F(JITBenchmark, Fallback_Scalar)
    ->RangeMultiplier(10)
    ->Range(1000, 1000000)
    ->Unit(benchmark::kMicrosecond);

BENCHMARK_REGISTER_F(JITBenchmark, JIT_NotAvailable)
    ->Range(1, 1)
    ->Unit(benchmark::kMicrosecond);

// Memory bandwidth benchmarks
class MemoryBandwidthBenchmark : public benchmark::Fixture {
public:
    void SetUp(const benchmark::State& state) override {
        num_points = static_cast<size_t>(state.range(0));
        
        input_data.resize(num_points * 3);
        output_data.resize(num_points * 3);
        
        // Fill with test data
        for (size_t i = 0; i < num_points * 3; ++i) {
            input_data[i] = static_cast<float>(i);
        }
        
        test_matrix = Mat4f::identity();
        test_matrix(0, 0) = 2.0f;
        test_matrix(1, 1) = 3.0f;
        test_matrix(2, 2) = 0.5f;
        test_matrix(0, 3) = 1.0f;
        test_matrix(1, 3) = 2.0f;
        test_matrix(2, 3) = 3.0f;
    }
    
protected:
    size_t num_points;
    std::vector<float> input_data;
    std::vector<float> output_data;
    Mat4f test_matrix;
};

BENCHMARK_DEFINE_F(MemoryBandwidthBenchmark, Fallback_Bandwidth)(benchmark::State& state) {
    for (auto _ : state) {
        fallback_transform_positions(
            input_data.data(),
            output_data.data(),
            num_points,
            test_matrix.data.data()
        );
        benchmark::DoNotOptimize(output_data);
    }
    
    // Calculate bandwidth
    size_t bytes_processed = state.iterations() * num_points * 3 * sizeof(float) * 2; // read + write
    state.SetBytesProcessed(bytes_processed);
    state.SetItemsProcessed(state.iterations() * num_points);
}

BENCHMARK_REGISTER_F(MemoryBandwidthBenchmark, Fallback_Bandwidth)
    ->RangeMultiplier(10)
    ->Range(1000, 1000000)
    ->Unit(benchmark::kMicrosecond);
