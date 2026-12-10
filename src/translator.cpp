#include "translator.h"

double Translator::translate(const std::string& inputLine, std::map<std::string, double> &variables) {

    std::cout << inputLine << std::endl;

    Lexer lexer;
    std::vector<Token> tokens = lexer.tokenize(inputLine);

    SyntaxChecker checker;
    checker.syntaxCheck(tokens);

    PolConverter converter;
    polForm polInput = converter.toPolForm(tokens);
    polInput.print();

    PolCalculator calculator;
    double result = calculator.calculate(polInput, variables);

    return result;
}
