#include "token.h"

Token Token::makeNumber(TokenType type_, double value_) {
    type = type_;
    value = value_;
    return *this;
}

Token Token::makeVariable(TokenType type_, const std::string& data_) {
    type = type_;
    data = data_;
    return *this;
}

Token Token::makeBracket(TokenType type_, const std::string& data_) {
    type = type_;
    data = data_;
    return *this;
}

Token Token::makeOperator(TokenType type_, const std::string& data_, int priority_) {
    type = type_;
    data = data_;
    priority = priority_;
    return *this;
}

Token Token::makeConstant(TokenType type_, double value_) { // константа хоть и пишется текстом, но ей нужно значение числа
    type = type_;
    value = value_;
    return *this;
}

Token Token::makeFunction(TokenType type_, const std::string& data_) {
    type = type_;
    data = data_;
    return *this;
}

Token Token::makeSymbol(TokenType type_, const std::string& data_) {
    type = type_;
    data = data_;
    return *this;
}

TokenType Token::getTokenType() {
    return type;
}

std::ostream& operator<<(std::ostream& os, const Token& t) {
    if (t.type == TokenType::NUMBER) {
        os << t.value;
    } else {
        os << t.data;
    }
    return os;
}

int Token::getPriority() {
    return priority;
}

std::string Token::getData() {
    return data;
}

double Token::getValue() {
    return value;
}
