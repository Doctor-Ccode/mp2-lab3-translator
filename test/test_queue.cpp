#include "translator.h"
#include <gtest.h>

TEST(Queue, empty_queue_rejects_reading)
{
  Queue<int> q;
  EXPECT_TRUE(q.empty());
  EXPECT_THROW(q.dequeue(), std::out_of_range);
  EXPECT_THROW(q.front(), std::out_of_range);
}

TEST(Queue, multiple_reads_preserve_first_element)
{
  Queue<int> q;
  q.enqueue(4);
  q.enqueue(8);
  EXPECT_EQ(4, q.front());
  EXPECT_EQ(4, q.front());
  EXPECT_EQ(2u, q.size());
}

TEST(Queue, new_elements_wait_until_output_stack_is_empty)
{
  Queue<std::string> q;
  q.enqueue("one");
  q.enqueue("two");
  EXPECT_EQ("one", q.dequeue());
  q.enqueue("three");
  q.enqueue("four");
  EXPECT_EQ(3u, q.size());
  EXPECT_EQ("two", q.dequeue());
  EXPECT_EQ("three", q.dequeue());
  EXPECT_EQ("four", q.dequeue());
  EXPECT_TRUE(q.empty());
}

TEST(Queue, copy_preserves_both_stacks)
{
  Queue<int> q;
  q.enqueue(1);
  q.front();
  q.enqueue(2);
  Queue<int> copy(q);
  EXPECT_EQ(1, copy.dequeue());
  EXPECT_EQ(2, copy.dequeue());
  EXPECT_EQ(1, q.front());
}

TEST(Queue, can_reuse_queue_after_multiple_transfers)
{
  Queue<int> q;
  for (int round = 0; round < 5; ++round)
  {
    for (int i = 0; i < 100; ++i)
      q.enqueue(i);
    for (int i = 0; i < 100; ++i)
      ASSERT_EQ(i, q.dequeue());
    EXPECT_TRUE(q.empty());
  }
}

TEST(CircularQueue, capacity_must_be_positive)
{
  EXPECT_THROW(CircularQueue<int>(0), std::invalid_argument);
}

TEST(CircularQueue, empty_queue_rejects_reading)
{
  CircularQueue<int> q(2);
  EXPECT_TRUE(q.empty());
  EXPECT_FALSE(q.full());
  EXPECT_THROW(q.front(), std::out_of_range);
  EXPECT_THROW(q.dequeue(), std::out_of_range);
}

TEST(CircularQueue, overflow_preserves_contents)
{
  CircularQueue<int> q(2);
  q.enqueue(1);
  q.enqueue(2);
  EXPECT_TRUE(q.full());
  EXPECT_THROW(q.enqueue(3), std::overflow_error);
  EXPECT_EQ(2u, q.size());
  EXPECT_EQ(1, q.dequeue());
  EXPECT_EQ(2, q.dequeue());
}

TEST(CircularQueue, tail_wraps_around_end_of_buffer)
{
  CircularQueue<int> q(3);
  q.enqueue(0);
  q.enqueue(1);
  for (int i = 2; i < 50; ++i)
  {
    q.enqueue(i);
    ASSERT_TRUE(q.full());
    ASSERT_EQ(i - 2, q.front());
    ASSERT_EQ(i - 2, q.dequeue());
  }
  EXPECT_EQ(48, q.dequeue());
  EXPECT_EQ(49, q.dequeue());
}

TEST(CircularQueue, single_cell_can_be_reused)
{
  CircularQueue<std::string> q(1);
  q.enqueue("A");
  EXPECT_EQ("A", q.dequeue());
  q.enqueue("B");
  EXPECT_TRUE(q.full());
  EXPECT_EQ("B", q.front());
}

TEST(CircularQueue, copy_preserves_order_after_wraparound)
{
  CircularQueue<int> q(2);
  q.enqueue(1);
  q.enqueue(2);
  q.dequeue();
  q.enqueue(3);
  CircularQueue<int> copy(q);
  EXPECT_EQ(2, copy.dequeue());
  EXPECT_EQ(3, copy.dequeue());
  EXPECT_EQ(2, q.front());
}
