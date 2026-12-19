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
    ASSIGN,
};

struct Token {
    TokenType type;
    double value = 0; // для чисел
    std::string data = ""; // для остального
    int priority = 0;

    public:
    Token() {};
    Token(TokenType type_, double value_, const std::string& data_, int priority_) : type(type_), value(value_), data(data_), priority(priority_) {};

    Token makeNumber(TokenType type_, double value_);
    Token makeVariable(TokenType type_, const std::string& data_);
    Token makeBracket(TokenType type_, const std::string& data_);
    Token makeOperator(TokenType type_, const std::string& data_, int priority_);
    Token makeConstant(TokenType type_, double value_);
    Token makeFunction(TokenType type_, const std::string& data_);
    Token makeSymbol(TokenType type_, const std::string& data_);

    TokenType getTokenType();

    friend std::ostream& operator<<(std::ostream& os, const Token& t);

    int getPriority();
    std::string getData();
    double getValue();

};

#endif //LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_TOKEN_H
