#include "lexer.h"
#include <cctype>
#include <stdexcept>

#define SET_ERROR(pos, ch) \
    do { \
        errorPos = (pos); \
        errorChar = (ch); \
    } while (0)

namespace {
    void pushOperator(std::vector<Token>& tokens, TokenType type, const char& c, int priority = 0) {
        Token curToken{};
        curToken.makeOperator(type, std::string{c}, priority);
        tokens.push_back(curToken);
    }

    void pushBracket(std::vector<Token>& tokens, const char& c) {
        if (c == '(') {
            Token curToken{};
            curToken.makeBracket(TokenType::LEFTBRACKET, "(");
            tokens.push_back(curToken);
        }
        else if (c == ')') {
            Token curToken{};
            curToken.makeBracket(TokenType::RIGHTBRACKET, ")");
            tokens.push_back(curToken);
        }
    }

    void pushNumber(std::vector<Token>& tokens, std::string& tmpString) {
        if (tmpString.empty()) return;
        Token fullNumber{};
        fullNumber.makeNumber(TokenType::NUMBER, std::stod(tmpString));
        tokens.push_back(fullNumber);
        tmpString.clear();
    }

    void pushName(std::vector<Token>& tokens, std::string& tmpString, bool isFunction) {
        if (tmpString.empty()) return;
        Token t{};
        if (isFunction) {
            t.makeFunction(TokenType::FUNCTION, tmpString);          // exp, log, pow
        } else {
            t.makeVariable(TokenType::VARIABLE, tmpString);          // a, PI, E (константы разберёт вычислитель)
        }
        tokens.push_back(t);
        tmpString.clear();
    }

    void pushComma(std::vector<Token>& tokens) {
        Token t{};
        t.makeSymbol(TokenType::COMMA, ",");
        tokens.push_back(t);
    }

    void pushAssign(std::vector<Token>& tokens) {
        Token t{};
        t.makeSymbol(TokenType::ASSIGN, "=");
        tokens.push_back(t);
    }

}

