#include <iostream>

#include <Token.h>

constexpr std::string_view to_string(TokenType type) {
    switch (type) {
        case TokenType::NUMBER:      return "NUMBER";
        case TokenType::PLUS:        return "PLUS";
        case TokenType::MINUS:       return "MINUS";
        case TokenType::MULTIPLY:    return "MULTIPLY";
        case TokenType::DIVIDE:      return "DIVIDE";
        case TokenType::LEFT_PAREN:  return "LEFT_PAREN";
        case TokenType::RIGHT_PAREN: return "RIGHT_PAREN";
        case TokenType::END:         return "END";
        case TokenType::INVALID:     return "INVALID";
    }
    return "UNKNOWN";
}

std::ostream& operator<<(std::ostream& os, TokenType type) {
    return os << to_string(type);
}

int main() {
    std::string s;
    std::cout << "Enter Expr: ";    
    std::getline(std::cin, s);
    std::cout << "\n" << s;
    std::cout << "\n";
    std::vector<Token> res = tokenize(s);
    for(size_t i = 0; i<res.size(); i++){
        std::cout << "\n" << res[i].type << "(" << res[i].value << ")";
    }
    return 0;
}