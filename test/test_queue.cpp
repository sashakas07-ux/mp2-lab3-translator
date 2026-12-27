#include <gtest/gtest.h>
#include <stdexcept>
#include "translator.h"

TEST(CircularQueueTest, StartsEmptyAndThrows) {
CircularQueue<int> q;
EXPECT_TRUE(q.empty());
EXPECT_EQ(q.size(), 0u);
EXPECT_THROW(q.front(), std::underflow_error);
EXPECT_THROW(q.back(), std::underflow_error);
EXPECT_THROW(q.pop(), std::underflow_error);
}

TEST(CircularQueueTest, FifoAndWrapAround) {
CircularQueue<int> q(4);
q.push(1);
q.push(2);
q.push(3);
EXPECT_EQ(q.front(), 1);
EXPECT_EQ(q.back(), 3);

q.pop();
q.push(4);
q.push(5);  // оборачивает хвост в начало буфера
EXPECT_EQ(q.size(), 4u);
EXPECT_EQ(q.capacity(), 4u);
EXPECT_EQ(q.front(), 2);
EXPECT_EQ(q.back(), 5);

q.push(6);  // расширяет буфер с сохранением порядка FIFO
EXPECT_GT(q.capacity(), 4u);
for (int expected : {2, 3, 4, 5, 6}) {
EXPECT_EQ(q.front(), expected);
q.pop();
}
EXPECT_TRUE(q.empty());
}

TEST(CircularQueueTest, ClearAndReuseAfterMove) {
CircularQueue<int> q(2);
q.push(10);
q.push(20);
q.clear();
EXPECT_TRUE(q.empty());

q.push(30);
CircularQueue<int> moved(std::move(q));
EXPECT_EQ(moved.front(), 30);
EXPECT_TRUE(q.empty());
q.push(40);
EXPECT_EQ(q.front(), 40);
}

TEST(StackQueueTest, StartsEmptyAndThrows) {
StackQueue<int> q;
EXPECT_TRUE(q.empty());
EXPECT_EQ(q.size(), 0u);
EXPECT_THROW(q.front(), std::underflow_error);
EXPECT_THROW(q.pop(), std::underflow_error);
}

TEST(StackQueueTest, FifoWithInterleavedOperations) {
StackQueue<int> q;
q.push(1);
q.push(2);
q.push(3);
EXPECT_EQ(q.front(), 1);
q.pop();

q.push(4);
q.push(5);
for (int expected : {2, 3, 4, 5}) {
ASSERT_FALSE(q.empty());
EXPECT_EQ(q.front(), expected);
q.pop();
}
EXPECT_TRUE(q.empty());
}

TEST(StackQueueTest, CopyMoveAndClear) {
StackQueue<int> q;
q.push(7);
q.push(8);
StackQueue<int> copy(q);
copy.pop();
EXPECT_EQ(q.front(), 7);
EXPECT_EQ(copy.front(), 8);

StackQueue<int> moved(std::move(q));
EXPECT_EQ(moved.front(), 7);
EXPECT_TRUE(q.empty());

moved.clear();
EXPECT_TRUE(moved.empty());
}

TEST(QueueAliasTest, WorksAsCircularQueue) {
Queue<int> q;
q.push(100);
q.push(200);
EXPECT_EQ(q.front(), 100);
q.pop();
EXPECT_EQ(q.front(), 200);
}