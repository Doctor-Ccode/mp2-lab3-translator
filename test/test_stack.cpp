#include "translator.h"
#include <gtest.h>

TEST(Stack, starts_empty)
{
  Stack<int> s;
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(0u, s.size());
}

TEST(Stack, top_does_not_remove_element)
{
  Stack<std::string> s;
  s.push("first");
  s.push("last");
  EXPECT_EQ("last", s.top());
  EXPECT_EQ(2u, s.size());
  EXPECT_EQ("last", s.pop());
  EXPECT_EQ("first", s.top());
}

TEST(Stack, pops_in_reverse_order)
{
  Stack<int> s;
  for (int i = 1; i <= 100; ++i)
    s.push(i);
  for (int i = 100; i >= 1; --i)
    ASSERT_EQ(i, s.pop());
  EXPECT_TRUE(s.empty());
}

TEST(Stack, cannot_read_empty_stack)
{
  Stack<int> s;
  EXPECT_THROW(s.top(), std::out_of_range);
  EXPECT_THROW(s.pop(), std::out_of_range);
}

TEST(Stack, can_push_after_removing_last_element)
{
  Stack<int> s;
  s.push(1);
  s.pop();
  s.push(2);
  EXPECT_EQ(2, s.pop());
}

TEST(Stack, copying_keeps_stacks_independent)
{
  Stack<int> s;
  s.push(5);
  Stack<int> copy = s;
  copy.pop();
  EXPECT_EQ(5, s.top());
}
