#include <cmath>
#include <initializer_list>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <gtest/gtest.h>
#include "lexer.h"
#include "pol_calculator.h"
#include "pol_converter.h"
#include "translator.h"
 
namespace {
 
using Variables = std::map<std::string, double>;
 
// Строка -> лексер -> польская запись -> результат
double calc(const std::string& expr, const Variables& vars = {})
{
  Lexer lexer;
  PolConverter converter;
  PolCalculator calculator;
  return calculator.calculate(converter.toPolForm(lexer.tokenize(expr)), vars);
}
 
// Помощники, чтобы собирать польскую запись вручную (для проверки внутренних ошибок)
Token num(double value)                  { return Token(TokenType::NUMBER, value, "", 0); }
Token var(const std::string& name)       { return Token(TokenType::VARIABLE, 0, name, 0); }
Token binary(const std::string& op)      { return Token(TokenType::BINARYOP, 0, op, 3); }
Token unaryMinus()                       { return Token(TokenType::UNARYOP, 0, "-", 2); }
Token func(const std::string& name)      { return Token(TokenType::FUNCTION, 0, name, 0); }
 
polForm makePol(std::initializer_list<Token> tokens)
{
  polForm result;
  for (const Token& t : tokens) {
    result.push_back(t);
  }
  return result;
}
 
double calcPol(const polForm& pol, const Variables& vars = {})
{
  PolCalculator calculator;
  return calculator.calculate(pol, vars);
}
 
// Translator печатает подробный отчёт в std::cout, в тестах он только мешает
class CoutSilencer {
public:
  CoutSilencer() : old(std::cout.rdbuf(sink.rdbuf())) {}
  ~CoutSilencer() { std::cout.rdbuf(old); }
private:
  std::ostringstream sink;
  std::streambuf* old;
};
 
}  // namespace
 
// ============================== PolCalculator: корректные вводы ==============================
 
TEST(PolCalculator, can_add_and_subtract)
{
  EXPECT_DOUBLE_EQ(42, calc("42"));
  EXPECT_DOUBLE_EQ(3, calc("1+2"));
  EXPECT_DOUBLE_EQ(-3, calc("5-8"));
  EXPECT_DOUBLE_EQ(3, calc("10-4-3"));
}
 
TEST(PolCalculator, can_multiply_and_divide)
{
  EXPECT_DOUBLE_EQ(12, calc("3*4"));
  EXPECT_DOUBLE_EQ(3.5, calc("7/2"));
  EXPECT_DOUBLE_EQ(2, calc("100/10/5"));
}
 
TEST(PolCalculator, respects_priority_and_brackets)
{
  EXPECT_DOUBLE_EQ(14, calc("2+3*4"));
  EXPECT_DOUBLE_EQ(20, calc("(2+3)*4"));
  EXPECT_DOUBLE_EQ(25, calc("((2+3))*((1+4))"));
}
 
TEST(PolCalculator, can_raise_to_power)
{
  EXPECT_DOUBLE_EQ(1024, calc("2^10"));
  EXPECT_DOUBLE_EQ(512, calc("2^3^2"));   // 2^(3^2), а не (2^3)^2
  EXPECT_DOUBLE_EQ(0.5, calc("2^-1"));
}
 
TEST(PolCalculator, can_calculate_unary_minus)
{
  EXPECT_DOUBLE_EQ(-5, calc("-5"));
  EXPECT_DOUBLE_EQ(-5, calc("-(2+3)"));
  EXPECT_DOUBLE_EQ(-6, calc("2*-3"));
  EXPECT_DOUBLE_EQ(3, calc("-(-3)"));
  EXPECT_DOUBLE_EQ(8, calc("5--3"));
  EXPECT_DOUBLE_EQ(-4, calc("-2^2"));     // -(2^2)
  EXPECT_DOUBLE_EQ(4, calc("(-2)^2"));
}
 
TEST(PolCalculator, can_calculate_fractional_numbers)
{
  EXPECT_DOUBLE_EQ(3.75, calc("1.5+2.25"));
  EXPECT_DOUBLE_EQ(10, calc("2.5*4"));
  EXPECT_DOUBLE_EQ(10.25, calc("10.75-0.5"));
  EXPECT_NEAR(0.3, calc("0.1+0.2"), 1e-12);
}
 
