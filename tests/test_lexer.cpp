
#include <stdexcept>
#include <string>
#include <vector>
#include <gtest/gtest.h>
#include "lexer.h"
#include "syntax_checker.h"

namespace {

std::vector<Token> lex(const std::string& expr)
{
  Lexer lexer;
  return lexer.tokenize(expr);
}

// Лексер + проверка синтаксиса
void check(const std::string& expr)
{
  SyntaxChecker checker;
  checker.syntaxCheck(lex(expr));
}

}  // namespace

// ============================== Lexer: корректные вводы ==============================

TEST(Lexer, can_tokenize_integer)
{
  std::vector<Token> tokens = lex("123");

  ASSERT_EQ(1u, tokens.size());
  EXPECT_EQ(TokenType::NUMBER, tokens[0].getTokenType());
  EXPECT_DOUBLE_EQ(123, tokens[0].getValue());
}

TEST(Lexer, can_tokenize_fractional_number)
{
  std::vector<Token> t = lex("3.5");
  ASSERT_EQ(1u, t.size());
  EXPECT_EQ(TokenType::NUMBER, t[0].getTokenType());
  EXPECT_DOUBLE_EQ(3.5, t[0].getValue());

  t = lex("10.75");
  ASSERT_EQ(1u, t.size());
  EXPECT_EQ(TokenType::NUMBER, t[0].getTokenType());
  EXPECT_DOUBLE_EQ(10.75, t[0].getValue());

  t = lex("0.125");
  ASSERT_EQ(1u, t.size());
  EXPECT_EQ(TokenType::NUMBER, t[0].getTokenType());
  EXPECT_DOUBLE_EQ(0.125, t[0].getValue());

  t = lex("1.5 + 2.5");
  ASSERT_EQ(3u, t.size());
  EXPECT_EQ(TokenType::NUMBER,   t[0].getTokenType()); EXPECT_DOUBLE_EQ(1.5, t[0].getValue());
  EXPECT_EQ(TokenType::BINARYOP, t[1].getTokenType()); EXPECT_EQ("+", t[1].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[2].getTokenType()); EXPECT_DOUBLE_EQ(2.5, t[2].getValue());

  t = lex("(1.5)");
  ASSERT_EQ(3u, t.size());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[0].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[1].getTokenType()); EXPECT_DOUBLE_EQ(1.5, t[1].getValue());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[2].getTokenType());

  t = lex("pow(1.5,2.5)");
  ASSERT_EQ(6u, t.size());
  EXPECT_EQ(TokenType::FUNCTION,     t[0].getTokenType()); EXPECT_EQ("pow", t[0].getData());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[1].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[2].getTokenType()); EXPECT_DOUBLE_EQ(1.5, t[2].getValue());
  EXPECT_EQ(TokenType::COMMA,        t[3].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[4].getTokenType()); EXPECT_DOUBLE_EQ(2.5, t[4].getValue());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[5].getTokenType());
}

TEST(Lexer, fractional_number_can_be_followed_by_any_binary_operator)
{
  const std::string operators = "+-*/^";

  for (char op : operators) {
    SCOPED_TRACE(op);
    std::vector<Token> t = lex(std::string("1.5") + op + "2");

    ASSERT_EQ(3u, t.size());
    EXPECT_EQ(TokenType::NUMBER,   t[0].getTokenType()); EXPECT_DOUBLE_EQ(1.5, t[0].getValue());
    EXPECT_EQ(TokenType::BINARYOP, t[1].getTokenType()); EXPECT_EQ(std::string(1, op), t[1].getData());
    EXPECT_EQ(TokenType::NUMBER,   t[2].getTokenType()); EXPECT_DOUBLE_EQ(2, t[2].getValue());
  }
}

