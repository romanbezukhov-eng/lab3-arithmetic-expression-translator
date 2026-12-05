#include "pol_converter.h"

polForm polConverter::toPolForm(std::vector<Token>& input) {
    TStack<Token> operators{};
    polForm result{};
    TokenType type{};
    for (size_t i = 0; i < input.size(); i++) {
        switch (type) {
            case TokenType::NUMBER:
                result.push_back(input[i]);
                break;
        }

    }

}
