#include "translator.h"
#include <gtest.h>

TEST(Vector, default_constructor_creates_empty_vector)
{
  Vector<int> v;
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(0u, v.size());
}

TEST(Vector, numeric_elements_are_initialized_with_zero)
{
  const Vector<int> v(3);
  ASSERT_EQ(3u, v.size());
  EXPECT_EQ(0, v[0]);
  EXPECT_EQ(0, v.at(2));
}

TEST(Vector, rejects_excessive_size)
{
  EXPECT_THROW(Vector<int>(MAX_VECTOR_SIZE + 1), std::out_of_range);
}

TEST(Vector, at_checks_both_const_and_mutable_access)
{
  Vector<int> v(2);
  v.at(1) = 17;
  const Vector<int>& view = v;
  EXPECT_EQ(17, view.at(1));
  EXPECT_THROW(v.at(2), std::out_of_range);
  EXPECT_THROW(view.at(2), std::out_of_range);
}

TEST(Vector, back_and_pop_on_empty_vector_throw)
{
  Vector<int> v;
  EXPECT_THROW(v.back(), std::out_of_range);
  EXPECT_THROW(v.pop_back(), std::out_of_range);
}

TEST(Vector, growing_keeps_all_elements_in_order)
{
  Vector<int> v;
  for (int i = 0; i < 1000; ++i)
    v.push_back(i);
  ASSERT_EQ(1000u, v.size());
  for (int i = 999; i >= 0; --i)
  {
    ASSERT_EQ(i, v.back());
    v.pop_back();
  }
  EXPECT_TRUE(v.empty());
}

TEST(Vector, can_append_own_element_during_reallocation)
{
  Vector<std::string> v(1);
  v[0] = "first";
  v.push_back(v[0]);
  EXPECT_EQ("first", v.back());
}

TEST(Vector, copy_has_independent_storage)
{
  Vector<int> a(2);
  a[1] = 15;
  Vector<int> b(a);
  EXPECT_EQ(a, b);
  b[1] = 9;
  EXPECT_NE(a, b);
  EXPECT_EQ(15, a[1]);
}

TEST(Vector, assignment_replaces_contents_and_size)
{
  Vector<int> a(4), b(1);
  b[0] = 8;
  a = b;
  b.pop_back();
  ASSERT_EQ(1u, a.size());
  EXPECT_EQ(8, a[0]);
  EXPECT_NE(a, b);
}

TEST(Vector, move_transfers_contents_and_source_can_be_reused)
{
  Vector<int> a(2);
  a[0] = 3;
  Vector<int> b(static_cast<Vector<int>&&>(a));
  EXPECT_TRUE(a.empty());
  a.push_back(4);
  EXPECT_EQ(4, a.back());
  a = static_cast<Vector<int>&&>(b);
  EXPECT_TRUE(b.empty());
  ASSERT_EQ(2u, a.size());
  EXPECT_EQ(3, a[0]);
}

TEST(Vector, writes_elements_to_stream)
{
  Vector<int> v(2);
  v[0] = 3;
  v[1] = 7;
  testing::Message stream;
  stream << v;
  EXPECT_EQ("3 7 ", stream.GetString());
}