TEST(Lexer, can_tokenize_all_binary_operators)
{
  std::vector<Token> t = lex("1+2-3*4/5^6");

  ASSERT_EQ(11u, t.size());
  EXPECT_EQ(TokenType::NUMBER,   t[0].getTokenType());  EXPECT_DOUBLE_EQ(1, t[0].getValue());
  EXPECT_EQ(TokenType::BINARYOP, t[1].getTokenType());  EXPECT_EQ("+", t[1].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[2].getTokenType());  EXPECT_DOUBLE_EQ(2, t[2].getValue());
  EXPECT_EQ(TokenType::BINARYOP, t[3].getTokenType());  EXPECT_EQ("-", t[3].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[4].getTokenType());  EXPECT_DOUBLE_EQ(3, t[4].getValue());
  EXPECT_EQ(TokenType::BINARYOP, t[5].getTokenType());  EXPECT_EQ("*", t[5].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[6].getTokenType());  EXPECT_DOUBLE_EQ(4, t[6].getValue());
  EXPECT_EQ(TokenType::BINARYOP, t[7].getTokenType());  EXPECT_EQ("/", t[7].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[8].getTokenType());  EXPECT_DOUBLE_EQ(5, t[8].getValue());
  EXPECT_EQ(TokenType::BINARYOP, t[9].getTokenType());  EXPECT_EQ("^", t[9].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[10].getTokenType()); EXPECT_DOUBLE_EQ(6, t[10].getValue());
}

TEST(Lexer, operators_have_correct_priorities)
{
  std::vector<Token> tokens = lex("-1+2*3^4");  // U N B N B N B N

  ASSERT_EQ(8u, tokens.size());
  EXPECT_EQ(2, tokens[0].getPriority());  // унарный минус
  EXPECT_EQ(4, tokens[2].getPriority());  // +
  EXPECT_EQ(3, tokens[4].getPriority());  // *
  EXPECT_EQ(1, tokens[6].getPriority());  // ^

  std::vector<Token> tokens2 = lex("1-2/3");
  ASSERT_EQ(5u, tokens2.size());
  EXPECT_EQ(4, tokens2[1].getPriority());  // -
  EXPECT_EQ(3, tokens2[3].getPriority());  // /
}

TEST(Lexer, spaces_are_ignored)
{
  std::vector<Token> a = lex("1+2*a");
  std::vector<Token> b = lex("  1   +  2 *   a  ");

  ASSERT_EQ(a.size(), b.size());
  for (size_t i = 0; i < a.size(); i++) {
    EXPECT_EQ(a[i].getTokenType(), b[i].getTokenType());
    EXPECT_EQ(a[i].getData(), b[i].getData());
    EXPECT_DOUBLE_EQ(a[i].getValue(), b[i].getValue());
  }
}

TEST(Lexer, can_tokenize_variables)
{
  std::vector<Token> t = lex("abc");
  ASSERT_EQ(1u, t.size());
  EXPECT_EQ(TokenType::VARIABLE, t[0].getTokenType()); EXPECT_EQ("abc", t[0].getData());

  t = lex("PI");
  ASSERT_EQ(1u, t.size());
  EXPECT_EQ(TokenType::VARIABLE, t[0].getTokenType()); EXPECT_EQ("PI", t[0].getData());

  t = lex("a+b*c");
  ASSERT_EQ(5u, t.size());
  EXPECT_EQ(TokenType::VARIABLE, t[0].getTokenType()); EXPECT_EQ("a", t[0].getData());
  EXPECT_EQ(TokenType::BINARYOP, t[1].getTokenType()); EXPECT_EQ("+", t[1].getData());
  EXPECT_EQ(TokenType::VARIABLE, t[2].getTokenType()); EXPECT_EQ("b", t[2].getData());
  EXPECT_EQ(TokenType::BINARYOP, t[3].getTokenType()); EXPECT_EQ("*", t[3].getData());
  EXPECT_EQ(TokenType::VARIABLE, t[4].getTokenType()); EXPECT_EQ("c", t[4].getData());
}

