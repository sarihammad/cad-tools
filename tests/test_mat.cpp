#include <gtest/gtest.h>
#include "cad/mat.hpp"
#include "cad/vec.hpp"
#include <cmath>
#include <limits>

using namespace cad;

class MatTest : public ::testing::Test {
protected:
    void SetUp() override {
        m1 = Mat3f{
            1, 2, 3,
            4, 5, 6,
            7, 8, 9
        };
        
        m2 = Mat3f{
            9, 8, 7,
            6, 5, 4,
            3, 2, 1
        };
        
        identity = Mat3f::identity();
    }
    
    Mat3f m1, m2, identity;
};

TEST_F(MatTest, Construction) {
    EXPECT_FLOAT_EQ(m1(0, 0), 1);
    EXPECT_FLOAT_EQ(m1(0, 1), 2);
    EXPECT_FLOAT_EQ(m1(0, 2), 3);
    EXPECT_FLOAT_EQ(m1(1, 0), 4);
    EXPECT_FLOAT_EQ(m1(1, 1), 5);
    EXPECT_FLOAT_EQ(m1(1, 2), 6);
    EXPECT_FLOAT_EQ(m1(2, 0), 7);
    EXPECT_FLOAT_EQ(m1(2, 1), 8);
    EXPECT_FLOAT_EQ(m1(2, 2), 9);
}

TEST_F(MatTest, Identity) {
    EXPECT_FLOAT_EQ(identity(0, 0), 1);
    EXPECT_FLOAT_EQ(identity(0, 1), 0);
    EXPECT_FLOAT_EQ(identity(0, 2), 0);
    EXPECT_FLOAT_EQ(identity(1, 0), 0);
    EXPECT_FLOAT_EQ(identity(1, 1), 1);
    EXPECT_FLOAT_EQ(identity(1, 2), 0);
    EXPECT_FLOAT_EQ(identity(2, 0), 0);
    EXPECT_FLOAT_EQ(identity(2, 1), 0);
    EXPECT_FLOAT_EQ(identity(2, 2), 1);
}

TEST_F(MatTest, Arithmetic) {
    Mat3f sum = m1 + m2;
    EXPECT_FLOAT_EQ(sum(0, 0), 10);
    EXPECT_FLOAT_EQ(sum(0, 1), 10);
    EXPECT_FLOAT_EQ(sum(0, 2), 10);
    
    Mat3f diff = m1 - m2;
    EXPECT_FLOAT_EQ(diff(0, 0), -8);
    EXPECT_FLOAT_EQ(diff(0, 1), -6);
    EXPECT_FLOAT_EQ(diff(0, 2), -4);
    
    Mat3f scaled = m1 * 2.0f;
    EXPECT_FLOAT_EQ(scaled(0, 0), 2);
    EXPECT_FLOAT_EQ(scaled(0, 1), 4);
    EXPECT_FLOAT_EQ(scaled(0, 2), 6);
}

TEST_F(MatTest, MatrixMultiplication) {
    Mat3f result = m1 * m2;
    
    // First row
    EXPECT_FLOAT_EQ(result(0, 0), 1*9 + 2*6 + 3*3);
    EXPECT_FLOAT_EQ(result(0, 1), 1*8 + 2*5 + 3*2);
    EXPECT_FLOAT_EQ(result(0, 2), 1*7 + 2*4 + 3*1);
    
    // Second row
    EXPECT_FLOAT_EQ(result(1, 0), 4*9 + 5*6 + 6*3);
    EXPECT_FLOAT_EQ(result(1, 1), 4*8 + 5*5 + 6*2);
    EXPECT_FLOAT_EQ(result(1, 2), 4*7 + 5*4 + 6*1);
    
    // Third row
    EXPECT_FLOAT_EQ(result(2, 0), 7*9 + 8*6 + 9*3);
    EXPECT_FLOAT_EQ(result(2, 1), 7*8 + 8*5 + 9*2);
    EXPECT_FLOAT_EQ(result(2, 2), 7*7 + 8*4 + 9*1);
}

TEST_F(MatTest, VectorMultiplication) {
    Vec3f v{1, 2, 3};
    Vec3f result = m1 * v;
    
    EXPECT_FLOAT_EQ(result.x, 1*1 + 2*2 + 3*3);
    EXPECT_FLOAT_EQ(result.y, 4*1 + 5*2 + 6*3);
    EXPECT_FLOAT_EQ(result.z, 7*1 + 8*2 + 9*3);
}

TEST_F(MatTest, Determinant) {
    Mat3f m{
        1, 0, 0,
        0, 2, 0,
        0, 0, 3
    };
    
    float det = m.determinant();
    EXPECT_FLOAT_EQ(det, 6);
}

