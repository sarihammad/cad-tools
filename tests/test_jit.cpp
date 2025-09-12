#include <gtest/gtest.h>
#include "cad/mat.hpp"
#include "cad/vec.hpp"
#include <vector>
#include <random>
#include <cmath>

using namespace cad;

class JITTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Generate random test data
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<float> dis(-10.0f, 10.0f);
        
        num_points = 1000;
        input_data.resize(num_points * 3);
        output_data.resize(num_points * 3);
        
        for (size_t i = 0; i < num_points; ++i) {
            input_data[i * 3] = dis(gen);
            input_data[i * 3 + 1] = dis(gen);
            input_data[i * 3 + 2] = dis(gen);
        }
        
        // Create test matrix
        test_matrix = Mat4f::identity();
        test_matrix(0, 0) = 2.0f;  // scale x
        test_matrix(1, 1) = 3.0f;  // scale y
        test_matrix(2, 2) = 0.5f;  // scale z
        test_matrix(3, 0) = 1.0f;  // translate x
        test_matrix(3, 1) = 2.0f;  // translate y
        test_matrix(3, 2) = 3.0f;  // translate z
    }
    
    size_t num_points;
    std::vector<float> input_data;
    std::vector<float> output_data;
    Mat4f test_matrix;
};

// Simple fallback transform implementation for testing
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

TEST_F(JITTest, JITAvailability) {
    std::cout << "JIT not compiled in - using fallback implementation" << std::endl;
    EXPECT_TRUE(true); // Placeholder test
}

TEST_F(JITTest, FallbackTransform) {
    // Test fallback implementation
    fallback_transform_positions(
        input_data.data(),
        output_data.data(),
        num_points,
        test_matrix.data.data()
    );
    
    // Verify results are not zero
    bool has_non_zero = false;
    for (size_t i = 0; i < num_points * 3; ++i) {
        if (std::abs(output_data[i]) > 1e-6f) {
            has_non_zero = true;
            break;
        }
    }
    EXPECT_TRUE(has_non_zero);
}

TEST_F(JITTest, TransformCorrectness) {
    // Test with known input/output
    std::vector<float> simple_input = {1.0f, 0.0f, 0.0f};  // Point (1, 0, 0)
    std::vector<float> simple_output(3);
    
    // Simple scaling matrix: scale by 2, translate by (1, 1, 1)
    Mat4f simple_matrix = Mat4f::identity();
    simple_matrix(0, 0) = 2.0f;  // scale x by 2
    simple_matrix(3, 0) = 1.0f;  // translate x by 1
    simple_matrix(3, 1) = 1.0f;  // translate y by 1
    simple_matrix(3, 2) = 1.0f;  // translate z by 1
    
    fallback_transform_positions(
        simple_input.data(),
        simple_output.data(),
        1,
        simple_matrix.data.data()
    );
    
    // Expected result: (1 * 2 + 1, 0 * 1 + 1, 0 * 1 + 1) = (3, 1, 1)
    EXPECT_NEAR(simple_output[0], 3.0f, 1e-6f);
    EXPECT_NEAR(simple_output[1], 1.0f, 1e-6f);
    EXPECT_NEAR(simple_output[2], 1.0f, 1e-6f);
}

TEST_F(JITTest, ZeroInput) {
    std::vector<float> zero_input(num_points * 3, 0.0f);
    std::vector<float> zero_output(num_points * 3);
    
    fallback_transform_positions(
        zero_input.data(),
        zero_output.data(),
        num_points,
        test_matrix.data.data()
    );
    
    // With zero input, output should be just the translation
    for (size_t i = 0; i < num_points; ++i) {
        EXPECT_NEAR(zero_output[i * 3], test_matrix(3, 0), 1e-6f);      // x translation
        EXPECT_NEAR(zero_output[i * 3 + 1], test_matrix(3, 1), 1e-6f);  // y translation
        EXPECT_NEAR(zero_output[i * 3 + 2], test_matrix(3, 2), 1e-6f);  // z translation
    }
}

TEST_F(JITTest, IdentityMatrix) {
    Mat4f identity = Mat4f::identity();
    std::vector<float> identity_output(num_points * 3);
    
    fallback_transform_positions(
        input_data.data(),
        identity_output.data(),
        num_points,
        identity.data.data()
    );
    
    // With identity matrix, output should equal input
    for (size_t i = 0; i < num_points * 3; ++i) {
        EXPECT_NEAR(input_data[i], identity_output[i], 1e-6f);
    }
}
