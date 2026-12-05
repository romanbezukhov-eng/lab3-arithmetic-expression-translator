#ifndef LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_POL_CONVERTER_H
#define LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_POL_CONVERTER_H

#include <iostream>
#include <vector>
#include "token.h"
#include "lexer.h"
#include "TStack.h"


struct polForm {
    std::vector<Token> tokens;

    void print() const {
        for (const Token& t : tokens) {
            std::cout << t << " ";
        }
        std::cout << std::endl;
    }
};

class polConverter {

   polForm toPolForm(std::vector<Token>& input);

};

#endif //LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_POL_CONVERTER_H