TEST(Lexer, name_before_bracket_is_function)
{
  std::vector<Token> t = lex("exp(1)");

  ASSERT_EQ(4u, t.size());
  EXPECT_EQ(TokenType::FUNCTION,     t[0].getTokenType()); EXPECT_EQ("exp", t[0].getData());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[1].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[2].getTokenType()); EXPECT_DOUBLE_EQ(1, t[2].getValue());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[3].getTokenType());
}

TEST(Lexer, can_tokenize_function_with_two_arguments)
{
  std::vector<Token> t = lex("pow(2,3)");
  ASSERT_EQ(6u, t.size());
  EXPECT_EQ(TokenType::FUNCTION,     t[0].getTokenType()); EXPECT_EQ("pow", t[0].getData());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[1].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[2].getTokenType()); EXPECT_DOUBLE_EQ(2, t[2].getValue());
  EXPECT_EQ(TokenType::COMMA,        t[3].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[4].getTokenType()); EXPECT_DOUBLE_EQ(3, t[4].getValue());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[5].getTokenType());

  t = lex("pow( 2 , 3 )");
  ASSERT_EQ(6u, t.size());
  EXPECT_EQ(TokenType::FUNCTION,     t[0].getTokenType()); EXPECT_EQ("pow", t[0].getData());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[1].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[2].getTokenType()); EXPECT_DOUBLE_EQ(2, t[2].getValue());
  EXPECT_EQ(TokenType::COMMA,        t[3].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[4].getTokenType()); EXPECT_DOUBLE_EQ(3, t[4].getValue());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[5].getTokenType());

  t = lex("pow(a,b)");
  ASSERT_EQ(6u, t.size());
  EXPECT_EQ(TokenType::FUNCTION,     t[0].getTokenType()); EXPECT_EQ("pow", t[0].getData());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[1].getTokenType());
  EXPECT_EQ(TokenType::VARIABLE,     t[2].getTokenType()); EXPECT_EQ("a", t[2].getData());
  EXPECT_EQ(TokenType::COMMA,        t[3].getTokenType());
  EXPECT_EQ(TokenType::VARIABLE,     t[4].getTokenType()); EXPECT_EQ("b", t[4].getData());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[5].getTokenType());

  t = lex("pow(exp(1),2)");
  ASSERT_EQ(9u, t.size());
  EXPECT_EQ(TokenType::FUNCTION,     t[0].getTokenType()); EXPECT_EQ("pow", t[0].getData());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[1].getTokenType());
  EXPECT_EQ(TokenType::FUNCTION,     t[2].getTokenType()); EXPECT_EQ("exp", t[2].getData());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[3].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[4].getTokenType()); EXPECT_DOUBLE_EQ(1, t[4].getValue());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[5].getTokenType());
  EXPECT_EQ(TokenType::COMMA,        t[6].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[7].getTokenType()); EXPECT_DOUBLE_EQ(2, t[7].getValue());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[8].getTokenType());
}

