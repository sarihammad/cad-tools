#include <benchmark/benchmark.h>
#include "cad/vec.hpp"
#include "cad/mat.hpp"
#include "cad/transform.hpp"
#include "cad/simd.hpp"
#include <vector>
#include <random>
#include <memory>

using namespace cad;

class TransformBenchmark : public benchmark::Fixture {
public:
    void SetUp(const benchmark::State& state) override {
        num_points = static_cast<size_t>(state.range(0));
        
        // Generate random points
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<float> dis(-10.0f, 10.0f);
        
        // AoS data
        points_aos.resize(num_points);
        for (size_t i = 0; i < num_points; ++i) {
            points_aos[i] = Vec3f{
                dis(gen),
                dis(gen),
                dis(gen)
            };
        }
        
        // SoA data
        x_coords.resize(num_points);
        y_coords.resize(num_points);
        z_coords.resize(num_points);
        
        for (size_t i = 0; i < num_points; ++i) {
            x_coords[i] = points_aos[i].x;
            y_coords[i] = points_aos[i].y;
            z_coords[i] = points_aos[i].z;
        }
        
        // Create transform
        transform = Transformf{
            Vec3f{1, 2, 3},
            Quatf::from_axis_angle(Vec3f{0, 1, 0}, 0.5f),
            Vec3f{2, 1, 0.5f}
        };
        
        matrix = transform.to_mat4();
    }
    
    void TearDown(const benchmark::State&) override {
        // Cleanup if needed
    }
    
protected:
    size_t num_points;
    std::vector<Vec3f> points_aos;
    std::vector<float> x_coords, y_coords, z_coords;
    Transformf transform;
    Mat4f matrix;
};

BENCHMARK_DEFINE_F(TransformBenchmark, AoS_Scalar)(benchmark::State& state) {
    for (auto _ : state) {
        std::vector<Vec3f> result = points_aos;
        for (size_t i = 0; i < num_points; ++i) {
            result[i] = transform.transform_point(points_aos[i]);
        }
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * num_points);
}

BENCHMARK_DEFINE_F(TransformBenchmark, AoS_TransformFunction)(benchmark::State& state) {
    for (auto _ : state) {
        std::vector<Vec3f> result = points_aos;
        transform::transform_points_aos(transform, std::span<Vec3f>(result));
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * num_points);
}

BENCHMARK_DEFINE_F(TransformBenchmark, SoA_TransformFunction)(benchmark::State& state) {
    for (auto _ : state) {
        std::vector<float> result_x = x_coords;
        std::vector<float> result_y = y_coords;
        std::vector<float> result_z = z_coords;
        
        transform::transform_points_soa(transform, std::span<float>(result_x), std::span<float>(result_y), std::span<float>(result_z), num_points);
        benchmark::DoNotOptimize(result_x);
        benchmark::DoNotOptimize(result_y);
        benchmark::DoNotOptimize(result_z);
    }
    state.SetItemsProcessed(state.iterations() * num_points);
}

BENCHMARK_DEFINE_F(TransformBenchmark, Matrix_Multiplication)(benchmark::State& state) {
    for (auto _ : state) {
        std::vector<Vec3f> result = points_aos;
        for (size_t i = 0; i < num_points; ++i) {
            Vec4f point4{points_aos[i], 1.0f};
            Vec4f transformed = matrix * point4;
            result[i] = transformed.homogeneous();
        }
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * num_points);
}

BENCHMARK_DEFINE_F(TransformBenchmark, SIMD_VectorAdd)(benchmark::State& state) {
    std::vector<float> a(num_points * 3);
    std::vector<float> b(num_points * 3);
    std::vector<float> result(num_points * 3);
    
    // Fill with test data
    for (size_t i = 0; i < num_points * 3; ++i) {
        a[i] = static_cast<float>(i);
        b[i] = static_cast<float>(i * 2);
    }
    
    for (auto _ : state) {
        // Simple scalar addition
        for (size_t i = 0; i < num_points * 3; ++i) {
            result[i] = a[i] + b[i];
        }
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * num_points * 3);
}

BENCHMARK_DEFINE_F(TransformBenchmark, SIMD_VectorMul)(benchmark::State& state) {
    std::vector<float> a(num_points * 3);
    std::vector<float> b(num_points * 3);
    std::vector<float> result(num_points * 3);
    
    // Fill with test data
    for (size_t i = 0; i < num_points * 3; ++i) {
        a[i] = static_cast<float>(i);
        b[i] = static_cast<float>(i * 2);
    }
    
    for (auto _ : state) {
        // Simple scalar multiplication
        for (size_t i = 0; i < num_points * 3; ++i) {
            result[i] = a[i] * b[i];
        }
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * num_points * 3);
}

