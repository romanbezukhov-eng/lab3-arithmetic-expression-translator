#include <iostream>
#include <map>
#include <string>
#include "../src/translator.h"

int main() {
    std::map<std::string, double> variables;
    variables["PI"] = 3.14159265358979;
    variables["E"] = 2.71828182845905;
    variables["F"] = 1.6180339887;

    Translator translator;
    std::string line;

    while (true) {
        std::cout << ">>> ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        if (line.empty()) {
            continue;
        }

        try {
            double result = translator.translate(line, variables);
            std::cout << result << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }

    return 0;
}