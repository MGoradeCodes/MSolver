#include <Token.h>

#include <iostream>


std::vector<Token> tokenize(std::string s) {
    std::vector<Token> res;

    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(s[i]);

        if (std::isspace(ch)) {
            continue;
        } else if (std::isdigit(ch)) {
            std::string num;
            bool hasDot = false;

            while (i < s.size()) {
                unsigned char curr = static_cast<unsigned char>(s[i]);

                if (std::isdigit(curr)) {
                    num += s[i];
                }
                else if (s[i] == '.' && !hasDot) {
                    hasDot = true;
                    num += s[i];
                }
                else {
                    break;
                }

                ++i;
            }
            if (num.back() == '.') {
                throw std::runtime_error("Invalid trailing decimal point: " + num);
            }
            res.push_back(Token{TokenType::NUMBER, num});
            --i;
        }
        else if (s[i] == '.') {
            throw std::runtime_error("Unexpected decimal point");
        }
        else {
            switch (s[i]) {
                case '+': res.push_back(Token{TokenType::PLUS, "+"}); break;
                case '-': res.push_back(Token{TokenType::MINUS, "-"}); break;
                case '*': res.push_back(Token{TokenType::MULTIPLY, "*"}); break;
                case '/': res.push_back(Token{TokenType::DIVIDE, "/"}); break;
                case '(': res.push_back(Token{TokenType::LEFT_PAREN, "("}); break;
                case ')': res.push_back(Token{TokenType::RIGHT_PAREN, ")"}); break;
                default:
                    throw std::runtime_error(std::string("Unexpected character: ") + s[i]);
            }
        }
    }
    res.push_back(Token{TokenType::END, ""});
    return res;
}