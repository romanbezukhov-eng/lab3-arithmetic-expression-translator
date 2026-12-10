#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <gtest/gtest.h>
#include "lexer.h"
#include "syntax_checker.h"

namespace {

// Превращает токены в короткую строку, чтобы проверять результат одним EXPECT_EQ:
//   N(3.5) - число,         V(a)   - переменная,    F(exp) - функция,
//   U(-)   - унарный минус, B(+)   - бинарный оператор,
//   (  )  ,  =  - скобки, запятая и присваивание
std::string describe(const std::vector<Token>& tokens)
{
  std::ostringstream os;
  for (size_t i = 0; i < tokens.size(); i++) {
    Token t = tokens[i];
    if (i > 0) {
      os << ' ';
    }
    switch (t.getTokenType()) {
      case TokenType::NUMBER:       os << "N(" << t.getValue() << ")"; break;
      case TokenType::VARIABLE:     os << "V(" << t.getData() << ")"; break;
      case TokenType::FUNCTION:     os << "F(" << t.getData() << ")"; break;
      case TokenType::UNARYOP:      os << "U(" << t.getData() << ")"; break;
      case TokenType::BINARYOP:     os << "B(" << t.getData() << ")"; break;
      case TokenType::LEFTBRACKET:  os << "("; break;
      case TokenType::RIGHTBRACKET: os << ")"; break;
      case TokenType::COMMA:        os << ","; break;
      case TokenType::ASSIGN:       os << "="; break;
    }
  }
  return os.str();
}

std::vector<Token> lex(const std::string& expr)
{
  Lexer lexer;
  return lexer.tokenize(expr);
}

// Выражение должно пройти лексер и пройти проверку синтаксиса
void expectSyntaxOk(const std::string& expr)
{
  SCOPED_TRACE(expr);
  std::vector<Token> tokens;
  ASSERT_NO_THROW(tokens = lex(expr));
  SyntaxChecker checker;
  EXPECT_NO_THROW(checker.syntaxCheck(tokens));
}

// Выражение должно пройти лексер, но не пройти проверку синтаксиса
// (чтобы ошибка точно была синтаксической, а не лексической)
void expectSyntaxError(const std::string& expr)
{
  SCOPED_TRACE(expr);
  std::vector<Token> tokens;
  ASSERT_NO_THROW(tokens = lex(expr));
  SyntaxChecker checker;
  EXPECT_THROW(checker.syntaxCheck(tokens), std::invalid_argument);
}

void expectSyntaxErrors(const std::vector<std::string>& exprs)
{
  for (const std::string& expr : exprs) {
    expectSyntaxError(expr);
  }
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
  EXPECT_EQ("N(3.5)", describe(lex("3.5")));
  EXPECT_EQ("N(10.75)", describe(lex("10.75")));
  EXPECT_EQ("N(0.125)", describe(lex("0.125")));
  EXPECT_EQ("N(1.5) B(+) N(2.5)", describe(lex("1.5 + 2.5")));
  EXPECT_EQ("( N(1.5) )", describe(lex("(1.5)")));
  EXPECT_EQ("F(pow) ( N(1.5) , N(2.5) )", describe(lex("pow(1.5,2.5)")));
}

TEST(Lexer, fractional_number_can_be_followed_by_any_binary_operator)
{
  const std::string operators = "+-*/^";

  for (char op : operators) {
    std::string expr = std::string("1.5") + op + "2";
    SCOPED_TRACE(expr);
    EXPECT_EQ(std::string("N(1.5) B(") + op + ") N(2)", describe(lex(expr)));
  }
}

TEST(Lexer, can_tokenize_all_binary_operators)
{
  EXPECT_EQ("N(1) B(+) N(2) B(-) N(3) B(*) N(4) B(/) N(5) B(^) N(6)",
            describe(lex("1+2-3*4/5^6")));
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
  EXPECT_EQ(describe(lex("1+2*a")), describe(lex("  1   +  2 *   a  ")));
}

TEST(Lexer, can_tokenize_variables)
{
  EXPECT_EQ("V(abc)", describe(lex("abc")));
  EXPECT_EQ("V(PI)", describe(lex("PI")));
  EXPECT_EQ("V(a) B(+) V(b) B(*) V(c)", describe(lex("a+b*c")));
}

TEST(Lexer, name_before_bracket_is_function)
{
  EXPECT_EQ("F(exp) ( N(1) )", describe(lex("exp(1)")));
}

TEST(Lexer, can_tokenize_function_with_two_arguments)
{
  EXPECT_EQ("F(pow) ( N(2) , N(3) )", describe(lex("pow(2,3)")));
  EXPECT_EQ("F(pow) ( N(2) , N(3) )", describe(lex("pow( 2 , 3 )")));
  EXPECT_EQ("F(pow) ( V(a) , V(b) )", describe(lex("pow(a,b)")));
  EXPECT_EQ("F(pow) ( F(exp) ( N(1) ) , N(2) )", describe(lex("pow(exp(1),2)")));
}

TEST(Lexer, minus_without_left_operand_is_unary)
{
  EXPECT_EQ("U(-) N(5)", describe(lex("-5")));
  EXPECT_EQ("( U(-) N(5) )", describe(lex("(-5)")));
  EXPECT_EQ("N(2) B(*) U(-) N(3)", describe(lex("2*-3")));
  EXPECT_EQ("N(2) B(-) U(-) N(3)", describe(lex("2--3")));
}

TEST(Lexer, minus_after_operand_is_binary)
{
  EXPECT_EQ("N(5) B(-) N(3)", describe(lex("5-3")));
  EXPECT_EQ("V(a) B(-) N(3)", describe(lex("a-3")));
  EXPECT_EQ("V(a) B(-) N(3)", describe(lex("a - 3")));
  EXPECT_EQ("( N(1) ) B(-) N(2)", describe(lex("(1)-2")));
}

TEST(Lexer, minus_after_assignment_or_comma_is_unary)
{
  EXPECT_EQ("V(a) = U(-) N(3)", describe(lex("a=-3")));
  EXPECT_EQ("F(pow) ( N(2) , U(-) N(3) )", describe(lex("pow(2,-3)")));
}

TEST(Lexer, can_tokenize_assignment)
{
  EXPECT_EQ("V(a) = N(1) B(+) N(2)", describe(lex("a=1+2")));
  EXPECT_EQ("V(a) = N(5)", describe(lex(" a = 5 ")));
}

TEST(Lexer, can_tokenize_brackets)
{
  EXPECT_EQ("N(2) B(*) ( N(3) B(+) N(4) )", describe(lex("2*(3+4)")));
  EXPECT_EQ("( ( N(1) ) )", describe(lex("((1))")));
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

TEST(Lexer, throws_when_letters_and_digits_are_mixed)
{
  EXPECT_THROW(lex("2a"), std::invalid_argument);
  EXPECT_THROW(lex("1.5a"), std::invalid_argument);
  EXPECT_THROW(lex("a1"), std::invalid_argument);
  EXPECT_THROW(lex("x2+1"), std::invalid_argument);
}

TEST(Lexer, throws_on_unknown_symbols)
{
  const std::vector<std::string> invalid = {
    "1 # 2", "1 % 2", "a_b", "1\t+ 2", "$", "1 + 2;", "[1]", "{1}", "3 > 2", "a.b", "1e3"
  };

  for (const std::string& expr : invalid) {
    SCOPED_TRACE(expr);
    EXPECT_THROW(lex(expr), std::invalid_argument);
  }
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
  EXPECT_EQ("N(1) B(+) N(2)", describe(lexer.tokenize("1+2")));
  EXPECT_EQ("V(a)", describe(lexer.tokenize("a")));
}

// ============================== SyntaxChecker: корректные вводы ==============================

TEST(SyntaxChecker, accepts_arithmetic_expression)
{
  expectSyntaxOk("5");
  expectSyntaxOk("a");
  expectSyntaxOk("1+2*3-4/5^6");
  expectSyntaxOk("a*b+c");
}

TEST(SyntaxChecker, accepts_brackets)
{
  expectSyntaxOk("(1+2)*3");
  expectSyntaxOk("((1))");
  expectSyntaxOk("(1+(2*(3-4)))");
}

TEST(SyntaxChecker, accepts_unary_minus)
{
  expectSyntaxOk("-1");
  expectSyntaxOk("2*-3");
  expectSyntaxOk("1+-2");
  expectSyntaxOk("-(1+2)");
  expectSyntaxOk("-(-3)");
}

TEST(SyntaxChecker, accepts_function_calls)
{
  expectSyntaxOk("exp(1)");
  expectSyntaxOk("log(2)");
  expectSyntaxOk("pow(2,3)");
  expectSyntaxOk("pow(1+2,3*(4-1))");
  expectSyntaxOk("pow(exp(1),log(2))");
  expectSyntaxOk("pow(2,pow(2,3))");
  expectSyntaxOk("2*exp(1)+pow(2,3)/4");
}

TEST(SyntaxChecker, accepts_assignment)
{
  expectSyntaxOk("a=1");
  expectSyntaxOk("a=b+2");
  expectSyntaxOk(" x = pow(2,3) ");
}

// ============================== SyntaxChecker: некорректные вводы ==============================

TEST(SyntaxChecker, throws_on_empty_expression)
{
  expectSyntaxErrors({"", "   "});
}

TEST(SyntaxChecker, throws_when_two_binary_operators_in_a_row)
{
  expectSyntaxErrors({"a++3", "1+*2", "1**2", "2^/3"});
}

TEST(SyntaxChecker, throws_when_operator_has_no_operand)
{
  // нет левого операнда
  expectSyntaxErrors({"*3", "+3", "/1", "^2", "(*3)"});
  // нет правого операнда
  expectSyntaxErrors({"3+", "3*", "2^", "-", "(1+)"});
}

TEST(SyntaxChecker, throws_when_two_operands_in_a_row)
{
  expectSyntaxErrors({"2 3", "a b", "1 a", "exp 1", "(1)2", "2(3)", "(1)(2)"});
}

TEST(SyntaxChecker, throws_on_unbalanced_brackets)
{
  // не закрыта открывающая скобка
  expectSyntaxErrors({"(1+2", "((1+2)", "exp(1", "pow(2,3"});
  // лишняя закрывающая скобка
  expectSyntaxErrors({"exp(1))", "1+2)", "(1))", ")", ")("});
}

TEST(SyntaxChecker, throws_on_empty_brackets)
{
  expectSyntaxErrors({"()", "exp()", "1+()", "pow()"});
}

TEST(SyntaxChecker, throws_on_unknown_function)
{
  expectSyntaxErrors({"jhdf(2)", "sin(1)", "a(1)", "Exp(1)"});
}

TEST(SyntaxChecker, throws_on_wrong_number_of_function_arguments)
{
  // лишние аргументы
  expectSyntaxErrors({"pow(2,2,2)", "exp(1,2)", "log(1,2)"});
  // не хватает аргументов
  expectSyntaxErrors({"pow(2)", "pow(1+1)", "pow(2,)"});
}

TEST(SyntaxChecker, throws_on_comma_outside_function)
{
  expectSyntaxErrors({"1,2", "a,b", "(1,2)", "pow((1,2),3)"});
}

TEST(SyntaxChecker, throws_on_invalid_assignment)
{
  expectSyntaxErrors({"=3", "3=4", "a=b=3", "a+1=3", "(a)=3", "pow(a=2,3)", "a=", "a = "});
}