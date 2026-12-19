#include "pol_converter.h"

polForm PolConverter::toPolForm(const std::vector<Token>& input) {

    TStack<Token> operators{};
    polForm result{};


    for (size_t i = 0; i < input.size(); i++) {
        Token t = input[i];
        TokenType type = t.getTokenType();

        switch (type) {
            case TokenType::NUMBER:
                result.push_back(t);
                break;

            case TokenType::BINARYOP: {
                bool rightAssoc = (t.getData() == "^");
                while (!operators.empty()
                       && (operators.top().getTokenType() == TokenType::BINARYOP
                           || operators.top().getTokenType() == TokenType::UNARYOP)
                       && (rightAssoc
                           ? operators.top().getPriority() < t.getPriority()
                           : operators.top().getPriority() <= t.getPriority())) {
                    result.push_back(operators.top());
                    operators.pop();
                           }
                operators.push(t);
                break;
            }

            case TokenType::UNARYOP:
                operators.push(t);
                break;

            case TokenType::LEFTBRACKET:
                operators.push(t);
                break;

            case TokenType::RIGHTBRACKET:{
                while (!operators.empty() && operators.top().getTokenType() != TokenType::LEFTBRACKET) {
                    result.push_back(operators.top());
                    operators.pop();
                }
                if (operators.empty()) {
                    throw std::invalid_argument("Отсутствует открывающая скобка");
                }
                operators.pop();  // убираем (
                if (!operators.empty() && operators.top().getTokenType() == TokenType::FUNCTION) {
                    result.push_back(operators.top());
                    operators.pop();
                }
                break;
                }

            case TokenType::VARIABLE:
                result.push_back(t);
                break;

            case TokenType::FUNCTION:
                operators.push(t);
                break;

            case TokenType::COMMA: {
                bool found = false;
                while (!operators.empty()) {
                    if (operators.top().getTokenType() == TokenType::LEFTBRACKET) {
                        found = true;
                        break;
                    }
                    result.push_back(operators.top());
                    operators.pop();
                }
                if (!found) {
                    throw std::invalid_argument("Запятая вне скобок");
                }
                break;
            }
            
            case TokenType::ASSIGN:
                throw std::invalid_argument("Присваивание внутри выражения");
        }
    }

    while (!operators.empty()) {
        if (operators.top().getTokenType() == TokenType::LEFTBRACKET) {
            throw std::invalid_argument("Незакрытая скобка");
        }
        result.push_back(operators.top());
        operators.pop();
    }
    return result;
}