TEST_F(MatTest, Transpose) {
    Mat3f transposed = m1.transposed();
    
    EXPECT_FLOAT_EQ(transposed(0, 0), m1(0, 0));
    EXPECT_FLOAT_EQ(transposed(0, 1), m1(1, 0));
    EXPECT_FLOAT_EQ(transposed(0, 2), m1(2, 0));
    EXPECT_FLOAT_EQ(transposed(1, 0), m1(0, 1));
    EXPECT_FLOAT_EQ(transposed(1, 1), m1(1, 1));
    EXPECT_FLOAT_EQ(transposed(1, 2), m1(2, 1));
    EXPECT_FLOAT_EQ(transposed(2, 0), m1(0, 2));
    EXPECT_FLOAT_EQ(transposed(2, 1), m1(1, 2));
    EXPECT_FLOAT_EQ(transposed(2, 2), m1(2, 2));
}

TEST_F(MatTest, Inverse) {
    Mat3f m{
        2, 0, 0,
        0, 3, 0,
        0, 0, 4
    };
    
    Mat3f inverse = m.inversed();
    Mat3f product = m * inverse;
    
    // Should be close to identity
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (i == j) {
                EXPECT_NEAR(product(i, j), 1.0f, 1e-6f);
            } else {
                EXPECT_NEAR(product(i, j), 0.0f, 1e-6f);
            }
        }
    }
}

TEST_F(MatTest, ScalingMatrix) {
    Mat3f scale = Mat3f::scaling(2, 3, 4);
    
    EXPECT_FLOAT_EQ(scale(0, 0), 2);
    EXPECT_FLOAT_EQ(scale(1, 1), 3);
    EXPECT_FLOAT_EQ(scale(2, 2), 4);
    
    // Off-diagonal elements should be zero
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (i != j) {
                EXPECT_FLOAT_EQ(scale(i, j), 0);
            }
        }
    }
}

TEST_F(MatTest, Mat4Operations) {
    Mat4f m4 = Mat4f::identity();
    
    EXPECT_FLOAT_EQ(m4(0, 0), 1);
    EXPECT_FLOAT_EQ(m4(1, 1), 1);
    EXPECT_FLOAT_EQ(m4(2, 2), 1);
    EXPECT_FLOAT_EQ(m4(3, 3), 1);
    
    Mat4f translation = Mat4f::translation(1, 2, 3);
    EXPECT_FLOAT_EQ(translation(0, 3), 1);
    EXPECT_FLOAT_EQ(translation(1, 3), 2);
    EXPECT_FLOAT_EQ(translation(2, 3), 3);
    
    Mat4f scaling = Mat4f::scaling(2, 3, 4);
    EXPECT_FLOAT_EQ(scaling(0, 0), 2);
    EXPECT_FLOAT_EQ(scaling(1, 1), 3);
    EXPECT_FLOAT_EQ(scaling(2, 2), 4);
}

TEST_F(MatTest, Mat4VectorMultiplication) {
    Mat4f m = Mat4f::translation(1, 2, 3);
    Vec4f v{1, 1, 1, 1};
    Vec4f result = m * v;
    
    EXPECT_FLOAT_EQ(result.x, 2);
    EXPECT_FLOAT_EQ(result.y, 3);
    EXPECT_FLOAT_EQ(result.z, 4);
    EXPECT_FLOAT_EQ(result.w, 1);
}

TEST_F(MatTest, Comparison) {
    Mat3f m1_copy = m1;
    EXPECT_EQ(m1, m1_copy);
    EXPECT_NE(m1, m2);
}

TEST_F(MatTest, ColumnAccess) {
    Vec3f col0 = m1.column(0);
    EXPECT_FLOAT_EQ(col0.x, 1);
    EXPECT_FLOAT_EQ(col0.y, 4);
    EXPECT_FLOAT_EQ(col0.z, 7);
    
    Vec3f col1 = m1.column(1);
    EXPECT_FLOAT_EQ(col1.x, 2);
    EXPECT_FLOAT_EQ(col1.y, 5);
    EXPECT_FLOAT_EQ(col1.z, 8);
}

TEST_F(MatTest, RowAccess) {
    Vec3f row0 = m1.row(0);
    EXPECT_FLOAT_EQ(row0.x, 1);
    EXPECT_FLOAT_EQ(row0.y, 2);
    EXPECT_FLOAT_EQ(row0.z, 3);
    
    Vec3f row1 = m1.row(1);
    EXPECT_FLOAT_EQ(row1.x, 4);
    EXPECT_FLOAT_EQ(row1.y, 5);
    EXPECT_FLOAT_EQ(row1.z, 6);
}
