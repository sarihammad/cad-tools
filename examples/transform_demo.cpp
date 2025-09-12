#include "cad/vec.hpp"
#include "cad/mat.hpp"
#include "cad/transform.hpp"
#include "cad/version.hpp"
#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <iomanip>

using namespace cad;

void benchmark_transform_methods() {
    const size_t num_points = 100000;
    const int num_iterations = 10;
    
    std::cout << "Transform Performance Benchmark" << std::endl;
    std::cout << "Points: " << num_points << ", Iterations: " << num_iterations << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    // Generate random points
    std::vector<Vec3f> points_aos(num_points);
    std::vector<float> x_coords(num_points);
    std::vector<float> y_coords(num_points);
    std::vector<float> z_coords(num_points);
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dis(-10.0f, 10.0f);
    
    for (size_t i = 0; i < num_points; ++i) {
        float x = dis(gen);
        float y = dis(gen);
        float z = dis(gen);
        
        points_aos[i] = Vec3f{x, y, z};
        x_coords[i] = x;
        y_coords[i] = y;
        z_coords[i] = z;
    }
    
    // Create transform
    Transformf transform{
        Vec3f{1, 2, 3},  // translation
        Quatf::from_axis_angle(Vec3f{0, 1, 0}, 0.5f),  // rotation
        Vec3f{2, 1, 0.5f}  // scale
    };
    
    Mat4f matrix = transform.to_mat4();
    
    // Benchmark AoS (Array of Structures)
    {
        std::vector<Vec3f> result_aos = points_aos;
        auto start = std::chrono::high_resolution_clock::now();
        
        for (int iter = 0; iter < num_iterations; ++iter) {
            for (size_t i = 0; i < num_points; ++i) {
                result_aos[i] = transform.transform_point(points_aos[i]);
            }
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        double avg_time = duration.count() / static_cast<double>(num_iterations);
        
        std::cout << "AoS Transform: " << std::fixed << std::setprecision(2) 
                  << avg_time << " μs" << std::endl;
    }
    
    // Benchmark SoA (Structure of Arrays)
    {
        std::vector<float> result_x = x_coords;
        std::vector<float> result_y = y_coords;
        std::vector<float> result_z = z_coords;
        
        auto start = std::chrono::high_resolution_clock::now();
        
        for (int iter = 0; iter < num_iterations; ++iter) {
            transform::transform_points_soa(transform, 
                                           std::span<float>(result_x), 
                                           std::span<float>(result_y), 
                                           std::span<float>(result_z), 
                                           num_points);
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        double avg_time = duration.count() / static_cast<double>(num_iterations);
        
        std::cout << "SoA Transform: " << std::fixed << std::setprecision(2) 
                  << avg_time << " μs" << std::endl;
    }
    
    // Benchmark Matrix multiplication
    {
        std::vector<Vec3f> result_aos = points_aos;
        auto start = std::chrono::high_resolution_clock::now();
        
        for (int iter = 0; iter < num_iterations; ++iter) {
            for (size_t i = 0; i < num_points; ++i) {
                Vec4f point4{points_aos[i], 1.0f};
                Vec4f transformed = matrix * point4;
                result_aos[i] = transformed.homogeneous();
            }
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        double avg_time = duration.count() / static_cast<double>(num_iterations);
        
        std::cout << "Matrix Transform: " << std::fixed << std::setprecision(2) 
                  << avg_time << " μs" << std::endl;
    }
}

void demonstrate_math_operations() {
    std::cout << "\nMath Operations Demo" << std::endl;
    std::cout << std::string(30, '=') << std::endl;
    
    // Vector operations
    Vec3f v1{1, 2, 3};
    Vec3f v2{4, 5, 6};
    
    std::cout << "v1: " << v1.x << ", " << v1.y << ", " << v1.z << std::endl;
    std::cout << "v2: " << v2.x << ", " << v2.y << ", " << v2.z << std::endl;
    std::cout << "v1 + v2: " << (v1 + v2).x << ", " << (v1 + v2).y << ", " << (v1 + v2).z << std::endl;
    std::cout << "v1 · v2: " << v1.dot(v2) << std::endl;
    std::cout << "v1 × v2: " << v1.cross(v2).x << ", " << v1.cross(v2).y << ", " << v1.cross(v2).z << std::endl;
    
    // Matrix operations
    Mat4f m1 = Mat4f::translation(Vec3f{1, 2, 3});
    Mat4f m2 = Mat4f::scaling(Vec3f{2, 2, 2});
    Mat4f m3 = m1 * m2;
    
    std::cout << "\nMatrix multiplication:" << std::endl;
    std::cout << "Translation * Scaling matrix:" << std::endl;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            std::cout << std::setw(8) << std::fixed << std::setprecision(2) << m3(i, j) << " ";
        }
        std::cout << std::endl;
    }
    
    // Quaternion operations
    Quatf q1 = Quatf::from_axis_angle(Vec3f{0, 1, 0}, M_PI / 4);
    Vec3f rotated = q1.rotate(Vec3f{1, 0, 0});
    
    std::cout << "\nQuaternion rotation:" << std::endl;
    std::cout << "Rotating (1, 0, 0) by 45° around Y: " 
              << rotated.x << ", " << rotated.y << ", " << rotated.z << std::endl;
}

int main() {
    std::cout << "CAD Tools Transform Demo" << std::endl;
    std::cout << "Version: " << cad::version_string() << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    demonstrate_math_operations();
    benchmark_transform_methods();
    
    return 0;
}