TEST(PolCalculator, can_use_variables)
{
  Variables vars = {{"a", 3}, {"b", 4}, {"PI", 3.14159265358979}};
 
  EXPECT_DOUBLE_EQ(10, calc("a*2+b", vars));
  EXPECT_DOUBLE_EQ(81, calc("a^b", vars));
  EXPECT_NEAR(6.28318530717958, calc("2*PI", vars), 1e-12);
}
 
TEST(PolCalculator, can_calculate_exp_and_log)
{
  EXPECT_DOUBLE_EQ(1, calc("exp(0)"));
  EXPECT_DOUBLE_EQ(std::exp(1.0), calc("exp(1)"));
  EXPECT_DOUBLE_EQ(0, calc("log(1)"));
  EXPECT_NEAR(2, calc("log(exp(2))"), 1e-12);
  EXPECT_NEAR(5, calc("exp(log(5))"), 1e-12);
}
 
TEST(PolCalculator, can_calculate_pow)
{
  EXPECT_DOUBLE_EQ(8, calc("pow(2,3)"));
  EXPECT_DOUBLE_EQ(64, calc("pow(1+1,2*3)"));
  EXPECT_DOUBLE_EQ(256, calc("pow(2,pow(2,3))"));
  EXPECT_NEAR(std::sqrt(2.0), calc("pow(2,0.5)"), 1e-12);
}
 
TEST(PolCalculator, functions_accept_negative_arguments)
{
  EXPECT_DOUBLE_EQ(-8, calc("pow(-2,3)"));
  EXPECT_DOUBLE_EQ(0.5, calc("pow(2,-1)"));
  EXPECT_DOUBLE_EQ(1, calc("exp(-0)"));
}
 
TEST(PolCalculator, can_calculate_expression_with_functions)
{
  EXPECT_DOUBLE_EQ(10, calc("2+pow(2,3)*exp(0)-log(1)"));
}
 
// ============================== PolCalculator: некорректные вводы ==============================
 
TEST(PolCalculator, throws_on_division_by_zero)
{
  EXPECT_THROW(calc("1/0"), std::runtime_error);
  EXPECT_THROW(calc("1/(2-2)"), std::runtime_error);
  EXPECT_THROW(calc("0/0"), std::runtime_error);
}
 
TEST(PolCalculator, throws_on_log_of_non_positive_number)
{
  EXPECT_THROW(calc("log(0)"), std::runtime_error);
  EXPECT_THROW(calc("log(-1)"), std::runtime_error);
  EXPECT_THROW(calc("log(1-2)"), std::runtime_error);
}
 
TEST(PolCalculator, throws_on_unknown_variable)
{
  EXPECT_THROW(calc("x+1"), std::out_of_range);
  EXPECT_THROW(calc("a+b", {{"a", 1}}), std::out_of_range);
  EXPECT_THROW(calcPol(makePol({var("x")})), std::out_of_range);
}
 
TEST(PolCalculator, throws_when_not_enough_operands)
{
  EXPECT_THROW(calcPol(makePol({binary("+")})), std::runtime_error);
  EXPECT_THROW(calcPol(makePol({num(1), binary("+")})), std::runtime_error);
  EXPECT_THROW(calcPol(makePol({unaryMinus()})), std::runtime_error);
  EXPECT_THROW(calcPol(makePol({num(2), func("pow")})), std::runtime_error);
  EXPECT_THROW(calcPol(makePol({func("exp")})), std::runtime_error);
}
 
TEST(PolCalculator, throws_when_polish_form_is_empty_or_has_extra_operands)
{
  EXPECT_THROW(calcPol(polForm{}), std::runtime_error);
  EXPECT_THROW(calcPol(makePol({num(1), num(2)})), std::runtime_error);
  EXPECT_THROW(calcPol(makePol({num(1), num(2), num(3), binary("+")})), std::runtime_error);
}
 
TEST(PolCalculator, throws_on_unknown_function_operator_or_token)
{
  EXPECT_THROW(calcPol(makePol({num(1), func("sin")})), std::runtime_error);
  EXPECT_THROW(calcPol(makePol({num(1), num(2), binary("%")})), std::invalid_argument);
  EXPECT_THROW(calcPol(makePol({Token(TokenType::LEFTBRACKET, 0, "(", 0)})), std::runtime_error);
}
 
