#include "matrix_set.hpp"

#include <gtest/gtest.h>
#include <sstream>
#include <utility>

TEST(MatrixSetTest, EmptySet) {
    Matrix2x2Set set;

    EXPECT_TRUE(set.empty());
    EXPECT_EQ(set.size(), 0u);
    EXPECT_EQ(set.capacity(), 0u);
    EXPECT_FALSE(set.contains(Matrix2x2{}));
    EXPECT_FALSE(set.remove(Matrix2x2{}));
}

TEST(MatrixSetTest, AddAndDuplicate) {
    Matrix2x2Set set;
    Matrix2x2 m(1, 2, 3, 4);

    EXPECT_TRUE(set.add(m));
    EXPECT_FALSE(set.add(m));

    EXPECT_EQ(set.size(), 1u);
    EXPECT_EQ(set.capacity(), 4u);
    EXPECT_TRUE(set.contains(m));
    EXPECT_FALSE(set.empty());
}

TEST(MatrixSetTest, EpsilonDuplicate) {
    Matrix2x2Set set;

    Matrix2x2 a(0.1 + 0.2, 2, 3, 4);
    Matrix2x2 b(0.3, 2, 3, 4);

    EXPECT_TRUE(set.add(a));
    EXPECT_FALSE(set.add(b));

    EXPECT_EQ(set.size(), 1u);
    EXPECT_TRUE(set.contains(b));
    EXPECT_TRUE(set(b));

    EXPECT_TRUE(set.remove(b));
    EXPECT_TRUE(set.empty());
}

TEST(MatrixSetTest, Remove) {
    Matrix2x2Set set;

    Matrix2x2 a(1, 0, 0, 0);
    Matrix2x2 b(2, 0, 0, 0);
    Matrix2x2 c(3, 0, 0, 0);

    set.add(a);
    set.add(b);
    set.add(c);

    EXPECT_TRUE(set.remove(b));
    EXPECT_FALSE(set.remove(b));

    EXPECT_EQ(set.size(), 2u);
    EXPECT_TRUE(set.contains(a));
    EXPECT_TRUE(set.contains(c));
    EXPECT_FALSE(set.contains(b));

    EXPECT_TRUE(set.remove(a));
    EXPECT_TRUE(set.remove(c));
    EXPECT_TRUE(set.empty());
    EXPECT_EQ(set.capacity(), 4u);
}

TEST(MatrixSetTest, SwapWithLast) {
    Matrix2x2Set set;

    set.add(Matrix2x2(1, 0, 0, 0));
    set.add(Matrix2x2(2, 0, 0, 0));
    set.add(Matrix2x2(3, 0, 0, 0));

    set.remove(Matrix2x2(1, 0, 0, 0));

    std::ostringstream os;
    os << set;

    EXPECT_EQ(os.str(),
        "{ [[3, 0], [0, 0]], [[2, 0], [0, 0]] }");
}

TEST(MatrixSetTest, MembershipOperator) {
    Matrix2x2Set set;

    Matrix2x2 a(1, 2, 3, 4);
    Matrix2x2 b(5, 6, 7, 8);

    set.add(a);

    EXPECT_EQ(set(a), set.contains(a));
    EXPECT_EQ(set(b), set.contains(b));

    EXPECT_TRUE(set(a));
    EXPECT_FALSE(set(b));
}

TEST(MatrixSetTest, CopyConstructor) {
    Matrix2x2Set original;

    Matrix2x2 a(1, 2, 3, 4);
    Matrix2x2 b(5, 6, 7, 8);

    original.add(a);

    Matrix2x2Set copy(original);

    EXPECT_EQ(copy, original);

    copy.remove(a);
    copy.add(b);

    EXPECT_TRUE(copy.contains(b));
    EXPECT_TRUE(original.contains(a));
    EXPECT_FALSE(original.contains(b));
}

TEST(MatrixSetTest, CopyAssignment) {
    Matrix2x2Set a;
    Matrix2x2Set b;

    Matrix2x2 m1(1, 2, 3, 4);
    Matrix2x2 m2(5, 6, 7, 8);

    a.add(m1);
    b.add(m2);

    b = a;

    EXPECT_EQ(a, b);

    b.remove(m1);
    b.add(m2);

    EXPECT_TRUE(a.contains(m1));
    EXPECT_FALSE(a.contains(m2));
    EXPECT_TRUE(b.contains(m2));
}

TEST(MatrixSetTest, MoveConstructor) {
    Matrix2x2Set source;
    Matrix2x2 m(1, 2, 3, 4);

    source.add(m);

    Matrix2x2Set target(std::move(source));

    EXPECT_TRUE(target.contains(m));
    EXPECT_EQ(target.size(), 1u);

    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.capacity(), 0u);

    EXPECT_TRUE(source.add(m));
}

TEST(MatrixSetTest, MoveAssignment) {
    Matrix2x2Set source;
    Matrix2x2Set target;

    Matrix2x2 m(1, 2, 3, 4);
    Matrix2x2 old(5, 6, 7, 8);

    source.add(m);
    target.add(old);

    target = std::move(source);

    EXPECT_TRUE(target.contains(m));
    EXPECT_FALSE(target.contains(old));
    EXPECT_EQ(target.size(), 1u);

    EXPECT_TRUE(source.empty());
    EXPECT_EQ(source.capacity(), 0u);

    EXPECT_TRUE(source.add(old));
}

