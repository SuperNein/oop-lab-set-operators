#include "matrix.hpp"

#include <gtest/gtest.h>
#include <sstream>

TEST(MatrixTest, DefaultConstructor) {
    Matrix2x2 m;

    EXPECT_EQ(m, Matrix2x2(0, 0, 0, 0));
}

TEST(MatrixTest, Equality) {
    Matrix2x2 a(1, 2, 3, 4);
    Matrix2x2 b(1, 2, 3, 4);
    Matrix2x2 c(1, 2, 3, 5);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
}

TEST(MatrixTest, FloatingPointEquality) {
    Matrix2x2 a(0.1 + 0.2, 2, 3, 4);
    Matrix2x2 b(0.3, 2, 3, 4);

    EXPECT_EQ(a, b);
}

TEST(MatrixTest, EpsilonComparison) {
    Matrix2x2 a(1, 2, 3, 4);
    Matrix2x2 close(1 + 1e-10, 2, 3, 4);

    EXPECT_EQ(a, close);

    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            Matrix2x2 different = a;
            different.data[i][j] += 1e-6;

            EXPECT_NE(a, different);
        }
    }
}

TEST(MatrixTest, CopyIndependence) {
    Matrix2x2 original(1, 2, 3, 4);
    Matrix2x2 copy(original);

    EXPECT_EQ(original, copy);

    copy.data[0][0] = 100;

    EXPECT_NE(original, copy);
    EXPECT_DOUBLE_EQ(original.data[0][0], 1.0);
}

TEST(MatrixTest, Output) {
    std::ostringstream os;

    os << Matrix2x2(1, 2, 3, 4);

    EXPECT_EQ(os.str(), "[[1, 2], [3, 4]]");
}
