#include <gtest/gtest.h>
#include "cad/transform.hpp"
#include "cad/vec.hpp"
#include "cad/mat.hpp"
#include "cad/quat.hpp"
#include <cmath>

using namespace cad;

class TransformTest : public ::testing::Test {
protected:
    void SetUp() override {
        transform = Transformf{
            Vec3f{1, 2, 3},  // translation
            Quatf::from_axis_angle(Vec3f{0, 1, 0}, M_PI / 4),  // rotation
            Vec3f{2, 1, 0.5f}  // scale
        };
        
        point = Vec3f{1, 0, 0};
        vector = Vec3f{1, 0, 0};
        normal = Vec3f{1, 0, 0};
    }
    
    Transformf transform;
    Vec3f point, vector, normal;
};

TEST_F(TransformTest, Construction) {
    EXPECT_FLOAT_EQ(transform.translation.x, 1);
    EXPECT_FLOAT_EQ(transform.translation.y, 2);
    EXPECT_FLOAT_EQ(transform.translation.z, 3);
    
    EXPECT_FLOAT_EQ(transform.scale.x, 2);
    EXPECT_FLOAT_EQ(transform.scale.y, 1);
    EXPECT_FLOAT_EQ(transform.scale.z, 0.5f);
}

TEST_F(TransformTest, Identity) {
    Transformf identity = Transformf::identity();
    
    EXPECT_FLOAT_EQ(identity.translation.x, 0);
    EXPECT_FLOAT_EQ(identity.translation.y, 0);
    EXPECT_FLOAT_EQ(identity.translation.z, 0);
    
    EXPECT_FLOAT_EQ(identity.scale.x, 1);
    EXPECT_FLOAT_EQ(identity.scale.y, 1);
    EXPECT_FLOAT_EQ(identity.scale.z, 1);
}

TEST_F(TransformTest, PointTransformation) {
    Vec3f transformed = transform.transform_point(point);
    
    // Should apply translation, rotation, and scale
    EXPECT_NE(transformed, point);
    EXPECT_GT(transformed.length(), 0);
}

TEST_F(TransformTest, VectorTransformation) {
    Vec3f transformed = transform.transform_vector(vector);
    
    // Should apply rotation and scale, but not translation
    EXPECT_NE(transformed, vector);
    EXPECT_GT(transformed.length(), 0);
}

TEST_F(TransformTest, NormalTransformation) {
    Vec3f transformed = transform.transform_normal(normal);
    
    // Should apply inverse transpose transformation
    EXPECT_NE(transformed, normal);
    EXPECT_GT(transformed.length(), 0);
}

TEST_F(TransformTest, MatrixConversion) {
    Mat4f matrix = transform.to_mat4();
    
    // Should be a valid 4x4 matrix
    EXPECT_NE(matrix(0, 0), 0);
    EXPECT_NE(matrix(1, 1), 0);
    EXPECT_NE(matrix(2, 2), 0);
    EXPECT_FLOAT_EQ(matrix(3, 3), 1);
}

TEST_F(TransformTest, TransformComposition) {
    Transformf t1{
        Vec3f{1, 0, 0},
        Quatf::identity(),
        Vec3f{2, 1, 1}
    };
    
    Transformf t2{
        Vec3f{0, 1, 0},
        Quatf::identity(),
        Vec3f{1, 2, 1}
    };
    
    Transformf composed = t1 * t2;
    
    // Translation should be combined
    EXPECT_NE(composed.translation.x, 0);
    EXPECT_NE(composed.translation.y, 0);
    
    // Scale should be multiplied
    EXPECT_FLOAT_EQ(composed.scale.x, 2);
    EXPECT_FLOAT_EQ(composed.scale.y, 2);
    EXPECT_FLOAT_EQ(composed.scale.z, 1);
}

TEST_F(TransformTest, Inverse) {
    Transformf inverse = transform.inversed();
    Transformf identity = transform * inverse;
    
    // Should be close to identity
    EXPECT_NEAR(identity.translation.x, 0, 1e-6f);
    EXPECT_NEAR(identity.translation.y, 0, 1e-6f);
    EXPECT_NEAR(identity.translation.z, 0, 1e-6f);
    
    EXPECT_NEAR(identity.scale.x, 1, 1e-6f);
    EXPECT_NEAR(identity.scale.y, 1, 1e-6f);
    EXPECT_NEAR(identity.scale.z, 1, 1e-6f);
}

