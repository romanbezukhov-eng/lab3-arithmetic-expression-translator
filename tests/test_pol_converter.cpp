#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <gtest/gtest.h>
#include "lexer.h"
#include "pol_converter.h"
 
namespace {
 
polForm convert(const std::string& expr)
{
  Lexer lexer;
  PolConverter converter;
  return converter.toPolForm(lexer.tokenize(expr));
}
 
// Польская запись в виде строки: "1 2 3 * +"
std::string toString(const polForm& pol)
{
  std::ostringstream os;
  for (size_t i = 0; i < pol.size(); i++) {
    if (i > 0) {
      os << ' ';
    }
    Token t = pol[i];
    os << t;
  }
  return os.str();
}
 
std::string pol(const std::string& expr)
{
  return toString(convert(expr));
}
 
}  // namespace
 
// ============================== корректные вводы ==============================
 
TEST(PolConverter, can_convert_simple_expressions)
{
  EXPECT_EQ("5", pol("5"));
  EXPECT_EQ("x", pol("x"));
  EXPECT_EQ("1 2 +", pol("1+2"));
 
  polForm result = convert("a+b*c");  // переменные остаются переменными
  EXPECT_EQ("a b c * +", toString(result));
  EXPECT_EQ(TokenType::VARIABLE, result[0].getTokenType());
  EXPECT_EQ(TokenType::BINARYOP, result[3].getTokenType());
}
 
TEST(PolConverter, multiplication_has_higher_priority_than_addition)
{
  EXPECT_EQ("1 2 3 * +", pol("1+2*3"));
  EXPECT_EQ("1 2 * 3 +", pol("1*2+3"));
  EXPECT_EQ("1 2 + 3 4 * 5 / -", pol("1+2-3*4/5"));
}
 
TEST(PolConverter, operators_with_equal_priority_are_left_associative)
{
  EXPECT_EQ("8 3 - 2 -", pol("8-3-2"));
  EXPECT_EQ("8 4 / 2 /", pol("8/4/2"));
  EXPECT_EQ("1 2 - 3 +", pol("1-2+3"));
  EXPECT_EQ("1 2 / 3 *", pol("1/2*3"));
}
 
TEST(PolConverter, power_is_right_associative_and_has_highest_priority)
{
  EXPECT_EQ("2 3 2 ^ ^", pol("2^3^2"));
  EXPECT_EQ("2 3 2 ^ *", pol("2*3^2"));
  EXPECT_EQ("3 2 ^ 2 *", pol("3^2*2"));
}
 
TEST(PolConverter, brackets_change_order_of_operations)
{
  EXPECT_EQ("1 2 + 3 *", pol("(1+2)*3"));
  EXPECT_EQ("2 1 2 + *", pol("2*(1+2)"));
}
 
TEST(PolConverter, brackets_are_not_present_in_result)
{
  polForm result = convert("((1+2)*(3-4))");
 
  EXPECT_EQ("1 2 + 3 4 - *", toString(result));
  EXPECT_EQ(7u, result.size());
  EXPECT_EQ("1 2 + 3 *", pol("(((1+2)))*3"));
}
 
TEST(PolConverter, unary_minus_goes_right_after_its_operand)
{
  EXPECT_EQ("5 -", pol("-5"));
  EXPECT_EQ("1 2 + -", pol("-(1+2)"));
 
  polForm result = convert("-5");  // унарный минус остаётся унарным
  ASSERT_EQ(2u, result.size());
  EXPECT_EQ(TokenType::NUMBER, result[0].getTokenType());
  EXPECT_EQ(TokenType::UNARYOP, result[1].getTokenType());
}
 
TEST(PolConverter, unary_minus_has_lower_priority_than_power)
{
  EXPECT_EQ("2 2 ^ -", pol("-2^2"));  // -(2^2)
  EXPECT_EQ("2 2 - ^", pol("2^-2"));  // 2^(-2)
}
 
TEST(PolConverter, unary_minus_has_higher_priority_than_multiplication)
{
  EXPECT_EQ("2 - 3 *", pol("-2*3"));  // (-2)*3
  EXPECT_EQ("2 3 - *", pol("2*-3"));  // 2*(-3)
}
 
TEST(PolConverter, can_convert_functions)
{
  EXPECT_EQ("1 exp", pol("exp(1)"));
  EXPECT_EQ("2 log", pol("log(2)"));
  EXPECT_EQ("2 3 pow", pol("pow(2,3)"));
}
 
TEST(PolConverter, function_arguments_can_be_expressions_and_functions)
{
  EXPECT_EQ("1 1 + 2 3 * pow", pol("pow(1+1,2*3)"));
  EXPECT_EQ("0 exp 1 log pow", pol("pow(exp(0),log(1))"));
  EXPECT_EQ("2 2 3 pow pow", pol("pow(2,pow(2,3))"));
}
 
TEST(PolConverter, function_can_be_a_part_of_expression)
{
  EXPECT_EQ("2 1 exp * 1 +", pol("2*exp(1)+1"));
  EXPECT_EQ("0 exp -", pol("-exp(0)"));
  EXPECT_EQ("2 3 pow 1 2 pow *", pol("pow(2,3)*pow(1,2)"));
}
 
TEST(PolConverter, empty_input_gives_empty_result)
{
  EXPECT_EQ(0u, convert("").size());
}
 
// ============================== некорректные вводы ==============================
 
TEST(PolConverter, throws_on_unclosed_bracket)
{
  EXPECT_THROW(convert("(1+2"), std::invalid_argument);
  EXPECT_THROW(convert("((1+2)"), std::invalid_argument);
  EXPECT_THROW(convert("exp(1"), std::invalid_argument);
}
 
TEST(PolConverter, throws_on_extra_closing_bracket)
{
  EXPECT_THROW(convert("1+2)"), std::invalid_argument);
  EXPECT_THROW(convert("exp(1))"), std::invalid_argument);
  EXPECT_THROW(convert(")"), std::invalid_argument);
}
 
TEST(PolConverter, throws_on_comma_outside_brackets)
{
  EXPECT_THROW(convert("1,2"), std::invalid_argument);
}
 
TEST(PolConverter, throws_on_assignment_inside_expression)
{
  EXPECT_THROW(convert("a=1"), std::invalid_argument);
}
 