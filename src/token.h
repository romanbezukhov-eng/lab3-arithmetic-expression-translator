//
// Created by Безухов Роман on 11/12/26.
//

#ifndef LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_TOKEN_H
#define LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_TOKEN_H

#include <string>
#include <iostream>

// объявление нового класса TokenType
enum class TokenType {
    NUMBER,
    VARIABLE,
    FUNCTION,
    UNARYOP,
    BINARYOP,
    LEFTBRACKET,
    RIGHTBRACKET,
    COMMA,
};

struct Token {
    TokenType type;
    double value = 0; // для чисел
    std::string data = ""; // для остального
    int priority = 0;

    public:
    Token();
    Token(TokenType type_, double value_, const std::string& data_, int priority_) : type(type_), value(value_), data(data_), priority(priority_) {};

    Token makeNumber(TokenType type_, double value_) {
        type = type_;
        value = value_;
        return *this;
    }
    Token makeVariable(TokenType type_, const std::string& data_) {
        type = type_;
        data = data_;
        return *this;
    }
    Token makeBracket(TokenType type_, const std::string& data_) {
        type = type_;
        data = data_;
        return *this;
    }
    Token makeOperator(TokenType type_, const std::string& data_, int priority_) {
        type = type_;
        data = data_;
        priority = priority_;
        return *this;
    }
    Token makeConstant(TokenType type_, double value_) { // константа хоть и пишется текстом, но ей нужно значение числа
        type = type_;
        value = value_;
        return *this;
    }
    Token makeFunction(TokenType type_, const std::string& data_) {
        type = type_;
        data = data_;
        return *this;
    }
    Token makeSymbol(TokenType type_, const std::string& data_) {
        type = type_;
        data = data_;
        return *this;
    }

    TokenType getTokenType() {
        return type;
    }

    friend std::ostream& operator<<(std::ostream& os, const Token& t) {
        if (t.type == TokenType::NUMBER) {
            os << t.value;
        } else {
            os << t.data;
        }
        return os;
    }

    int getPriority() {
        return priority;
    }

    std::string getData() {
        return data;
    }

    double getValue() {
        return value;
    }
};

#endif //LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_TOKEN_H
