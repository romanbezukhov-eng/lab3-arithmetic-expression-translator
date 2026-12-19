#ifndef LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_TRANSLATOR_H
#define LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_TRANSLATOR_H
#include <string>
#include <map>
#include <optional>
#include "token.h"
#include "lexer.h"
#include "pol_converter.h"
#include "pol_calculator.h"
#include "syntax_checker.h"

class Translator {
    public:

    // возвращает значение выражения, а для присваивания — пустой optional
    std::optional<double> translate(const std::string& inputLine, std::map<std::string, double>& variables);

};

#endif //LAB3_ARITHMETIC_EXPRESSION_TRANSLATOR_TRANSLATOR_H
