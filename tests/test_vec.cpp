#include <gtest/gtest.h>
#include "cad/vec.hpp"
#include <cmath>
#include <limits>

using namespace cad;

class VecTest : public ::testing::Test {
protected:
    void SetUp() override {
        v1 = Vec3f{1, 2, 3};
        v2 = Vec3f{4, 5, 6};
        v3 = Vec3f{0, 0, 0};
    }
    
    Vec3f v1, v2, v3;
};

TEST_F(VecTest, Construction) {
    EXPECT_EQ(v1.x, 1);
    EXPECT_EQ(v1.y, 2);
    EXPECT_EQ(v1.z, 3);
    
    Vec3f v4{5};
    EXPECT_EQ(v4.x, 5);
    EXPECT_EQ(v4.y, 5);
    EXPECT_EQ(v4.z, 5);
}

TEST_F(VecTest, Arithmetic) {
    Vec3f sum = v1 + v2;
    EXPECT_FLOAT_EQ(sum.x, 5);
    EXPECT_FLOAT_EQ(sum.y, 7);
    EXPECT_FLOAT_EQ(sum.z, 9);
    
    Vec3f diff = v2 - v1;
    EXPECT_FLOAT_EQ(diff.x, 3);
    EXPECT_FLOAT_EQ(diff.y, 3);
    EXPECT_FLOAT_EQ(diff.z, 3);
    
    Vec3f scaled = v1 * 2.0f;
    EXPECT_FLOAT_EQ(scaled.x, 2);
    EXPECT_FLOAT_EQ(scaled.y, 4);
    EXPECT_FLOAT_EQ(scaled.z, 6);
    
    Vec3f neg = -v1;
    EXPECT_FLOAT_EQ(neg.x, -1);
    EXPECT_FLOAT_EQ(neg.y, -2);
    EXPECT_FLOAT_EQ(neg.z, -3);
}

TEST_F(VecTest, DotProduct) {
    float dot = v1.dot(v2);
    EXPECT_FLOAT_EQ(dot, 1*4 + 2*5 + 3*6);
}

TEST_F(VecTest, CrossProduct) {
    Vec3f cross = v1.cross(v2);
    EXPECT_FLOAT_EQ(cross.x, 2*6 - 3*5);
    EXPECT_FLOAT_EQ(cross.y, 3*4 - 1*6);
    EXPECT_FLOAT_EQ(cross.z, 1*5 - 2*4);
}

TEST_F(VecTest, Length) {
    Vec3f v{3, 4, 0};
    EXPECT_FLOAT_EQ(v.length(), 5);
    EXPECT_FLOAT_EQ(v.length_squared(), 25);
}

TEST_F(VecTest, Normalization) {
    Vec3f v{3, 4, 0};
    Vec3f normalized = v.normalized();
    
    EXPECT_FLOAT_EQ(normalized.length(), 1.0f);
    EXPECT_FLOAT_EQ(normalized.x, 0.6f);
    EXPECT_FLOAT_EQ(normalized.y, 0.8f);
    EXPECT_FLOAT_EQ(normalized.z, 0.0f);
}

TEST_F(VecTest, NormalizeInPlace) {
    Vec3f v{3, 4, 0};
    v.normalize();
    
    EXPECT_FLOAT_EQ(v.length(), 1.0f);
    EXPECT_FLOAT_EQ(v.x, 0.6f);
    EXPECT_FLOAT_EQ(v.y, 0.8f);
    EXPECT_FLOAT_EQ(v.z, 0.0f);
}

TEST_F(VecTest, ZeroVectorNormalization) {
    Vec3f zero{0, 0, 0};
    Vec3f normalized = zero.normalized();
    
    EXPECT_FLOAT_EQ(normalized.x, 0);
    EXPECT_FLOAT_EQ(normalized.y, 0);
    EXPECT_FLOAT_EQ(normalized.z, 0);
}

TEST_F(VecTest, Comparison) {
    Vec3f v1_copy = v1;
    EXPECT_EQ(v1, v1_copy);
    EXPECT_NE(v1, v2);
}

TEST_F(VecTest, ElementAccess) {
    EXPECT_FLOAT_EQ(v1[0], 1);
    EXPECT_FLOAT_EQ(v1[1], 2);
    EXPECT_FLOAT_EQ(v1[2], 3);
    
    v1[0] = 10;
    EXPECT_FLOAT_EQ(v1.x, 10);
}

TEST_F(VecTest, Vec2Operations) {
    Vec2f v2a{1, 2};
    Vec2f v2b{3, 4};
    
    Vec2f sum = v2a + v2b;
    EXPECT_FLOAT_EQ(sum.x, 4);
    EXPECT_FLOAT_EQ(sum.y, 6);
    
    float dot = v2a.dot(v2b);
    EXPECT_FLOAT_EQ(dot, 1*3 + 2*4);
    
    float cross = v2a.cross(v2b);
    EXPECT_FLOAT_EQ(cross, 1*4 - 2*3);
}

TEST_F(VecTest, Vec4Operations) {
    Vec4f v4a{1, 2, 3, 4};
    Vec4f v4b{5, 6, 7, 8};
    
    Vec4f sum = v4a + v4b;
    EXPECT_FLOAT_EQ(sum.x, 6);
    EXPECT_FLOAT_EQ(sum.y, 8);
    EXPECT_FLOAT_EQ(sum.z, 10);
    EXPECT_FLOAT_EQ(sum.w, 12);
    
    Vec3f xyz = v4a.xyz();
    EXPECT_FLOAT_EQ(xyz.x, 1);
    EXPECT_FLOAT_EQ(xyz.y, 2);
    EXPECT_FLOAT_EQ(xyz.z, 3);
    
    Vec3f homogeneous = v4a.homogeneous();
    EXPECT_FLOAT_EQ(homogeneous.x, 0.25f);
    EXPECT_FLOAT_EQ(homogeneous.y, 0.5f);
    EXPECT_FLOAT_EQ(homogeneous.z, 0.75f);
}

TEST_F(VecTest, ScalarMultiplication) {
    Vec3f v{1, 2, 3};
    Vec3f scaled1 = v * 2.0f;
    Vec3f scaled2 = 2.0f * v;
    
    EXPECT_EQ(scaled1, scaled2);
    EXPECT_FLOAT_EQ(scaled1.x, 2);
    EXPECT_FLOAT_EQ(scaled1.y, 4);
    EXPECT_FLOAT_EQ(scaled1.z, 6);
}