std::vector<Token> Lexer::tokenize(const std::string& input) {

    std::vector<Token> tokens;
    std::string tmpString = "";
    size_t errorPos = 0;
    char errorChar = '\0';
    curState state = curState::START;

    for (int i = 0; i < input.length(); i++) {
        char c = input[i];
        switch (state) {
            case curState::START:
                if (c == ' ') {
                    continue;
                }
                else if (c >= '0' && c <= '9') {
                    state = curState::INT;
                    tmpString += c;
                }
                else if (c == '.') {
                    state = curState::ERROR;
                    SET_ERROR(i, c);
                    break;
                }
                else if (c == ',') {
                    bool afterArgument = !tokens.empty() &&
                        (tokens.back().getTokenType() == TokenType::RIGHTBRACKET || tokens.back().getTokenType() == TokenType::NUMBER || tokens.back().getTokenType() == TokenType::VARIABLE);
                    if (!afterArgument) {
                        state = curState::ERROR;
                        SET_ERROR(i, c);
                        break;
                    }
                    pushComma(tokens);
                    state = curState::START;
                }
                else if (c == '-' && (tokens.empty() ||
                        tokens.back().getTokenType() == TokenType::LEFTBRACKET ||
                        tokens.back().getTokenType() == TokenType::BINARYOP ||
                        tokens.back().getTokenType() == TokenType::ASSIGN ||
                        tokens.back().getTokenType() == TokenType::COMMA)) {
                    pushOperator(tokens, TokenType::UNARYOP, c, 2);
                    state = curState::START;
                }
                else if (c == '=') {
                    pushAssign(tokens);
                    state = curState::START;
                }
                else if (c == '(') {
                    pushBracket(tokens, c);
                    state = curState::START;
                }
                else if (c == ')') {
                    pushBracket(tokens, c);
                    state = curState::START;
                }
                else if (c == '+' || c == '-') {
                    pushOperator(tokens, TokenType::BINARYOP, c, 4);
                    state = curState::START;
                }
                else if (c == '*' || c == '/') {
                    pushOperator(tokens, TokenType::BINARYOP, c, 3);
                    state = curState::START;
                }
                else if (c == '^') {
                    pushOperator(tokens, TokenType::BINARYOP, c, 1);
                    state = curState::START;
                }
                else if (std::isalpha(static_cast<unsigned char>(c))) {
                    state = curState::IDENT;
                    tmpString += c;
                }
                else  {
                    state = curState::ERROR;
                    SET_ERROR(i, c);
                    break;
                }
                break;
            case curState::INT:
                if (c == ' ') {
                    pushNumber(tokens, tmpString);
                    state = curState::START;
                }
                else if (c >= '0' && c <= '9') {
                    state = curState::INT;
                    tmpString += c;
                }
                else if (c == '.') {
                    tmpString += c;
                    state = curState::FRAC_START;
                }
                else if (c == ',') {
                    pushNumber(tokens, tmpString);
                    pushComma(tokens);
                    state = curState::START;
                }
                else if (c == '+' || c == '-') {
                    pushNumber(tokens, tmpString);
                    pushOperator(tokens, TokenType::BINARYOP, c, 4);
                    state = curState::START;
                }
                else if (c == '*' || c == '/') {
                    pushNumber(tokens, tmpString);
                    pushOperator(tokens, TokenType::BINARYOP, c, 3);
                    state = curState::START;
                }
                else if (c == '^') {
                    pushNumber(tokens, tmpString);
                    pushOperator(tokens, TokenType::BINARYOP, c, 1);
                    state = curState::START;
                }
                else if (c == '=') {
                    pushNumber(tokens, tmpString);
                    pushAssign(tokens);
                    state = curState::START;
                }
                else if (c == '(' || c == ')') {
                    pushNumber(tokens, tmpString);
                    pushBracket(tokens, c);
                    state = curState::START;
                }
                else {
                    state = curState::ERROR;
                    SET_ERROR(i, c);
                    break;
                }
                break;
            case curState::FRAC_START:
                if (c >= '0' && c <= '9') {
                    state = curState::FRAC;
                    tmpString += c;
                }
                else {
                    state = curState::ERROR;
                    SET_ERROR(i, c);
                    break;
                }
                break;
            case curState::FRAC:
                if (c == ' ') {
                    pushNumber(tokens, tmpString);
                    state = curState::START;
                }
                else if (c == '+' || c == '-') {
                    pushNumber(tokens, tmpString);
                    pushOperator(tokens, TokenType::BINARYOP, c, 4);
                    state = curState::START;
                }
                else if (c == '*' || c == '/') {
                    pushNumber(tokens, tmpString);
                    pushOperator(tokens, TokenType::BINARYOP, c, 3);
                    state = curState::START;
                }
                else if (c == '^') {
                    pushNumber(tokens, tmpString);
                    pushOperator(tokens, TokenType::BINARYOP, c, 1);
                    state = curState::START;
                }
                else if (c >= '0' && c <= '9') {
                    state = curState::FRAC;
                    tmpString += c;
                }
                else if (c == '.') {
                    state = curState::ERROR;
                    SET_ERROR(i, c);
                    break;
                }
                else if (c == ',') {
                    pushNumber(tokens, tmpString);
                    pushComma(tokens);
                    state = curState::START;
                }
                else if (c == '=') {
                    pushNumber(tokens, tmpString);
                    pushAssign(tokens);
                    state = curState::START;
                }
                else if (std::isalpha(static_cast<unsigned char>(c))) {
                    state = curState::ERROR;
                    SET_ERROR(i, c);
                    break;
                }
                else if (c == '(' || c == ')') {
                    pushNumber(tokens, tmpString);
                    pushBracket(tokens, c);
                    state = curState::START;
                }
                else {
                    state = curState::ERROR;
                    SET_ERROR(i, c);
                    break;
                }
                break;
            case curState::IDENT:
                if (c == ' ') {
                    pushName(tokens, tmpString, false);
                    state = curState::START;
                }
                else if (std::isalpha(static_cast<unsigned char>(c)) ||
                            (c >= '0' && c <= '9')) {
                    tmpString += c;        // цифры внутри имени допустимы
                    }
                else if (c == ',') {
                    pushName(tokens, tmpString, false);
                    pushComma(tokens);
                    state = curState::START;
                }
                else if (c == '=') {
                    pushName(tokens, tmpString, false);
                    pushAssign(tokens);
                    state = curState::START;
                }
                else if (c == '(') {
                    pushName(tokens, tmpString, true);
                    pushBracket(tokens, c);
                    state = curState::START;
                }
                else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^' || c == ')') {
                    pushName(tokens, tmpString, false);
                    if (c == '+' || c == '-') {
                        pushOperator(tokens, TokenType::BINARYOP, c, 4);
                    }
                    else if (c == '*' || c == '/') {
                        pushOperator(tokens, TokenType::BINARYOP, c, 3);
                    }
                    else if (c == '^') {
                        pushOperator(tokens, TokenType::BINARYOP, c, 1);
                    }
                    else if (c == ')') {
                        pushBracket(tokens, c);
                    }
                    state = curState::START;
                }
                else {
                    state = curState::ERROR;
                    SET_ERROR(i, c);
                    break;
                }
                break;
            default:
                throw std::logic_error("Неизвестное состояние");
        }
        if (state == curState::ERROR) {
            throw std::invalid_argument("Неверный символ '" + std::string(1, errorChar) + "' в позиции " + std::to_string(errorPos));
        }
    }
    //для последнего токена
    if (state == curState::INT || state == curState::FRAC) {
        pushNumber(tokens, tmpString);
    }
    else if (state == curState::IDENT) {
        pushName(tokens, tmpString, false);
    }
    else if (state == curState::FRAC_START) {
        throw std::invalid_argument("Незавершённое число: после точки нет цифр");
    }

    return tokens;
}
