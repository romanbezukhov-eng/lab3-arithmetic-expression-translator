//
// Created by Безухов Роман on 11/12/26.
//

#ifndef LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_TOKEN_H
#define LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_TOKEN_H

// объявление нового класса TokenType
enum class TokenType {
    Number,
    Variable,
    Function,
    UnaryOp,
    BinaryOp,
    LeftBracket,
    RightBracket,
    Comma,
};

struct Token {
    TokenType type;
    double value; // для чисел
    std::string data; // для остального
    int priority;
};

#endif //LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_TOKEN_H
