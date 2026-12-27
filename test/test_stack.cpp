#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include "translator.h"

TEST(StackTest, StartsEmptyAndThrows) {
Stack<int> s;
EXPECT_TRUE(s.empty());
EXPECT_EQ(s.size(), 0u);
EXPECT_THROW(s.top(), std::underflow_error);
EXPECT_THROW(s.pop(), std::underflow_error);
}

TEST(StackTest, LifoOrder) {
Stack<int> s;
s.push(1);
s.push(2);
s.push(3);
EXPECT_EQ(s.size(), 3u);
EXPECT_EQ(s.top(), 3);
s.pop();
EXPECT_EQ(s.top(), 2);
s.pop();
EXPECT_EQ(s.top(), 1);
s.pop();
EXPECT_TRUE(s.empty());
}

TEST(StackTest, WorksWithStringsAndClear) {
Stack<std::string> s;
s.push("first");
s.push("second");
EXPECT_EQ(s.top(), "second");
s.clear();
EXPECT_TRUE(s.empty());
EXPECT_THROW(s.pop(), std::underflow_error);
}

TEST(StackTest, CopyAndMoveAreIndependent) {
Stack<int> s;
s.push(10);
s.push(20);

Stack<int> copy(s);
copy.pop();
EXPECT_EQ(s.top(), 20);
EXPECT_EQ(copy.top(), 10);

Stack<int> moved(std::move(s));
EXPECT_EQ(moved.size(), 2u);
EXPECT_EQ(moved.top(), 20);
EXPECT_TRUE(s.empty());
}