TEST_F(TransformTest, StaticConstructors) {
    Transformf translation_only = Transformf::translation_only(Vec3f{1, 2, 3});
    EXPECT_FLOAT_EQ(translation_only.translation.x, 1);
    EXPECT_FLOAT_EQ(translation_only.translation.y, 2);
    EXPECT_FLOAT_EQ(translation_only.translation.z, 3);
    EXPECT_FLOAT_EQ(translation_only.scale.x, 1);
    EXPECT_FLOAT_EQ(translation_only.scale.y, 1);
    EXPECT_FLOAT_EQ(translation_only.scale.z, 1);
    
    Transformf rotation_only = Transformf::rotation_only(Quatf::from_axis_angle(Vec3f{0, 1, 0}, M_PI / 2));
    EXPECT_FLOAT_EQ(rotation_only.translation.x, 0);
    EXPECT_FLOAT_EQ(rotation_only.translation.y, 0);
    EXPECT_FLOAT_EQ(rotation_only.translation.z, 0);
    EXPECT_FLOAT_EQ(rotation_only.scale.x, 1);
    EXPECT_FLOAT_EQ(rotation_only.scale.y, 1);
    EXPECT_FLOAT_EQ(rotation_only.scale.z, 1);
    
    Transformf scaling_only = Transformf::scaling_only(Vec3f{2, 3, 4});
    EXPECT_FLOAT_EQ(scaling_only.translation.x, 0);
    EXPECT_FLOAT_EQ(scaling_only.translation.y, 0);
    EXPECT_FLOAT_EQ(scaling_only.translation.z, 0);
    EXPECT_FLOAT_EQ(scaling_only.scale.x, 2);
    EXPECT_FLOAT_EQ(scaling_only.scale.y, 3);
    EXPECT_FLOAT_EQ(scaling_only.scale.z, 4);
}

TEST_F(TransformTest, AoSTransform) {
    std::vector<Vec3f> points = {Vec3f{1, 0, 0}, Vec3f{0, 1, 0}, Vec3f{0, 0, 1}};
    std::vector<Vec3f> original = points;
    
    transform::transform_points_aos(transform, std::span<Vec3f>(points));
    
    // All points should be transformed
    for (size_t i = 0; i < points.size(); ++i) {
        EXPECT_NE(points[i], original[i]);
    }
}

TEST_F(TransformTest, SoATransform) {
    std::vector<float> x = {1, 0, 0};
    std::vector<float> y = {0, 1, 0};
    std::vector<float> z = {0, 0, 1};
    
    std::vector<float> original_x = x;
    std::vector<float> original_y = y;
    std::vector<float> original_z = z;
    
    transform::transform_points_soa(transform, std::span<float>(x), std::span<float>(y), std::span<float>(z), 3);
    
    // All coordinates should be transformed
    for (size_t i = 0; i < 3; ++i) {
        EXPECT_NE(x[i], original_x[i]);
        EXPECT_NE(y[i], original_y[i]);
        EXPECT_NE(z[i], original_z[i]);
    }
}

TEST_F(TransformTest, AoSSoAEquivalence) {
    std::vector<Vec3f> points_aos = {Vec3f{1, 0, 0}, Vec3f{0, 1, 0}, Vec3f{0, 0, 1}};
    std::vector<float> x = {1, 0, 0};
    std::vector<float> y = {0, 1, 0};
    std::vector<float> z = {0, 0, 1};
    
    // Transform using AoS
    transform::transform_points_aos(transform, std::span<Vec3f>(points_aos));
    
    // Transform using SoA
    transform::transform_points_soa(transform, std::span<float>(x), std::span<float>(y), std::span<float>(z), 3);
    
    // Results should be equivalent
    for (size_t i = 0; i < 3; ++i) {
        EXPECT_NEAR(points_aos[i].x, x[i], 1e-6f);
        EXPECT_NEAR(points_aos[i].y, y[i], 1e-6f);
        EXPECT_NEAR(points_aos[i].z, z[i], 1e-6f);
    }
}
