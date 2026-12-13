#include "pol_calculator.h"
#include <cmath>

namespace {
    /* int numberOfArguments(Token& t) {
        std::string data = t.getData();
        if (data == "exp") {
            return 1;
        }
        else if (data == "log") {
            return 1;
        }
        else if (data == "pow") {
            return 2;
        }
        else {
            throw std::invalid_argument("Неизвестная функция: " + data);
        }
    } */

    // вспомогательная функция, которая проверяет пустой стек, возвращает и удаляет значение
    double popAndCheck(TStack<double>& values) {
        if (values.empty()) {
            throw std::runtime_error("Не хватает операндов");
        }
        double v = values.top();
        values.pop();
        return v;
    }

    double checkResult(double value) {
        if (std::isnan(value)) {
            throw std::runtime_error("Результат не является действительным числом");
        }
        if (std::isinf(value)) {
            throw std::runtime_error("Переполнение: результат слишком велик");
        }
        return value;
    }
}

double PolCalculator::calculate(const polForm& input, const std::map<std::string,double>& variables) {

    TStack<double> values;
    double result;

    for (size_t i = 0; i < input.size(); i++) {

        Token t = input[i];
        TokenType type = t.getTokenType();

        switch (type) {
            case TokenType::NUMBER:
                values.push(t.getValue());
                break;

            case TokenType::VARIABLE: {
                std::string tmpStr = t.getData();
                if (variables.find(tmpStr) == variables.end()) {
                    throw std::out_of_range("Неизвестная переменная: " + tmpStr);
                }
                double x = variables.at(tmpStr);
                values.push(x);
                break;
            }

            case TokenType::BINARYOP: {
                double right = popAndCheck(values);
                double left = popAndCheck(values);

                double curRes;
                char op = t.getData()[0];

                switch (op) {
                    case '+': curRes = left + right; break;
                    case '-': curRes = left - right; break;
                    case '*': curRes = left * right; break;
                    case '/':
                        if (right == 0) throw std::runtime_error("Деление на ноль");
                        curRes = left / right;
                        break;
                    case '^': curRes = std::pow(left, right); break;
                    default: throw std::invalid_argument("Неизвестный оператор");
                }

                values.push(checkResult(curRes));
                break;
            }

            case TokenType::UNARYOP: {
                double right = popAndCheck(values);

                double curRes = (-1)*right;
                values.push(curRes);
                break;
            }

            case TokenType::FUNCTION: {
                Token curFunc = t;
                std::string funcName = curFunc.getData();
                double curRes;

                if (funcName == "pow") {
                    double right = popAndCheck(values);
                    double left = popAndCheck(values);

                    values.push(checkResult(std::pow(left, right)));
                }
                else if (funcName == "log") {
                    double arg = popAndCheck(values);
                    if (arg <= 0.0) {
                        throw std::runtime_error("log от неположительного числа");
                    }
                    values.push(std::log(arg));
                }
                else if (funcName == "exp") {
                    double arg = popAndCheck(values);

                    curRes = std::exp(arg);
                    curRes = checkResult(std::exp(arg));
                }
                else if (funcName == "log2") {
                    double arg = popAndCheck(values);
                    if (arg <= 0.0) {
                        throw std::runtime_error("log2 от неположительного числа");
                    }
                    values.push(checkResult(std::log2(arg)));
                }
                else if (funcName == "sin") {
                    double arg = popAndCheck(values);
                    values.push(checkResult(std::sin(arg)));
                }
                else if (funcName == "cos") {
                    double arg = popAndCheck(values);
                    values.push(checkResult(std::cos(arg)));
                }
                else if (funcName == "tan") {
                    double arg = popAndCheck(values);
                    values.push(checkResult(std::tan(arg)));
                }
                else if (funcName == "sqrt") {
                    double arg = popAndCheck(values);
                    if (arg < 0.0) {
                        throw std::runtime_error("sqrt от отрицательного числа");
                    }
                    values.push(checkResult(std::sqrt(arg)));
                }
                else if (funcName == "abs") {
                    double arg = popAndCheck(values);
                    values.push(std::fabs(arg));
                }
                else {
                    throw std::runtime_error("Неизвестная функция: " + funcName);
                }
                break;
            }

            default:
                throw std::runtime_error("Неизвестный тип токена");
        }
    }
    if (values.empty()) {
        throw std::runtime_error("Пустое выражение");
    }
    result = checkResult(popAndCheck(values));
    if (!values.empty()) {
        throw std::runtime_error("Лишние операнды");
    }
    return result;
}