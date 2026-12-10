#include "translator.h"
#include <stdexcept>
#include <iostream>

std::optional<double> Translator::translate(const std::string& inputLine, std::map<std::string, double>& variables) {

    std::cout << "\n";
    std::cout << "  ========== ВХОД ==========\n";
    std::cout << "  строка:      " << inputLine << "\n";

    Lexer lexer;
    std::vector<Token> tokens = lexer.tokenize(inputLine);

    SyntaxChecker checker;
    checker.syntaxCheck(tokens);
    std::cout << "  синтаксис:   OK\n";

    // присваивание: переменная = выражение
    bool isAssign = tokens.size() >= 2 && tokens[1].getTokenType() == TokenType::ASSIGN;

    std::string name;
    auto exprStart = tokens.begin();
    if (isAssign) {
        name = tokens[0].getData();
        if (name == "PI" || name == "E" || name == "F") {
            throw std::invalid_argument("Нельзя менять константу: " + name);
        }
        exprStart += 2;   // пропускаем имя и знак '='
    }

    std::vector<Token> exprTokens(exprStart, tokens.end());

    std::cout << "  --------- ПЕРЕВОД ---------\n";
    PolConverter converter;
    polForm polInput = converter.toPolForm(exprTokens);
    std::cout << "  польская запись: ";
    polInput.print();

    PolCalculator calculator;
    double result = calculator.calculate(polInput, variables);

    std::cout << "  ---------- ИТОГ ----------\n";
    if (isAssign) {
        variables[name] = result;
        std::cout << "  присвоено:   " << name << " = " << result << "\n";
        std::cout << "  ==========================\n";
        return std::nullopt;
    }

    std::cout << "  результат:   " << result << "\n";
    std::cout << "  ==========================\n";
    return result;
}