TEST(Lexer, minus_without_left_operand_is_unary)
{
  std::vector<Token> t = lex("-5");
  ASSERT_EQ(2u, t.size());
  EXPECT_EQ(TokenType::UNARYOP, t[0].getTokenType()); EXPECT_EQ("-", t[0].getData());
  EXPECT_EQ(TokenType::NUMBER,  t[1].getTokenType()); EXPECT_DOUBLE_EQ(5, t[1].getValue());

  t = lex("(-5)");
  ASSERT_EQ(4u, t.size());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[0].getTokenType());
  EXPECT_EQ(TokenType::UNARYOP,      t[1].getTokenType()); EXPECT_EQ("-", t[1].getData());
  EXPECT_EQ(TokenType::NUMBER,       t[2].getTokenType()); EXPECT_DOUBLE_EQ(5, t[2].getValue());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[3].getTokenType());

  t = lex("2*-3");
  ASSERT_EQ(4u, t.size());
  EXPECT_EQ(TokenType::NUMBER,   t[0].getTokenType()); EXPECT_DOUBLE_EQ(2, t[0].getValue());
  EXPECT_EQ(TokenType::BINARYOP, t[1].getTokenType()); EXPECT_EQ("*", t[1].getData());
  EXPECT_EQ(TokenType::UNARYOP,  t[2].getTokenType()); EXPECT_EQ("-", t[2].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[3].getTokenType()); EXPECT_DOUBLE_EQ(3, t[3].getValue());

  t = lex("2--3");
  ASSERT_EQ(4u, t.size());
  EXPECT_EQ(TokenType::NUMBER,   t[0].getTokenType()); EXPECT_DOUBLE_EQ(2, t[0].getValue());
  EXPECT_EQ(TokenType::BINARYOP, t[1].getTokenType()); EXPECT_EQ("-", t[1].getData());
  EXPECT_EQ(TokenType::UNARYOP,  t[2].getTokenType()); EXPECT_EQ("-", t[2].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[3].getTokenType()); EXPECT_DOUBLE_EQ(3, t[3].getValue());
}

TEST(Lexer, minus_after_operand_is_binary)
{
  std::vector<Token> t = lex("5-3");
  ASSERT_EQ(3u, t.size());
  EXPECT_EQ(TokenType::NUMBER,   t[0].getTokenType()); EXPECT_DOUBLE_EQ(5, t[0].getValue());
  EXPECT_EQ(TokenType::BINARYOP, t[1].getTokenType()); EXPECT_EQ("-", t[1].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[2].getTokenType()); EXPECT_DOUBLE_EQ(3, t[2].getValue());

  t = lex("a-3");
  ASSERT_EQ(3u, t.size());
  EXPECT_EQ(TokenType::VARIABLE, t[0].getTokenType()); EXPECT_EQ("a", t[0].getData());
  EXPECT_EQ(TokenType::BINARYOP, t[1].getTokenType()); EXPECT_EQ("-", t[1].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[2].getTokenType()); EXPECT_DOUBLE_EQ(3, t[2].getValue());

  t = lex("a - 3");
  ASSERT_EQ(3u, t.size());
  EXPECT_EQ(TokenType::VARIABLE, t[0].getTokenType()); EXPECT_EQ("a", t[0].getData());
  EXPECT_EQ(TokenType::BINARYOP, t[1].getTokenType()); EXPECT_EQ("-", t[1].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[2].getTokenType()); EXPECT_DOUBLE_EQ(3, t[2].getValue());

  t = lex("(1)-2");
  ASSERT_EQ(5u, t.size());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[0].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[1].getTokenType()); EXPECT_DOUBLE_EQ(1, t[1].getValue());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[2].getTokenType());
  EXPECT_EQ(TokenType::BINARYOP,     t[3].getTokenType()); EXPECT_EQ("-", t[3].getData());
  EXPECT_EQ(TokenType::NUMBER,       t[4].getTokenType()); EXPECT_DOUBLE_EQ(2, t[4].getValue());
}

TEST(Lexer, minus_after_assignment_or_comma_is_unary)
{
  std::vector<Token> t = lex("a=-3");
  ASSERT_EQ(4u, t.size());
  EXPECT_EQ(TokenType::VARIABLE, t[0].getTokenType()); EXPECT_EQ("a", t[0].getData());
  EXPECT_EQ(TokenType::ASSIGN,   t[1].getTokenType());
  EXPECT_EQ(TokenType::UNARYOP,  t[2].getTokenType()); EXPECT_EQ("-", t[2].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[3].getTokenType()); EXPECT_DOUBLE_EQ(3, t[3].getValue());

  t = lex("pow(2,-3)");
  ASSERT_EQ(7u, t.size());
  EXPECT_EQ(TokenType::FUNCTION,     t[0].getTokenType()); EXPECT_EQ("pow", t[0].getData());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[1].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[2].getTokenType()); EXPECT_DOUBLE_EQ(2, t[2].getValue());
  EXPECT_EQ(TokenType::COMMA,        t[3].getTokenType());
  EXPECT_EQ(TokenType::UNARYOP,      t[4].getTokenType()); EXPECT_EQ("-", t[4].getData());
  EXPECT_EQ(TokenType::NUMBER,       t[5].getTokenType()); EXPECT_DOUBLE_EQ(3, t[5].getValue());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[6].getTokenType());
}

