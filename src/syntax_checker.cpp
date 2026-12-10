#include "syntax_checker.h"
#include "TStack.h"

namespace {
    enum class synState {
        EXPECT_OPERAND,
        EXPECT_OPERATOR,
        EXPECT_LEFTBRACKET,
    };

    struct Bracket {
        bool isFunction;   // скобка функции
        int commasLeft;    // сколько запятых нужно для аргументов функции
    };

    int argCount(const std::string& name) {
        if (name == "exp" || name == "log" || name == "log2" ||
            name == "sin" || name == "cos" || name == "tan" ||
            name == "sqrt" || name == "abs") {
            return 1;
            }
        if (name == "pow") {
            return 2;
        }
        throw std::invalid_argument("Неизвестная функция: " + name);
    }
}

void SyntaxChecker::syntaxCheck(const std::vector<Token>& input) {
    TStack<Bracket> brackets;
    std::string pendingFunc;
    synState state = synState::EXPECT_OPERAND;

    if (input.empty()) {
        throw std::invalid_argument("Пустое выражение");
    }

    for (size_t i = 0; i < input.size(); ++i) {
        Token t = input[i];
        TokenType type = t.getTokenType();
        switch (type) {
            case TokenType::NUMBER:
                if (state != synState::EXPECT_OPERAND) {
                    throw std::invalid_argument("Ожидался оператор, пришёл операнд");
                }
                state = synState::EXPECT_OPERATOR;
                break;

            case TokenType::BINARYOP:
                if (state != synState::EXPECT_OPERATOR) {
                    throw std::invalid_argument(
                        "Оператор '" + t.getData() + "' стоит там, где нужен операнд (токен " +
                        std::to_string(i + 1) + ")");
                }
                state = synState::EXPECT_OPERAND;
                break;

            case TokenType::UNARYOP:
                if (state != synState::EXPECT_OPERAND) {
                    throw std::invalid_argument("Унарный минус на месте оператора");
                }
                // состояние не меняем: после минуса всё равно ждём операнд
                break;

            case TokenType::LEFTBRACKET:
                if (state != synState::EXPECT_OPERAND && state != synState::EXPECT_LEFTBRACKET) {
                    throw std::invalid_argument("Открывающая скобка на месте оператора");
                }
                if (state == synState::EXPECT_LEFTBRACKET) {
                    // указываем что скобка относится к функции и сколько скобок нужно внутри аргумента функции
                    brackets.push({true, argCount(pendingFunc) - 1});
                }
                else {
                    brackets.push({false, 0});
                }
                state = synState::EXPECT_OPERAND;
                break;

            case TokenType::RIGHTBRACKET:
                if (state != synState::EXPECT_OPERATOR) {
                    throw std::invalid_argument("Закрывающая скобка на месте операнда");
                }
                if (brackets.empty()) {
                    throw std::invalid_argument("Лишняя закрывающая скобка");
                }
                if (brackets.top().isFunction && brackets.top().commasLeft != 0) {
                    throw std::invalid_argument("Не хватает аргументов функции");
                }
                brackets.pop();
                // состояние остаётся EXPECT_OPERATOR
                break;

            case TokenType::VARIABLE:
                if (state != synState::EXPECT_OPERAND) {
                    throw std::invalid_argument("Ожидался оператор, пришёл операнд");
                }
                state = synState::EXPECT_OPERATOR;
                break;

            case TokenType::FUNCTION:
                if (state != synState::EXPECT_OPERAND) {
                    throw std::invalid_argument("Функция на месте оператора");
                }
                state = synState::EXPECT_LEFTBRACKET;
                pendingFunc = t.getData(); // для кол-ва аргументов в левой скобке
                break;

            case TokenType::COMMA: {
                if (state != synState::EXPECT_OPERATOR) {
                    throw std::invalid_argument("Запятая на месте операнда");
                }
                if (brackets.empty() || !brackets.top().isFunction) {
                    throw std::invalid_argument("Запятая вне функции");
                }
                if (brackets.top().commasLeft == 0) {
                    throw std::invalid_argument("Лишний аргумент функции");
                }
                // здесь уменьшаем commasLeft у верхней скобки
                brackets.top().commasLeft--;
                state = synState::EXPECT_OPERAND;
                break;
            }
            case TokenType::ASSIGN: {
                Token first = input[0];
                if (i != 1 || first.getTokenType() != TokenType::VARIABLE) {
                    throw std::invalid_argument("Присваивание возможно только вида: переменная = выражение");
                }
                state = synState::EXPECT_OPERAND;   // справа от = ждём выражение
                break;
            }
            default:
                throw std::invalid_argument("Неизвестный токен");
            }
        }
    if (state != synState::EXPECT_OPERATOR) {
        throw std::invalid_argument("Выражение оборвано");
    }
    if (!brackets.empty()) {
        throw std::invalid_argument("Незакрытая скобка");
    }
}
