#include "translator.h"
#include <gtest.h>

TEST(Translator, translation_returns_queue_of_tokens)
{
  auto q = Translator::Translate("12+x");
  ASSERT_EQ(3u, q.size());
  EXPECT_EQ("12", q.dequeue());
  EXPECT_EQ("x", q.dequeue());
  EXPECT_EQ("+", q.dequeue());
}

TEST(Translator, multiplication_precedes_addition)
{
  EXPECT_EQ("2 3 4 * +", Translator::ToRPN("2 + 3 * 4"));
  EXPECT_EQ(14, Translator::Evaluate("2 + 3 * 4"));
}

TEST(Translator, parentheses_change_order)
{
  EXPECT_EQ("2 3 + 4 *", Translator::ToRPN("(2+3)*4"));
  EXPECT_EQ(20, Translator::Evaluate("(2+3)*4"));
}

TEST(Translator, nested_parentheses_and_variables)
{
  const int vars[][2] = {{'a', 2}, {'b', 8}, {'c', 5}, {'d', 4}};
  EXPECT_EQ("a b c - d 1 + * +", Translator::ToRPN("a+((b-c)*(d+1))"));
  EXPECT_EQ(17, Translator::Evaluate("a+((b-c)*(d+1))", vars));
}

TEST(Translator, equal_priority_operators_are_left_associative)
{
  EXPECT_EQ("24 4 / 3 *", Translator::ToRPN("24/4*3"));
  EXPECT_EQ(18, Translator::Evaluate("24/4*3"));
  EXPECT_EQ(5, Translator::Evaluate("12-4-3"));
}

TEST(Translator, accepts_whitespace_and_multidigit_numbers)
{
  EXPECT_EQ("103 25 -", Translator::ToRPN(" 103\t-\n25 "));
  EXPECT_EQ(78, Translator::Evaluate(" 103\t-\n25 "));
}

TEST(Translator, single_operand_is_valid)
{
  EXPECT_EQ(42, Translator::Evaluate("((42))"));
  EXPECT_EQ(-6, Translator::Evaluate("x", {{'x', -6}}));
  const int vars[][2] = {{'x', 7}, {'X', -2}};
  EXPECT_EQ(12, Translator::Evaluate("x + X + x", vars));
}

TEST(Translator, unary_signs_apply_to_numbers_variables_and_groups)
{
  EXPECT_EQ("2 x 3 + u- *", Translator::ToRPN("2*-(x+3)"));
  EXPECT_EQ(-14, Translator::Evaluate("2*-(x+3)", {{'x', 4}}));
  EXPECT_EQ(-4, Translator::Evaluate("-x", {{'x', 4}}));
  EXPECT_EQ(5, Translator::Evaluate("--2 + +3"));
  EXPECT_EQ(7, Translator::Evaluate("5--2"));
}

TEST(Translator, integer_division_truncates_towards_zero)
{
  EXPECT_EQ(-2, Translator::Evaluate("-7/3"));
  EXPECT_EQ(2, Translator::Evaluate("7/3"));
}

TEST(Translator, rejects_empty_input_and_empty_group)
{
  EXPECT_THROW(Translator::Translate(""), std::invalid_argument);
  EXPECT_THROW(Translator::Translate("   "), std::invalid_argument);
  EXPECT_THROW(Translator::Translate("1 + ()"), std::invalid_argument);
}

TEST(Translator, rejects_unbalanced_parentheses)
{
  EXPECT_THROW(Translator::ToRPN("(1+2"), std::invalid_argument);
  EXPECT_THROW(Translator::ToRPN("1+2)"), std::invalid_argument);
}

TEST(Translator, rejects_missing_operators)
{
  EXPECT_THROW(Translator::ToRPN("a b"), std::invalid_argument);
  EXPECT_THROW(Translator::ToRPN("2(3+4)"), std::invalid_argument);
  EXPECT_THROW(Translator::ToRPN("(1)2"), std::invalid_argument);
}

TEST(Translator, rejects_missing_operands)
{
  EXPECT_THROW(Translator::ToRPN("1+"), std::invalid_argument);
  EXPECT_THROW(Translator::ToRPN("*2"), std::invalid_argument);
  EXPECT_THROW(Translator::ToRPN("2*/3"), std::invalid_argument);
}

TEST(Translator, rejects_unknown_symbols)
{
  EXPECT_THROW(Translator::ToRPN("a$1"), std::invalid_argument);
}

TEST(Translator, detects_undefined_variable)
{
  EXPECT_THROW(Translator::Evaluate("1+x"), std::invalid_argument);
}

TEST(Translator, detects_zero_divisor_after_evaluation)
{
  EXPECT_THROW(Translator::Evaluate("15/(3-3)"), std::invalid_argument);
}

TEST(Translator, checks_integer_limits)
{
  EXPECT_EQ(-2147483647 - 1, Translator::Evaluate("-2147483648"));
  EXPECT_THROW(Translator::Evaluate("2147483647+1"), std::overflow_error);
  EXPECT_THROW(Translator::Evaluate("2147483647*2"), std::overflow_error);
  EXPECT_THROW(Translator::Evaluate("-2147483648/-1"), std::overflow_error);
  EXPECT_THROW(Translator::Evaluate("999999999999999999999999"), std::overflow_error);
}
