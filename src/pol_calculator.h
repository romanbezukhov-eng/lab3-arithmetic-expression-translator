#ifndef LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_POL_CALCULATOR_H
#define LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_POL_CALCULATOR_H

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include "token.h"
#include "lexer.h"
#include "TStack.h"
#include "pol_converter.h"

class polCalculator {

    public:
    double calculate(const polForm& input, const std::map<std::string,double>& variables);

};

#endif //LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_POL_CALCULATOR_H
