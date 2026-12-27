#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include "translator.h"

TEST(VectorTest, DefaultConstructedIsEmpty) {
Vector<int> v;
EXPECT_TRUE(v.empty());
EXPECT_EQ(v.size(), 0u);
EXPECT_EQ(v.capacity(), 0u);
}

TEST(VectorTest, ConstructWithSizeAndValue) {
Vector<int> v(4, 7);
EXPECT_EQ(v.size(), 4u);
for (size_t i = 0; i < v.size(); ++i) {
EXPECT_EQ(v[i], 7);
}
}

TEST(VectorTest, InitializerListAndEquality) {
Vector<int> a{1, 2, 3};
Vector<int> b{1, 2, 3};
Vector<int> c{1, 2, 4};
EXPECT_EQ(a, b);
EXPECT_NE(a, c);
}

TEST(VectorTest, PushBackAndGrow) {
Vector<int> v;
for (int i = 0; i < 20; ++i) {
v.push_back(i);
}
EXPECT_EQ(v.size(), 20u);
EXPECT_GE(v.capacity(), 20u);
EXPECT_EQ(v.front(), 0);
EXPECT_EQ(v.back(), 19);
EXPECT_EQ(v.at(10), 10);
}

TEST(VectorTest, PushBackSelfReferenceOnRealloc) {
Vector<std::string> v{"alpha", "beta", "gamma", "delta"};
ASSERT_EQ(v.size(), v.capacity());
v.push_back(v[0]);
EXPECT_EQ(v.size(), 5u);
EXPECT_EQ(v.back(), "alpha");
}

TEST(VectorTest, PopBackAndClear) {
Vector<int> v{10, 20, 30};
v.pop_back();
EXPECT_EQ(v.size(), 2u);
EXPECT_EQ(v.back(), 20);
v.clear();
EXPECT_TRUE(v.empty());
EXPECT_THROW(v.pop_back(), std::out_of_range);
}

TEST(VectorTest, OutOfRangeThrows) {
Vector<int> v;
EXPECT_THROW(v.front(), std::out_of_range);
EXPECT_THROW(v.back(), std::out_of_range);
EXPECT_THROW(v.at(0), std::out_of_range);
v.push_back(42);
EXPECT_THROW(v.at(1), std::out_of_range);
}

TEST(VectorTest, ResizeWorksBothWays) {
Vector<int> v{1, 2};
v.resize(5, 9);
EXPECT_EQ(v.size(), 5u);
EXPECT_EQ(v[1], 2);
EXPECT_EQ(v[2], 9);
EXPECT_EQ(v[4], 9);
v.resize(1);
EXPECT_EQ(v.size(), 1u);
EXPECT_EQ(v[0], 1);
}

TEST(VectorTest, CopyAndMoveSemantics) {
Vector<int> orig{1, 2, 3};
Vector<int> copy(orig);
copy[0] = 99;
EXPECT_EQ(orig[0], 1);
EXPECT_EQ(copy[0], 99);

Vector<int> moved(std::move(copy));
EXPECT_EQ(moved.size(), 3u);
EXPECT_EQ(moved[0], 99);
EXPECT_TRUE(copy.empty());

Vector<int> assigned;
assigned = orig;
EXPECT_EQ(assigned, orig);
}