// ============================== Translator: сквозные тесты ==============================
 
class TranslatorTest : public ::testing::Test {
protected:
  void SetUp() override
  {
    vars["PI"] = 3.14159265358979;
    vars["E"] = 2.71828182845905;
    vars["F"] = 1.6180339887;
  }
 
  Variables vars;
  Translator translator;
 
private:
  CoutSilencer silencer;
};
 
TEST_F(TranslatorTest, returns_value_of_expression)
{
  std::optional<double> result = translator.translate("1+2*3", vars);
 
  ASSERT_TRUE(result.has_value());
  EXPECT_DOUBLE_EQ(7, *result);
 
  // константы PI, E, F лежат в vars
  EXPECT_NEAR(6.28318530717958, *translator.translate("2*PI", vars), 1e-12);
  EXPECT_NEAR(2.71828182845905, *translator.translate("E", vars), 1e-12);
}
 
TEST_F(TranslatorTest, assignment_stores_value_and_returns_nothing)
{
  std::optional<double> result = translator.translate("a=2+3", vars);
 
  EXPECT_FALSE(result.has_value());
  ASSERT_EQ(1u, vars.count("a"));
  EXPECT_DOUBLE_EQ(5, vars["a"]);
}
 
TEST_F(TranslatorTest, can_use_and_reassign_variable)
{
  translator.translate("a=2", vars);
  EXPECT_DOUBLE_EQ(20, *translator.translate("a*10", vars));
 
  translator.translate("a=a+1", vars);
  EXPECT_DOUBLE_EQ(3, vars["a"]);
}
 
TEST_F(TranslatorTest, can_assign_negative_number)
{
  translator.translate("a=-3", vars);
 
  EXPECT_DOUBLE_EQ(-3, vars["a"]);
}
 
TEST_F(TranslatorTest, can_calculate_expression_with_spaces)
{
  translator.translate(" a = 2 * ( 3 + 4 ) ", vars);
 
  EXPECT_DOUBLE_EQ(14, vars["a"]);
  EXPECT_DOUBLE_EQ(17, *translator.translate("pow(2,3)+exp(0)*(4-1)^2-log(1)", vars));
}
 
TEST_F(TranslatorTest, cannot_assign_to_constants)
{
  EXPECT_THROW(translator.translate("PI=3", vars), std::invalid_argument);
  EXPECT_THROW(translator.translate("E=1", vars), std::invalid_argument);
  EXPECT_THROW(translator.translate("F=0", vars), std::invalid_argument);
  EXPECT_DOUBLE_EQ(3.14159265358979, vars["PI"]);
}
 
TEST_F(TranslatorTest, throws_on_incorrect_expressions)
{
  const std::vector<std::string> invalid = {
    "a++3", ".3-3", "pow(2,2,2)", "exp(1))", "jhdf(2)",   // примеры из задания
    "", "   ", "2 3", "(1+2", "1+", "*3", "()", "exp()", "pow(2)",
    "=3", "3=4", "a=b=3", "a=", "1.5.2", "2a", "1 # 2", "pow(,2)", "1,2"
  };
 
  for (const std::string& expr : invalid) {
    SCOPED_TRACE(expr);
    EXPECT_THROW(translator.translate(expr, vars), std::invalid_argument);
  }
}
 
TEST_F(TranslatorTest, throws_runtime_error_on_math_errors)
{
  EXPECT_THROW(translator.translate("1/0", vars), std::runtime_error);
  EXPECT_THROW(translator.translate("1/(3-3)", vars), std::runtime_error);
  EXPECT_THROW(translator.translate("log(0)", vars), std::runtime_error);
}
 
TEST_F(TranslatorTest, throws_on_unknown_variable)
{
  EXPECT_THROW(translator.translate("x+1", vars), std::out_of_range);
  EXPECT_THROW(translator.translate("a=x", vars), std::out_of_range);
  EXPECT_EQ(0u, vars.count("a"));
}
 
TEST_F(TranslatorTest, failed_assignment_does_not_change_variables)
{
  translator.translate("a=1", vars);
 
  EXPECT_THROW(translator.translate("a=1/0", vars), std::runtime_error);
  EXPECT_THROW(translator.translate("a=2+", vars), std::invalid_argument);
  EXPECT_DOUBLE_EQ(1, vars["a"]);
}
 