TEST(MatrixSetTest, SelfAssignment) {
    Matrix2x2Set set;
    Matrix2x2 m(1, 2, 3, 4);

    set.add(m);

    Matrix2x2Set& alias = set;

    set = alias;

    EXPECT_EQ(set.size(), 1u);
    EXPECT_TRUE(set.contains(m));

    set = std::move(alias);

    EXPECT_EQ(set.size(), 1u);
    EXPECT_TRUE(set.contains(m));
}

TEST(MatrixSetTest, CompoundOperators) {
    Matrix2x2Set set;

    Matrix2x2 a(1, 0, 0, 0);
    Matrix2x2 b(2, 0, 0, 0);

    EXPECT_EQ(&((set += a) += b), &set);
    EXPECT_EQ(set.size(), 2u);

    EXPECT_EQ(&((set -= a) -= b), &set);
    EXPECT_TRUE(set.empty());
}

TEST(MatrixSetTest, SetOperations) {
    Matrix2x2 a(1, 0, 0, 0);
    Matrix2x2 b(2, 0, 0, 0);
    Matrix2x2 c(3, 0, 0, 0);

    Matrix2x2Set first;
    Matrix2x2Set second;

    (first += a) += b;
    (second += b) += c;

    Matrix2x2Set united = first | second;
    Matrix2x2Set intersection = first & second;
    Matrix2x2Set difference = first - second;

    EXPECT_EQ(united.size(), 3u);
    EXPECT_TRUE(united.contains(a));
    EXPECT_TRUE(united.contains(b));
    EXPECT_TRUE(united.contains(c));

    EXPECT_EQ(intersection.size(), 1u);
    EXPECT_TRUE(intersection.contains(b));

    EXPECT_EQ(difference.size(), 1u);
    EXPECT_TRUE(difference.contains(a));

    EXPECT_EQ(first.size(), 2u);
    EXPECT_EQ(second.size(), 2u);

    EXPECT_TRUE(first.contains(a));
    EXPECT_TRUE(first.contains(b));
    EXPECT_TRUE(second.contains(b));
    EXPECT_TRUE(second.contains(c));
}

TEST(MatrixSetTest, OperationsWithEmptySet) {
    Matrix2x2Set a;
    Matrix2x2Set empty;

    a.add(Matrix2x2(1, 2, 3, 4));

    EXPECT_EQ(a | empty, a);
    EXPECT_EQ(empty | a, a);
    EXPECT_TRUE((a & empty).empty());
    EXPECT_EQ(a - empty, a);
    EXPECT_TRUE((empty - a).empty());

    EXPECT_EQ(a | a, a);
    EXPECT_EQ(a & a, a);
    EXPECT_TRUE((a - a).empty());
}

TEST(MatrixSetTest, EqualityIgnoringOrder) {
    Matrix2x2Set first;
    Matrix2x2Set second;

    Matrix2x2 a(1, 0, 0, 0);
    Matrix2x2 b(2, 0, 0, 0);

    (first += a) += b;
    (second += b) += a;

    EXPECT_TRUE(first == second);
    EXPECT_FALSE(first != second);

    second.remove(a);
    second.add(Matrix2x2(3, 0, 0, 0));

    EXPECT_FALSE(first == second);
    EXPECT_TRUE(first != second);
}

TEST(MatrixSetTest, Output) {
    Matrix2x2Set set;

    std::ostringstream empty_output;
    empty_output << set;

    EXPECT_EQ(empty_output.str(), "{ }");

    set.add(Matrix2x2(1, 2, 3, 4));
    set.add(Matrix2x2(5, 6, 7, 8));

    std::ostringstream output;
    output << set;

    EXPECT_EQ(output.str(),
        "{ [[1, 2], [3, 4]], [[5, 6], [7, 8]] }");
}

TEST(MatrixSetTest, CapacityGrowth) {
    Matrix2x2Set set;

    for (int i = 0; i < 4; ++i) {
        EXPECT_TRUE(set.add(Matrix2x2(i, 0, 0, 0)));
        EXPECT_EQ(set.capacity(), 4u);
    }

    EXPECT_FALSE(set.add(Matrix2x2(0, 0, 0, 0)));
    EXPECT_EQ(set.capacity(), 4u);

    EXPECT_TRUE(set.add(Matrix2x2(4, 0, 0, 0)));
    EXPECT_EQ(set.capacity(), 8u);
}

TEST(MatrixSetTest, StressTest) {
    Matrix2x2Set set;
    std::size_t allocations = 0;

    for (int i = 0; i < 1000; ++i) {
        std::size_t old_capacity = set.capacity();

        ASSERT_TRUE(set.add(Matrix2x2(i, 0, 0, 0)));

        if (set.capacity() != old_capacity) {
            ++allocations;
        }
    }

    EXPECT_EQ(set.size(), 1000u);
    EXPECT_EQ(set.capacity(), 1000u);
    EXPECT_EQ(allocations, 250u);

    for (int i = 0; i < 1000; ++i) {
        Matrix2x2 m(i, 0, 0, 0);

        EXPECT_TRUE(set.contains(m));
        EXPECT_FALSE(set.add(m));
    }

    EXPECT_EQ(set.size(), 1000u);
}
