#ifndef LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_SYNTAX_CHECKER_H
#define LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_SYNTAX_CHECKER_H
#include "token.h"
#include <vector>

class SyntaxChecker {
    public:
    void syntaxCheck(const std::vector<Token>& input);
};

#endif //LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_SYNTAX_CHECKER_H