TEST(Lexer, can_tokenize_assignment)
{
  std::vector<Token> t = lex("a=1+2");
  ASSERT_EQ(5u, t.size());
  EXPECT_EQ(TokenType::VARIABLE, t[0].getTokenType()); EXPECT_EQ("a", t[0].getData());
  EXPECT_EQ(TokenType::ASSIGN,   t[1].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,   t[2].getTokenType()); EXPECT_DOUBLE_EQ(1, t[2].getValue());
  EXPECT_EQ(TokenType::BINARYOP, t[3].getTokenType()); EXPECT_EQ("+", t[3].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[4].getTokenType()); EXPECT_DOUBLE_EQ(2, t[4].getValue());

  t = lex(" a = 5 ");
  ASSERT_EQ(3u, t.size());
  EXPECT_EQ(TokenType::VARIABLE, t[0].getTokenType()); EXPECT_EQ("a", t[0].getData());
  EXPECT_EQ(TokenType::ASSIGN,   t[1].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,   t[2].getTokenType()); EXPECT_DOUBLE_EQ(5, t[2].getValue());
}

TEST(Lexer, can_tokenize_brackets)
{
  std::vector<Token> t = lex("2*(3+4)");
  ASSERT_EQ(7u, t.size());
  EXPECT_EQ(TokenType::NUMBER,       t[0].getTokenType()); EXPECT_DOUBLE_EQ(2, t[0].getValue());
  EXPECT_EQ(TokenType::BINARYOP,     t[1].getTokenType()); EXPECT_EQ("*", t[1].getData());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[2].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[3].getTokenType()); EXPECT_DOUBLE_EQ(3, t[3].getValue());
  EXPECT_EQ(TokenType::BINARYOP,     t[4].getTokenType()); EXPECT_EQ("+", t[4].getData());
  EXPECT_EQ(TokenType::NUMBER,       t[5].getTokenType()); EXPECT_DOUBLE_EQ(4, t[5].getValue());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[6].getTokenType());

  t = lex("((1))");
  ASSERT_EQ(5u, t.size());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[0].getTokenType());
  EXPECT_EQ(TokenType::LEFTBRACKET,  t[1].getTokenType());
  EXPECT_EQ(TokenType::NUMBER,       t[2].getTokenType()); EXPECT_DOUBLE_EQ(1, t[2].getValue());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[3].getTokenType());
  EXPECT_EQ(TokenType::RIGHTBRACKET, t[4].getTokenType());
}

TEST(Lexer, empty_or_blank_string_gives_no_tokens)
{
  EXPECT_TRUE(lex("").empty());
  EXPECT_TRUE(lex("     ").empty());
}

// ============================== Lexer: некорректные вводы ==============================

TEST(Lexer, throws_when_fraction_is_malformed)
{
  EXPECT_THROW(lex(".3-3"), std::invalid_argument);   // число начинается с точки
  EXPECT_THROW(lex(".5"), std::invalid_argument);
  EXPECT_THROW(lex("1+.5"), std::invalid_argument);
  EXPECT_THROW(lex("3."), std::invalid_argument);     // после точки нет цифр, конец строки
  EXPECT_THROW(lex("3.+1"), std::invalid_argument);   // после точки не цифра
  EXPECT_THROW(lex("(3.)"), std::invalid_argument);
  EXPECT_THROW(lex("3..4"), std::invalid_argument);   // две точки подряд
  EXPECT_THROW(lex("3.4.5"), std::invalid_argument);  // две точки в числе
}

