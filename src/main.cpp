#include <iostream>

#include <MSolver.h>

constexpr std::string_view to_string(TokenType type) {
    switch (type) {
        case TokenType::NUMBER:      return "NUMBER";
        case TokenType::PLUS:        return "PLUS";
        case TokenType::MINUS:       return "MINUS";
        case TokenType::MULTIPLY:    return "MULTIPLY";
        case TokenType::DIVIDE:      return "DIVIDE";
        case TokenType::LEFT_PAREN:  return "LEFT_PAREN";
        case TokenType::RIGHT_PAREN: return "RIGHT_PAREN";
        case TokenType::FUNCTION:    return "FUNCTION";
        case TokenType::END:         return "END";
        case TokenType::INVALID:     return "INVALID";
    }
    return "UNKNOWN";
}

std::ostream& operator<<(std::ostream& os, TokenType type) {
    return os << to_string(type);
}

int main() {
    std::cout << "Please Enter an Expression: ";
    std::string expr;
    std::getline(std::cin, expr);

    try {
        std::vector<Token> tokens = tokenize(expr);
        std::deque<Token> rpn = shuntingYard(tokens);

        std::cout << "RPN: ";
        for (const auto& t : rpn) {
            std::cout << t.value << " ";
        }
        std::cout << "\n";

        double result = evaluateRPN(rpn);
        std::cout << "Result: " << result << "\n"; // Outputs: 1
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }

    return 0;
}