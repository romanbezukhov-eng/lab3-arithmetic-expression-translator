#ifndef LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_LEXER_H
#define LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_LEXER_H

#include "token.h"
#include <vector>
#include <string>

enum class curState {
    START,
    INT,
    FRAC_START,
    FRAC,
    IDENT,
    ERROR,
};

class Lexer {
private:
    curState state = curState::START;
public:
    std::vector<Token> tokenize(const std::string& input);
};



#endif //LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_LEXER_H