TEST(Lexer, throws_when_number_is_followed_by_letters)
{
  EXPECT_THROW(lex("2a"), std::invalid_argument);
  EXPECT_THROW(lex("1.5a"), std::invalid_argument);
  EXPECT_THROW(lex("3ab+1"), std::invalid_argument);
}

TEST(Lexer, digits_are_allowed_inside_variable_names)
{
  std::vector<Token> t = lex("a1");
  ASSERT_EQ(1u, t.size());
  EXPECT_EQ(TokenType::VARIABLE, t[0].getTokenType()); EXPECT_EQ("a1", t[0].getData());

  t = lex("x2+1");
  ASSERT_EQ(3u, t.size());
  EXPECT_EQ(TokenType::VARIABLE, t[0].getTokenType()); EXPECT_EQ("x2", t[0].getData());
  EXPECT_EQ(TokenType::BINARYOP, t[1].getTokenType()); EXPECT_EQ("+", t[1].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[2].getTokenType()); EXPECT_DOUBLE_EQ(1, t[2].getValue());

  t = lex("log23");
  ASSERT_EQ(1u, t.size());
  EXPECT_EQ(TokenType::VARIABLE, t[0].getTokenType()); EXPECT_EQ("log23", t[0].getData());
}

TEST(Lexer, throws_on_unknown_symbols)
{
  EXPECT_THROW(lex("1 # 2"), std::invalid_argument);
  EXPECT_THROW(lex("1 % 2"), std::invalid_argument);
  EXPECT_THROW(lex("a_b"), std::invalid_argument);
  EXPECT_THROW(lex("1\t+ 2"), std::invalid_argument);
  EXPECT_THROW(lex("$"), std::invalid_argument);
  EXPECT_THROW(lex("1 + 2;"), std::invalid_argument);
  EXPECT_THROW(lex("[1]"), std::invalid_argument);
  EXPECT_THROW(lex("{1}"), std::invalid_argument);
  EXPECT_THROW(lex("3 > 2"), std::invalid_argument);
  EXPECT_THROW(lex("a.b"), std::invalid_argument);
  EXPECT_THROW(lex("1e3"), std::invalid_argument);
}

TEST(Lexer, throws_when_comma_does_not_follow_an_argument)
{
  EXPECT_THROW(lex(",1"), std::invalid_argument);
  EXPECT_THROW(lex("pow(,2)"), std::invalid_argument);
  EXPECT_THROW(lex("pow(2,,3)"), std::invalid_argument);
  EXPECT_THROW(lex("pow(2+,3)"), std::invalid_argument);
}

TEST(Lexer, error_message_contains_symbol_and_position)
{
  try {
    lex("1 + #");
    FAIL() << "expected std::invalid_argument";
  } catch (const std::invalid_argument& e) {
    std::string message = e.what();
    EXPECT_NE(std::string::npos, message.find('#'));
    EXPECT_NE(std::string::npos, message.find('4'));
  }
}

TEST(Lexer, can_be_reused_after_error)
{
  Lexer lexer;

  EXPECT_THROW(lexer.tokenize("1 # 2"), std::invalid_argument);

  std::vector<Token> t = lexer.tokenize("1+2");
  ASSERT_EQ(3u, t.size());
  EXPECT_EQ(TokenType::NUMBER,   t[0].getTokenType()); EXPECT_DOUBLE_EQ(1, t[0].getValue());
  EXPECT_EQ(TokenType::BINARYOP, t[1].getTokenType()); EXPECT_EQ("+", t[1].getData());
  EXPECT_EQ(TokenType::NUMBER,   t[2].getTokenType()); EXPECT_DOUBLE_EQ(2, t[2].getValue());

  t = lexer.tokenize("a");
  ASSERT_EQ(1u, t.size());
  EXPECT_EQ(TokenType::VARIABLE, t[0].getTokenType()); EXPECT_EQ("a", t[0].getData());
}

