#include <iostream>
#include <map>
#include <string>
#include <optional>
#include "../src/translator.h"

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    const UINT previousCodePage = GetConsoleOutputCP();
    const bool restoreCodePage = previousCodePage != 0 && previousCodePage != CP_UTF8
                                 && SetConsoleOutputCP(CP_UTF8);
#endif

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
            translator.translate(line, variables);
        }
        catch (const std::exception& e) {
            std::cout << "  ОШИБКА: " << e.what() << "\n";
        }
    }

#ifdef _WIN32
    if (restoreCodePage) {
        std::cout.flush();
        SetConsoleOutputCP(previousCodePage);
    }
#endif
    return 0;
}