BENCHMARK_DEFINE_F(TransformBenchmark, SIMD_VectorMulScalar)(benchmark::State& state) {
    std::vector<float> a(num_points * 3);
    std::vector<float> result(num_points * 3);
    float scalar = 2.5f;
    
    // Fill with test data
    for (size_t i = 0; i < num_points * 3; ++i) {
        a[i] = static_cast<float>(i);
    }
    
    for (auto _ : state) {
        // Simple scalar multiplication
        for (size_t i = 0; i < num_points * 3; ++i) {
            result[i] = a[i] * scalar;
        }
        benchmark::DoNotOptimize(result);
    }
    state.SetItemsProcessed(state.iterations() * num_points * 3);
}

// Register benchmarks with different sizes
BENCHMARK_REGISTER_F(TransformBenchmark, AoS_Scalar)
    ->RangeMultiplier(10)
    ->Range(1000, 1000000)
    ->Unit(benchmark::kMicrosecond);

BENCHMARK_REGISTER_F(TransformBenchmark, AoS_TransformFunction)
    ->RangeMultiplier(10)
    ->Range(1000, 1000000)
    ->Unit(benchmark::kMicrosecond);

BENCHMARK_REGISTER_F(TransformBenchmark, SoA_TransformFunction)
    ->RangeMultiplier(10)
    ->Range(1000, 1000000)
    ->Unit(benchmark::kMicrosecond);

BENCHMARK_REGISTER_F(TransformBenchmark, Matrix_Multiplication)
    ->RangeMultiplier(10)
    ->Range(1000, 1000000)
    ->Unit(benchmark::kMicrosecond);

BENCHMARK_REGISTER_F(TransformBenchmark, SIMD_VectorAdd)
    ->RangeMultiplier(10)
    ->Range(1000, 1000000)
    ->Unit(benchmark::kMicrosecond);

BENCHMARK_REGISTER_F(TransformBenchmark, SIMD_VectorMul)
    ->RangeMultiplier(10)
    ->Range(1000, 1000000)
    ->Unit(benchmark::kMicrosecond);

BENCHMARK_REGISTER_F(TransformBenchmark, SIMD_VectorMulScalar)
    ->RangeMultiplier(10)
    ->Range(1000, 1000000)
    ->Unit(benchmark::kMicrosecond);

// Memory access pattern benchmarks
class MemoryAccessBenchmark : public benchmark::Fixture {
public:
    void SetUp(const benchmark::State& state) override {
        num_points = static_cast<size_t>(state.range(0));
        
        // AoS layout
        aos_data.resize(num_points);
        for (size_t i = 0; i < num_points; ++i) {
            aos_data[i] = Vec3f{static_cast<float>(i), static_cast<float>(i * 2), static_cast<float>(i * 3)};
        }
        
        // SoA layout
        soa_x.resize(num_points);
        soa_y.resize(num_points);
        soa_z.resize(num_points);
        
        for (size_t i = 0; i < num_points; ++i) {
            soa_x[i] = static_cast<float>(i);
            soa_y[i] = static_cast<float>(i * 2);
            soa_z[i] = static_cast<float>(i * 3);
        }
    }
    
protected:
    size_t num_points;
    std::vector<Vec3f> aos_data;
    std::vector<float> soa_x, soa_y, soa_z;
};

BENCHMARK_DEFINE_F(MemoryAccessBenchmark, AoS_Sum)(benchmark::State& state) {
    for (auto _ : state) {
        float sum = 0.0f;
        for (size_t i = 0; i < num_points; ++i) {
            sum += aos_data[i].x + aos_data[i].y + aos_data[i].z;
        }
        benchmark::DoNotOptimize(sum);
    }
    state.SetItemsProcessed(state.iterations() * num_points);
}

BENCHMARK_DEFINE_F(MemoryAccessBenchmark, SoA_Sum)(benchmark::State& state) {
    for (auto _ : state) {
        float sum = 0.0f;
        for (size_t i = 0; i < num_points; ++i) {
            sum += soa_x[i] + soa_y[i] + soa_z[i];
        }
        benchmark::DoNotOptimize(sum);
    }
    state.SetItemsProcessed(state.iterations() * num_points);
}

BENCHMARK_REGISTER_F(MemoryAccessBenchmark, AoS_Sum)
    ->RangeMultiplier(10)
    ->Range(1000, 1000000)
    ->Unit(benchmark::kMicrosecond);

BENCHMARK_REGISTER_F(MemoryAccessBenchmark, SoA_Sum)
    ->RangeMultiplier(10)
    ->Range(1000, 1000000)
    ->Unit(benchmark::kMicrosecond);