// ============================== SyntaxChecker: корректные вводы ==============================

TEST(SyntaxChecker, accepts_arithmetic_expression)
{
  EXPECT_NO_THROW(check("5"));
  EXPECT_NO_THROW(check("a"));
  EXPECT_NO_THROW(check("1+2*3-4/5^6"));
  EXPECT_NO_THROW(check("a*b+c"));
}

TEST(SyntaxChecker, accepts_brackets)
{
  EXPECT_NO_THROW(check("(1+2)*3"));
  EXPECT_NO_THROW(check("((1))"));
  EXPECT_NO_THROW(check("(1+(2*(3-4)))"));
}

TEST(SyntaxChecker, accepts_unary_minus)
{
  EXPECT_NO_THROW(check("-1"));
  EXPECT_NO_THROW(check("2*-3"));
  EXPECT_NO_THROW(check("1+-2"));
  EXPECT_NO_THROW(check("-(1+2)"));
  EXPECT_NO_THROW(check("-(-3)"));
}

TEST(SyntaxChecker, accepts_function_calls)
{
  EXPECT_NO_THROW(check("exp(1)"));
  EXPECT_NO_THROW(check("log(2)"));
  EXPECT_NO_THROW(check("pow(2,3)"));
  EXPECT_NO_THROW(check("pow(1+2,3*(4-1))"));
  EXPECT_NO_THROW(check("pow(exp(1),log(2))"));
  EXPECT_NO_THROW(check("pow(2,pow(2,3))"));
  EXPECT_NO_THROW(check("2*exp(1)+pow(2,3)/4"));
  EXPECT_NO_THROW(check("log2(8)"));
  EXPECT_NO_THROW(check("sin(0)"));
  EXPECT_NO_THROW(check("cos(0)+tan(1)"));
  EXPECT_NO_THROW(check("sqrt(4)"));
  EXPECT_NO_THROW(check("abs(-3)"));
}

TEST(SyntaxChecker, accepts_assignment)
{
  EXPECT_NO_THROW(check("a=1"));
  EXPECT_NO_THROW(check("a=b+2"));
  EXPECT_NO_THROW(check(" x = pow(2,3) "));
}

// ============================== SyntaxChecker: некорректные вводы ==============================

TEST(SyntaxChecker, throws_on_empty_expression)
{
  EXPECT_THROW(check(""), std::invalid_argument);
  EXPECT_THROW(check("   "), std::invalid_argument);
}

TEST(SyntaxChecker, throws_when_two_binary_operators_in_a_row)
{
  EXPECT_THROW(check("a++3"), std::invalid_argument);
  EXPECT_THROW(check("1+*2"), std::invalid_argument);
  EXPECT_THROW(check("1**2"), std::invalid_argument);
  EXPECT_THROW(check("2^/3"), std::invalid_argument);
}

TEST(SyntaxChecker, throws_when_operator_has_no_operand)
{
  // нет левого операнда
  EXPECT_THROW(check("*3"), std::invalid_argument);
  EXPECT_THROW(check("+3"), std::invalid_argument);
  EXPECT_THROW(check("/1"), std::invalid_argument);
  EXPECT_THROW(check("^2"), std::invalid_argument);
  EXPECT_THROW(check("(*3)"), std::invalid_argument);
  // нет правого операнда
  EXPECT_THROW(check("3+"), std::invalid_argument);
  EXPECT_THROW(check("3*"), std::invalid_argument);
  EXPECT_THROW(check("2^"), std::invalid_argument);
  EXPECT_THROW(check("-"), std::invalid_argument);
  EXPECT_THROW(check("(1+)"), std::invalid_argument);
}

TEST(SyntaxChecker, throws_when_two_operands_in_a_row)
{
  EXPECT_THROW(check("2 3"), std::invalid_argument);
  EXPECT_THROW(check("a b"), std::invalid_argument);
  EXPECT_THROW(check("1 a"), std::invalid_argument);
  EXPECT_THROW(check("exp 1"), std::invalid_argument);
  EXPECT_THROW(check("(1)2"), std::invalid_argument);
  EXPECT_THROW(check("2(3)"), std::invalid_argument);
  EXPECT_THROW(check("(1)(2)"), std::invalid_argument);
}

TEST(SyntaxChecker, throws_on_unbalanced_brackets)
{
  // не закрыта открывающая скобка
  EXPECT_THROW(check("(1+2"), std::invalid_argument);
  EXPECT_THROW(check("((1+2)"), std::invalid_argument);
  EXPECT_THROW(check("exp(1"), std::invalid_argument);
  EXPECT_THROW(check("pow(2,3"), std::invalid_argument);
  // лишняя закрывающая скобка
  EXPECT_THROW(check("exp(1))"), std::invalid_argument);
  EXPECT_THROW(check("1+2)"), std::invalid_argument);
  EXPECT_THROW(check("(1))"), std::invalid_argument);
  EXPECT_THROW(check(")"), std::invalid_argument);
  EXPECT_THROW(check(")("), std::invalid_argument);
}

TEST(SyntaxChecker, throws_on_empty_brackets)
{
  EXPECT_THROW(check("()"), std::invalid_argument);
  EXPECT_THROW(check("exp()"), std::invalid_argument);
  EXPECT_THROW(check("1+()"), std::invalid_argument);
  EXPECT_THROW(check("pow()"), std::invalid_argument);
}

TEST(SyntaxChecker, throws_on_unknown_function)
{
  EXPECT_THROW(check("jhdf(2)"), std::invalid_argument);
  EXPECT_THROW(check("foo(1)"), std::invalid_argument);
  EXPECT_THROW(check("a(1)"), std::invalid_argument);
  EXPECT_THROW(check("Exp(1)"), std::invalid_argument);
}

TEST(SyntaxChecker, throws_on_wrong_number_of_function_arguments)
{
  // лишние аргументы
  EXPECT_THROW(check("pow(2,2,2)"), std::invalid_argument);
  EXPECT_THROW(check("exp(1,2)"), std::invalid_argument);
  EXPECT_THROW(check("log(1,2)"), std::invalid_argument);
  // не хватает аргументов
  EXPECT_THROW(check("pow(2)"), std::invalid_argument);
  EXPECT_THROW(check("pow(1+1)"), std::invalid_argument);
  EXPECT_THROW(check("pow(2,)"), std::invalid_argument);
  EXPECT_THROW(check("sin(1,2)"), std::invalid_argument);
  EXPECT_THROW(check("log2()"), std::invalid_argument);
}

TEST(SyntaxChecker, throws_on_comma_outside_function)
{
  EXPECT_THROW(check("1,2"), std::invalid_argument);
  EXPECT_THROW(check("a,b"), std::invalid_argument);
  EXPECT_THROW(check("(1,2)"), std::invalid_argument);
  EXPECT_THROW(check("pow((1,2),3)"), std::invalid_argument);
}

TEST(SyntaxChecker, throws_on_invalid_assignment)
{
  EXPECT_THROW(check("=3"), std::invalid_argument);
  EXPECT_THROW(check("3=4"), std::invalid_argument);
  EXPECT_THROW(check("a=b=3"), std::invalid_argument);
  EXPECT_THROW(check("a+1=3"), std::invalid_argument);
  EXPECT_THROW(check("(a)=3"), std::invalid_argument);
  EXPECT_THROW(check("pow(a=2,3)"), std::invalid_argument);
  EXPECT_THROW(check("a="), std::invalid_argument);
  EXPECT_THROW(check("a = "), std::invalid_argument);
}
